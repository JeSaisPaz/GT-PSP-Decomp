//! A course's pack (`PACL`): what the game loads before a race. Most of it may be empty.

use crate::bytes::Bytes;
use crate::road::Fault;

/// Places in the first part.
pub const SCENERY: usize = 0x04;
pub const SKY: usize = 0x08;
pub const SKY_IN_MIRROR: usize = 0x14;
pub const SEEN: usize = 0x28;
pub const ROAD: usize = 0x74;
/// The first part may not be larger.
const LARGEST: usize = 6_760_000;
const PARTS: usize = 8;
const MIRRORED: usize = 6;

pub fn make(parts: &[(usize, &[u8])], balls: &[u8]) -> Result<Vec<u8>, Fault> {
    let mut first = Bytes::zeros(0x100);
    for (slot, bytes) in parts {
        let at = first.align(128) as u32;
        first.put_u32(*slot, &[at]);
        first.0.extend(*bytes);
    }
    first.align(128);
    if first.len() > LARGEST {
        return Err(Fault::new(format!(
            "The road takes {} bytes in the game's memory. There is room for {LARGEST}.",
            first.len()
        )));
    }
    let mut b = Bytes::zeros(0x100);
    b.put(0, b"PACL");
    b.put_u32(0x3c, &[PARTS as u32]);
    for i in 0..PARTS {
        let part: &[u8] = match i {
            0 => &first.0,
            MIRRORED => balls,
            _ => &[0; 16],
        };
        let at = b.align(128) as u32;
        b.0.extend(part);
        b.put_u32(
            0x40 + 16 * i,
            &[
                if i == 0 { 0 } else { 0x1_0000 },
                0x80,
                at,
                part.len() as u32,
            ],
        );
    }
    Ok(b.0)
}
