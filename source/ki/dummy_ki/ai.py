import random
from game.moves import generate_moves

def find_random_move(board, current_player):
    """Gibt einen zufälligen legalen Zug zurück oder None."""
    moves = generate_moves(board, current_player)
    return random.choice(moves) if moves else None
