// src/main.rs

use guards_game::bitboard::*;
use rand::seq::IteratorRandom;
use rand::thread_rng;
use std::io::{self, Write};

fn coord(idx: usize) -> (char, usize) {
    let file = (b'A' + (idx % COLS) as u8) as char;
    let rank = idx / COLS + 1;
    (file, rank)
}

fn main() {
    println!("FEN eingeben (ENTER für Default):");
    let mut buf = String::new();
    io::stdin().read_line(&mut buf).unwrap();
    let fen = buf.trim();
    let fen = if fen.is_empty() {
        "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
    } else { fen };
    let mut pos = Position::from_fen(fen);

    loop {
        println!("{}", pos);

        let moves = pos.generate_move_list();
        if moves.is_empty() {
            println!("Keine Züge – Spiel vorbei.");
            break;
        }

        print!("Legal: ");
        for &(s, d, h) in &moves {
            let (sf, sr) = coord(s);
            let (df, dr) = coord(d);
            match h {
                Some(x) => print!("{}{}-{}{}-{}  ", sf, sr, df, dr, x),
                None    => print!("{}{}-{}{}  ",   sf, sr, df, dr),
            }
        }
        println!();

        print!("Dein Zug: ");
        io::stdout().flush().unwrap();
        buf.clear();
        io::stdin().read_line(&mut buf).unwrap();
        // parse & apply_move …

        let &(s, d, h) = moves.iter().choose(&mut thread_rng()).unwrap();
        let (sf, sr) = coord(s);
        let (df, dr) = coord(d);
        if let Some(x) = h {
            println!("Bot: {}{}-{}{}-{}", sf, sr, df, dr, x);
        } else {
            println!("Bot: {}{}-{}{}", sf, sr, df, dr);
        }
        pos.apply_move(d);
    }
}
