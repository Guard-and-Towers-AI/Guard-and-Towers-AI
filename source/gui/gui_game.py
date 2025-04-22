import tkinter as tk
from game.constants import ROWS, COLS, CELL_SIZE
from game.board import parse_fen, board_to_fen, generate_moves, do_move
from game.rules import is_player_piece, check_win_condition
from game.ai import find_best_move

canvas = None
board = []
current_player = None
selected_cell = None
selected_highlight_id = None
new_game_button = None
game_mode = "pvp"
fen_entry = None


def start_game_gui(mode="pvp"):
    global canvas, board, current_player, selected_cell, selected_highlight_id, new_game_button, game_mode, fen_entry
    game_mode = mode
    root = tk.Tk()
    root.title("Guard Towers")

    # Canvas für das Spielfeld
    canvas = tk.Canvas(root, width=COLS * CELL_SIZE, height=ROWS * CELL_SIZE)
    canvas.pack()

    # Steuerungs-Frame
    control_frame = tk.Frame(root)
    control_frame.pack(pady=10)

    tk.Label(control_frame, text="FEN & Zug:").pack(side="left")
    fen_entry = tk.Entry(control_frame, width=60)
    fen_entry.pack(side="left")

    def load_fen():
        global board, current_player, selected_cell
        fen = fen_entry.get().strip()
        board, side = parse_fen(fen)
        current_player = "red" if side == "r" else "blue"
        selected_cell = None
        draw_board_from_fen()
        print("Am Zug:", current_player)

    def new_game():
        global board, current_player, selected_cell
        fen = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
        board, side = parse_fen(fen)
        current_player = "red" if side == "r" else "blue"
        selected_cell = None
        fen_entry.delete(0, tk.END)
        fen_entry.insert(0, fen)
        draw_board_from_fen()
        canvas.bind("<Button-1>", on_cell_click)
        new_game_button.pack_forget()

    # Buttons
    tk.Button(control_frame, text="Laden", command=load_fen).pack(side="left", padx=5)
    new_game_button = tk.Button(control_frame, text="Neues Spiel", command=new_game)
    new_game_button.pack(side="left", padx=5)
    fen_entry.insert(0, "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r")
    tk.Button(control_frame, text="Zurück zum Start", command=lambda: return_to_start(root)).pack(side="left", padx=5)

    # Erste Darstellung
    draw_board()
    load_fen()
    canvas.bind("<Button-1>", on_cell_click)

    # KI vs KI Modus
    if game_mode == "ai_vs_ai":
        canvas.unbind("<Button-1>")

        def ai_turn():
            global board, current_player
            # Spielende prüfen
            result = check_win_condition(board, current_player)
            if result:
                msg = f"🏆 {current_player.upper()} hat {'den Wächter geschlagen' if result=='guard_capture' else 'das Ziel erreicht'}!"
                print(msg)
                new_game_button.pack(side="left")
                return

            # Besten Zug holen und ausführen
            move = find_best_move(board, current_player)
            if move is None:
                print("Keine Züge mehr möglich. Unentschieden.")
                new_game_button.pack(side="left")
                return

            print(f"KI zieht: {current_player} → {move}")
            board = do_move(board, move)
            update_fen()
            draw_board_from_fen()
            # Spieler wechseln
            current_player = "blue" if current_player == "red" else "red"
            print("Am Zug:", current_player)

            # Nächsten Zug nach 500ms ausführen
            root.after(500, ai_turn)

        # Ersten KI-Zug starten
        root.after(500, ai_turn)

    root.mainloop()


def draw_board():
    canvas.delete("all")
    for r in range(ROWS):
        for c in range(COLS):
            x1, y1 = c * CELL_SIZE, r * CELL_SIZE
            x2, y2 = x1 + CELL_SIZE, y1 + CELL_SIZE
            canvas.create_rectangle(x1, y1, x2, y2, fill="white", outline="black", width=2)


def draw_board_from_fen():
    draw_board()
    canvas.delete("figure")
    for r in range(ROWS):
        for c in range(COLS):
            stack = board[r][c]
            if not stack:
                continue
            for idx, fig in enumerate(stack):
                x1 = c * CELL_SIZE + 10
                y1 = r * CELL_SIZE + 10 + idx * 5
                x2 = (c + 1) * CELL_SIZE - 10
                y2 = (r + 1) * CELL_SIZE - 10 + idx * 5
                if fig == "RG":
                    color, label = "red", "W"
                elif fig == "BG":
                    color, label = "blue", "W"
                elif fig == "r":
                    color, label = "red", "T"
                else:
                    color, label = "blue", "T"
                canvas.create_oval(x1, y1, x2, y2, fill=color, tags="figure")
                canvas.create_text((x1+x2)/2, (y1+y2)/2, text=label, fill="white", tags="figure")
            if stack[-1] in ("r","b"):
                cnt = len(stack)
                canvas.create_text(c*CELL_SIZE+CELL_SIZE-12, r*CELL_SIZE+12,
                                   text=str(cnt), fill="black",
                                   font=("Arial", 12, "bold"), tags="figure")


def on_cell_click(event):
    global selected_cell, board, current_player, selected_highlight_id
    c = event.x // CELL_SIZE
    r = event.y // CELL_SIZE
    if not (0 <= r < ROWS and 0 <= c < COLS):
        return
    if selected_cell == (r, c):
        selected_cell = None
        if selected_highlight_id:
            canvas.delete(selected_highlight_id)
            selected_highlight_id = None
        return
    if selected_cell is None:
        if board[r][c] and is_player_piece(board[r][c][-1], current_player):
            selected_cell = (r, c)
            highlight_selection(r, c)
    else:
        sr, sc = selected_cell
        dr, dc = r, c
        move = (sr, sc, dr, dc)
        selected_cell = None
        if selected_highlight_id:
            canvas.delete(selected_highlight_id)
            selected_highlight_id = None
        if move not in generate_moves(board, current_player):
            print("Ungültiger Zug")
            return
        board = do_move(board, move)
        update_fen()
        draw_board_from_fen()
        check_and_continue()


def highlight_selection(row, col):
    global selected_highlight_id
    x1 = col * CELL_SIZE + 5
    y1 = row * CELL_SIZE + 5
    x2 = (col + 1) * CELL_SIZE - 5
    y2 = (row + 1) * CELL_SIZE - 5
    if selected_highlight_id:
        canvas.delete(selected_highlight_id)
    selected_highlight_id = canvas.create_oval(x1, y1, x2, y2, outline="yellow", width=4, tags="highlight")


def check_and_continue():
    global board, current_player, new_game_button
    result = check_win_condition(board, current_player)
    if result:
        msg = f"🏆 {current_player.upper()} hat {'den Wächter geschlagen' if result=='guard_capture' else 'das Ziel erreicht'}!"
        print(msg)
        canvas.unbind("<Button-1>")
        new_game_button.pack(side="left")
        return
    current_player = 'blue' if current_player=='red' else 'red'
    if game_mode == 'pve' and current_player == 'blue':
        print("KI zieht...")
        ai_move = find_best_move(board, current_player)
        board = do_move(board, ai_move)
        update_fen()
        draw_board_from_fen()
        result = check_win_condition(board, current_player)
        if result:
            print(f"🏁 {current_player.upper()} gewinnt!")
            canvas.unbind("<Button-1>")
            new_game_button.pack(side="left")
            return
        current_player = 'red'
        print("Am Zug:", current_player)


def update_fen():
    global fen_entry
    if fen_entry is not None:
        side = 'r' if current_player == 'red' else 'b'
        fen_entry.delete(0, tk.END)
        fen_entry.insert(0, board_to_fen(board, side))


def return_to_start(window):
    window.destroy()
    from gui.start_screen import show_start_screen
    show_start_screen()