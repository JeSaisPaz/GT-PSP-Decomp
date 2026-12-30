//! A track file comes from anywhere: whatever is in it, the maker answers with files or a sentence, and soon.

mod common;

use common::Chance;
use std::panic::{AssertUnwindSafe, catch_unwind};
use std::sync::atomic::AtomicBool;
use std::time::{Duration, Instant};
use trackmake::road::{Point, Road, Surface, Triangle, Wall};
use trackmake::{Input, Lens, Lines, Scenery, Time, course, join, make};

fn small() -> (common::Track, Input) {
    let knots = [
        [0.0, 0.0, 0.0],
        [0.0, 160.0, 3.0],
        [90.0, 240.0, 5.0],
        [180.0, 160.0, 3.0],
        [180.0, 0.0, 0.0],
        [90.0, -80.0, 0.0],
    ];
    let track = common::track(&knots, true, 10, None, |_| Surface::Tarmac);
    let walls = track.walls();
    let road = join::mesh(&track.road);
    let course = course::find(&road, &walls, track.start, None).unwrap();
    let line: Vec<Point> = course.across.iter().map(|c| c.middle).collect();
    let lines = Some(Lines {
        main: line.clone(),
        left: line.clone(),
        right: line,
    });
    let camera = trackmake::Camera {
        at: [5.0, 4.0, 5.0],
        target: None,
        lens: Lens::Degrees(30.0),
        from: 500.0,
        to: 100.0,
    };
    let input = Input {
        road,
        walls,
        course,
        lines,
        cameras: vec![camera; 3],
        grid: vec![([0.0, 0.0, 10.0], [0.0, 0.0, 1.0])],
    };
    (track, input)
}

fn odd(chance: &mut Chance) -> f32 {
    [
        f32::NAN,
        f32::INFINITY,
        -1e30,
        49_999.0,
        -50_001.0,
        0.0,
        1e-30,
        60.0,
        -3.0,
        12.5,
    ][chance.below(10)]
}

#[test]
fn damaged_input_is_answered() {
    let (track, whole) = small();
    let stop = AtomicBool::new(false);
    assert!(make(&whole, &Time::DAY, Scenery::Ours, &stop).is_ok());
    let mut chance = Chance(77);
    for round in 0..150 {
        let mut i = whole.clone();
        for _ in 0..1 + chance.below(6) {
            let n = i.road.points.len();
            match chance.below(14) {
                0 => i.road.points[chance.below(n)][chance.below(3)] = odd(&mut chance),
                1 => {
                    let t = chance.below(i.road.triangles.len());
                    i.road.triangles[t].corners[chance.below(3)] = chance.next() as u32;
                }
                2 => i.road.triangles.truncate(chance.below(200)),
                3 => i.road.points.iter_mut().for_each(|p| p[1] = 0.0),
                4 => i.road.points.iter_mut().for_each(|p| p[0] *= 40.0),
                5 => i.walls.clear(),
                6 => {
                    let w = chance.below(i.walls.len() + 1);
                    if let Some(w) = i.walls.get_mut(w) {
                        let k = chance.below(w.points.len());
                        w.points[k][chance.below(3)] = odd(&mut chance);
                        w.closed = !w.closed;
                    }
                }
                7 => i.walls.push(Wall {
                    points: (0..chance.below(4))
                        .map(|_| [odd(&mut chance), 0.0, odd(&mut chance)])
                        .collect(),
                    closed: true,
                }),
                8 => {
                    let k = chance.below(i.course.across.len().max(1));
                    if let Some(c) = i.course.across.get_mut(k) {
                        c.middle[chance.below(3)] = odd(&mut chance);
                    }
                }
                9 => i.course.across.truncate(chance.below(12)),
                10 => i.course.open = !i.course.open,
                11 => i.course.length = odd(&mut chance),
                12 => {
                    i.lines = Some(Lines {
                        main: vec![[odd(&mut chance); 3]; chance.below(40)],
                        left: vec![[1.0; 3]; 9],
                        right: Vec::new(),
                    })
                }
                _ => {
                    i.cameras[0].from = odd(&mut chance);
                    i.grid[0].1 = [0.0; 3];
                }
            }
        }
        let back = if round % 3 == 0 { i.reversed() } else { i };
        let begin = Instant::now();
        let answer = catch_unwind(AssertUnwindSafe(|| {
            _ = make(&back, &Time::DAY, Scenery::Plain, &stop);
            _ = course::find(&back.road, &back.walls, track.start, None);
        }));
        assert!(answer.is_ok(), "round {round}");
        assert!(
            begin.elapsed() < Duration::from_secs(60),
            "round {round}: {:?}",
            begin.elapsed()
        );
    }
}

#[test]
fn the_largest_input_ends_soon() {
    // As many triangles as there may be, each a strip across everything, and as many corners of walls.
    let mut chance = Chance(5);
    let mut road = Road::default();
    for _ in 0..65_535 {
        let n = road.points.len() as u32;
        let p = [chance.part() * 3000.0, chance.part() * 3000.0];
        let q = [p[0] + chance.part() * 40.0, p[1] + chance.part() * 14.0];
        road.points.extend([
            [p[0] as f32, 0.0, p[1] as f32],
            [q[0] as f32, 0.1, p[1] as f32],
            [p[0] as f32, 0.2, q[1] as f32],
        ]);
        road.triangles.push(Triangle {
            corners: [n, n + 1, n + 2],
            surface: Surface::Tarmac,
        });
    }
    let points = (0..65_535)
        .map(|_| {
            [
                chance.part() as f32 * 60.0,
                0.0,
                chance.part() as f32 * 60.0,
            ]
        })
        .collect();
    let walls = [Wall {
        points,
        closed: true,
    }];
    let (track, whole) = small();
    let begin = Instant::now();
    _ = join::mesh(&road);
    _ = course::find(&road, &walls, track.start, None);
    _ = make(
        &Input {
            road,
            walls: walls.to_vec(),
            ..whole
        },
        &Time::DAY,
        Scenery::Ours,
        &AtomicBool::new(false),
    );
    assert!(
        begin.elapsed() < Duration::from_secs(if cfg!(debug_assertions) { 300 } else { 60 }),
        "{:?}",
        begin.elapsed()
    );
}
