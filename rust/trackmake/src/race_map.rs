//! The map in the corner of the race: a ribbon the game places cars by (`GTCM`), and its picture (`3SXT`).

use crate::bytes::Bytes;
use crate::geom::{V2, V3, ahead, flat, resample, sub, to_piece};

/// Pixels of the map's square, and pairs of points along it.
const SIDE: f64 = 140.0;
const PAIRS: usize = 255;
/// The picture with room at the right and below.
const WIDTH: usize = 256;
const HEIGHT: usize = 144;

pub struct RaceMap {
    /// `piece_gt5m/course_map_race/<label>.bin`
    pub ribbon: Vec<u8>,
    /// and `.img`
    pub picture: Vec<u8>,
}

/// `way` from the start line on, to the finish of an open road.
pub fn make(way: &[V3], closed: bool) -> RaceMap {
    let whole = crate::geom::along(way, closed).1;
    let count = if closed { PAIRS } else { PAIRS - 1 };
    let points = resample(way, whole / count as f64, closed);
    let go = ahead(&points, closed);
    let edge = |a: usize, high: bool| {
        let all = points.iter().map(|p| p[a]);
        if high {
            all.fold(f64::NEG_INFINITY, f64::max)
        } else {
            all.fold(f64::INFINITY, f64::min)
        }
    };
    let (low, high) = (
        [edge(0, false), edge(2, false)],
        [edge(0, true), edge(2, true)],
    );
    let half = [(high[0] - low[0]) / 2.0, (high[1] - low[1]) / 2.0];
    let scale = (SIDE / 2.0 - 10.0) / half[0].max(half[1]).max(1.0);
    // The map is moved into the upper left corner of its square.
    let used = [
        (half[0] * scale + 9.0).floor(),
        (half[1] * scale + 9.0).floor(),
    ];
    let zero: V2 =
        std::array::from_fn(|a| (low[a] + high[a]) / 2.0 + (SIDE / 2.0 - used[a]) / scale);
    let mut b = Bytes::zeros(0x80);
    b.put(0, b"GTCM");
    b.put_u32(0x10, &[SIDE as u32, SIDE as u32]);
    b.put_floats(0x18, &[zero[0] as f32, zero[1] as f32, scale as f32, 0.0]);
    b.put_u32(0x28, &[0, points.len() as u32, 0x80]);
    b.put_u16(0x34, &used.map(|u| u as u16));
    let wide = 2.0 / scale;
    for (p, go) in points.iter().zip(&go) {
        let off = [go[1] * wide, -go[0] * wide];
        b.floats(&[p[0] - off[0], p[2] - off[1], p[0] + off[0], p[2] + off[1]].map(|v| v as f32));
    }
    let on_map = |p: V2| -> V2 { std::array::from_fn(|a| SIDE / 2.0 + (p[a] - zero[a]) * scale) };
    let line: Vec<V2> = points.iter().map(|p| on_map(flat(*p))).collect();
    RaceMap {
        ribbon: b.0,
        picture: picture(&line, go[0], closed),
    }
}

// Places in the picture's sixteen colours.
const EDGE: u8 = 0;
const START: u8 = 9;
const CLEAR: u8 = 14;
const LINE: u8 = 15;

fn picture(line: &[V2], start: V2, closed: bool) -> Vec<u8> {
    let mut pixels = vec![CLEAR; WIDTH * HEIGHT];
    let pieces = line.len() - usize::from(!closed);
    let mut paint = |a: V2, b: V2, room: f64, colour: u8, over: &dyn Fn(u8) -> bool| {
        let span = |axis: usize, end: usize| {
            let (l, h) = (a[axis].min(b[axis]) - room, a[axis].max(b[axis]) + room);
            l.max(0.0) as usize..=(h.max(0.0) as usize).min(end - 1)
        };
        for y in span(1, HEIGHT) {
            for x in span(0, WIDTH) {
                let there = &mut pixels[y * WIDTH + x];
                if to_piece([x as f64, y as f64], a, b).0 <= room && over(*there) {
                    *there = colour;
                }
            }
        }
    };
    for (room, colour) in [(3.0, EDGE), (1.1, LINE)] {
        (0..pieces)
            .for_each(|i| paint(line[i], line[(i + 1) % line.len()], room, colour, &|_| true));
    }
    let across = [start[1] * 5.0, -start[0] * 5.0];
    paint(
        sub(line[0], across),
        [line[0][0] + across[0], line[0][1] + across[1]],
        0.8,
        START,
        &|_| true,
    );
    file(&pixels)
}

/// The picture as the graphics chip takes it: four bits a pixel, in blocks of 16 bytes by 8 rows, and what has to be
/// set to draw it.
fn file(pixels: &[u8]) -> Vec<u8> {
    const DATA: usize = 0x150;
    let grey = |v: u32| 0xff00_0000 + v * 0x01_0101;
    let mut colours = [0; 16];
    colours[0] = grey(16);
    (1..8).for_each(|i| colours[i] = grey(12 + 16 * i as u32));
    (colours[8], colours[usize::from(START)]) = (0xff20_20d0, 0xff30_30f0);
    (10..14).for_each(|i| colours[i] = grey(150 + 25 * (i as u32 - 10)));
    (colours[usize::from(CLEAR)], colours[usize::from(LINE)]) = (0x00ff_ffff, grey(250));

    let mut b = Bytes::zeros(DATA);
    for top in (0..HEIGHT).step_by(8) {
        for left in (0..WIDTH).step_by(32) {
            for y in top..top + 8 {
                let row = &pixels[y * WIDTH + left..][..32];
                b.0.extend(row.chunks(2).map(|p| p[0] | p[1] << 4));
            }
        }
    }
    let size = (b.len() - DATA) as u32;
    let end = b.len() as u32;
    let part = (SIDE as f32 / WIDTH as f32).to_bits();
    let set = |command: u32, value: u32| command << 24 | value;
    // Kinds of picture, how it is mapped, sampled and mixed.
    let state = [
        set(0xc6, 0x101),
        set(0xc7, 0x101),
        set(0xc8, 0),
        set(0xc9, 0x8100),
        set(0xca, 0),
    ];
    b.put(0, b"3SXT");
    b.put_u32(0x14, &[0x1_0001, 0x40, 0x12c, 0, 0x1_0000, 0, end]);
    b.put_u32(0x40, &[0xd8, 0, part, part, 0x8000_0000, 0x8000_0000]);
    b.put_u32(
        0x58,
        &[
            set(0xc0, 0x100),
            set(0xc1, 0),
            set(0xc2, 1),
            set(0xc3, 0x104),
            set(0xc4, 2),
            set(0xc5, 0xff03),
        ],
    );
    b.put_u32(0x70, &state);
    b.put_u32(0x84, &[0, 0, 0x0808_0100]);
    b.put_u32(
        0xd8,
        &[
            set(0xb0, 0),
            set(0xb1, 0),
            set(0xa0, 0),
            set(0xa8, 0x100),
            set(0xb8, 0x808),
        ],
    );
    b.put_u32(
        0xec,
        &[
            set(0x48, part >> 8),
            set(0x49, part >> 8),
            set(0x4a, 0x80_0000),
            set(0x4b, 0x80_0000),
        ],
    );
    b.put_u32(0xfc, &[set(0xc0, 0x100), set(0xc2, 1), set(0xc3, 0x104)]);
    b.put_u32(0x108, &state);
    b.put_u32(
        0x11c,
        &[set(0xc5, 0xff03), set(0xc4, 2), set(0xcb, 0), set(0x0b, 0)],
    );
    b.put_u32(
        0x12c,
        &[
            DATA as u32,
            size,
            0x0101_0408,
            SIDE as u32 | (SIDE as u32) << 16,
            1,
        ],
    );
    b.u32(0x0010_0300).u32(end + 16).u32(0).u32(0);
    colours.iter().for_each(|c| _ = b.u32(*c));
    let whole = b.align(128) as u32;
    b.put_u32(4, &[whole]);
    b.put_u32(0x20, &[whole]);
    b.0
}
