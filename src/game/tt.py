# tt.py
from game.constants import TT_SIZE

# Arrays
tt_keys  = [0]*TT_SIZE
tt_vals  = [0]*TT_SIZE
tt_depth = [0]*TT_SIZE
tt_flags = [0]*TT_SIZE
tt_age   = [0]*TT_SIZE

def tt_lookup(key, depth, age):
    idx = key & (TT_SIZE-1)
    if tt_keys[idx]==key and tt_depth[idx]>=depth and tt_age[idx]==age:
        return tt_vals[idx], tt_flags[idx]
    return None

def tt_store(key, val, flag, depth, age):
    idx = key & (TT_SIZE-1)
    # primary
    if tt_age[idx]!=age or depth >= tt_depth[idx]:
        tt_keys[idx]  = key
        tt_vals[idx]  = val
        tt_flags[idx] = flag
        tt_depth[idx] = depth
        tt_age[idx]   = age
    else:
        # secondary
        idx2 = idx ^ (1 << (TT_SIZE.bit_length()-1))
        tt_keys[idx2]  = key
        tt_vals[idx2]  = val
        tt_flags[idx2] = flag
        tt_depth[idx2] = depth
        tt_age[idx2]   = age
