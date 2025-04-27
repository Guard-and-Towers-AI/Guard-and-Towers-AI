import tkinter as tk
from gui.game_gui import DEFAULT_FEN
from gui.game_loop import start_pvp, start_pve, start_ai_vs_ai

from ki.alphabeta_ki.ai import find_best_move
from ki.dummy_ki.ai import find_random_move

default_strategies = {
    "Alpha-Beta": find_best_move,
    "Random":     find_random_move,
}

DEFAULT_FEN = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"

def show_start_screen():
    root = tk.Tk()
    root.title("Guard and Towers - Start")
    root.geometry("400x300")

    tk.Label(root, text="Wähle Spielmodus", font=("Arial", 16)).pack(pady=20)

    tk.Button(root, text="Spieler vs Spieler", width=25,
              command=lambda: (_destroy_and_start(root, start_pvp))
    ).pack(pady=5)

    tk.Button(root, text="Spieler vs KI", width=25,
              command=lambda: (_start_pve_with_config(root))
    ).pack(pady=5)

    tk.Button(root, text="KI vs KI", width=25,
              command=lambda: (_start_ai_vs_ai_with_config(root))
    ).pack(pady=5)

    tk.Button(root, text="Beenden", width=25,
              command=root.destroy
    ).pack(pady=20)

    root.mainloop()


def _destroy_and_start(root, launch_fn):
    root.destroy()
    launch_fn()


def _start_ai_vs_ai_with_config(root):
    root.destroy()
    config = tk.Tk()
    config.title("KI vs KI Konfiguration")
    config.geometry("500x200")

    container = tk.Frame(config)
    container.pack(padx=20, pady=20, fill=tk.BOTH, expand=True)

    red_var = tk.StringVar(config);  red_var.set("Alpha-Beta")
    blue_var = tk.StringVar(config); blue_var.set("Random")

    left = tk.Frame(container)
    left.pack(side=tk.LEFT, expand=True, fill=tk.BOTH)
    tk.Label(left, text="KI Rot", fg="red", font=("Arial",12,"bold")).pack(anchor=tk.W)
    tk.OptionMenu(left, red_var, *default_strategies.keys()).pack(fill=tk.X, pady=5)

    mid = tk.Frame(container)
    mid.pack(side=tk.LEFT, padx=10)
    tk.Label(mid, text="VS", font=("Arial",14,"bold")).pack(expand=True)

    right = tk.Frame(container)
    right.pack(side=tk.LEFT, expand=True, fill=tk.BOTH)
    tk.Label(right, text="KI Blau", fg="blue", font=("Arial",12,"bold")).pack(anchor=tk.W)
    tk.OptionMenu(right, blue_var, *default_strategies.keys()).pack(fill=tk.X, pady=5)

    def on_start():
        import gui.model as model
        model.ai_strategies["red"]  = default_strategies[red_var.get()]
        model.ai_strategies["blue"] = default_strategies[blue_var.get()]
        config.destroy()
        start_ai_vs_ai()

    tk.Button(config, text="Los", width=20, command=on_start).pack(pady=10)


def _start_pve_with_config(root):
    root.destroy()
    config = tk.Tk()
    config.title("Spieler vs KI Konfiguration")
    config.geometry("500x240")

    container = tk.Frame(config)
    container.pack(pady=10, padx=20, fill=tk.BOTH, expand=True)

    left_frame = tk.Frame(container)
    vs_frame   = tk.Frame(container)
    right_frame= tk.Frame(container)
    left_frame.pack(side=tk.LEFT, expand=True, fill=tk.BOTH)
    vs_frame.pack(side=tk.LEFT, padx=10)
    right_frame.pack(side=tk.LEFT, expand=True, fill=tk.BOTH)

    swapped     = {'flag': False}
    blue_choice = tk.StringVar(config)
    blue_choice.set("Random")

    def render_pve():
        for f in (left_frame, right_frame):
            for widget in f.winfo_children():
                widget.destroy()
        if not swapped['flag']:
            tk.Label(left_frame, text="Spieler Rot", fg="red", font=("Arial", 12, "bold")).pack(anchor=tk.W)
            tk.Label(right_frame, text="KI Blau",     fg="blue", font=("Arial", 12, "bold")).pack(anchor=tk.W)
            tk.OptionMenu(right_frame, blue_choice, *default_strategies.keys()).pack(fill=tk.X, pady=5)
        else:
            tk.Label(left_frame, text="KI Rot",       fg="red", font=("Arial", 12, "bold")).pack(anchor=tk.W)
            tk.OptionMenu(left_frame, blue_choice, *default_strategies.keys()).pack(fill=tk.X, pady=5)
            tk.Label(right_frame, text="Spieler Blau",fg="blue", font=("Arial", 12, "bold")).pack(anchor=tk.W)
    render_pve()

    tk.Label(vs_frame, text="VS", font=("Arial", 14, "bold")).pack(pady=5)
    tk.Button(config, text="Farben tauschen",
              command=lambda: (swapped.update(flag=not swapped['flag']), render_pve())
    ).pack(pady=5)

    def on_start_pve():
        import gui.model as model
        if not swapped['flag']:
            model.human_player = 'red'
            model.ai_player    = 'blue'
            model.ai_strategies['blue'] = default_strategies[blue_choice.get()]
        else:
            model.human_player = 'blue'
            model.ai_player    = 'red'
            model.ai_strategies['red']  = default_strategies[blue_choice.get()]
        import gui.game_gui as gg
        gg.DEFAULT_FEN = DEFAULT_FEN[:-1] + model.human_player[0]
        config.destroy()
        start_pve()

    tk.Button(config, text="Los", width=20, command=on_start_pve).pack(pady=10)
