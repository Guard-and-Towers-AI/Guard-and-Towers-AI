import tkinter as tk
from game.fen        import parse_fen
from game.moves      import do_move
from game.rules      import check_win_condition
from ki.alphabeta_ki.ai import find_best_move
from ki.dummy_ki.ai     import find_random_move

board = []
current_player = None
human_player = None
ai_player    = None
game_mode = "pvp"

ai_strategies = {
    "red":   find_best_move,
    "blue":  find_random_move,
}


def load_fen(fen_str):
    global board, current_player
    board, side = parse_fen(fen_str)
    current_player = "red" if side == "r" else "blue"
    return board, current_player


def new_game():
    default = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    return load_fen(default)


def ai_turn():
    global board, current_player

    result = check_win_condition(board, current_player)
    if result:
        return result, None

    strategy = ai_strategies[current_player]
    move = strategy(board, current_player)
    if move is None:
        return None, None

    board = do_move(board, move)

    result = check_win_condition(board, current_player)
    if result:
        return result, move

    current_player = "blue" if current_player == "red" else "red"
    return None, move