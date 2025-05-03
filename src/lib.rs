pub fn add(left: u64, right: u64) -> u64 {
    left + right
}

pub mod bitboard;

#[cfg(test)]
mod tests {
    use super::add;
    #[test]
    fn it_works() {
        assert_eq!(add(2,2), 4);
    }
}
