// src/bitboard.rs

use std::char;

pub type Board = u64;
pub const ROWS: usize = 7;
pub const COLS: usize = 7;
pub const BOARD_MASK: Board = (1u64 << (ROWS * COLS)) - 1;
pub const FILE_A: Board = 0x0101_0101_0101_01u64 & BOARD_MASK;
pub const FILE_G: Board = 0x4040_4040_4040_40u64 & BOARD_MASK;

/// Bit für Index 0..48
#[inline]
pub fn square_to_bit(idx: usize) -> Board {
    1u64 << idx
}

/// Zeile (0 oben) + Spalte (0=A) → Index (0..48)
#[inline]
pub fn rc_to_index(row: usize, col: usize) -> usize {
    row * COLS + col
}

#[derive(Debug, Copy, Clone)]
pub struct Guards {
    pub white: Board,
    pub black: Board,
}

impl Guards {
    /// orthogonal-1 Moves auf leere Felder
    pub fn generate_moves(&self, is_white: bool, occ: Board) -> Board {
        let mut out = 0;
        let bb = if is_white { self.white } else { self.black };
        let mut b = bb;
        while b != 0 {
            let m = b & (!b + 1);
            b &= b - 1;
            let src = m.trailing_zeros() as usize;
            for &delta in &[COLS as isize, -(COLS as isize), 1, -1] {
                let dst_i = src as isize + delta;
                if dst_i < 0 || dst_i >= (ROWS * COLS) as isize {
                    continue;
                }
                let dst_bit = square_to_bit(dst_i as usize);
                if occ & dst_bit == 0 {
                    out |= dst_bit;
                }
            }
        }
        out
    }
}

#[derive(Copy, Clone, Debug)]
pub enum Dir { North, South, East, West }

#[derive(Debug)]
pub struct Stacks {
    pub white: Board,
    pub black: Board,
    pub height: [u8; ROWS * COLS],
}

impl Stacks {
    /// orthogonal-h_src Moves mit Block-Check
    pub fn generate_moves(&self, is_white: bool, occ: Board, guards: &Guards) -> Board {
        let mut out = 0;
        let own_bb    = if is_white { self.white } else { self.black };
        let enemy_bb  = if is_white { self.black } else { self.white };
        let guard_occ = guards.white | guards.black;

        let mut b = own_bb;
        while b != 0 {
            let m = b & (!b + 1);
            b &= b - 1;
            let src   = m.trailing_zeros() as usize;
            let h_src = self.height[src] as usize;
            if h_src == 0 { continue; }

            for &dir in &[Dir::North, Dir::South, Dir::East, Dir::West] {
                // 1) Zwischenfelder leer?
                let mut path = m;
                let mut blocked = false;
                for _ in 1..h_src {
                    path = match dir {
                        Dir::North => (path << COLS) & BOARD_MASK,
                        Dir::South => (path >> COLS) & BOARD_MASK,
                        Dir::East  => ((path & !FILE_G) << 1) & BOARD_MASK,
                        Dir::West  => ((path & !FILE_A) >> 1) & BOARD_MASK,
                    };
                    if path == 0 || (path & occ) != 0 {
                        blocked = true;
                        break;
                    }
                }
                if blocked { continue; }

                // 2) Zielfeld
                let dst_bit = match dir {
                    Dir::North => (m << ((COLS * h_src) as u32)) & BOARD_MASK,
                    Dir::South => (m >> ((COLS * h_src) as u32)) & BOARD_MASK,
                    Dir::East  => ((m & !FILE_G) << (h_src as u32)) & BOARD_MASK,
                    Dir::West  => ((m & !FILE_A) >> (h_src as u32)) & BOARD_MASK,
                };
                if dst_bit == 0 { continue; }
                let dst = dst_bit.trailing_zeros() as usize;

                // 3) Legality & Höhe
                let mut legal = false;
                let mut new_h = h_src;

                if dst_bit & occ == 0 {
                    // leer
                    legal = true;
                } else if dst_bit & own_bb != 0 {
                    // eigenes Stapeln
                    if is_white {
                        let h_dst = self.height[dst] as usize;
                        new_h = h_src + h_dst;
                    } else {
                        // Black stapelt nicht zusammen, bleibt h_src
                        new_h = h_src;
                    }
                    legal = true;
                } else if dst_bit & enemy_bb != 0 {
                    // feindlichen Turm schlagen (nur wenn <= hoch)
                    let h_dst = self.height[dst] as usize;
                    if h_dst <= h_src {
                        // Höhe bleibt h_src
                        new_h = h_src;
                        legal = true;
                    }
                } else if dst_bit & guard_occ != 0 {
                    // feindlichen Wächter schlagen
                    new_h = h_src;
                    legal = true;
                }

                if legal {
                    out |= dst_bit;
                }
            }
        }

        out
    }
}

/// Parst 7×7-FEN mit RG/BG (Guards) und rD/bD (Stacks)
/// und rotiert die Reihen (Row 0 → Intern 6, …, Row 6 → Intern 0).
pub fn from_fen(fen: &str)
    -> (Guards, Board, Board, [u8; ROWS * COLS], bool)
{
    let parts: Vec<&str> = fen.split_whitespace().collect();
    assert!(parts.len() == 2, "Invalid FEN");
    let rows: Vec<&str> = parts[0].split('/').collect();
    assert!(rows.len() == ROWS, "FEN braucht 7 Reihen");
    let white_to_move = parts[1] == "r";

    let mut wg = 0;
    let mut bg = 0;
    let mut ws = 0;
    let mut bs = 0;
    let mut height = [0u8; ROWS * COLS];

    for (r, row) in rows.iter().enumerate() {
        let mut file = 0;
        let cs: Vec<char> = row.chars().collect();
        let mut i = 0;
        while i < cs.len() {
            if cs[i] == 'R' && i + 1 < cs.len() && cs[i + 1] == 'G' {
                let idx = rc_to_index(ROWS - 1 - r, file);
                wg |= square_to_bit(idx);
                file += 1; i += 2;
            }
            else if cs[i] == 'B' && i + 1 < cs.len() && cs[i + 1] == 'G' {
                let idx = rc_to_index(ROWS - 1 - r, file);
                bg |= square_to_bit(idx);
                file += 1; i += 2;
            }
            else if (cs[i] == 'r' || cs[i] == 'b') && i + 1 < cs.len() && cs[i + 1].is_digit(10) {
                let h = cs[i + 1].to_digit(10).unwrap() as u8;
                let idx = rc_to_index(ROWS - 1 - r, file);
                height[idx] = h;
                let bit = square_to_bit(idx);
                if cs[i] == 'r' { ws |= bit; } else { bs |= bit; }
                file += 1; i += 2;
            }
            else if cs[i].is_digit(10) {
                let cnt = cs[i].to_digit(10).unwrap() as usize;
                file += cnt; i += 1;
            }
            else {
                panic!("Unbekanntes FEN-Zeichen {}", cs[i]);
            }
        }
        assert!(
            file == COLS,
            "Reihe {} hat {} statt 7 Spalten",
            r, file
        );
    }

    (
        Guards { white: wg, black: bg },
        ws, bs, height,
        white_to_move,
    )
}

#[derive(Debug)]
pub struct Position {
    pub guards: Guards,
    pub stacks: Stacks,
    pub side_to_move: bool,
}

impl Position {
    pub fn from_fen(fen: &str) -> Self {
        let (g, ws, bs, h, side) = from_fen(fen);
        Position {
            guards: g,
            stacks: Stacks { white: ws, black: bs, height: h },
            side_to_move: side,
        }
    }

    pub fn all_moves(&self) -> Board {
        let occ = self.guards.white
            | self.guards.black
            | self.stacks.white
            | self.stacks.black;
        let mut m = self.guards.generate_moves(self.side_to_move, occ);
        m |= self.stacks.generate_moves(self.side_to_move, occ, &self.guards);
        m
    }


    /// Gibt alle legalen Züge als `(src, dst, Option<new_height>)` zurück.
    pub fn generate_move_list(&self) -> Vec<(usize, usize, Option<usize>)> {
        let mut moves = Vec::new();
        let occ = self.guards.white
            | self.guards.black
            | self.stacks.white
            | self.stacks.black;

        // 1) Guards (orthogonal-1), jetzt mit File-Wrap-Prüfung
        let guard_bb = if self.side_to_move { self.guards.white } else { self.guards.black };
        let gm_bb    = self.guards.generate_moves(self.side_to_move, occ);
        let mut gb   = guard_bb;
        while gb != 0 {
            let src_bit = gb & (!gb + 1);
            gb &= gb - 1;
            let src = src_bit.trailing_zeros() as usize;
            let file = src % COLS;               // 0=A … 6=G

            for &delta in &[COLS as isize, -(COLS as isize), 1, -1] {
                // **Wrap-around verhindern**:
                if delta ==  1 && file == COLS - 1 { continue; } // von G → H (nicht erlaubt)
                if delta == -1 && file == 0         { continue; } // von A → „vor A“

                let dst_i = src as isize + delta;
                if dst_i < 0 || dst_i >= (ROWS * COLS) as isize { continue; }
                let dst = dst_i as usize;
                if gm_bb & square_to_bit(dst) != 0 {
                    moves.push((src, dst, None));
                }
            }
        }

        // 2) Stacks (orthogonal-h_src), mit korrekter Höhe für Schwarz/Weiß
        let own_bb    = if self.side_to_move { self.stacks.white } else { self.stacks.black };
        let enemy_bb  = if self.side_to_move { self.stacks.black } else { self.stacks.white };
        let guard_occ = self.guards.white | self.guards.black;
        let mut sb    = own_bb;

        while sb != 0 {
            let src_bit = sb & (!sb + 1);
            sb &= sb - 1;
            let src   = src_bit.trailing_zeros() as usize;
            let h_src = self.stacks.height[src] as usize;
            if h_src == 0 { continue; }

            for &dir in &[Dir::North, Dir::South, Dir::East, Dir::West] {
                // 2.1) Zwischenfelder prüfen
                let mut path = src_bit;
                let mut blocked = false;
                for _ in 1..h_src {
                    path = match dir {
                        Dir::North => (path << COLS) & BOARD_MASK,
                        Dir::South => (path >> COLS) & BOARD_MASK,
                        Dir::East  => ((path & !FILE_G) << 1) & BOARD_MASK,
                        Dir::West  => ((path & !FILE_A) >> 1) & BOARD_MASK,
                    };
                    if path == 0 || (path & occ) != 0 {
                        blocked = true;
                        break;
                    }
                }
                if blocked { continue; }

                // 2.2) Zielfeld bestimmen
                let dst_bit = match dir {
                    Dir::North => (src_bit << ((COLS * h_src) as u32)) & BOARD_MASK,
                    Dir::South => (src_bit >> ((COLS * h_src) as u32)) & BOARD_MASK,
                    Dir::East  => ((src_bit & !FILE_G) << (h_src as u32)) & BOARD_MASK,
                    Dir::West  => ((src_bit & !FILE_A) >> (h_src as u32)) & BOARD_MASK,
                };
                if dst_bit == 0 { continue; }
                let dst = dst_bit.trailing_zeros() as usize;

                // 2.3) Legale Fälle & neue Höhe
                let mut legal = false;
                let mut new_h = h_src;

                if dst_bit & occ == 0 {
                    // freies Feld
                    legal = true;
                } else if dst_bit & own_bb != 0 {
                    // eigenes Stapeln
                    if self.side_to_move {
                        // Weiß addiert
                        let h_dst = self.stacks.height[dst] as usize;
                        new_h = h_src + h_dst;
                    } else {
                        // Schwarz bleibt bei eigener Höhe
                        new_h = h_src;
                    }
                    legal = true;
                } else if dst_bit & enemy_bb != 0 {
                    // gegnerischen Stapel angreifen (nur wenn <= hoch)
                    let h_dst = self.stacks.height[dst] as usize;
                    if h_dst <= h_src {
                        new_h = h_src;
                        legal = true;
                    }
                } else if dst_bit & guard_occ != 0 {
                    // Wächter schlagen
                    new_h = h_src;
                    legal = true;
                }

                if legal {
                    moves.push((src, dst, Some(new_h)));
                }
            }
        }

        moves
    }



    pub fn apply_move(&mut self, _dst: usize) {
        // Deine bestehende Logik…
    }
}

impl std::fmt::Display for Position {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        let mut s = String::new();
        for r in 0..ROWS {
            for c in 0..COLS {
                let idx = rc_to_index(r, c);
                let m   = square_to_bit(idx);
                if self.guards.white & m != 0 {
                    s.push_str("RG");
                } else if self.guards.black & m != 0 {
                    s.push_str("BG");
                } else if (self.stacks.white | self.stacks.black) & m != 0 {
                    s.push(
                        char::from_digit(self.stacks.height[idx] as u32, 10).unwrap()
                    );
                } else {
                    s.push('.');
                }
            }
            s.push('\n');
        }
        write!(f, "{}", s)
    }
}
