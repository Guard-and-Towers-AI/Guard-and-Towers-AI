import tkinter as tk
from constants import ROWS, COLS, CELL_SIZE
from game import parse_fen, board_to_fen, is_player_piece, check_win_condition, generate_moves, do_move
from alpha_beta import find_best_move

# --- Globale State ---
canvas = None
board = []
current_player = None
selected_cell = None
new_game_button = None

# --- Zeichnen ---
def draw_board():
    for r in range(ROWS):
        for c in range(COLS):
            x1, y1 = c*CELL_SIZE, r*CELL_SIZE
            x2, y2 = x1+CELL_SIZE, y1+CELL_SIZE
            color = "white" if (r+c)%2==0 else "gray"
            canvas.create_rectangle(x1, y1, x2, y2, fill=color, outline="black")


def draw_board_from_fen():
    draw_board(); canvas.delete("figure")
    for r in range(ROWS):
        for c in range(COLS):
            stack = board[r][c]
            if not stack: continue
            for idx, fig in enumerate(stack):
                x1 = c*CELL_SIZE+10; y1 = r*CELL_SIZE+10+idx*5
                x2 = (c+1)*CELL_SIZE-10; y2 = (r+1)*CELL_SIZE-10+idx*5
                if fig=="RG": color,label="red","W"
                elif fig=="BG": color,label="blue","W"
                elif fig=="r": color,label="red","T"
                else: color,label="blue","T"
                canvas.create_oval(x1,y1,x2,y2,fill=color,tags="figure")
                canvas.create_text((x1+x2)/2,(y1+y2)/2,text=label,fill="white",tags="figure")
            if stack[-1] in ("r","b"):
                cnt = len(stack)
                canvas.create_text(c*CELL_SIZE+CELL_SIZE-12, r*CELL_SIZE+12,
                                   text=str(cnt), fill="black",
                                   font=("Arial",12,"bold"), tags="figure")

# --- GUI-Callbacks ---
def new_game():
    global board, current_player, selected_cell
    fen = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    board, side = parse_fen(fen)
    current_player = "red" if side=="r" else "blue"
    selected_cell = None
    fen_entry.delete(0, tk.END); fen_entry.insert(0, fen)
    draw_board_from_fen(); canvas.bind("<Button-1>", on_cell_click)
    new_game_button.pack_forget()
    print("Neues Spiel gestartet")


def load_fen():
    global board, current_player, selected_cell
    fen = fen_entry.get().strip()
    board, side = parse_fen(fen)
    current_player = "red" if side=="r" else "blue"
    selected_cell = None
    draw_board_from_fen()
    print("Am Zug:", current_player)


def on_cell_click(event):
    global selected_cell, board, current_player
    c = event.x // CELL_SIZE; r = event.y // CELL_SIZE
    if not (0<=r<ROWS and 0<=c<COLS): return
    if selected_cell is None:
        if board[r][c] and is_player_piece(board[r][c][-1], current_player):
            selected_cell = (r,c)
    else:
        sr,sc = selected_cell; dr,dc = r,c; selected_cell=None
        move = (sr, sc, dr, dc)
        if move not in generate_moves(board, current_player):
            print("Ungültiger Zug"); return
        board = do_move(board, move)
        draw_board_from_fen()
        fen = board_to_fen(board, 'r' if current_player=='red' else 'b')
        fen_entry.delete(0,tk.END); fen_entry.insert(0, fen)
        # Sieg prüfen und Nachricht ausgeben
        result = check_win_condition(board, current_player)
        if result:
            if result == "guard_capture":
                print(f"🏆 {current_player.upper()} hat den Wächter geschlagen!")
            elif result == "goal":
                msg = "RED" if current_player=="red" else "BLUE"
                print(f"🏁 {msg} hat das Ziel erreicht!")
            canvas.unbind("<Button-1>")
            new_game_button.pack(side="left")
            return
        # Wechsel zu KI
        current_player = 'blue' if current_player=='red' else 'red'
        print("KI zieht...")
        ai_move = find_best_move(board, current_player)
        board = do_move(board, ai_move)
        draw_board_from_fen()
        fen = board_to_fen(board, 'r' if current_player=='red' else 'b')
        fen_entry.delete(0,tk.END); fen_entry.insert(0, fen)
        result = check_win_condition(board, current_player)
        if result:
            if result == "guard_capture":
                print(f"🏆 {current_player.upper()} hat den Wächter geschlagen!")
            elif result == "goal":
                msg = "RED" if current_player=="red" else "BLUE"
                print(f"🏁 {msg} hat das Ziel erreicht!")
            canvas.unbind("<Button-1>")
            new_game_button.pack(side="left")
            return
        current_player = 'red'
        print("Am Zug:", current_player)

# --- Main GUI Setup ---
root = tk.Tk(); root.title("Guard Tower mit KI")
canvas = tk.Canvas(root, width=COLS*CELL_SIZE, height=ROWS*CELL_SIZE)
canvas.pack();
canvas.bind("<Button-1>", on_cell_click)

control_frame = tk.Frame(root); control_frame.pack(pady=10)
tk.Label(control_frame, text="FEN & Zug:").pack(side="left")
fen_entry = tk.Entry(control_frame, width=60); fen_entry.pack(side="left")
fen_entry.insert(0, "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r")

load_button = tk.Button(control_frame, text="Laden", command=load_fen)
load_button.pack(side="left", padx=5)
new_game_button = tk.Button(control_frame, text="Neues Spiel", command=new_game)

load_fen(); root.mainloop()