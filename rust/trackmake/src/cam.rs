//! The cameras of replays (`.cam`): a `REP4` in a box named `GCam`, whose own numbers are big-endian.

use crate::bytes::Bytes;
use crate::road::Point;
use serde::{Deserialize, Serialize};

/// What a camera shows.
#[derive(Debug, Clone, Copy, PartialEq, Serialize, Deserialize)]
pub enum Lens {
    /// So many metres from left to right, where the car is.
    Metres(f32),
    /// Degrees from left to right.
    Degrees(f32),
}

/// One shot. The camera stands still.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Shot {
    pub at: Point,
    /// `None`: it follows the car.
    pub target: Option<Point>,
    pub lens: Lens,
    /// The game's metres of a lap. The shots of a lap follow each other without a gap.
    pub from: f32,
    pub to: f32,
}

const RECORD: usize = 0x7c;
const FIRST: usize = 0x50;
/// The game takes shots by the metres driven since the start; this many laps are written, then it begins again.
const LAPS: usize = 2;

// The kind of a shot.
const CAR: u32 = 4;
const METRES: u32 = 0x100;
/// On every shot of the disc.
const ALWAYS: u32 = 0x2000;

pub fn make(shots: &[Shot], length: f32) -> Vec<u8> {
    let count = shots.len() * LAPS;
    let curves = FIRST + RECORD * count;
    let mut b = Bytes::zeros(FIRST);
    let mut values: Vec<f32> = Vec::new();
    // A curve from one value to the same.
    let mut curve = |v: f32| {
        let i = values
            .iter()
            .position(|w| w.to_bits() == v.to_bits())
            .unwrap_or_else(|| {
                values.push(v);
                values.len() - 1
            });
        (curves + 36 * i) as u32
    };
    for lap in 0..LAPS {
        for shot in shots {
            let mut r = Bytes::zeros(RECORD);
            let (lens, by_metres) = match shot.lens {
                Lens::Metres(m) => (m, METRES),
                Lens::Degrees(d) => (d, 0),
            };
            let follow = if shot.target.is_none() { CAR } else { 0 };
            let [x, y, z] = shot.at;
            let [tx, ty, tz] = shot.target.unwrap_or([x, y, z + 1.0]);
            r.put_u32(0, &[ALWAYS | by_metres | follow]);
            r.put_floats(
                4,
                &[
                    shot.from + lap as f32 * length,
                    shot.to + lap as f32 * length,
                ],
            );
            r.put_floats(0x1c, &[8.0]);
            let row = [x, y, z, tx, ty, tz, lens, 0.0, 0.0].map(&mut curve);
            r.put_u32(0x34, &row);
            // The narrowest and widest lens in degrees; how fast it follows; it does not lean.
            r.put_floats(0x5c, &[4.0, 65.0]);
            let row = [1.0, 1.0, 0.0, 0.0].map(&mut curve);
            r.put_u32(0x64, &row);
            b.0.extend(r.0);
        }
    }
    for v in values {
        b.u32(2).floats(&[0.0, v, 0.0, 0.0, 1.0, v, 0.0, 0.0]);
    }
    let end = b.len() as u32;
    b.put(0, b"REP4");
    b.put_u32(0xc, &[end, 0]);
    b.put_floats(0x14, &[length, LAPS as f32 * length]);
    b.put_u32(0x1c, &[LAPS as u32, count as u32, FIRST as u32]);
    [0x2c, 0x34, 0x3c]
        .iter()
        .for_each(|at| b.put_u32(*at, &[0, end]));
    let mut out = vec![0; 0x80];
    out[..4].copy_from_slice(b"GCam");
    // Its size, one part, its table; there: a replay, and where that begins.
    for (at, v) in [
        (0xc, 0x80 + end),
        (0x10, 1),
        (0x14, 0x40),
        (0x1c, 0x80),
        (0x40, 1),
        (0x44, 0x80),
    ] {
        out[at..at + 4].copy_from_slice(&v.to_be_bytes());
    }
    out.extend(b.0);
    out
}
