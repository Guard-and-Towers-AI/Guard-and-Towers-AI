import tkinter as tk
from game.fen        import parse_fen
from game.moves      import do_move
from game.rules      import check_win_condition
from ki.alphabeta_ki.ai import find_best_move

# Spielfeld und Spieler
board = []
current_player = None
# Spielmodus: "pvp", "pve" oder "ai_vs_ai"
game_mode = "pvp"


def load_fen(fen_str):
    """Lädt ein FEN-String in board und setzt current_player"""
    global board, current_player
    board, side = parse_fen(fen_str)
    current_player = "red" if side == "r" else "blue"
    return board, current_player


def new_game():
    """Setzt auf die Standard-Startposition zurück"""
    default = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    return load_fen(default)


def ai_turn():
    """
    Führt einen KI-Zug aus. Rückgabe:
    - result: None oder Gewinn-Bedingung
    - move: der angewendete Zug (sr,sc,dr,dc)
    """
    global board, current_player
    result = check_win_condition(board, current_player)
    if result:
        return result, None
    move = find_best_move(board, current_player)
    if move is None:
        return None, None
    board = do_move(board, move)
    # Spieler wechseln
    current_player = "blue" if current_player == "red" else "red"
    return None, move