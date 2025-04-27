import tkinter as tk
from game.constants import CELL_SIZE
from game.moves      import generate_moves, do_move
from game.rules      import is_player_piece, check_win_condition
from game.fen        import board_to_fen
import gui.model as model
import gui.view  as view

selected_cell = None
selected_highlight_id = None


def on_cell_click(event, canvas, fen_entry, new_game_button, status_label):
    global selected_cell, selected_highlight_id

    x_adj = event.x - view.LEFT_MARGIN
    y_adj = event.y - view.TOP_MARGIN

    c = x_adj // CELL_SIZE
    r = y_adj // CELL_SIZE

    if not (0 <= r < view.ROWS and 0 <= c < view.COLS):
        return
    if selected_cell == (r, c):
        selected_cell = None
        canvas.delete("highlight")
        return
    if selected_cell is None:
        top = model.board[r][c][-1] if model.board[r][c] else None
        if top and is_player_piece(top, model.current_player):
            selected_cell = (r, c)
            view.highlight_selection(canvas, r, c)
    else:
        sr, sc = selected_cell
        move = (sr, sc, r, c)
        selected_cell = None
        canvas.delete("highlight")
        if move not in generate_moves(model.board, model.current_player):
            print("Ungültiger Zug")
            return
        model.board = do_move(model.board, move)
        update_fen(fen_entry)
        view.draw_board_from_fen(canvas, model.board)
        check_and_continue(canvas, fen_entry, new_game_button, status_label)


def update_fen(fen_entry):
    side = 'r' if model.current_player == 'red' else 'b'
    fen_entry.delete(0, tk.END)
    fen_entry.insert(0, board_to_fen(model.board, side))


def check_and_continue(canvas, fen_entry, new_game_button, status_label):
    result = check_win_condition(model.board, model.current_player)
    if result:
        if result == 'guard_capture':
            if model.current_player == 'red' and 'RG' in model.board[6][3]:
                msg = f"{model.current_player.upper()} hat den Wächter geschlagen und das Ziel eingenommen!"
            elif model.current_player == 'blue' and 'BG' in model.board[0][3]:
                msg = f"{model.current_player.upper()} hat den Wächter geschlagen und das Ziel eingenommen!"
            else:
                msg = f"{model.current_player.upper()} hat den Wächter geschlagen!"
        else:
            msg = f"{model.current_player.upper()} hat das Ziel erreicht!"

        status_label.config(text=msg)
        canvas.unbind("<Button-1>")
        new_game_button.pack(side="left")
        return

    model.current_player = 'blue' if model.current_player == 'red' else 'red'

    from gui import model as m
    if model.game_mode == 'pve' and model.current_player == m.ai_player:
        print("KI zieht...")
        res, move = model.ai_turn()
        view.draw_board_from_fen(canvas, model.board)
        update_fen(fen_entry)
        if res:
            if res == 'guard_capture':
                if model.current_player == 'red' and 'RG' in model.board[6][3]:
                    msg = f"{model.current_player.upper()} hat den Wächter geschlagen und das Ziel eingenommen!"
                elif model.current_player == 'blue' and 'BG' in model.board[0][3]:
                    msg = f"{model.current_player.upper()} hat den Wächter geschlagen und das Ziel eingenommen!"
                else:
                    msg = f"{model.current_player.upper()} hat den Wächter geschlagen!"
            else:
                msg = f"{model.current_player.upper()} hat das Ziel erreicht!"

            status_label.config(text=msg)
            canvas.unbind("<Button-1>")
            new_game_button.pack(side="left")
            return
        model.current_player = m.human_player


def return_to_start(window):
    import gui.game_gui as gg
    if gg.ai_after_id is not None:
        window.after_cancel(gg.ai_after_id)
        gg.ai_after_id = None
    window.destroy()
    from gui.start_screen import show_start_screen
    show_start_screen()