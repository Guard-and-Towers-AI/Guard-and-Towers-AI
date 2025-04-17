import copy

MAX_DEPTH = 3  # Tiefe der Suche

def evaluate(board):
    """
    Gibt einen Score zurück: positiv gut für Rot, negativ gut für Blau.
    Beispiel:
    +100 Punkte pro Wächter,
    +10 Punkte pro Turm,
    +Distanz-Bonus des RG zu (6,3) für Rot,
    -Distanz-Bonus des BG zu (0,3) für Blau.
    """
    score = 0
    for r in range(ROWS):
        for c in range(COLS):
            stack = board[r][c]
            if not stack:
                continue
            top = stack[-1]
            # Wächter
            if top == "RG":
                score += 100
                # Distanz zum Ziel (6,3)
                score -= abs(6 - r) + abs(3 - c)
            elif top == "BG":
                score -= 100
                score += abs(r - 0) + abs(c - 3)
            # Türme
            else:
                cnt = len(stack)
                if top == "r":
                    score += 10 * cnt
                else:
                    score -= 10 * cnt
    return score

def generate_moves(board, player):
    """
    Liefert eine Liste aller legalen Züge für 'player' in Form
    [(sr, sc, dr, dc), ...]
    Verwende im Kern eure on_cell_click‑Logik, aber abstrahiert ohne GUI!
    """
    moves = []
    for sr in range(ROWS):
        for sc in range(COLS):
            stack = board[sr][sc]
            if not stack: continue
            top = stack[-1]
            if not ((player=="red" and top in ("r","RG")) or
                    (player=="blue" and top in ("b","BG"))):
                continue
            # für jede Richtung orthogonal
            for dx, dy in [(1,0),(-1,0),(0,1),(0,-1)]:
                for dist in range(1, len(stack)+1 if top not in ("RG","BG") else 2):
                    dr, dc = sr + dx*dist, sc + dy*dist
                    if 0 <= dr < ROWS and 0 <= dc < COLS:
                        # Prüfe Blockade bei Soldaten
                        blocked = False
                        if top not in ("RG","BG"):
                            for i in range(1, dist):
                                if board[sr+dx*i][sc+dy*i]:
                                    blocked = True; break
                        if blocked: break
                        # Zulässige Ziele
                        dst = board[dr][dc]
                        if top in ("RG","BG"):
                            # Wächter nur 1 Feld und nicht eigene schlagen
                            if dist==1 and (not dst or dst[-1][0].lower()!=player[0]):
                                moves.append((sr,sc,dr,dc))
                            break
                        else:
                            # Soldaten: immer bis dist ≤ Stapelhöhe
                            if dist <= len(stack):
                                # eigener Turm
                                moves.append((sr,sc,dr,dc))
                            # und weiter ausprobieren
                    else:
                        break
    return moves

def do_move(board, move):
    """Führt move=(sr,sc,dr,dc) im kopierten Board aus und gibt es zurück."""
    b = copy.deepcopy(board)
    sr,sc,dr,dc = move
    src, dst = b[sr][sc], b[dr][dc]
    top = src[-1]
    dx, dy = dr-sr, dc-sc
    dist = abs(dx if dx else dy)
    if top in ("RG","BG"):
        b[dr][dc] = [top]
        src.pop()
    else:
        moving = src[-dist:]
        if not dst or dst[-1][0]==top:
            dst.extend(moving)
        else:
            if dst[-1] in ("RG","BG") or len(moving)>=len(dst):
                b[dr][dc] = moving
        b[sr][sc] = src[:-dist]
    return b

def alpha_beta(board, depth, α, β, maximizing):
    if depth == 0 or check_win_condition_sim(board):
        return evaluate(board)
    player = "red" if maximizing else "blue"
    moves = generate_moves(board, player)
    if not moves:
        return evaluate(board)
    if maximizing:
        value = -float('inf')
        for m in moves:
            child = do_move(board, m)
            val = alpha_beta(child, depth-1, α, β, False)
            value = max(value, val)
            α = max(α, value)
            if α >= β:
                break  # prune
        return value
    else:
        value = float('inf')
        for m in moves:
            child = do_move(board, m)
            val = alpha_beta(child, depth-1, α, β, True)
            value = min(value, val)
            β = min(β, value)
            if β <= α:
                break
        return value

def find_best_move(board):
    """Startet Alpha-Beta und gibt den besten Move für current_player."""
    best_move = None
    best_val = -float('inf') if current_player=="red" else float('inf')
    maximizing = (current_player=="red")
    for m in generate_moves(board, current_player):
        child = do_move(board, m)
        val = alpha_beta(child, MAX_DEPTH-1, -float('inf'), float('inf'), not maximizing)
        if maximizing and val > best_val:
            best_val, best_move = val, m
        if not maximizing and val < best_val:
            best_val, best_move = val, m
    return best_move

# Integration in eure GUI-Logik:
# Nach dem menschlichen Zug, wenn current_player ein KI-Spieler ist,
# ruft ihr statt Spielerwechsel direkt:
#
#    ai_move = find_best_move(board)
#    board = do_move(board, ai_move)
#    draw_board_from_fen(board)
#    if check_win_condition(): return
#    current_player = "red" if current_player=="blue" else "blue"
#
# So spielt die KI ihren Zug automatisch.
