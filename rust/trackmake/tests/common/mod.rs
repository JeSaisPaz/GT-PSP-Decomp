//! A circuit of our own, as an artist would give it: loose triangles in any order and any way up. Hills, a bridge
//! over itself, a hairpin of 12 m, a stretch of dirt, kerbs, walls.
#![allow(dead_code)]

use trackmake::Time;
use trackmake::query::Query;
use trackmake::road::{Gate, Point, Road, Surface, Triangle, Wall};
use trackmake::sky::{self, SkyChoice, SkyPicture};

pub const HALF: f64 = 6.0;
const KERB: f64 = 1.2;
const GRASS: f64 = 7.0;
pub const WALL: f64 = 12.5;

/// x, z, height.
const RING: [[f64; 3]; 31] = [
    [0.0, -330.0, 6.0],
    [0.0, -190.0, 6.0],
    [0.0, -60.0, 7.0],
    [0.0, 60.0, 8.0],
    [10.0, 170.0, 12.0],
    [70.0, 250.0, 18.0],
    [170.0, 255.0, 24.0],
    [230.0, 180.0, 28.0],
    [215.0, 90.0, 27.0],
    [140.0, 40.0, 22.0],
    [60.0, 20.0, 18.5],
    [-60.0, -6.0, 17.5],
    [-150.0, -30.0, 20.0],
    [-225.0, -85.0, 24.0],
    [-300.0, -60.0, 20.0],
    [-335.0, 20.0, 14.0],
    [-300.0, 90.0, 9.0],
    [-235.0, 80.0, 7.0],
    [-205.0, 30.0, 8.0],
    [-160.0, 60.0, 10.0],
    [-150.0, 130.0, 13.0],
    [-205.0, 205.0, 16.0],
    [-300.0, 235.0, 14.0],
    [-390.0, 200.0, 10.0],
    [-440.0, 100.0, 8.0],
    [-445.0, -40.0, 7.0],
    [-430.0, -190.0, 6.0],
    [-350.0, -300.0, 8.0],
    [-225.0, -345.0, 12.0],
    [-140.0, -400.0, 14.0],
    [-70.0, -420.0, 10.0],
];

/// Points every 4 metres on a smooth curve through `knots`, each with the direction of driving.
pub fn curve(knots: &[[f64; 3]], closed: bool) -> Vec<([f64; 3], [f64; 2])> {
    let n = knots.len() as isize;
    let knot = |i: isize| {
        knots[(if closed {
            i.rem_euclid(n)
        } else {
            i.clamp(0, n - 1)
        }) as usize]
    };
    // A Catmull-Rom spline by the root of the distance, which does not overshoot.
    let mut dense: Vec<[f64; 3]> = Vec::new();
    for i in 0..(if closed { n } else { n - 1 }) {
        let p = [knot(i - 1), knot(i), knot(i + 1), knot(i + 2)];
        let gap = |a: [f64; 3], b: [f64; 3]| {
            ((a[0] - b[0]).powi(2) + (a[1] - b[1]).powi(2))
                .sqrt()
                .sqrt()
                .max(1e-3)
        };
        let t = [
            0.0,
            gap(p[0], p[1]),
            gap(p[0], p[1]) + gap(p[1], p[2]),
            gap(p[0], p[1]) + gap(p[1], p[2]) + gap(p[2], p[3]),
        ];
        for s in 0..200 {
            let at = t[1] + (t[2] - t[1]) * s as f64 / 200.0;
            let mix = |a: [f64; 3], b: [f64; 3], ta: f64, tb: f64| -> [f64; 3] {
                std::array::from_fn(|k| (a[k] * (tb - at) + b[k] * (at - ta)) / (tb - ta))
            };
            let (a, b, c) = (
                mix(p[0], p[1], t[0], t[1]),
                mix(p[1], p[2], t[1], t[2]),
                mix(p[2], p[3], t[2], t[3]),
            );
            dense.push(mix(
                mix(a, b, t[0], t[2]),
                mix(b, c, t[1], t[3]),
                t[1],
                t[2],
            ));
        }
    }
    if closed {
        dense.push(dense[0]);
    } else {
        dense.push(knots[knots.len() - 1]);
    }
    let mut at = vec![0.0];
    for w in dense.windows(2) {
        at.push(
            at[at.len() - 1] + ((w[0][0] - w[1][0]).powi(2) + (w[0][1] - w[1][1]).powi(2)).sqrt(),
        );
    }
    let whole = at[at.len() - 1];
    let count = (whole / 4.0).round() as usize;
    let place = |metre: f64| {
        let i = at
            .partition_point(|a| *a <= metre)
            .clamp(1, dense.len() - 1)
            - 1;
        let t = (metre - at[i]) / (at[i + 1] - at[i]);
        let p: [f64; 3] =
            std::array::from_fn(|k| dense[i][k] + (dense[i + 1][k] - dense[i][k]) * t);
        p
    };
    (0..count + usize::from(!closed))
        .map(|i| {
            let metre = whole * i as f64 / count as f64;
            let round = |m: f64| {
                if closed {
                    m.rem_euclid(whole)
                } else {
                    m.clamp(0.0, whole)
                }
            };
            let (a, b) = (place(round(metre - 1.0)), place(round(metre + 1.0)));
            let l = ((b[0] - a[0]).powi(2) + (b[1] - a[1]).powi(2)).sqrt();
            let p = place(metre);
            ([p[0], p[2], p[1]], [(b[0] - a[0]) / l, (b[1] - a[1]) / l])
        })
        .collect()
}

/// Numbers that look like chance and are the same every time.
pub struct Chance(pub u64);

impl Chance {
    pub fn next(&mut self) -> u64 {
        self.0 = self.0.wrapping_add(0x9e37_79b9_7f4a_7c15);
        let mut z = self.0;
        z = (z ^ (z >> 30)).wrapping_mul(0xbf58_476d_1ce4_e5b9);
        z = (z ^ (z >> 27)).wrapping_mul(0x94d0_49bb_1331_11eb);
        z ^ (z >> 31)
    }

    pub fn below(&mut self, n: usize) -> usize {
        (self.next() % n as u64) as usize
    }

    /// 0 to 1.
    pub fn part(&mut self) -> f64 {
        (self.next() >> 11) as f64 / (1u64 << 53) as f64
    }

    pub fn shuffle<T>(&mut self, of: &mut [T]) {
        for i in (1..of.len()).rev() {
            of.swap(i, self.below(i + 1));
        }
    }
}

pub struct Track {
    /// Every triangle has its own three corners.
    pub road: Road,
    /// Faces of the walls, two triangles a piece.
    pub walls: Vec<[Point; 3]>,
    pub start: Gate,
    pub finish: Option<Gate>,
    pub middle: Vec<[f64; 3]>,
}

impl Track {
    pub fn walls(&self) -> Vec<Wall> {
        trackmake::join::walls(&self.walls)
    }
}

/// `start` and `finish` as places in the way of 4 m steps.
pub fn track(
    knots: &[[f64; 3]],
    closed: bool,
    start: usize,
    finish: Option<usize>,
    surface: impl Fn(usize) -> Surface,
) -> Track {
    let way = curve(knots, closed);
    let n = way.len();
    let side = [
        -HALF - KERB - GRASS,
        -HALF - KERB,
        -HALF,
        0.0,
        HALF,
        HALF + KERB,
        HALF + KERB + GRASS,
    ];
    let point = |i: usize, off: f64, down: f64| -> Point {
        let (p, ahead) = way[i % n];
        [
            (p[0] - ahead[1] * off) as f32,
            (p[1] - down) as f32,
            (p[2] + ahead[0] * off) as f32,
        ]
    };
    let ground = |i: usize, c: usize| point(i, side[c], if c == 0 || c == 6 { 0.35 } else { 0.0 });
    let mut faces = Vec::new();
    let mut walls = Vec::new();
    for i in 0..(if closed { n } else { n - 1 }) {
        let (a, b) = (way[i].1, way[(i + 1) % n].1);
        let bend = (a[0] * b[1] - a[1] * b[0]).abs() > 4.0 / 140.0;
        let middle = surface(i);
        for c in 0..6 {
            let kind = match c {
                0 | 5 => Surface::Grass,
                1 | 4 if bend && middle == Surface::Tarmac => Surface::Kerb,
                1 | 4 => Surface::Grass,
                _ => middle,
            };
            faces.push(([ground(i, c), ground(i, c + 1), ground(i + 1, c)], kind));
            faces.push((
                [ground(i, c + 1), ground(i + 1, c + 1), ground(i + 1, c)],
                kind,
            ));
        }
        for off in [-WALL, WALL] {
            let (a, b) = (point(i, off, 0.3), point(i + 1, off, 0.3));
            let up = |p: Point| [p[0], p[1] + 1.1, p[2]];
            walls.push([a, b, up(a)]);
            walls.push([up(a), b, up(b)]);
        }
    }
    if !closed {
        for i in [0, n - 1] {
            let (a, b) = (point(i, -WALL, 0.3), point(i, WALL, 0.3));
            walls.push([a, b, [b[0], b[1] + 1.1, b[2]]]);
        }
    }
    let mut chance = Chance(3);
    chance.shuffle(&mut faces);
    chance.shuffle(&mut walls);
    let mut road = Road::default();
    for (mut corners, surface) in faces {
        if chance.below(2) == 0 {
            corners.reverse();
        }
        let first = road.points.len() as u32;
        road.points.extend(corners);
        road.triangles.push(Triangle {
            corners: [first, first + 1, first + 2],
            surface,
        });
    }
    let gate = |i: usize| Gate {
        left: ground(i, 0),
        right: ground(i, 6),
    };
    Track {
        road,
        walls,
        start: gate(start),
        finish: finish.map(gate),
        middle: way.iter().map(|w| w.0).collect(),
    }
}

pub fn ring() -> Track {
    track(&RING, true, 45, None, |i| {
        if (430..620).contains(&(i * 4)) {
            Surface::Dirt
        } else {
            Surface::Tarmac
        }
    })
}

/// The ring cut open near its start line, 3 km: start and finish as places counted from its ends.
fn opened(start: usize, finish: usize) -> Track {
    let surface = |i: usize| {
        if (430..620).contains(&(i * 4)) {
            Surface::Dirt
        } else {
            Surface::Tarmac
        }
    };
    let whole = curve(&RING[1..], false).len();
    track(&RING[1..], false, start, Some(whole - finish), surface)
}

/// The finish lies 440 m before the end, the start 80 m from the beginning.
pub fn a_to_b() -> Track {
    opened(20, 111)
}

/// With room to slow down at both ends, so that it can be driven back.
pub fn two_way() -> Track {
    opened(105, 111)
}

/// A road of the game as an author would give it.
pub fn loose(pack: &[u8]) -> Track {
    let at = |p: usize| u32::from_le_bytes(pack[p..p + 4].try_into().unwrap()) as usize;
    let first = at(0x48);
    let q = Query::new(&pack[first + at(first + 0x74)..]).expect("no road in this pack");
    let mut chance = Chance(1);
    let mut faces: Vec<([[f32; 3]; 3], Surface)> = (q.triangles.iter().zip(&q.surface))
        .map(|(t, s)| {
            let surface = match s {
                1 | 10 | 11 => Surface::Kerb,
                2 => Surface::Grass,
                3 => Surface::Gravel,
                5 => Surface::Dirt,
                _ => Surface::Tarmac,
            };
            (
                t.map(|c| q.points[usize::from(c)].map(|v| v as f32)),
                surface,
            )
        })
        .collect();
    chance.shuffle(&mut faces);
    let mut road = Road::default();
    for (mut t, surface) in faces {
        t.rotate_left(chance.below(3));
        if chance.below(2) == 0 {
            t.reverse();
        }
        let n = road.points.len() as u32;
        road.points.extend(t);
        road.triangles.push(Triangle {
            corners: [n, n + 1, n + 2],
            surface,
        });
    }
    let mut walls = Vec::new();
    let mut i = 0;
    while i < q.walls.len() {
        let n = q.walls[i].1 as usize;
        for k in 0..n {
            let (a, b) = (
                q.walls[i + k].0.map(|v| v as f32),
                q.walls[i + (k + 1) % n].0.map(|v| v as f32),
            );
            let up = |p: [f32; 3]| [p[0], p[1] + 1.0, p[2]];
            walls.extend([[a, b, up(a)], [up(a), b, up(b)]]);
        }
        i += n;
    }
    chance.shuffle(&mut walls);
    // The disc's first line lies at any height and may reach over a second road: what an author draws is the part of
    // it on the ground round its middle.
    let [left, middle, right] = q.checks[0].0;
    let start = {
        let on = |to: [f64; 3], t: f64| {
            let p: [f64; 3] = std::array::from_fn(|k| middle[k] + (to[k] - middle[k]) * t);
            let y = q.below([p[0], 1000.0, p[2]])?.y;
            Some([p[0] as f32, y as f32, p[2] as f32])
        };
        let end = |to: [f64; 3]| {
            let first = on(to, 0.0).expect("the middle of the first line is on no ground");
            let mut steps = (0..=200).map_while(|i| on(to, f64::from(i) / 200.0));
            steps.try_fold(first, |last, p| {
                let near = (p[1] - last[1]).abs() < 1.0;
                near.then_some(p).ok_or(last)
            })
        };
        let end = |to| end(to).unwrap_or_else(|last| last);
        Gate {
            left: end(left),
            right: end(right),
        }
    };
    Track {
        road,
        walls,
        start,
        finish: None,
        middle: Vec::new(),
    }
}

/// The light of an evening: a low sun, the sky red where it stands. A picture of 128 x 64.
pub fn evening() -> Time {
    let (width, height) = (128, 64);
    let light: Vec<[f32; 3]> = (0..width * height)
        .map(|i| {
            let (x, y) = (i % width, i / width);
            let high = 1.0 - y as f32 / (height / 2) as f32;
            if (30..33).contains(&x) && (26..29).contains(&y) {
                [900.0, 420.0, 140.0]
            } else if high < 0.0 {
                [0.05, 0.05, 0.04]
            } else {
                [0.9 - 0.7 * high, 0.45 - 0.2 * high, 0.25 + 0.2 * high]
            }
        })
        .collect();
    let picture = SkyPicture {
        width,
        height,
        light: &light,
    };
    let choice = SkyChoice {
        turn: 0.0,
        exposure: 1.0,
        lamps: true,
    };
    Time::from(&sky::light(&picture, &choice).unwrap())
}
