import tkinter as tk
from game.fen       import board_to_fen
from game.constants import (
    ROWS, COLS, CELL_SIZE,
    LABEL_MARGIN_LEFT, LABEL_MARGIN_BOTTOM
)

LINE_WIDTH = 2       # Breite der Gitternetz-Linien
LEFT_MARGIN   = 30   # Platz für Zeilenziffern
BOTTOM_MARGIN = 30   # Platz für Spaltenbuchstaben
TOP_MARGIN  = LINE_WIDTH

def draw_board(canvas):
    canvas.delete("all")

    # Zeichne das Gitter: x verschoben um LEFT_MARGIN, y ab 0
    for r in range(ROWS + 1):
        y = TOP_MARGIN + r * CELL_SIZE
        canvas.create_line(
            LEFT_MARGIN, y,
            LEFT_MARGIN + COLS * CELL_SIZE, y,
            width=LINE_WIDTH
        )
    for c in range(COLS + 1):
        x = LEFT_MARGIN + c * CELL_SIZE
        canvas.create_line(x, TOP_MARGIN, x, TOP_MARGIN + ROWS * CELL_SIZE, width=LINE_WIDTH)

    _draw_axis_labels(canvas)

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
                x1 = LEFT_MARGIN + c * CELL_SIZE + 10
                y1 = r * CELL_SIZE + 10 + idx * 5
                x2 = LEFT_MARGIN + (c + 1) * CELL_SIZE - 10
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
                    LEFT_MARGIN + c * CELL_SIZE + CELL_SIZE - 12,
                    r*CELL_SIZE + 12,
                    text=str(cnt),
                    fill="black",
                    font=("Arial", 12, "bold"),
                    tags="figure"
                )

def highlight_selection(canvas, row, col):
    x1 = LEFT_MARGIN + col * CELL_SIZE + 5
    y1 = row * CELL_SIZE + 5
    x2 = LEFT_MARGIN + (col + 1) * CELL_SIZE - 5
    y2 = (row + 1) * CELL_SIZE - 5
    canvas.create_oval(x1, y1, x2, y2,
                       outline="yellow", width=4, tags="highlight")

def _draw_axis_labels(canvas):
    # — Spaltenbuchstaben unterhalb —
    for c in range(COLS):
        letter = chr(ord('A') + c)
        x = LEFT_MARGIN + c * CELL_SIZE + CELL_SIZE/2
        y = ROWS * CELL_SIZE + BOTTOM_MARGIN/2
        canvas.create_text(
            x, y,
            text=letter,
            font=("Arial", 12, "bold")
        )

    # — Zeilenziffern links daneben —
    for r in range(ROWS):
        number = ROWS - r
        x = LEFT_MARGIN/2
        y = r * CELL_SIZE + CELL_SIZE/2
        canvas.create_text(
            x, y,
            text=str(number),
            font=("Arial", 12, "bold")
        )