import sys
import os

sys.path.append(os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from game.fen   import parse_fen
from game.moves import generate_moves, do_move

LETTER_TO_NAME = {'r': 'rot', 'b': 'blau'}
LETTER_TO_FULL = {'r': 'red', 'b': 'blue'}


def to_coord(r, c):
    return chr(ord('A') + c) + str(7 - r)


def move_to_str(orig_board, move):
    """
    (sr, sc, dr, dc) -> "A7-B7-2" für Türme, "A7-B7" für Wächter
    """
    sr, sc, dr, dc = move
    new_board = do_move(orig_board, move)
    piece = orig_board[sr][sc][-1]
    if piece in ("RG", "BG"):
        return f"{to_coord(sr, sc)}-{to_coord(dr, dc)}"
    else:
        new_height = len(new_board[dr][dc])
        return f"{to_coord(sr, sc)}-{to_coord(dr, dc)}-{new_height}"


def run_test(fen, expected_moves):
    board, side = parse_fen(fen)
    player_name = LETTER_TO_NAME[side]
    player_arg = LETTER_TO_FULL[side]

    actual = set(move_to_str(board, m) for m in generate_moves(board, player_arg))
    missing = expected_moves - actual
    unexpected = actual - expected_moves

    assert not missing and not unexpected, (
        f"Fehler bei {player_name}: fehlend={{{', '.join(sorted(missing))}}}, "
        f"unerwartet={{{', '.join(sorted(unexpected))}}}"
    )