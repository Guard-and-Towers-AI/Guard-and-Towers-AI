import sys
import os

# Damit 'from game.board import …' aus tests/ klappt
sys.path.append(os.path.abspath(os.path.join(os.path.dirname(__file__), '..')))

from game.board import parse_fen, generate_moves, do_move

# Mapping für Side-Letter
LETTER_TO_NAME = {'r': 'rot', 'b': 'blau'}
LETTER_TO_FULL = {'r': 'red', 'b': 'blue'}


def move_to_str(orig_board, move):
    """
    (sr, sc, dr, dc) -> "A7-B7-2"  
    "-<Höhe>" = Anzahl Steine nach do_move.
    """
    sr, sc, dr, dc = move

    def to_coord(r, c):
        return chr(ord('A') + c) + str(7 - r)

    new_board = do_move(orig_board, move)
    new_height = len(new_board[dr][dc])
    return f"{to_coord(sr, sc)}-{to_coord(dr, dc)}-{new_height}"


def _run_test(fen, expected_moves):
    board, side = parse_fen(fen)
    player_name = LETTER_TO_NAME[side]
    player_arg  = LETTER_TO_FULL[side]
    print(f"\n▶️ Spieler am Zug: {player_name} ({player_arg})\n")

    moves = generate_moves(board, player_arg)
    actual = set(move_to_str(board, m) for m in moves)

    missing    = expected_moves - actual
    unexpected = actual - expected_moves

    if missing or unexpected:
        print("❌ Test fehlgeschlagen!\n")
        print("📌 Erwartete Züge:")
        for z in sorted(expected_moves):
            print("   ", z)
        print("\n📌 Generierte Züge:")
        for z in sorted(actual):
            print("   ", z)
        if missing:
            print("\n❗ Fehlende Züge:")
            for z in sorted(missing):
                print("   ", z)
        if unexpected:
            print("\n⚠️ Unerwartete Züge:")
            for z in sorted(unexpected):
                print("   ", z)
        assert False, f"Zugvergleich fehlgeschlagen für Spieler {player_name}"
    else:
        print("✅ Test bestanden: Alle erwarteten Züge wurden gefunden.")


def test_generate_moves_startstellung_rot():
    fen = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    expected = {
        "A7-A6-1", "A7-B7-2",
        "B7-B6-1", "B7-C7-1", "B7-A7-2",
        "C6-C7-1", "C6-B6-1", "C6-D6-1", "C6-C5-1",
        "D7-D6-1", "D7-E7-1", "D7-C7-1",
        "D5-D4-1", "D5-E5-1", "D5-D6-1", "D5-C5-1",
        "E6-E5-1", "E6-E7-1", "E6-D6-1", "E6-F6-1",
        "F7-E7-1", "F7-F6-1", "F7-G7-2",
        "G7-G6-1", "G7-F7-2",
    }
    _run_test(fen, expected)


def test_generate_moves_startstellung_blau():
    fen = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 b"
    expected = {
        "A1-A2-1", "A1-B1-2",
        "B1-B2-1", "B1-C1-1", "B1-A1-2",
        "C2-C1-1", "C2-B2-1", "C2-D2-1", "C2-C3-1",
        "D1-D2-1", "D1-E1-1", "D1-C1-1",
        "D3-D4-1", "D3-E3-1", "D3-D2-1", "D3-C3-1",
        "E2-E3-1", "E2-E1-1", "E2-D2-1", "E2-F2-1",
        "F1-E1-1", "F1-F2-1", "F1-G1-2",
        "G1-G2-1", "G1-F1-2",
    }
    _run_test(fen, expected)

def test_stack_in_corner():
    fen = "r6/7/7/7/7/7/7 r"
    expected = {
        "A7-A1-6", "A7-A2-5", "A7-A3-4", "A7-A4-3", "A7-A5-2", "A7-A6-1",
        "A7-B7-1", "A7-C7-2", "A7-D7-3", "A7-E7-4", "A7-F7-5", "A7-G7-6"
    }
    _run_test(fen, expected)

def test_generate_moves_custom_position_blau():
    # FEN mit leerer Zeile („//“) und blau am Zug
    fen = "3RG3/7/3r53/7/3b43//3BG3 b"
    expected = {
        "D1-C1-1",
        "D1-D2-1",
        "D1-E1-1",
        "D3-A3-3",
        "D3-B3-2",
        "D3-C3-1",
        "D3-D2-1",
        "D3-D4-1",
        "D3-E3-1",
        "D3-F3-2",
        "D3-G3-3",
    }
    _run_test(fen, expected)

def test_generate_moves_custom_position_rot2():
    fen = "7/7/7/7/3b13/2b6RG3/3BGr72 r"
    expected = {
        "D2-C2-1", "D2-D1-1", "D2-D3-1", "D2-E2-1",
        "E1-D1-1", "E1-E2-1", "E1-E3-2", "E1-E4-3",
        "E1-E5-4", "E1-E6-5", "E1-E7-6", "E1-F1-1",
        "E1-G1-2",
    }
    _run_test(fen, expected)





if __name__ == "__main__":
    test_generate_moves_startstellung_rot()
    test_generate_moves_startstellung_blau()
    test_stack_in_corner()
    test_generate_moves_custom_position_blau()
    test_generate_moves_custom_position_rot2()
