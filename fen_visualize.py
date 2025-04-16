import tkinter as tk

ROWS = 7
COLS = 7
CELL_SIZE = 80

canvas = None
board = [[[] for _ in range(COLS)] for _ in range(ROWS)]
selected_cell = None


def parse_fen(fen_string):
    rows = fen_string.strip().split("/")
    new_board = [[[] for _ in range(COLS)] for _ in range(ROWS)]

    if len(rows) != ROWS:
        print("❌ Der FEN-String muss genau 7 Reihen enthalten.")
        return new_board

    for row_index, row_str in enumerate(rows):
        col = 0
        i = 0
        while i < len(row_str):
            if col >= COLS:
                print(f"⚠️ Zu viele Spalten in Zeile {row_index + 1}")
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
                print(f"⚠️ Ungültiges Zeichen in FEN: {row_str[i]}")
                i += 1

    return new_board


def board_to_fen(b):
    fen_rows = []
    for row in b:
        row_str = ""
        empty_count = 0
        for stack in row:
            if not stack:
                empty_count += 1
            else:
                if empty_count:
                    row_str += str(empty_count)
                    empty_count = 0
                if stack[-1] in ("RG", "BG"):
                    row_str += stack[-1]
                else:
                    count_r = stack.count("r")
                    count_b = stack.count("b")
                    if count_r:
                        row_str += f"r{count_r}"
                    if count_b:
                        row_str += f"b{count_b}"
        if empty_count:
            row_str += str(empty_count)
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


def on_cell_click(event):
    global selected_cell, board

    col = event.x // CELL_SIZE
    row = event.y // CELL_SIZE

    if row < 0 or row >= ROWS or col < 0 or col >= COLS:
        return

    if selected_cell is None:
        # Erste Auswahl
        if board[row][col]:
            selected_cell = (row, col)
            print("Figur gewählt:", board[row][col][-1])
    else:
        src_row, src_col = selected_cell
        dst_row, dst_col = row, col

        # Nur orthogonale Bewegung um 1 Feld erlaubt
        if (abs(src_row - dst_row) == 1 and src_col == dst_col) or \
           (abs(src_col - dst_col) == 1 and src_row == dst_row):

            if board[src_row][src_col]:
                top = board[src_row][src_col][-1]

                # Wächter darf nicht gestapelt werden
                if top in ("RG", "BG") and board[dst_row][dst_col]:
                    print("❌ Wächter kann nicht auf einen Stack gezogen werden.")
                else:
                    board[dst_row][dst_col].append(board[src_row][src_col].pop())
                    selected_cell = None
                    draw_board_from_fen(board)
                    fen_string = board_to_fen(board)
                    fen_entry.delete(0, tk.END)
                    fen_entry.insert(0, fen_string)
                    print("✅ Zug erfolgreich. Neuer FEN:", fen_string)
        else:
            print("❌ Ungültiger Zug.")
            selected_cell = None


# GUI Setup
root = tk.Tk()
root.title("FEN-Spielbrett mit Bewegung")

canvas = tk.Canvas(root, width=COLS * CELL_SIZE, height=ROWS * CELL_SIZE)
canvas.pack()

canvas.bind("<Button-1>", on_cell_click)

control_frame = tk.Frame(root)
control_frame.pack(pady=10)

tk.Label(control_frame, text="FEN-Eingabe:").pack(side="left")
fen_entry = tk.Entry(control_frame, width=50)
fen_entry.pack(side="left")
fen_entry.insert(0, "r3RG2/7/7/7/7/7/2BGb3")

load_button = tk.Button(control_frame, text="Laden", command=load_fen)
load_button.pack(side="left", padx=5)

# Initialisierung
load_fen()
root.mainloop()
