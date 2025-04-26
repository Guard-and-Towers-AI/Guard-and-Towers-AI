# constants.py
import random

ROWS = 7
COLS = 7
MAX_STACK_HEIGHT = ROWS * COLS
MAX_DEPTH = 3

# Bit-Masks
CELL_MASK = [1 << (r * COLS + c) for r in range(ROWS) for c in range(COLS)]
FULL_MASK = (1 << (ROWS * COLS)) - 1

# Richtungen als (dr,dc)
DIRS = ((-1,0),(1,0),(0,-1),(0,1))  # NORTH, SOUTH, WEST, EAST

# Zobrist (Beispiel; PIECE_TYPES muss als 0..3 RG,r,BG,b definiert werden)
PIECE_TYPES = range(4)
ZOBRIST = [[random.getrandbits(64) for _ in PIECE_TYPES] for _ in range(ROWS*COLS)]


# constants.py (ergänzen)
RED_START_IDX  = 0*COLS + COLS//2   # z.B. (0,3) → Index 3
BLUE_START_IDX = (ROWS-1)*COLS + COLS//2  # z.B. (6,3) → Index 45
RED_GOAL_MASK  = 1 << BLUE_START_IDX
BLUE_GOAL_MASK = 1 << RED_START_IDX
