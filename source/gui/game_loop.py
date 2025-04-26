from gui.game_gui import start_game_gui


def start_pvp():
    start_game_gui(mode="pvp")


def start_pve():
    start_game_gui(mode="pve")


def start_ai_vs_ai():
    start_game_gui(mode="ai_vs_ai")