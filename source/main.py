import sys
import os

# Pfad zum Projektordner (damit gui als Modul erkannt wird)
sys.path.append(os.path.dirname(os.path.abspath(__file__)))

from gui.start_screen import show_start_screen

if __name__ == "__main__":
    show_start_screen()