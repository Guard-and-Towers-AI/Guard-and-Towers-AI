import sys
import os

sys.path.insert(
    0,
    os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
)

import timeit
from game.fen   import parse_fen
from game.moves import generate_moves

FENS = {
    "Startstellung": "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r",
    "Mittelspiel":   "5r11/r11RG2r11/4r12/2b1b13/1r22b12/b12BG1b21/7 r",
    "Endspiel":      "7/1b25/3BG3/1r22b12/7/2RG4/7 r",
}

def bench_zuggenerator(fen, repeats=10_000):
    board, _ = parse_fen(fen)
    timer = timeit.timeit(
        stmt=lambda: generate_moves(board, "red"),
        number=repeats
    )
    return timer

if __name__ == "__main__":
    repeats = 10_000
    print(f"Benchmark: generate_moves, {repeats} Wiederholungen\n")
    for name, fen in FENS.items():
        t = bench_zuggenerator(fen, repeats)
        print(f"{name:15s}: {t:.4f} s")
