import tkinter as tk
import gui.state as state
from gui.controller import on_cell_click
from gui.view       import draw_board, draw_board_from_bb
from game.fen       import parse_fen
from game.moves     import do_move            # für ai_vs_ai
from ki.dummy_ki.ai import find_best_move
from game.rules     import check_win_condition

def load_and_draw(canvas, fen_entry):
    """Liée FEN aus Entry, parse und zeichnet neu."""
    fen = fen_entry.get().strip()
    if not fen:
        return
    state.board_bb, state.current_player = parse_fen(fen)
    state.selected = None
    draw_board_from_bb(canvas, state.board_bb)

def start_game_gui(mode="pvp"):
    state.game_mode = mode
    state.selected = None

    # Start‐FEN
    start_fen = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    state.board_bb, state.current_player = parse_fen(start_fen)

    root = tk.Tk()
    root.title(f"Guard & Towers – {mode.upper()}")
    canvas = tk.Canvas(root, width=7*80, height=7*80)
    canvas.pack()

    control = tk.Frame(root)
    control.pack(pady=10)

    fen_entry = tk.Entry(control, width=50)
    fen_entry.insert(0, start_fen)
    fen_entry.pack(side="left", padx=5)

    tk.Button(control, text="Laden",
              command=lambda: load_and_draw(canvas, fen_entry)).pack(side="left", padx=5)

    new_btn = tk.Button(control, text="Neues Spiel",
                        command=lambda: [fen_entry.delete(0,tk.END),
                                         fen_entry.insert(0,start_fen),
                                         load_and_draw(canvas, fen_entry),
                                         new_btn.pack_forget()])
    new_btn.pack(side="left", padx=5)

    tk.Button(control, text="Zurück", command=root.destroy).pack(side="left", padx=5)

    draw_board(canvas)
    draw_board_from_bb(canvas, state.board_bb)

    if mode != "ai_vs_ai":
        canvas.bind("<Button-1>",
                    lambda e: on_cell_click(e, canvas, fen_entry, new_btn))
    else:
        # KI vs KI
        def ai_loop():
            mv = find_best_move(state.board_bb, state.current_player)
            state.board_bb = do_move(state.board_bb, mv)
            draw_board_from_bb(canvas, state.board_bb)

            res = check_win_condition(state.board_bb, state.current_player)
            if res:
                print("Spiel beendet:", res)
                new_btn.pack(pady=5)
                return

            state.current_player = "blue" if state.current_player=="red" else "red"
            root.after(500, ai_loop)

        root.after(500, ai_loop)

    root.mainloop()
