import tkinter as tk
from game.fen       import board_to_fen
from game.constants import ROWS, COLS, CELL_SIZE

def draw_board(canvas):
    canvas.delete("all")
    for r in range(ROWS):
        for c in range(COLS):
            x1, y1 = c * CELL_SIZE, r * CELL_SIZE
            x2, y2 = x1 + CELL_SIZE, y1 + CELL_SIZE
            canvas.create_rectangle(x1, y1, x2, y2,
                                    fill="white", outline="black", width=2)

def draw_board_from_fen(canvas, board):
    # innerer Import entfernt!
    draw_board(canvas)
    canvas.delete("figure")
    for r in range(ROWS):
        for c in range(COLS):
            stack = board[r][c]
            if not stack:
                continue
            for idx, fig in enumerate(stack):
                x1 = c * CELL_SIZE + 10
                y1 = r * CELL_SIZE + 10 + idx * 5
                x2 = (c + 1) * CELL_SIZE - 10
                y2 = (r + 1) * CELL_SIZE - 10 + idx * 5
                if fig == "RG":
                    color, label = "red", "W"
                elif fig == "BG":
                    color, label = "blue", "W"
                elif fig == "r":
                    color, label = "red", "T"
                else:
                    color, label = "blue", "T"
                canvas.create_oval(x1, y1, x2, y2, fill=color, tags="figure")
                canvas.create_text((x1+x2)/2, (y1+y2)/2,
                                   text=label, fill="white", tags="figure")
            if stack[-1] in ("r","b"):
                cnt = len(stack)
                canvas.create_text(
                    c*CELL_SIZE + CELL_SIZE - 12,
                    r*CELL_SIZE + 12,
                    text=str(cnt),
                    fill="black",
                    font=("Arial", 12, "bold"),
                    tags="figure"
                )

def highlight_selection(canvas, row, col):
    x1 = col * CELL_SIZE + 5
    y1 = row * CELL_SIZE + 5
    x2 = (col + 1) * CELL_SIZE - 5
    y2 = (row + 1) * CELL_SIZE - 5
    canvas.create_oval(x1, y1, x2, y2,
                       outline="yellow", width=4, tags="highlight")
