# game/moves.py
from game.constants import ROWS, COLS
from game.rules     import is_player_piece
import copy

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