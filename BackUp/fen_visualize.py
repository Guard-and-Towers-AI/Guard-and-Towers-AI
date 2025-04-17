import tkinter as tk
import copy

# --- Konstanten ---
ROWS = 7
COLS = 7
CELL_SIZE = 80
MAX_DEPTH = 3  # Suchtiefe der KI

# --- Globale Variablen ---
canvas = None
board = [[[] for _ in range(COLS)] for _ in range(ROWS)]
selected_cell = None
current_player = None  # "red" oder "blue"
new_game_button = None

# --- FEN Parsing & Serialisierung ---
def parse_fen(fen_string):
    global current_player
    parts = fen_string.strip().split()
    board_part = parts[0]
    side = parts[1] if len(parts) > 1 and parts[1] in ("r","b") else "r"
    current_player = "red" if side == "r" else "blue"

    rows = board_part.split("/")
    new_board = [[[] for _ in range(COLS)] for _ in range(ROWS)]
    for r, row_str in enumerate(rows):
        c = 0; i = 0
        while i < len(row_str) and c < COLS:
            token = row_str[i:i+2]
            if token in ("RG","BG"):
                new_board[r][c].append(token)
                c += 1; i += 2
            elif row_str[i] in "rb" and i+1 < len(row_str) and row_str[i+1].isdigit():
                cnt = int(row_str[i+1])
                new_board[r][c].extend([row_str[i]] * cnt)
                c += 1; i += 2
            elif row_str[i].isdigit():
                c += int(row_str[i]); i += 1
            else:
                i += 1
    return new_board

def board_to_fen(b):
    rows = []
    for stack_row in b:
        s = ""; empty = 0
        for stack in stack_row:
            if not stack:
                empty += 1
            else:
                if empty:
                    s += str(empty); empty = 0
                top = stack[-1]
                if top in ("RG","BG"):
                    s += top
                else:
                    rc = stack.count("r"); bc = stack.count("b")
                    if rc: s += f"r{rc}"
                    if bc: s += f"b{bc}"
        if empty:
            s += str(empty)
        rows.append(s)
    return "/".join(rows)

# --- Zeichnen ---
def draw_board():
    for r in range(ROWS):
        for c in range(COLS):
            x1, y1 = c*CELL_SIZE, r*CELL_SIZE
            x2, y2 = x1+CELL_SIZE, y1+CELL_SIZE
            fill = "white" if (r+c)%2==0 else "gray"
            canvas.create_rectangle(x1, y1, x2, y2, fill=fill, outline="black")

def draw_board_from_fen(b):
    draw_board()
    canvas.delete("figure")
    for r in range(ROWS):
        for c in range(COLS):
            stack = b[r][c]
            if not stack: continue
            for idx, fig in enumerate(stack):
                x1 = c*CELL_SIZE + 10
                y1 = r*CELL_SIZE + 10 + idx*5
                x2 = (c+1)*CELL_SIZE - 10
                y2 = (r+1)*CELL_SIZE - 10 + idx*5
                if fig == "RG": color, label = "red", "W"
                elif fig == "BG": color, label = "blue", "W"
                elif fig == "r": color, label = "red", "T"
                else: color, label = "blue", "T"
                canvas.create_oval(x1, y1, x2, y2, fill=color, tags="figure")
                canvas.create_text((x1+x2)/2, (y1+y2)/2, text=label, fill="white", tags="figure")
            # Stapelhöhe für Türme
            if stack[-1] in ("r", "b"):
                cnt = len(stack)
                canvas.create_text(
                    c*CELL_SIZE + CELL_SIZE - 12,
                    r*CELL_SIZE + 12,
                    text=str(cnt), fill="black",
                    font=("Arial", 12, "bold"), tags="figure"
                )

# --- Spielsteuerung ---
def new_game():
    global board, selected_cell
    default = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    board = parse_fen(default)
    selected_cell = None
    fen_entry.delete(0, tk.END)
    fen_entry.insert(0, default)
    draw_board_from_fen(board)
    canvas.bind("<Button-1>", on_cell_click)
    new_game_button.pack_forget()
    print("Neues Spiel gestartet")

def load_fen():
    global board
    fen = fen_entry.get().strip()
    board = parse_fen(fen)
    draw_board_from_fen(board)
    print("Am Zug:", current_player)

def is_player_piece(p):
    return (current_player == "red" and p in ("r", "RG")) or \
           (current_player == "blue" and p in ("b", "BG"))

def end_game():
    canvas.unbind("<Button-1>")
    new_game_button.pack(side="left", padx=5)
    print("Spiel fertig")

def check_win_condition():
    global current_player
    opp = "BG" if current_player == "red" else "RG"
    for row in board:
        if opp in sum(row, []):
            break
    else:
        print(f"🏆 {current_player.upper()} gewinnt durch Wächter-Schlag!")
        end_game()
        return True
    if current_player == "red" and "RG" in board[6][3]:
        print("🏁 RED hat das Ziel erreicht!")
        end_game()
        return True
    if current_player == "blue" and "BG" in board[0][3]:
        print("🏁 BLUE hat das Ziel erreicht!")
        end_game()
        return True
    return False

# --- KI mit Alpha-Beta ---
def evaluate(bd):
    score = 0
    for r in range(ROWS):
        for c in range(COLS):
            stk = bd[r][c]
            if not stk: continue
            top = stk[-1]
            if top == "RG":
                score += 99 - (abs(6-r) + abs(3-c)) # RG will nach Pos (6,3)
            elif top == "BG":
                score -= 99 - (abs(r-0) + abs(c-3)) # BG will nach Pos (0,3)
            else:
                cnt = len(stk)
                score += 1*cnt if top == "r" else -1*cnt
    return score

def generate_moves(bd, player):
    moves = []
    guard, tower = ("RG","r") if player == "red" else ("BG","b")
    for sr in range(ROWS):
        for sc in range(COLS):
            stk = bd[sr][sc]
            if not stk: continue
            top = stk[-1]
            if top == guard:
                for dx, dy in [(1,0),(-1,0),(0,1),(0,-1)]:
                    dr, dc = sr+dx, sc+dy
                    if not (0<=dr<ROWS and 0<=dc<COLS): continue
                    dst = bd[dr][dc]
                    if not dst:
                        moves.append((sr, sc, dr, dc))
                    else:
                        # Capture enemy guard or tower
                        if dst[-1] not in (guard, tower):
                            moves.append((sr, sc, dr, dc))
            elif top == tower:
                for dx, dy in [(1,0),(-1,0),(0,1),(0,-1)]:
                    for dist in range(1, len(stk)+1):
                        dr, dc = sr+dx*dist, sc+dy*dist
                        if not (0<=dr<ROWS and 0<=dc<COLS): break
                        # Blockade bei Soldaten
                        blocked = False
                        for i in range(1, dist):
                            if bd[sr+dx*i][sc+dy*i]: blocked = True; break
                        if blocked: break
                        dst = bd[dr][dc]
                        if not dst:
                            moves.append((sr, sc, dr, dc))
                        else:
                            top_dst = dst[-1]
                            # Capture enemy guard
                            if top_dst in ("RG","BG") and top_dst != guard:
                                moves.append((sr, sc, dr, dc))
                                break
                            # Merge with own tower
                            if top_dst == tower:
                                moves.append((sr, sc, dr, dc))
                                continue
                            # Capture weaker enemy tower
                            if top_dst not in ("RG","BG") and len(stk) >= len(dst):
                                moves.append((sr, sc, dr, dc))
                                break
    return moves

def do_move(bd, move):
    b2 = copy.deepcopy(bd)
    sr, sc, dr, dc = move
    src, dst = b2[sr][sc], b2[dr][dc]
    top = src[-1]
    if top in ("RG","BG"):
        b2[dr][dc] = [top]
        src.pop()
    else:
        dx, dy = dr-sr, dc-sc
        dist = abs(dx if dx else dy)
        moving = src[-dist:]
        if not dst or dst[-1][0] == top:
            dst.extend(moving)
        else:
            top_dst = dst[-1]
            # Capture guard or weaker tower
            if top_dst in ("RG","BG") or len(moving) >= len(dst):
                b2[dr][dc] = moving
        b2[sr][sc] = src[:-dist]
    return b2

def check_win_sim(bd, player):
    opp = "BG" if player == "red" else "RG"
    for row in bd:
        if opp in sum(row, []): break
    else: return True
    if player == "red" and "RG" in bd[6][3]: return True
    if player == "blue" and "BG" in bd[0][3]: return True
    return False

def alpha_beta(bd, depth, a, b, maximizing):
    player = "red" if maximizing else "blue"
    if depth == 0 or check_win_sim(bd, player):
        return evaluate(bd)
    moves = generate_moves(bd, player)
    if not moves:
        return evaluate(bd)
    if maximizing:
        value = -float('inf')
        for m in moves:
            val = alpha_beta(do_move(bd, m), depth-1, a, b, False)
            value = max(value, val); a = max(a, value)
            if a >= b: break
        return value
    else:
        value = float('inf')
        for m in moves:
            val = alpha_beta(do_move(bd, m), depth-1, a, b, True)
            value = min(value, val); b = min(b, value)
            if b <= a: break
        return value

def find_best_move(bd):
    maximizing = (current_player == "red")
    best_val = -float('inf') if maximizing else float('inf')
    best_move = None
    for m in generate_moves(bd, current_player):
        val = alpha_beta(do_move(bd, m), MAX_DEPTH-1, -float('inf'), float('inf'), not maximizing)
        if (maximizing and val > best_val) or (not maximizing and val < best_val):
            best_val, best_move = val, m
    return best_move

# --- Klick-Handler inkl. Mensch + KI ---
def on_cell_click(event):
    global selected_cell, board, current_player
    c = event.x // CELL_SIZE; r = event.y // CELL_SIZE
    if not (0 <= r < ROWS and 0 <= c < COLS): return
    if selected_cell is None:
        if board[r][c] and is_player_piece(board[r][c][-1]):
            selected_cell = (r, c)
            print("Ausgewählt:", board[r][c])
    else:
        sr, sc = selected_cell; dr, dc = r, c; selected_cell = None
        move = (sr, sc, dr, dc)
        if move not in generate_moves(board, current_player):
            print("Ungültiger Zug")
            return
        board = do_move(board, move)
        # 1) Draw & FEN update
        draw_board_from_fen(board)
        fen_entry.delete(0, tk.END)
        side = 'r' if current_player == 'red' else 'b'
        fen_entry.insert(0, f"{board_to_fen(board)} {side}")
        # 2) Sieg prüfen
        if check_win_condition(): return
        # 3) Wechsel & KI
        current_player = 'blue' if current_player == 'red' else 'red'
        print("Am Zug:", current_player)
        if current_player == 'blue':
            ai_move = find_best_move(board)
            print("KI zieht:", ai_move)
            board = do_move(board, ai_move)
            draw_board_from_fen(board)
            fen_entry.delete(0, tk.END)
            side = 'r' if current_player=='red' else 'b'
            fen_entry.insert(0, f"{board_to_fen(board)} {side}")
            if check_win_condition(): return
            current_player = 'red'
            print("Am Zug:", current_player)

# --- GUI Setup ---
root = tk.Tk()
root.title("Guard Tower mit KI")

canvas = tk.Canvas(root, width=COLS*CELL_SIZE, height=ROWS*CELL_SIZE)
canvas.pack()
canvas.bind("<Button-1>", on_cell_click)

control_frame = tk.Frame(root)
control_frame.pack(pady=10)

tk.Label(control_frame, text="FEN & Zug:").pack(side="left")
fen_entry = tk.Entry(control_frame, width=60)
fen_entry.pack(side="left")
fen_entry.insert(0, "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r")

load_button = tk.Button(control_frame, text="Laden", command=load_fen)
load_button.pack(side="left", padx=5)

new_game_button = tk.Button(control_frame, text="Neues Spiel", command=new_game)
# erscheint erst nach Sieg

# Initialisieren
load_fen()
root.mainloop()
