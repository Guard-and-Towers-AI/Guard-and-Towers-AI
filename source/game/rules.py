def is_player_piece(piece, player):
    return piece in ("r","RG") if player == "red" else piece in ("b","BG")

def check_win_condition(board, current_player):
    opp = "BG" if current_player=="red" else "RG"
    for row in board:
        if opp in sum(row,[]): break
    else:
        return "guard_capture"
    if current_player=="red" and "RG" in board[6][3]: return "goal"
    if current_player=="blue" and "BG" in board[0][3]: return "goal"
    return None
