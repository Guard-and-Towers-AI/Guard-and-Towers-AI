import tkinter as tk
from gui.game_loop import start_pvp, start_pve, start_ai_vs_ai

def show_start_screen():
    root = tk.Tk()
    root.title("Guard & Towers")
    tk.Label(root, text="Wähle Spielmodus", font=("Arial",16)).pack(pady=20)
    tk.Button(root, text="Spieler vs Spieler", width=25, command=lambda:[root.destroy(), start_pvp()]).pack(pady=5)
    tk.Button(root, text="Spieler vs KI",       width=25, command=lambda:[root.destroy(), start_pve()]).pack(pady=5)
    tk.Button(root, text="KI vs KI",            width=25, command=lambda:[root.destroy(), start_ai_vs_ai()]).pack(pady=5)
    tk.Button(root, text="Beenden", width=25, command=root.destroy).pack(pady=20)
    root.mainloop()
