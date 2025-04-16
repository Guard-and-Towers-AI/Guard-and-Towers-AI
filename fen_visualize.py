import tkinter as tk

ROWS = 7
COLS = 7
CELL_SIZE = 80

canvas = None
board = [[[] for _ in range(COLS)] for _ in range(ROWS)]
selected_cell = None
current_player = "red"  # "red" oder "blue"

def parse_fen(fen_string):
    rows = fen_string.strip().split("/")
    new_board = [[[] for _ in range(COLS)] for _ in range(ROWS)]

    for row_index, row_str in enumerate(rows):
        col = 0
        i = 0
        while i < len(row_str):
            if col >= COLS:
                break
            token = row_str[i:i + 2]

            if token in ("RG", "BG"):
                new_board[row_index][col].append(token)
                col += 1
                i += 2
            elif row_str[i] in "rb" and i + 1 < len(row_str) and row_str[i + 1].isdigit():
                count = int(row_str[i + 1])
                new_board[row_index][col].extend([row_str[i]] * count)
                col += 1
                i += 2
            elif row_str[i].isdigit():
                col += int(row_str[i])
                i += 1
            else:
                i += 1
    return new_board


def board_to_fen(b):
    fen_rows = []
    for row in b:
        row_str = ""
        empty = 0
        for stack in row:
            if not stack:
                empty += 1
            else:
                if empty:
                    row_str += str(empty)
                    empty = 0
                if stack[-1] in ("RG", "BG"):
                    row_str += stack[-1]
                else:
                    r = stack.count("r")
                    b = stack.count("b")
                    if r:
                        row_str += f"r{r}"
                    if b:
                        row_str += f"b{b}"
        if empty:
            row_str += str(empty)
        fen_rows.append(row_str)
    return "/".join(fen_rows)


def draw_board():
    for row in range(ROWS):
        for col in range(COLS):
            x1 = col * CELL_SIZE
            y1 = row * CELL_SIZE
            x2 = x1 + CELL_SIZE
            y2 = y1 + CELL_SIZE
            color = "white" if (row + col) % 2 == 0 else "gray"
            canvas.create_rectangle(x1, y1, x2, y2, fill=color, outline="black")


def draw_board_from_fen(b):
    draw_board()
    canvas.delete("figure")
    for row in range(ROWS):
        for col in range(COLS):
            stack = b[row][col]
            if not stack:
                continue

            for idx, fig in enumerate(stack):
                x1 = col * CELL_SIZE + 10
                y1 = row * CELL_SIZE + 10 + idx * 5
                x2 = (col + 1) * CELL_SIZE - 10
                y2 = (row + 1) * CELL_SIZE - 10 + idx * 5

                if fig == "RG":
                    color = "red"
                    label = "W"
                elif fig == "BG":
                    color = "blue"
                    label = "W"
                elif fig == "r":
                    color = "red"
                    label = "T"
                elif fig == "b":
                    color = "blue"
                    label = "T"
                else:
                    continue

                canvas.create_oval(x1, y1, x2, y2, fill=color, tags="figure")
                canvas.create_text((x1 + x2) / 2, (y1 + y2) / 2, text=label, fill="white", tags="figure")


def load_fen():
    global board
    fen = fen_entry.get()
    board = parse_fen(fen)
    draw_board_from_fen(board)


def is_player_piece(piece):
    if current_player == "red":
        return piece == "r" or piece == "RG"
    else:
        return piece == "b" or piece == "BG"


def on_cell_click(event):
    global selected_cell, board, current_player

    col = event.x // CELL_SIZE
    row = event.y // CELL_SIZE

    if row < 0 or row >= ROWS or col < 0 or col >= COLS:
        return

    if selected_cell is None:
        # Figur des Spielers auswählen
        if board[row][col] and is_player_piece(board[row][col][-1]):
            selected_cell = (row, col)
            print("Ausgewählt:", board[row][col])
    else:
        src_row, src_col = selected_cell
        dst_row, dst_col = row, col
        selected_cell = None

        src_stack = board[src_row][src_col]
        dst_stack = board[dst_row][dst_col]

        if not src_stack:
            return

        top = src_stack[-1]
        dx = dst_row - src_row
        dy = dst_col - src_col

        # nur orthogonal erlaubt
        if (dx != 0 and dy != 0) or (dx == 0 and dy == 0):
            print("❌ Nur orthogonale Bewegung erlaubt.")
            return

        distance = abs(dx if dx != 0 else dy)

        step_x = dx // distance if dx != 0 else 0
        step_y = dy // distance if dy != 0 else 0

        # Prüfen ob Zwischenfelder leer sind (nur bei Soldaten)
        if top not in ("RG", "BG"):
            for i in range(1, distance):
                mx = src_row + step_x * i
                my = src_col + step_y * i
                if board[mx][my]:
                    print("🚫 Weg blockiert bei", (mx, my))
                    return

        # Wächterlogik
        if top in ("RG", "BG"):
            if distance != 1:
                print("🚫 Wächter darf nur 1 Feld gehen.")
                return
            if not dst_stack or dst_stack[-1][0].lower() != current_player[0].lower():
                # Schlag ausführen oder leer
                board[dst_row][dst_col] = [top]
                board[src_row][src_col].pop()
                print("🛡️ Wächter bewegt oder schlägt")
            else:
                print("🚫 Wächter kann keine eigenen schlagen.")
                return

        # Soldatenlogik
        else:
            if distance > len(src_stack):
                print("🚫 Zugweite zu groß.")
                return

            moving_stack = src_stack[-distance:]

            if not dst_stack:
                # einfach bewegen
                board[dst_row][dst_col].extend(moving_stack)
                board[src_row][src_col] = src_stack[:-distance]
            else:
                target_top = dst_stack[-1]

                if target_top[0] == top[0]:
                    # eigene Figuren -> zusammenführen
                    board[dst_row][dst_col].extend(moving_stack)
                    board[src_row][src_col] = src_stack[:-distance]
                elif target_top in ("RG", "BG"):
                    # gegnerischer Wächter -> darf immer geschlagen werden
                    board[dst_row][dst_col] = moving_stack
                    board[src_row][src_col] = src_stack[:-distance]
                    print(f"🏆 {current_player} hat den Wächter geschlagen!")
                    # Spielende hier möglich
                else:
                    if len(moving_stack) >= len(dst_stack):
                        board[dst_row][dst_col] = moving_stack
                        board[src_row][src_col] = src_stack[:-distance]
                        print("⚔️ Gegnerischer Stack geschlagen!")
                    else:
                        print("🚫 Stack zu schwach zum Schlagen.")
                        return

        # Nach dem Zug

        check_win_condition()
        current_player = "blue" if current_player == "red" else "red"
        draw_board_from_fen(board)
        fen_entry.delete(0, tk.END)
        fen_entry.insert(0, board_to_fen(board))
        print("Aktueller Spieler:", current_player)

        


# Prüfe Siegbedingungen
def check_win_condition():
    for row in range(ROWS):
        for col in range(COLS):
            cell = board[row][col]
            for piece in cell:
                # Gegnerischer Wächter noch da?
                if piece == "RG" and current_player == "blue":
                    break
                if piece == "BG" and current_player == "red":
                    break
            else:
                continue
            break
        else:
            continue
        break
    else:
        # Gegnerischer Wächter ist NICHT mehr auf dem Brett
        print(f"🏆 {current_player.upper()} gewinnt durch Wächter-Schlag!\n")
        print("Spiel fertig")
        return

    # Hat mein Wächter das gegnerische Heimfeld erreicht?
    if board[0][3] == ["BG"]:
        print("🏁 BLUE hat das Ziel erreicht!")
        print("Spiel fertig")
    elif board[6][3] == ["RG"]:
        print("🏁 RED hat das Ziel erreicht!")
        print("Spiel fertig")


# GUI Setup
root = tk.Tk()
root.title("Guard Tower Spiel")

canvas = tk.Canvas(root, width=COLS * CELL_SIZE, height=ROWS * CELL_SIZE)
canvas.pack()

canvas.bind("<Button-1>", on_cell_click)

control_frame = tk.Frame(root)
control_frame.pack(pady=10)

tk.Label(control_frame, text="FEN-Eingabe:").pack(side="left")
fen_entry = tk.Entry(control_frame, width=50)
fen_entry.pack(side="left")
fen_entry.insert(0, "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r")

load_button = tk.Button(control_frame, text="Laden", command=load_fen)
load_button.pack(side="left", padx=5)

load_fen()
root.mainloop()
