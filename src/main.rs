use guards_game::bitboard::*;
use std::io::{self, Write};
use rand::seq::SliceRandom;
use rand::thread_rng;

/// Move mit optionaler Turmhöhe als Suffix
type MoveRep = (usize, usize, Option<usize>);

fn main() {
    println!("FEN eingeben (oder ENTER für Standard):");
    let mut line = String::new();
    io::stdin().read_line(&mut line).unwrap();
    let fen = {
        let t = line.trim();
        if t.is_empty() {
            "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r"
        } else {
            t
        }
    };

    let mut pos = Position::from_fen(fen);

    loop {
        print_board(&pos.guards, pos.stacks.white, pos.stacks.black, &pos.stacks.height);

        // 1) alle Züge sammeln
        let mut moves: Vec<MoveRep> = Vec::new();
        let occ = pos.guards.white
            | pos.guards.black
            | pos.stacks.white
            | pos.stacks.black;
        let guard_occ = pos.guards.white | pos.guards.black;
        let enemy_stacks = if pos.side_to_move { pos.stacks.black } else { pos.stacks.white };
        let own_stacks = if pos.side_to_move { pos.stacks.white } else { pos.stacks.black };

        // Guard-Züge
        let gs = if pos.side_to_move { pos.guards.white } else { pos.guards.black };
        let s_idx = gs.trailing_zeros() as usize;
        let gm = pos.guards.generate_moves(pos.side_to_move, occ);
        let mut tmp = gm;
        while tmp != 0 {
            let dst = tmp.trailing_zeros() as usize;
            moves.push((s_idx, dst, None));
            tmp &= tmp - 1;
        }

        // Stack-Züge
        let mut bb = own_stacks;
        while bb != 0 {
            let src_bit = bb & bb.wrapping_neg();
            bb &= bb - 1;
            let src = src_bit.trailing_zeros() as usize;
            let h = pos.stacks.height[src] as usize;

            for &dir in &[Dir::North, Dir::South, Dir::East, Dir::West] {
                // 1) Zwischenfelder prüfen (1..h-1)
                let mut p = src_bit;
                let mut blocked = false;
                for _step in 1..h {
                    p = match dir {
                        Dir::North => (p << COLS) & BOARD_MASK,
                        Dir::South => (p >> COLS) & BOARD_MASK,
                        Dir::East  => (p << 1)  & !FILE_A & BOARD_MASK,
                        Dir::West  => (p >> 1)  & !FILE_G & BOARD_MASK,
                    };
                    if p == 0 || (p & occ) != 0 {
                        blocked = true; break;
                    }
                }
                if blocked { continue; }

                // 2) Destination-Bit
                let dst_bit = match dir {
                    Dir::North => (src_bit << ((COLS * h) as u32)) & BOARD_MASK,
                    Dir::South => (src_bit >> ((COLS * h) as u32)) & BOARD_MASK,
                    Dir::East  => (src_bit << (h as u32))      & !FILE_A & BOARD_MASK,
                    Dir::West  => (src_bit >> (h as u32))      & !FILE_G & BOARD_MASK,
                };
                if dst_bit == 0 { continue; }
                let dst = dst_bit.trailing_zeros() as usize;

                // legal?
                let legal = (dst_bit & occ) == 0
                    || (dst_bit & own_stacks) != 0
                    || ((dst_bit & enemy_stacks) != 0 && pos.stacks.height[dst] as usize <= h)
                    || ((dst_bit & guard_occ) != 0);

                if legal {
                    moves.push((src, dst, Some(h)));
                }
            }
        }

        if moves.is_empty() {
            println!("Keine Züge – Spiel vorbei.");
            break;
        }

        // 2) ausgeben
        println!("Verfügbare Züge:");
        for &(src, dst, opt_h) in &moves {
            let sf = (b'A' + (src % COLS) as u8) as char;
            let sr = src / COLS + 1;
            let df = (b'A' + (dst % COLS) as u8) as char;
            let dr = dst / COLS + 1;
            match opt_h {
                Some(d) => print!("{}{}-{}{}-{}  ", sf, sr, df, dr, d),
                None    => print!("{}{}-{}{}  ", sf, sr, df, dr),
            }
        }
        println!();

        // 3) Nutzereingabe
        print!("Dein Zug: ");
        io::stdout().flush().unwrap();
        let mut mvstr = String::new();
        io::stdin().read_line(&mut mvstr).unwrap();
        let parts: Vec<&str> = mvstr.trim().split('-').collect();
        if parts.len() != 2 {
            println!("Ungültiges Format!"); continue;
        }
        let sc = parts[0].chars().next().unwrap();
        let sr: usize = parts[0][1..].parse().unwrap();
        let dc = parts[1].chars().next().unwrap();
        let dr: usize = parts[1][1..].parse().unwrap();
        let src_idx = (sr - 1) * COLS + (sc as u8 - b'A') as usize;
        let dst_idx = (dr - 1) * COLS + (dc as u8 - b'A') as usize;
        if !moves.iter().any(|&(s, d, _)| s == src_idx && d == dst_idx) {
            println!("Ungültiger Zug!"); continue;
        }
        pos.apply_move(dst_idx);

        // 4) Bot
        let bb2 = pos.all_moves();
        let mut ds = Vec::new();
        let mut t2 = bb2;
        while t2 != 0 {
            ds.push(t2.trailing_zeros() as usize);
            t2 &= t2 - 1;
        }
        let &bot_dst = ds.choose(&mut thread_rng()).unwrap();
        // find suffix
        let &(_, _, bh) = moves.iter()
            .find(|&&(_s, d, _)| d == bot_dst).unwrap();
        let sf = (b'A' + (bot_dst % COLS) as u8) as char; // not used, but okay
        let src_src = moves.iter()
            .find(|&&(_s, d, _)| d == bot_dst).unwrap().0;
        let bsf = (b'A' + (src_src % COLS) as u8) as char;
        let bsr = src_src / COLS + 1;
        let bdf = (b'A' + (bot_dst % COLS) as u8) as char;
        let bdr = bot_dst / COLS + 1;
        match bh {
            Some(d) => println!("Bot zieht: {}{}-{}{}-{}", bsf, bsr, bdf, bdr, d),
            None    => println!("Bot zieht: {}{}-{}{}",   bsf, bsr, bdf, bdr),
        }
        pos.apply_move(bot_dst);
    }
}
