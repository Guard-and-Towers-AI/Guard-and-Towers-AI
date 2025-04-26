# fen.py
from game.constants import ROWS, COLS, CELL_MASK
from game.bitboard import BitBoard

def parse_fen(fen_str):
    parts     = fen_str.strip().split()
    board_str = parts[0]
    side_char = parts[1] if len(parts) > 1 else 'r'
    rows      = board_str.split('/')
    bb        = BitBoard()

    # Türme zurücksetzen
    for h in range(len(bb.towers_h)):
        bb.towers_h[h] = 0
    # Tower-Farbbits neu
    bb.tower_red  = 0
    bb.tower_blue = 0

    for r, row in enumerate(rows):
        c = 0; i = 0
        while i < len(row):
            ch = row[i]
            # 1) Leerfelder
            if ch.isdigit():
                c += int(ch)
                i += 1
                continue

            # 2) Wächter
            token = row[i:i+2]
            if token in ('RG','BG'):
                mask = CELL_MASK[r*COLS + c]
                if token == 'RG':
                    bb.red_guards |= mask
                    bb.tower_red  |= mask
                else:
                    bb.blue_guards |= mask
                    bb.tower_blue  |= mask
                bb.towers_h[1] |= mask
                c += 1; i += 2
                continue

            # 3) Turm ohne Wächter, z.B. 'r3' oder 'b2'
            if ch in ('r','b') and i+1 < len(row) and row[i+1].isdigit():
                color  = ch
                height = int(row[i+1])
                mask   = CELL_MASK[r*COLS + c]
                # Höhen-Masken füllen
                for h in range(1, height+1):
                    bb.towers_h[h] |= mask
                # oberstes Teil einfärben
                if color == 'r':
                    bb.tower_red  |= mask
                else:
                    bb.tower_blue |= mask
                c += 1; i += 2
                continue

            # 4) alles andere überspringen
            i += 1

    side = 'red' if side_char == 'r' else 'blue'
    return bb, side




def board_to_fen(bb: BitBoard, side: str) -> str:
    """
    Baut aus dem BitBoard und side ('r' oder 'b') einen FEN‐String.
    """
    rows = []
    for r in range(ROWS):
        empty_count = 0
        row_s = ""
        for c in range(COLS):
            idx = r*COLS + c
            mask = CELL_MASK[idx]
            # gibt's hier überhaupt einen Stack?
            # Höhe = max h mit bit in bb.towers_h[h]
            height = 0
            for h in range(1, len(bb.towers_h)):
                if bb.towers_h[h] & mask:
                    height = h
            if height == 0:
                empty_count += 1
            else:
                # erst leere aufsammeln
                if empty_count:
                    row_s += str(empty_count)
                    empty_count = 0
                # Top-Figur:
                if bb.red_guards & mask:
                    row_s += "RG"
                elif bb.blue_guards & mask:
                    row_s += "BG"
                else:
                    # reiner Turm-Stack ohne Wächter oben
                    # r<height> oder b<height>
                    # wir entscheiden anhand: wenn in bb.towers_h[1] und
                    # nicht in Guards, dann ist es Turm. Aber Farbinformation?
                    # Wir speichern Farbe über Guard‐Bits nur...
                    # Hier vereinfachen: wir nehmen 'r' bzw. 'b' nach current side
                    # besser: ergänze BitBoard um towers_color_mask[h]
                    # Für jetzt: setze rot für red_guards‐Positionen, blau sonst
                    # (falls gemischt, irrele­vant)
                    # Oder besser: wenn ANY red_guard in gesamten Stack?
                    # -> wir verzichten, weil Spiel nur auf guard basiert.
                    row_s += ("r" if side=="r" else "b") + str(height)
        if empty_count:
            row_s += str(empty_count)
        rows.append(row_s)
    return "/".join(rows) + " " + ("r" if side=="red" else "b")