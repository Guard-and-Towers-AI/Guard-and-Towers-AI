import tkinter as tk
from gui.game_loop import start_pvp, start_pve, start_ai_vs_ai

def show_start_screen():
    root = tk.Tk()
    root.title("Guard and Towers - Start")

    def launch_pvp():
        root.destroy()
        start_pvp()

    def launch_pve():
        root.destroy()
        start_pve()

    def launch_ai_vs_ai():
        root.destroy()
        start_ai_vs_ai()

    tk.Label(root, text="Wähle Spielmodus", font=("Arial", 16)).pack(pady=20)
    tk.Button(root, text="Spieler vs Spieler", width=25, command=launch_pvp).pack(pady=10)
    tk.Button(root, text="Spieler vs KI", width=25, command=launch_pve).pack(pady=10)
    tk.Button(root, text="KI vs KI",             width=25, state="normal",   command=launch_ai_vs_ai).pack(pady=10)
    tk.Button(root, text="Beenden", width=25, command=root.destroy).pack(pady=10)

    root.mainloop()