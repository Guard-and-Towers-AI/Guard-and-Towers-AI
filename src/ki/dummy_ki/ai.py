from game.constants import MAX_DEPTH
from game.moves     import generate_moves, do_move
from game.rules     import check_win_condition

def evaluate(bb):
    return bin(bb.red_guards).count('1') - bin(bb.blue_guards).count('1')

def alpha_beta(bb, depth, alpha, beta, maximizing, player):
    if depth==0 or check_win_condition(bb, player):
        return evaluate(bb)
    moves = generate_moves(bb, player)
    opp   = 'blue' if player=='red' else 'red'
    if maximizing:
        v = -1e9
        for m in moves:
            v = max(v, alpha_beta(do_move(bb,m), depth-1, alpha, beta, False, opp))
            alpha = max(alpha,v)
            if alpha>=beta: break
        return v
    else:
        v = 1e9
        for m in moves:
            v = min(v, alpha_beta(do_move(bb,m), depth-1, alpha, beta, True, opp))
            beta = min(beta,v)
            if beta<=alpha: break
        return v

def find_best_move(bb, player):
    best, best_move = None, None
    opp = 'blue' if player=='red' else 'red'
    for m in generate_moves(bb,player):
        v = alpha_beta(do_move(bb,m), MAX_DEPTH, -1e9, 1e9, False, opp)
        if best is None or (player=='red' and v>best) or (player=='blue' and v<best):
            best, best_move = v, m
    return best_move
