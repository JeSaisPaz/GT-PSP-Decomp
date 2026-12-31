//! `texture_key` of `runtime/ge/hdtex.cpp`: the name a picture is known by.

fn mix(h: u64, v: u64) -> u64 {
    let h = h ^ v.wrapping_add(0x9E37_79B9_7F4A_7C15).wrapping_add(h << 6).wrapping_add(h >> 2);
    h.wrapping_mul(0xFF51_AFD7_ED55_8CCD)
}

fn hash_bytes(bytes: &[u8]) -> u64 {
    let mut h = 0xCBF2_9CE4_8422_2325u64;
    let mut at = 0;
    while at + 8 <= bytes.len() {
        let word = u64::from_le_bytes(bytes[at..at + 8].try_into().unwrap());
        h = mix(h, word);
        at += 8;
    }
    let mut tail = 0u64;
    for (k, &byte) in bytes[at..].iter().enumerate() {
        tail |= u64::from(byte) << (8 * k);
    }
    mix(h, tail ^ bytes.len() as u64)
}

/// `<width>x<height>-<16 hex digits>`, the same as the game's `texture_key`.
pub fn texture_key(rgba: &[u8], width: u32, height: u32) -> String {
    format!("{width}x{height}-{:016x}", hash_bytes(rgba))
}
