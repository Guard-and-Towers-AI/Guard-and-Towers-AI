from game.constants import ROWS, COLS
import copy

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

def do_move(board, move):
    b2 = copy.deepcopy(board)
    sr, sc, dr, dc = move
    src, dst = b2[sr][sc], b2[dr][dc]
    top = src[-1]
    if top in ("RG", "BG"):
        b2[dr][dc] = [top]
        src.pop()
    else:
        dx, dy = dr - sr, dc - sc
        dist = abs(dx if dx else dy)
        moving = src[-dist:]
        if not dst or dst[-1][0] == top:
            dst.extend(moving)
        else:
            if dst[-1] in ("RG", "BG") or len(moving) >= len(dst):
                b2[dr][dc] = moving
        b2[sr][sc] = src[:-dist]
    return b2

def generate_moves(board, player):
    from game.rules import is_player_piece
    guard, tower = ("RG", "r") if player == "red" else ("BG", "b")
    moves = []
    for sr in range(ROWS):
        for sc in range(COLS):
            stack = board[sr][sc]
            if not stack:
                continue
            top = stack[-1]
            # Guard moves: one step orthogonally
            if top == guard:
                for dx, dy in [(1,0),(-1,0),(0,1),(0,-1)]:
                    dr, dc = sr + dx, sc + dy
                    if not (0 <= dr < ROWS and 0 <= dc < COLS):
                        continue
                    dst = board[dr][dc]
                    if not dst:
                        # leeres Feld: normaler Zug
                        moves.append((sr, sc, dr, dc))
                    else:
                        dst_top = dst[-1]
                        # Wächter kann jede gegnerische Figur schlagen, egal ob Wächter oder Turm und egal wie hoch
                        from game.rules import is_player_piece
                        if not is_player_piece(dst_top, player):
                            moves.append((sr, sc, dr, dc))
                        # Tower moves: up to height steps orthogonally
            elif top == tower:
                for dx, dy in [(1,0),(-1,0),(0,1),(0,-1)]:
                    for dist in range(1, len(stack) + 1):
                        dr, dc = sr + dx*dist, sc + dy*dist
                        if not (0 <= dr < ROWS and 0 <= dc < COLS):
                            break
                        # blocked by any piece before destination
                        blocked = any(board[sr+dx*i][sc+dy*i] for i in range(1, dist))
                        if blocked:
                            break
                        dst = board[dr][dc]
                        if not dst:
                            # empty cell: allow move
                            moves.append((sr, sc, dr, dc))
                        else:
                            dst_top = dst[-1]
                            # own guard: cannot land, stop
                            if dst_top == guard:
                                break
                            # opposing guard: can capture, then stop
                            if dst_top in ("RG", "BG") and dst_top != guard:
                                moves.append((sr, sc, dr, dc))
                                break
                            # own tower: stack, continue scanning
                            if dst_top == tower:
                                moves.append((sr, sc, dr, dc))
                                continue
                            # opposing tower: capture only if distance >= height of dest stack
                            dest_height = len(dst)
                            if dist >= dest_height:
                                moves.append((sr, sc, dr, dc))
                            # stop scanning further in any case of non-empty dest
                            break
    return moves
