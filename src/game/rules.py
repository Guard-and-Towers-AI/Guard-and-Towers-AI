from game.constants import FULL_MASK, CELL_MASK, RED_GOAL_MASK, BLUE_GOAL_MASK

def is_player_piece(bit, player, bb):
    if player=='red':
        return bool((bb.red_guards | bb.red_towers) & bit)
    else:
        return bool((bb.blue_guards | bb.blue_towers) & bit)

def check_win_condition(bb, current_player):
    # 1) Wächter geschlagen?
    opp_guards = bb.blue_guards if current_player=='red' else bb.red_guards
    if opp_guards == 0:
        return 'guard_capture'

    # 2) Wächter auf Ziel-Square?
    if current_player=='red' and (bb.red_guards & RED_GOAL_MASK):
        return 'goal'
    if current_player=='blue' and (bb.blue_guards & BLUE_GOAL_MASK):
        return 'goal'

    return None
