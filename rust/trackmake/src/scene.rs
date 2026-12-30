//! What the game itself draws of a course: a model of coloured triangles (`3LDM`), what is seen from where (`Vls0`),
//! the sky around the camera, the two balls cars mirror. Our renderer draws the track where the scenery's model stands.

use crate::bytes::Bytes;
use crate::road::Point;
use crate::sky::BALL;

/// A triangle seen from its front, where its corners go counter-clockwise, with its colour from alpha down to red.
pub type Face = ([Point; 3], [u32; 3]);

/// Where our renderer draws the track: a triangle nobody sees, known by the colours of its corners.
pub const MARK: [u32; 3] = [0x4b52_5447, 1, 0];

/// The game leaves out a model whose box is out of view, and the track goes with its mark: the box holds every place a
/// camera can stand, also one beside or above the road that looks away from it.
pub fn mark(low: [f32; 3], high: [f32; 3]) -> Vec<Face> {
    const AROUND: f32 = 1000.0;
    let (l, h) = (low.map(|v| v - AROUND), high.map(|v| v + AROUND));
    vec![([l, [h[0], h[1], l[2]], [l[0], l[1], h[2]]], MARK)]
}

/// A flat colour as [`Face`] has it.
pub fn colour(rgb: [f32; 3]) -> u32 {
    rgb.iter().rev().fold(0xff, |all, v| {
        all << 8 | (v.clamp(0.0, 1.0) * 255.0 + 0.5) as u32
    })
}

// The places of the parts in a model's file. The game writes into the first of them.
const SCRATCH: usize = 0xb0;
const MODEL: usize = 0xe0;
const FRAME: usize = 0x110;
const PROGRAM: usize = 0x170;
const SHAPE: usize = 0x190;
const PASS: usize = 0x1c0;
const CHUNK: usize = 0x208;
const LIST: usize = 0x228;
/// The graphics chip takes at most so many corners at once.
const AT_ONCE: usize = 65_535 / 3 * 3;

pub fn model(faces: &[Face]) -> Vec<u8> {
    let points = || faces.iter().flat_map(|f| f.0);
    let edge = |a: usize, high: bool| {
        let all = points().map(|p| p[a]);
        if high {
            all.fold(f32::NEG_INFINITY, f32::max)
        } else {
            all.fold(f32::INFINITY, f32::min)
        }
    };
    let (low, high): ([f32; 3], [f32; 3]) = if faces.is_empty() {
        ([0.0; 3], [0.0; 3])
    } else {
        (
            std::array::from_fn(|a| edge(a, false)),
            std::array::from_fn(|a| edge(a, true)),
        )
    };
    let middle: [f32; 3] = std::array::from_fn(|a| (low[a] + high[a]) / 2.0);
    let half: [f32; 3] = std::array::from_fn(|a| (high[a] - low[a]) / 2.0 + 1.0);
    let mut b = Bytes::zeros(LIST);
    b.put_floats(
        MODEL,
        &[
            (half.iter().map(|h| h * h).sum::<f32>()).sqrt(),
            middle[0],
            middle[1],
            middle[2],
        ],
    );
    b.put_u32(
        MODEL + 16,
        &[
            8 << 24,
            FRAME as u32,
            PROGRAM as u32,
            0x1e,
            u32::MAX,
            u32::MAX,
            u32::MAX,
            0x4_0000,
        ],
    );
    for i in 0..8 {
        let sign = |bit: usize| if i & bit == 0 { -1.0 } else { 1.0 };
        let corner = [
            middle[0] + sign(4) * half[0],
            middle[1] + sign(2) * half[1],
            middle[2] + sign(1) * half[2],
        ];
        b.put_floats(FRAME + 12 * i, &corner);
    }
    // Keep the matrix; move by nothing and scale by 1, for corners in metres; draw shape 0; the matrix as before; end.
    b.put(PROGRAM, &[0x0e, 0x44]);
    b.put_floats(PROGRAM + 2, &[0.0, 0.0, 0.0, 1.0, 1.0, 1.0]);
    b.put(PROGRAM + 26, &[0x03, 0, 0x0f, 0]);
    b.put_u32(SHAPE + 0x24, &[0x4800]);
    b.put_u32(SHAPE + 0x2c, &[PASS as u32]);
    b.put_u32(PASS + 0x30, &[CHUNK as u32]);

    let corners = faces.len() * 3;
    let mut list = Bytes::default();
    let bytes = 16 * corners as u32;
    // Light off, the sizes of list and corners, no picture, no mixing, where the corners lie (put in when it is
    // loaded), four bytes of colour and three floats each.
    [
        0x1700_0000,
        0,
        bytes,
        0x1e00_0000,
        0x2100_0000,
        0x1000_0001,
        0x0100_0000,
        0x1200_019c,
    ]
    .iter()
    .for_each(|w| _ = list.u32(*w));
    let mut left = corners;
    while left > 0 {
        let now = left.min(AT_ONCE);
        list.u32(0x0403_0000 | now as u32);
        left -= now;
    }
    list.u32(0x0b00_0000).u32(0);
    let size = list.len() as u32;
    list.put_u32(4, &[size - 4]);
    b.0.extend(list.0);
    for (at, colours) in faces {
        for i in 0..3 {
            b.u32(colours[i]).floats(&at[i]);
        }
    }
    let fixes = b.len() as u32;
    // In the list the 20th byte names a place: that of the corners, right behind the list.
    b.u32(20 << 8).u32(size);
    b.put_u32(
        CHUNK,
        &[
            LIST as u32,
            fixes,
            fixes - LIST as u32,
            1,
            0x48,
            corners as u32 & 0xffff,
            0x481,
            0,
        ],
    );
    let whole = b.align(16) as u32;
    b.put(0, b"3LDM");
    b.put_u32(4, &[whole, 0, 1]);
    b.put_u16(0x10, &[1, 0, 1, 0]);
    b.put_u32(0x30, &[MODEL as u32]);
    b.put_u32(0x38, &[SHAPE as u32]);
    b.put_u32(0x68, &[SCRATCH as u32, whole]);
    b.0
}

/// The one model is seen from everywhere between `low` and `high`.
pub fn seen(low: [f32; 3], high: [f32; 3]) -> Vec<u8> {
    let side = (high[0] - low[0]).max(high[2] - low[2]) + 400.0;
    let mut b = Bytes::zeros(0x90);
    b.put(0, b"Vls0");
    b.put_u16(0x10, &[1, 1]);
    b.put_u32(0x14, &[0x40]);
    b.put_floats(
        0x18,
        &[
            low[0] - 200.0,
            low[2] - 200.0,
            side,
            side,
            1.0 / side,
            1.0 / side,
        ],
    );
    b.put_u32(0x30, &[1, 0x60]);
    b.put_u32(0x40, &[0x50]);
    b.put_u32(0x50, &[0x60]);
    b.put_u32(0x60, &[0x80]);
    b.put_u16(0x80, &[1, 0]);
    b.0
}

/// Colours of a plain sky.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Sky {
    pub above: [f32; 3],
    pub horizon: [f32; 3],
    pub ground: [f32; 3],
}

impl Sky {
    pub const DAY: Self = Self {
        above: [0.25, 0.45, 0.74],
        horizon: [0.77, 0.85, 0.91],
        ground: [0.28, 0.42, 0.25],
    };

    fn at(&self, up: f32) -> [f32; 3] {
        let mix =
            |a: [f32; 3], b: [f32; 3], t: f32| std::array::from_fn(|i| a[i] + (b[i] - a[i]) * t);
        if up >= 0.0 {
            mix(self.horizon, self.above, up.sqrt())
        } else {
            mix(self.horizon, self.ground, (-up * 6.0).min(1.0))
        }
    }
}

/// A small dome that goes with the camera. The game draws it first, and it wipes the last picture and its depths.
pub fn dome(sky: &Sky) -> Vec<Face> {
    const ROUND: usize = 24;
    const HEIGHTS: [f32; 11] = [
        -1.0, -0.4, -0.15, -0.06, 0.0, 0.05, 0.14, 0.3, 0.55, 0.85, 1.0,
    ];
    const RADIUS: f32 = 60.0;
    let point = |i: usize, up: f32| {
        let angle = (i % ROUND) as f32 * std::f32::consts::TAU / ROUND as f32;
        let out = (1.0 - up * up).max(0.0).sqrt();
        [
            libm::sinf(angle) * out * RADIUS,
            up * RADIUS,
            libm::cosf(angle) * out * RADIUS,
        ]
    };
    let mut faces = Vec::new();
    for i in 0..ROUND {
        for h in HEIGHTS.windows(2) {
            let (low, high) = (colour(sky.at(h[0])), colour(sky.at(h[1])));
            let q = [
                point(i, h[0]),
                point(i + 1, h[0]),
                point(i, h[1]),
                point(i + 1, h[1]),
            ];
            faces.push(([q[0], q[1], q[2]], [low, low, high]));
            faces.push(([q[2], q[1], q[3]], [high, low, high]));
        }
    }
    // Seen from within, whichever way that is.
    let back = faces
        .iter()
        .map(|(p, c)| ([p[0], p[2], p[1]], [c[0], c[2], c[1]]))
        .collect::<Vec<Face>>();
    faces.extend(back);
    faces
}

/// The balls cars mirror in a plain sky, the dull one above the bright one.
pub fn balls(sky: &Sky) -> Vec<u8> {
    mirrored(|x, y| {
        let bright = if y < BALL { 0.8 } else { 1.15 };
        let at = |p: usize| (p as f32 + 0.5) / BALL as f32 * 2.0 - 1.0;
        let (x, y) = (at(x), -at(y % BALL));
        let r = x * x + y * y;
        if r > 1.0 {
            return [0.0; 3];
        }
        // The way a look straight on goes off the ball.
        sky.at((2.0 * (1.0 - r).sqrt() * y).clamp(-1.0, 1.0))
            .map(|v| (v * bright).clamp(0.0, 1.0))
    })
}

/// The balls of a sky picture, three bytes a pixel, row by row; black where some are missing.
pub fn pictured(pixels: &[u8]) -> Vec<u8> {
    mirrored(|x, y| {
        let at = 3 * (y * BALL + x);
        std::array::from_fn(|i| pixels.get(at + i).map_or(0.0, |v| f32::from(*v) / 255.0))
    })
}

/// A DDS of the kind DXT1, both balls one above the other.
fn mirrored(pixel: impl Fn(usize, usize) -> [f32; 3]) -> Vec<u8> {
    let mut blocks = Vec::with_capacity(BALL * BALL);
    for y in (0..2 * BALL).step_by(4) {
        for x in (0..BALL).step_by(4) {
            blocks.extend(block(std::array::from_fn(|i| pixel(x + i % 4, y + i / 4))));
        }
    }
    let mut b = Bytes::zeros(128);
    b.put(0, b"DDS ");
    let (high, wide) = (2 * BALL as u32, BALL as u32);
    b.put_u32(4, &[124, 0x81007, high, wide, blocks.len() as u32, 0, 1]);
    b.put_u32(76, &[32, 4]);
    b.put(84, b"DXT1");
    b.put_u32(108, &[0x1000]);
    b.0.extend(blocks);
    b.0
}

/// 4 x 4 pixels between the brightest and the darkest of them.
fn block(pixels: [[f32; 3]; 16]) -> [u8; 8] {
    let packed = |c: [f32; 3]| {
        let part = |i: usize, most: f32| (c[i] * most + 0.5) as u16;
        (part(0, 31.0) << 11) | (part(1, 63.0) << 5) | part(2, 31.0)
    };
    let bright = |c: &[f32; 3]| c.iter().sum::<f32>();
    let by = |a: &&[f32; 3], b: &&[f32; 3]| bright(a).total_cmp(&bright(b));
    let (mut a, mut b) = (
        packed(*pixels.iter().max_by(by).unwrap_or(&[0.0; 3])),
        packed(*pixels.iter().min_by(by).unwrap_or(&[0.0; 3])),
    );
    if a < b {
        std::mem::swap(&mut a, &mut b);
    }
    let open = |c: u16| {
        [
            f32::from(c >> 11) / 31.0,
            f32::from(c >> 5 & 63) / 63.0,
            f32::from(c & 31) / 31.0,
        ]
    };
    let (p, q) = (open(a), open(b));
    let mix = |t: f32| std::array::from_fn(|i| p[i] + (q[i] - p[i]) * t);
    let palette: [[f32; 3]; 4] = [p, q, mix(1.0 / 3.0), mix(2.0 / 3.0)];
    let mut bits = 0u32;
    if a != b {
        for (i, c) in pixels.iter().enumerate() {
            let off = |k: &usize| {
                palette[*k]
                    .iter()
                    .zip(c)
                    .map(|(x, y)| (x - y) * (x - y))
                    .sum::<f32>()
            };
            let k = (0..4).min_by(|x, y| off(x).total_cmp(&off(y))).unwrap_or(0);
            bits |= (k as u32) << (2 * i);
        }
    }
    let mut out = [0; 8];
    out[..2].copy_from_slice(&a.to_le_bytes());
    out[2..4].copy_from_slice(&b.to_le_bytes());
    out[4..].copy_from_slice(&bits.to_le_bytes());
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    /// The box the game asks about holds a camera on the road's edge that looks away from it.
    #[test]
    fn mark_covers_the_road() {
        let (low, high) = ([-10.0, 0.0, -20.0], [30.0, 5.0, 40.0]);
        let faces = mark(low, high);
        assert_eq!(faces.len(), 1);
        assert_eq!(faces[0].1, MARK);
        let file = model(&faces);
        let corner = |i: usize| -> [f32; 3] {
            std::array::from_fn(|a| {
                let at = FRAME + 12 * i + 4 * a;
                f32::from_le_bytes(file[at..at + 4].try_into().unwrap())
            })
        };
        for a in 0..3 {
            assert!((0..8).any(|i| corner(i)[a] < low[a] - 500.0));
            assert!((0..8).any(|i| corner(i)[a] > high[a] + 500.0));
        }
    }
}
