import tkinter as tk
import gui.model as model
import gui.view  as view
import gui.controller as ctrl
from game.constants import ROWS, COLS, CELL_SIZE
from gui.view       import LEFT_MARGIN, BOTTOM_MARGIN, TOP_MARGIN


# Ganz oben, einmalig:
DEFAULT_FEN = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"

def start_game_gui(mode="pvp"):
    model.game_mode = mode
    root = tk.Tk()
    root.title("Guard Towers")


    status_label = tk.Label(root, text="", font=("Arial", 16, "bold"))
    status_label.pack(pady=(10,0))

    canvas = tk.Canvas(
        root,
        width  = LEFT_MARGIN + COLS * CELL_SIZE,
        height = TOP_MARGIN + ROWS * CELL_SIZE + BOTTOM_MARGIN
    )    
    canvas.pack()
    control = tk.Frame(root)
    control.pack(pady=10)

    tk.Label(control, text="FEN & Zug:").pack(side="left")
    fen_entry = tk.Entry(control, width=60)
    fen_entry.pack(side="left")

    tk.Button(control, text="Laden", command=lambda: [
        model.load_fen(fen_entry.get().strip()),
        view.draw_board_from_fen(canvas, model.board),
        print("Am Zug:", model.current_player)
    ]).pack(side="left", padx=5)

    def restart_game():
        status_label.config(text="")        
        model.load_fen(DEFAULT_FEN)
        fen_entry.delete(0, tk.END)
        fen_entry.insert(0, DEFAULT_FEN)
        view.draw_board_from_fen(canvas, model.board)
        canvas.bind("<Button-1>", lambda e: ctrl.on_cell_click(e, canvas, fen_entry, new_btn, status_label))

    new_btn = tk.Button(control, text="Neues Spiel", command=restart_game)
    new_btn.pack(side="left", padx=5)

    tk.Button(control, text="Zurück zum Start", command=lambda: ctrl.return_to_start(root)).pack(side="left", padx=5)

    # Initialer Aufbau
    view.draw_board(canvas)
    restart_game()  # setzt Modell, FEN‐Entry und zeichnet Board

    canvas.bind("<Button-1>", lambda e: ctrl.on_cell_click(e, canvas, fen_entry, new_btn, status_label=status_label))

    if mode == "ai_vs_ai":
        canvas.unbind("<Button-1>")
        def loop_ai():
            res, mv = model.ai_turn()
            view.draw_board_from_fen(canvas, model.board)
            if res:
                status_label.config(text=f"🏆 {model.current_player.upper()} WINS!")
                new_btn.pack(side="left")
                return
            print(f"KI zieht: {mv}")
            root.after(500, loop_ai)
        root.after(500, loop_ai)

    root.mainloop()