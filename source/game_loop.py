from gui.gui_game import start_game_gui

def start_pvp():
    start_game_gui(mode="pvp")

def start_pve():
    start_game_gui(mode="pve")

def start_ai_vs_ai():
    start_game_gui(mode="ai_vs_ai")  # für zukünftige Nutzung