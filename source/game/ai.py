from game.constants import MAX_DEPTH
from game.board import generate_moves, do_move
from game.rules import check_win_condition

def evaluate(board):
    score = 0
    for r, row in enumerate(board):
        for c, stack in enumerate(row):
            if not stack: continue
            top = stack[-1]
            if top == "RG":
                score += 99 - (abs(6-r) + abs(3-c))
            elif top == "BG":
                score -= 99 - (abs(r-0) + abs(c-3))
            else:
                cnt = len(stack)
                score += cnt if top=="r" else -cnt
    return score

def alpha_beta(board, depth, alpha, beta, maximizing):
    player = "red" if maximizing else "blue"
    if depth==0 or check_win_condition(board, player):
        return evaluate(board)
    moves = generate_moves(board, player)
    if not moves:
        return evaluate(board)
    if maximizing:
        value = -float('inf')
        for m in moves:
            val = alpha_beta(do_move(board, m), depth-1, alpha, beta, False)
            value = max(value, val)
            alpha = max(alpha, value)
            if alpha>=beta: break
        return value
    else:
        value = float('inf')
        for m in moves:
            val = alpha_beta(do_move(board, m), depth-1, alpha, beta, True)
            value = min(value, val)
            beta = min(beta, value)
            if beta<=alpha: break
        return value

def find_best_move(board, current_player):
    maximizing = current_player=="red"
    best_val = -float('inf') if maximizing else float('inf')
    best_move = None
    for m in generate_moves(board, current_player):
        val = alpha_beta(do_move(board, m), MAX_DEPTH-1, -float('inf'), float('inf'), not maximizing)
        if (maximizing and val>best_val) or (not maximizing and val<best_val):
            best_val, best_move = val, m
    return best_move
