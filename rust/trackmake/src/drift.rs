//! The sections of the drift trial (`.cinf`), big-endian.

/// Metres before the first section that must be road of the lap: the car rolls through the first of them by itself.
pub const ROOM: f64 = 170.0;
const ROLLED: f32 = 70.0;
/// km/h it rolls with.
const SPEED: u8 = 50;

/// Sections as metres of the lap of `length`, in the order they are driven.
pub fn make(sections: &[[f32; 2]], length: f32) -> Vec<u8> {
    let n = sections.len();
    let list = 0x100;
    let first = (list + 4 * n).next_multiple_of(16);
    let mut b = vec![0; first + 16 * n];
    b[..4].copy_from_slice(b"Gcif");
    let mut put = |at: usize, v: u32| b[at..at + 4].copy_from_slice(&v.to_be_bytes());
    put(0xc, (first + 16 * n) as u32);
    put(0x10, 1);
    put(0x14, 0x80);
    put(0x80, 0xc0);
    put(0xc0, n as u32);
    put(0xc4, list as u32);
    if let Some([from, _]) = sections.first() {
        let start = (from - ROOM as f32).rem_euclid(length);
        put(0xc8, start.to_bits());
        put(0xcc, ((start + ROLLED) % length).to_bits());
    }
    for (i, [from, to]) in sections.iter().enumerate() {
        put(list + 4 * i, (first + 16 * i) as u32);
        put(first + 16 * i, from.to_bits());
        put(first + 16 * i + 4, to.to_bits());
    }
    b[0xd0] = SPEED;
    b
}
