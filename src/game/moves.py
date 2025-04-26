# moves.py
from game.constants import ROWS, COLS, FULL_MASK, CELL_MASK, DIRS, MAX_STACK_HEIGHT
from game.rules     import is_player_piece

def _pop_lsb(bb):
    lsb = bb & -bb
    idx = lsb.bit_length() - 1
    return idx, bb ^ lsb

def generate_moves(bb, player):
    moves = []
    guards     = bb.red_guards  if player=='red'  else bb.blue_guards
    occupied   = bb.red_guards | bb.blue_guards
    empty_mask = (~occupied) & FULL_MASK

    # 1) Guard moves
    x = guards
    while x:
        src, x = _pop_lsb(x)
        sr, sc = divmod(src, COLS)
        for dr, dc in DIRS:
            r2, c2 = sr+dr, sc+dc
            if 0 <= r2 < ROWS and 0 <= c2 < COLS:
                dst = r2*COLS + c2
                dst_mask = 1 << dst
                if (empty_mask & dst_mask) or not is_player_piece(dst_mask, player, bb):
                    moves.append((src, dst))

    # 2) Tower moves
    for h in range(MAX_STACK_HEIGHT, 0, -1):
        mask_h = bb.towers_h[h]
        if not mask_h:
            continue
        y = mask_h
        while y:
            src, y = _pop_lsb(y)
            sr, sc = divmod(src, COLS)
            for dr, dc in DIRS:
                # ziehe genau h Felder weit
                for dist in range(1, h+1):
                    r2, c2 = sr+dr*dist, sc+dc*dist
                    if not (0 <= r2 < ROWS and 0 <= c2 < COLS):
                        break
                    dst = r2*COLS + c2
                    dst_mask = 1 << dst
                    # Block-Check (Zwischenfelder)
                    blocked = False
                    for i in range(1, dist):
                        mid = (sr+dr*i)*COLS + (sc+dc*i)
                        if (occupied >> mid) & 1:
                            blocked = True
                            break
                    if blocked:
                        break
                    # Zielzelle prüfen
                    if (empty_mask & dst_mask) or not is_player_piece(dst_mask, player, bb):
                        moves.append((src, dst))
                    if not (empty_mask & dst_mask):
                        break
    return moves

def do_move(bb, move):
    new = bb.clone()
    src, dst = move
    m_src, m_dst = 1<<src, 1<<dst

    # --- Guard?
    if (bb.red_guards|bb.blue_guards) & m_src:
        # wie gehabt …
        return new

    # --- Tower?
    # Farbe der Quelle merken:
    if bb.red_towers & m_src:
        tower_color = 'red'
    else:
        tower_color = 'blue'

    # Stapelhöhe bestimmen
    for height in range(MAX_STACK_HEIGHT, 0, -1):
        if bb.towers_h[height] & m_src:
            break

    # towers_h updaten
    for h in range(1, height+1):
        new.towers_h[h] ^= m_src; new.towers_h[h] |= m_dst

    # tower‐farbe verschieben
    if tower_color=='red':
        new.red_towers  ^= m_src; new.red_towers  |= m_dst
    else:
        new.blue_towers ^= m_src; new.blue_towers |= m_dst

    return new
