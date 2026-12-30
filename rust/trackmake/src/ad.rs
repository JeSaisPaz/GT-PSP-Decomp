//! The opponents' file (`.ad`): their lines and how they drive.

use crate::bytes::Bytes;
use crate::pieces::Piece;

/// What the game does with a line, by its place in the file.
pub const PASS_LEFT: usize = 1;
pub const PASS_RIGHT: usize = 2;
pub const MAIN: usize = 6;
const LINES: usize = 10;

/// `main` is also the line of the driving aid and of the ideal; without a pit lane nobody stops.
pub fn make(main: &[Piece], left: &[Piece], right: &[Piece]) -> Vec<u8> {
    let mut lines: [&[Piece]; LINES] = [&[]; LINES];
    (
        lines[PASS_LEFT],
        lines[PASS_RIGHT],
        lines[MAIN],
        lines[8],
        lines[9],
    ) = (left, right, main, main, main);
    let mut b = Bytes::zeros(0x58);
    b.put(0, b"ADLN");
    let mut places = [0; LINES];
    for (place, line) in places.iter_mut().zip(lines) {
        *place = b.len() as u32;
        b.u32(line.len() as u32);
        b.0.resize(*place as usize + 64, 0);
        for p in line {
            let from = b.len();
            b.0.extend([u8::from(p.radius != 0.0), 0, p.speed as u8, 0]);
            // The file is a mirror picture of the course.
            b.floats(&[-p.at[0] as f32, p.at[1] as f32, 0.0])
                .u16(0xffff)
                .u16(0);
            b.floats(&[0.0, p.radius as f32, 0.0, 0.0, p.heading as f32]);
            b.0.resize(from + 64, 0);
        }
    }
    let size = b.len() as u32;
    b.put_u32(4, &[0, 0, size, 0, LINES as u32, 0x30]);
    b.put_u32(0x30, &places);
    b.align(0x80);
    let mut head = Bytes::zeros(0x80);
    let drivers = 0x80 + b.len() as u32;
    head.put_u32(
        0,
        &[
            0,
            0x80,
            drivers,
            drivers + 0x80,
            drivers + 0x100,
            drivers + 0x180,
        ],
    );
    head.0.extend(b.0);
    // By the driven axle: the engine behind, before, and two kinds of four wheels.
    [98, 112, 112, 112]
        .iter()
        .for_each(|brake| head.0.extend(driver(*brake)));
    head.0
}

/// How an opponent drives.
fn driver(braking: u8) -> [u8; 0x80] {
    let mut set = [0; 0x80];
    // In percent braking and speed in bends, the engine's top km/h less 100, steering, throttle and brake when it
    // slides, then how far ahead he looks: up to 156 km/h from 3 to 24 m.
    set[..9].copy_from_slice(&[braking, 102, 100, 42, 96, 0, 78, 3, 24]);
    set[9..19].copy_from_slice(&[95, 10, 0, 0, 30, 100, 0, 9, 0, 80]);
    set[19..30].copy_from_slice(&[90, 100, 220, 0, 150, 50, 40, 6, 0, 10, 36]);
    set[0x26] = 10;
    set
}
