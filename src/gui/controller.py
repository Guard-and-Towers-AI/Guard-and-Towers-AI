import tkinter as tk
import gui.state as state
from game.moves       import generate_moves, do_move
from game.rules       import check_win_condition, is_player_piece
from ki.dummy_ki.ai   import find_best_move
from gui.view         import draw_board_from_bb
from game.fen import board_to_fen


def on_cell_click(event, canvas, fen_entry, new_btn):
    c = event.x // 80; r = event.y // 80
    if not (0 <= r < 7 and 0 <= c < 7):
        return
    idx = r*7 + c
    bit = 1 << idx

    # 1) Auswahlphase
    if state.selected is None:
        # nur, wenn hier eine eigene Figur steht (Guard oder über Stapel)
        if is_player_piece(bit, state.current_player, state.board_bb) or any(src==idx for src,dst in generate_moves(state.board_bb, state.current_player)):
            state.selected = idx
            canvas.delete("sel")
            canvas.create_rectangle(
                c*80+4, r*80+4, c*80+76, r*80+76,
                outline="yellow", width=4, tag="sel"
            )
    # 2) Ziehphase
    else:
        src = state.selected
        dst = idx
        state.selected = None
        canvas.delete("sel")

        move = (src, dst)
        if move not in generate_moves(state.board_bb, state.current_player):
            print("Ungültiger Zug!")
            return

        # Zug ausführen
        state.board_bb = do_move(state.board_bb, move)
        draw_board_from_bb(canvas, state.board_bb)
        fen_entry.delete(0, tk.END)
        fen_entry.insert(0, board_to_fen(state.board_bb, 'r' if state.current_player=='red' else 'b'))

        # Sieg prüfen
        res = check_win_condition(state.board_bb, state.current_player)
        if res:
            print(state.current_player, "hat gewonnen:", res)
            canvas.unbind("<Button-1>")
            new_btn.pack(pady=5)
            return

        # Spieler wechseln / KI einbinden
        if state.game_mode == "pvp":
            state.current_player = "blue" if state.current_player == "red" else "red"
        elif state.game_mode == "pve":
            # jetzt KI-Zug
            state.current_player = "blue"
            ai_move = find_best_move(state.board_bb, state.current_player)
            state.board_bb = do_move(state.board_bb, ai_move)
            draw_board_from_bb(canvas, state.board_bb)

            res = check_win_condition(state.board_bb, state.current_player)
            if res:
                print("KI hat gewonnen:", res)
                canvas.unbind("<Button-1>")
                new_btn.pack(pady=5)
                return

            state.current_player = "red"
        # bei ai_vs_ai passiert das alles in game_gui, hier nicht nötig
