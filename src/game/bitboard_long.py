import enum
import tkinter as tk
from tkinter import messagebox
import re

# --- Bitboard-Konstanten ---
BOARD_SIZE = 7
NUM_SQUARES = BOARD_SIZE * BOARD_SIZE

# Orthogonale Richtungen: Delta in Index-Schritten
DIRECTIONS = {
    'N': -BOARD_SIZE,
    'S': BOARD_SIZE,
    'W': -1,
    'E': 1,
}

class Player(enum.Enum):
    BLUE = 0  # entspricht Weiß: blau
    RED  = 1  # entspricht Schwarz: rot

class GameState:
    # Default-FEN für Startposition
    DEFAULT_FEN = (
        "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    )

    def __init__(self, fen: str = None):
        # Guard-Bitboards
        self.guards = {Player.BLUE: 0, Player.RED: 0}
        # Unary-Bitboards für Stapelhöhen
        self.levels = [0] * 7
        # Stellung setzen
        self.set_position_from_fen(fen or self.DEFAULT_FEN)

    def set_position_from_fen(self, fen: str):
        """
        Liest eine FEN-ähnliche Zeichenkette:
          - Zeilen durch '/'
          - 'rN' roter Turm-Höhe N, 'bN' blauer Turm-Höhe N
          - 'RG' roter Guard, 'BG' blauer Guard
          - Ziffern für leere Felder
          - Am Ende ' r' oder ' b' für rot/blau am Zug
          - Ignoriert Zeilenumbrüche und zusätzliche Leerzeichen im Board-Teil
        """
        # Rücksetzen der Bitboards
        self.guards = {Player.BLUE: 0, Player.RED: 0}
        self.levels = [0] * 7
        # Bereinige FEN: Newlines zu Leerzeichen, trim
        fen_clean = fen.replace('\n', ' ').strip()
        # FEN in Board-Teil und Side-Part aufteilen (letztes Feld)
        board_str, sep, side_str = fen_clean.rpartition(' ')
        if not sep:
            raise ValueError(f"Ungültige FEN (kein Side-Part): {fen}")
        # Entferne eingeblendete Leerzeichen im Board-String
        board_str = board_str.replace(' ', '')
        rows = board_str.split('/')
        if len(rows) != BOARD_SIZE:
            raise ValueError(f"Falsche Zeilenanzahl in FEN: {len(rows)} statt {BOARD_SIZE}")
        # Regex für Tokens: RG, BG, rN, bN oder Ziffern
        token_re = re.compile(r'RG|BG|[rb]\d?|\d+')
        # Parsen jeder Zeile
        for r, row in enumerate(rows):
            col = 0
            for tok in token_re.findall(row):
                if tok.isdigit():
                    col += int(tok)
                elif tok == 'RG':
                    idx = r * BOARD_SIZE + col
                    self.guards[Player.RED] |= 1 << idx
                    col += 1
                elif tok == 'BG':
                    idx = r * BOARD_SIZE + col
                    self.guards[Player.BLUE] |= 1 << idx
                    col += 1
                elif tok[0] in ('r', 'b'):
                    color = Player.RED if tok[0] == 'r' else Player.BLUE
                    height = int(tok[1]) if len(tok) > 1 else 1
                    idx = r * BOARD_SIZE + col
                    for h in range(height):
                        self.levels[h] |= 1 << idx
                    col += 1
                else:
                    raise ValueError(f"Unbekanntes Token in FEN: {tok}")
            if col != BOARD_SIZE:
                raise ValueError(f"Zeile {r} enthält {col} statt {BOARD_SIZE} Spalten")
        # Seite am Zug
        s = side_str.lower()
        if s == 'r':
            self.to_move = Player.RED
        elif s == 'b':
            self.to_move = Player.BLUE
        else:
            raise ValueError(f"Ungültiger Zug-Token: {side_str}")

    def _height_at(self, idx: int) -> int:
        mask = 1 << idx
        return sum(1 for lvl in self.levels if lvl & mask)

    def valid_guard_move(self, from_idx: int, to_idx: int) -> bool:
        # Nur orthogonal um 1 Feld
        delta = to_idx - from_idx
        if delta not in DIRECTIONS.values():
            return False
        if abs(delta) == 1 and from_idx // BOARD_SIZE != to_idx // BOARD_SIZE:
            return False
        # Ziel darf nicht von eigenem Guard belegt sein
        if (self.guards[self.to_move] >> to_idx) & 1:
            return False
        return True

    def _opponent(self) -> Player:
        return Player.RED if self.to_move == Player.BLUE else Player.BLUE

    def make_guard_move(self, from_idx: int, to_idx: int):
        m_from = 1 << from_idx
        m_to = 1 << to_idx
        # Move und eventuelles Schlagen
        self.guards[self.to_move] = (self.guards[self.to_move] & ~m_from) | m_to
        opp = self._opponent()
        if (self.guards[opp] & m_to):
            self.guards[opp] &= ~m_to
        # Seitenwechsel
        self.to_move = opp

class GameGUI(tk.Frame):
    def __init__(self, master, state: GameState):
        super().__init__(master)
        self.state = state
        self.cell_size = 60
        size = BOARD_SIZE * self.cell_size
        self.canvas = tk.Canvas(self, width=size, height=size)
        self.canvas.pack()
        self.pack()
        self.selected = None
        self.draw_board()
        self.canvas.bind("<Button-1>", self.on_click)

    def draw_board(self):
        self.canvas.delete("all")
        for r in range(BOARD_SIZE):
            for c in range(BOARD_SIZE):
                x0, y0 = c*self.cell_size, r*self.cell_size
                x1, y1 = x0+self.cell_size, y0+self.cell_size
                self.canvas.create_rectangle(x0, y0, x1, y1, fill='#EEE', outline='#333')
                idx = r * BOARD_SIZE + c
                # Guards
                for player, color in [(Player.BLUE, 'blue'), (Player.RED, 'red')]:
                    if (self.state.guards[player] >> idx) & 1:
                        self.canvas.create_oval(x0+10, y0+10, x1-10, y1-10, fill=color)
                # Stapelhöhe anzeigen
                h = self.state._height_at(idx)
                if h:
                    self.canvas.create_text(x0+self.cell_size/2, y1-15,
                                             text=str(h), font=('Arial', 14, 'bold'))
        turn = 'Blau' if self.state.to_move == Player.BLUE else 'Rot'
        self.master.title(f"Guard & Towers - Am Zug: {turn}")

    def on_click(self, event):
        c, r = event.x//self.cell_size, event.y//self.cell_size
        if not (0 <= c < BOARD_SIZE and 0 <= r < BOARD_SIZE): return
        idx = r * BOARD_SIZE + c
        if self.selected is None:
            if (self.state.guards[self.state.to_move] >> idx) & 1:
                self.selected = idx
                x0, y0 = c*self.cell_size, r*self.cell_size
                x1, y1 = x0+self.cell_size, y0+self.cell_size
                self.sel_rect = self.canvas.create_rectangle(x0, y0, x1, y1,
                                                             outline='green', width=3)
        else:
            if self.state.valid_guard_move(self.selected, idx):
                self.state.make_guard_move(self.selected, idx)
            else:
                messagebox.showwarning("Ungültiger Zug",
                                       "Nur orthogonale Moves auf leere Felder oder Schlagzug erlaubt.")
            self.selected = None
            self.canvas.delete(getattr(self, 'sel_rect', None))
            self.draw_board()

if __name__ == '__main__':
    state = GameState()
    root = tk.Tk()
    GameGUI(root, state).mainloop()
