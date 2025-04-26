# bitboard.py
from game.constants import MAX_STACK_HEIGHT

class BitBoard:
    def __init__(self):
        self.red_guards   = 0
        self.blue_guards  = 0
        self.red_towers   = 0     # <<< neu
        self.blue_towers  = 0     # <<< neu
        self.towers_h     = [0] * (MAX_STACK_HEIGHT + 1)
        self.tower_red   = 0    # bitmask aller Felder, deren oberstes Teil ein roter Turm ist
        self.tower_blue  = 0    # analog für blauen Turm


    def clone(self):
        new = BitBoard()
        new.red_guards  = self.red_guards
        new.blue_guards = self.blue_guards
        new.red_towers  = self.red_towers    # <<< kopieren
        new.blue_towers = self.blue_towers   # <<< kopieren
        new.towers_h    = self.towers_h.copy()
        return new

    def to_fen(self, side_char):
        return board_to_fen(self, 'r' if side_char=='red' else 'b')