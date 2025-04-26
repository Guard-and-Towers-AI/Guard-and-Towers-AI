# view.py
from game.constants import ROWS, COLS, CELL_MASK
import tkinter as tk

def draw_board(canvas):
    canvas.delete("all")
    for r in range(ROWS):
        for c in range(COLS):
            x1, y1 = c*80, r*80
            x2, y2 = x1+80, y1+80
            canvas.create_rectangle(x1,y1,x2,y2,fill="white",outline="black",width=2)

def draw_board_from_bb(canvas, bb):
    draw_board(canvas)
    for idx in range(ROWS*COLS):
        mask = 1<<idx
        r, c = divmod(idx, COLS)
        x,y = c*80, r*80

        # 1) Farbe bestimmen + Label
        if bb.red_guards & mask:
            color, label = "red", "W"
        elif bb.blue_guards & mask:
            color, label = "blue", "W"
        elif bb.tower_red & mask:
            color, label = "red", "T"
        elif bb.tower_blue & mask:
            color, label = "blue", "T"
        else:
            continue  # leer

        # 2) Stapel zeichnen
        height = max(h for h,m in enumerate(bb.towers_h) if m & mask)
        for i in range(height):
            canvas.create_oval(x+10, y+10+i*5, x+70, y+70+i*5, fill=color, tags="fig")

        # 3) Label ("W" oder "T")
        canvas.create_text(x+40, y+40, text=label,
                           fill="white", font=("Arial", 16, "bold"),
                           tags="fig")