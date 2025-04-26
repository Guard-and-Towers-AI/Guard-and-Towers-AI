from game.constants import ROWS, COLS

def parse_fen(fen_string):
    parts = fen_string.strip().split()
    board_part = parts[0]
    side = parts[1] if len(parts) > 1 and parts[1] in ("r", "b") else "r"
    rows = board_part.split("/")
    board = [[[] for _ in range(COLS)] for _ in range(ROWS)]
    for r, row_str in enumerate(rows):
        c = 0; i = 0
        while i < len(row_str) and c < COLS:
            token = row_str[i:i+2]
            if token in ("RG", "BG"):
                board[r][c].append(token); c += 1; i += 2
            elif row_str[i] in "rb" and i+1 < len(row_str) and row_str[i+1].isdigit():
                cnt = int(row_str[i+1])
                board[r][c].extend([row_str[i]] * cnt)
                c += 1; i += 2
            elif row_str[i].isdigit():
                c += int(row_str[i]); i += 1
            else:
                i += 1
    return board, side

def board_to_fen(board, side):
    rows = []
    for row in board:
        s = ""; empty = 0
        for stack in row:
            if not stack:
                empty += 1
            else:
                if empty:
                    s += str(empty); empty = 0
                top = stack[-1]
                if top in ("RG", "BG"):
                    s += top
                else:
                    rc = stack.count("r"); bc = stack.count("b")
                    if rc: s += f"r{rc}"
                    if bc: s += f"b{bc}"
        if empty:
            s += str(empty)
        rows.append(s)
    return "/".join(rows) + " " + side