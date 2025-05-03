/// 7×7-Board als 64-Bit-Wert
pub type Board = u64;
pub const ROWS: usize = 7;
pub const COLS: usize = 7;
pub const BOARD_MASK: Board = (1u64 << (ROWS * COLS)) - 1;
pub const FILE_A: Board = 0x0101_0101_0101_01u64 & BOARD_MASK;
pub const FILE_G: Board = 0x4040_4040_4040_40u64 & BOARD_MASK;

#[inline]
pub fn square_to_bit(idx: usize) -> Board {
    1u64 << idx
}
#[inline]
pub fn rc_to_index(row: usize, col: usize) -> usize {
    row * COLS + col
}

pub struct Guards {
    pub white: Board,
    pub black: Board,
}

impl Guards {
    pub fn generate_moves(&self, is_white: bool, occ: Board) -> Board {
        let g = if is_white { self.white } else { self.black };
        let n = (g << COLS) & BOARD_MASK;
        let s = (g >> COLS) & BOARD_MASK;
        let e = (g << 1) & !FILE_A & BOARD_MASK;
        let w = (g >> 1) & !FILE_G & BOARD_MASK;
        (n | s | e | w) & !occ
    }
}

pub fn from_fen(fen: &str) -> (Guards, Board, Board, [u8; ROWS*COLS], bool) {
    let parts: Vec<&str> = fen.split_whitespace().collect();
    assert!(parts.len() == 2, "Invalid FEN");
    let rows: Vec<&str> = parts[0].split('/').collect();
    assert!(rows.len() == ROWS, "Invalid number of rows");

    let mut ws = 0u64;
    let mut bs = 0u64;
    let mut height = [0u8; ROWS * COLS];
    let mut gw = 0u64;
    let mut gb = 0u64;

    for (r, row) in rows.iter().enumerate() {
        let mut file = 0;
        let cs: Vec<char> = row.chars().collect();
        let mut i = 0;
        while i < cs.len() {
            match cs[i] {
                d if d.is_digit(10) => {
                    file += d.to_digit(10).unwrap() as usize;
                    i += 1;
                }
                'R' if i + 1 < cs.len() && cs[i + 1] == 'G' => {
                    let idx = rc_to_index(ROWS - 1 - r, file);
                    gw = square_to_bit(idx);
                    file += 1;
                    i += 2;
                }
                'B' if i + 1 < cs.len() && cs[i + 1] == 'G' => {
                    let idx = rc_to_index(ROWS - 1 - r, file);
                    gb = square_to_bit(idx);
                    file += 1;
                    i += 2;
                }
                'r' | 'b' if i + 1 < cs.len() && cs[i + 1].is_digit(10) => {
                    let color = cs[i];
                    let h = cs[i + 1].to_digit(10).unwrap() as u8;
                    let idx = rc_to_index(ROWS - 1 - r, file);
                    height[idx] = h;
                    let m = square_to_bit(idx);
                    if color == 'r' {
                        ws |= m;
                    } else {
                        bs |= m;
                    }
                    file += 1;
                    i += 2;
                }
                _ => {
                    i += 1;
                }
            }
        }
        assert!(file == COLS, "Invalid FEN row length");
    }

    let side = parts[1] == "r";
    (Guards { white: gw, black: gb }, ws, bs, height, side)
}

pub fn to_fen(
    guards: &Guards,
    ws: Board,
    bs: Board,
    height: &[u8; ROWS * COLS],
    side: bool,
) -> String {
    let mut fen = String::new();
    for r in (0..ROWS).rev() {
        let mut empt = 0;
        for c in 0..COLS {
            let idx = rc_to_index(r, c);
            let m = square_to_bit(idx);
            if guards.white == m {
                flush_empty(&mut fen, &mut empt);
                fen.push_str("RG");
            } else if guards.black == m {
                flush_empty(&mut fen, &mut empt);
                fen.push_str("BG");
            } else if ws & m != 0 {
                flush_empty(&mut fen, &mut empt);
                fen.push('r');
                fen.push_str(&height[idx].to_string());
            } else if bs & m != 0 {
                flush_empty(&mut fen, &mut empt);
                fen.push('b');
                fen.push_str(&height[idx].to_string());
            } else {
                empt += 1;
            }
        }
        flush_empty(&mut fen, &mut empt);
        if r > 0 {
            fen.push('/');
        }
    }
    fen.push(' ');
    fen.push(if side { 'r' } else { 'b' });
    fen
}

#[inline]
fn flush_empty(fen: &mut String, empt: &mut usize) {
    if *empt > 0 {
        fen.push_str(&empt.to_string());
        *empt = 0;
    }
}

pub struct Stacks {
    pub white: Board,
    pub black: Board,
    pub height: [u8; ROWS * COLS],
}

#[derive(Copy, Clone)]
pub enum Dir {
    North,
    South,
    East,
    West,
}

impl Stacks {
    pub fn generate_moves(&self, is_white: bool, occ: Board, guards: &Guards) -> Board {
        let own_stacks = if is_white { self.white } else { self.black };
        let enemy_stacks = if is_white { self.black } else { self.white };
        let guard_occ = guards.white | guards.black;
        let mut out = 0u64;
        let mut bb = own_stacks;

        while bb != 0 {
            let src_bit = bb & bb.wrapping_neg();
            bb &= bb - 1;
            let src_idx = src_bit.trailing_zeros() as usize;
            let h = self.height[src_idx] as usize;
            if h == 0 {
                continue;
            }

            for &dir in &[Dir::North, Dir::South, Dir::East, Dir::West] {
                // Zwischenfelder 1..h-1 prüfen
                let mut p = src_bit;
                let mut blocked = false;
                for _step in 1..h {
                    p = match dir {
                        Dir::North => (p << COLS) & BOARD_MASK,
                        Dir::South => (p >> COLS) & BOARD_MASK,
                        Dir::East => (p << 1) & !FILE_A & BOARD_MASK,
                        Dir::West => (p >> 1) & !FILE_G & BOARD_MASK,
                    };
                    if p == 0 || (p & occ) != 0 {
                        blocked = true;
                        break;
                    }
                }
                if blocked {
                    continue;
                }

                // Destination berechnen
                let dst_bit = match dir {
                    Dir::North => (src_bit << ((COLS * h) as u32)) & BOARD_MASK,
                    Dir::South => (src_bit >> ((COLS * h) as u32)) & BOARD_MASK,
                    Dir::East => (src_bit << (h as u32)) & !FILE_A & BOARD_MASK,
                    Dir::West => (src_bit >> (h as u32)) & !FILE_G & BOARD_MASK,
                };
                if dst_bit == 0 {
                    continue;
                }

                // a) leer
                if (dst_bit & occ) == 0 {
                    out |= dst_bit;
                    continue;
                }
                // b) eigenes Stapeln
                if (dst_bit & own_stacks) != 0 {
                    out |= dst_bit;
                    continue;
                }
                // c) gegnerischer Stack (Capture-Regel)
                if (dst_bit & enemy_stacks) != 0 {
                    let di = dst_bit.trailing_zeros() as usize;
                    if self.height[di] as usize <= h {
                        out |= dst_bit;
                    }
                    continue;
                }
                // d) gegnerischer Guard
                if (dst_bit & guard_occ) != 0 {
                    out |= dst_bit;
                }
            }
        }

        out
    }
}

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
            stacks: Stacks {
                white: ws,
                black: bs,
                height: h,
            },
            side_to_move: side,
        }
    }

    pub fn all_moves(&self) -> Board {
        let occ = self.guards.white
            | self.guards.black
            | self.stacks.white
            | self.stacks.black;
        let mut mv = self.guards.generate_moves(self.side_to_move, occ);
        mv |= self.stacks.generate_moves(self.side_to_move, occ, &self.guards);
        mv
    }

    pub fn apply_move(&mut self, dst: usize) {
        let dst_bit = square_to_bit(dst);
        let occ = self.guards.white
            | self.guards.black
            | self.stacks.white
            | self.stacks.black;

        // Guard-Zug?
        let gm = self.guards.generate_moves(self.side_to_move, occ);
        if gm & dst_bit != 0 {
            if self.side_to_move {
                self.guards.white = dst_bit;
            } else {
                self.guards.black = dst_bit;
            }
            self.side_to_move = !self.side_to_move;
            return;
        }

        // Stack-Zug / Stapeln
        let own = if self.side_to_move {
            self.stacks.white
        } else {
            self.stacks.black
        };
        let mut bb = own;
        while bb != 0 {
            let src_bit = bb & bb.wrapping_neg();
            bb &= bb - 1;
            let src = src_bit.trailing_zeros() as usize;
            let h = self.stacks.height[src] as usize;

            let n = (src_bit << ((COLS * h) as u32)) & BOARD_MASK;
            let s = (src_bit >> ((COLS * h) as u32)) & BOARD_MASK;
            let e = (src_bit << (h as u32)) & !FILE_A & BOARD_MASK;
            let w = (src_bit >> (h as u32)) & !FILE_G & BOARD_MASK;
            let targets = n | s | e | w;

            if targets & dst_bit != 0 {
                let own_stack = if self.side_to_move {
                    &mut self.stacks.white
                } else {
                    &mut self.stacks.black
                };
                if (*own_stack & dst_bit) != 0 {
                    let old = self.stacks.height[dst];
                    self.stacks.height[dst] = old + self.stacks.height[src];
                    self.stacks.height[src] = 0;
                } else {
                    if self.side_to_move {
                        self.stacks.white &= !src_bit;
                        self.stacks.white |= dst_bit;
                    } else {
                        self.stacks.black &= !src_bit;
                        self.stacks.black |= dst_bit;
                    }
                    self.stacks.height[dst] = self.stacks.height[src];
                    self.stacks.height[src] = 0;
                }
                break;
            }
        }

        self.side_to_move = !self.side_to_move;
    }
}

pub fn print_board(guards: &Guards, ws: Board, bs: Board, height: &[u8; ROWS * COLS]) {
    for r in (0..ROWS).rev() {
        for c in 0..COLS {
            let idx = rc_to_index(r, c);
            let m = square_to_bit(idx);
            let ch = if guards.white == m {
                'r'
            } else if guards.black == m {
                'b'
            } else if (ws | bs) & m != 0 {
                char::from_digit(height[idx] as u32, 10).unwrap()
            } else {
                '.'
            };
            print!("{} ", ch);
        }
        println!();
    }
}
