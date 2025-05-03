// src/lib.rs

pub fn add(left: u64, right: u64) -> u64 {
    left + right
}

pub mod bitboard;

#[cfg(test)]
mod tests {
    use super::add;
    use crate::bitboard::{Position, COLS};

    #[test]
    fn it_works() {
        assert_eq!(add(2, 2), 4);
    }

    #[test]
    fn test_moves_rot_list() {
        let fen = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r";
        let mut got = Position::from_fen(fen)
            .generate_move_list()
            .into_iter()
            .map(|(s, d, oh)| {
                let sf = (b'A' + (s % COLS) as u8) as char;
                let sr = s / COLS + 1;
                let df = (b'A' + (d % COLS) as u8) as char;
                let dr = d / COLS + 1;
                if let Some(h) = oh {
                    format!("{}{}-{}{}-{}", sf, sr, df, dr, h)
                } else {
                    format!("{}{}-{}{}", sf, sr, df, dr)
                }
            })
            .collect::<Vec<_>>();

        let mut exp = vec![
            "A7-A6-1","A7-B7-2",
            "B7-A7-2","B7-B6-1","B7-C7-1",
            "C6-B6-1","C6-C5-1","C6-C7-1","C6-D6-1",
            "D5-C5-1","D5-D4-1","D5-D6-1","D5-E5-1",
            "D7-C7","D7-D6","D7-E7",
            "E6-D6-1","E6-E5-1","E6-E7-1","E6-F6-1",
            "F7-E7-1","F7-F6-1","F7-G7-2",
            "G7-F7-2","G7-G6-1",
        ].iter().map(|s| s.to_string()).collect::<Vec<_>>();

        got.sort(); exp.sort();
        assert_eq!(got, exp);
    }

    #[test]
    fn test_moves_blau_list() {
        let fen = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 b";
        let mut got = Position::from_fen(fen)
            .generate_move_list()
            .into_iter()
            .map(|(s, d, oh)| {
                let sf = (b'A' + (s % COLS) as u8) as char;
                let sr = s / COLS + 1;
                let df = (b'A' + (d % COLS) as u8) as char;
                let dr = d / COLS + 1;
                if let Some(h) = oh {
                    format!("{}{}-{}{}-{}", sf, sr, df, dr, h)
                } else {
                    format!("{}{}-{}{}", sf, sr, df, dr)
                }
            })
            .collect::<Vec<_>>();

        let mut exp = vec![
            "D1-C1","D1-D2","D1-E1",
            "A1-A2-1","A1-B1-1","B1-A1-1","B1-B2-1","B1-C1-1",
            "F1-F2-1","F1-G1-1","F1-E1-1","G1-G2-1","G1-F1-1",
            "C2-C3-1","C2-C1-1","C2-D2-1","C2-B2-1",
            "E2-E3-1","E2-E1-1","E2-F2-1","E2-D2-1",
            "D3-D4-1","D3-D2-1","D3-E3-1","D3-C3-1",
        ].iter().map(|s| s.to_string()).collect::<Vec<_>>();

        got.sort(); exp.sort();
        assert_eq!(got, exp);
    }
}
