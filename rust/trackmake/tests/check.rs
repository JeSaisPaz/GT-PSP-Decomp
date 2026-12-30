//! Every fault beside a good road that has none.

mod common;

use common::Chance;
use std::f64::consts::{PI, TAU};
use trackmake::check::{Fault, Kind, course, ground, start};
use trackmake::road::{Course, Cross, Point, Road, Surface, Triangle, Wall};

/// Triangles with corners of their own, as an author's mesh may come.
fn face(road: &mut Road, mut corners: [Point; 3], surface: Surface) {
    let [a, b, c] = corners;
    if (b[0] - a[0]) * (c[2] - a[2]) - (b[2] - a[2]) * (c[0] - a[0]) > 0.0 {
        corners.swap(1, 2);
    }
    let n = road.points.len() as u32;
    road.points.extend(corners);
    road.triangles.push(Triangle {
        corners: [n, n + 1, n + 2],
        surface,
    });
}

fn quad(road: &mut Road, [a, b, c, d]: [Point; 4], surface: Surface) {
    face(road, [a, b, c], surface);
    face(road, [c, b, d], surface);
}

/// Squares of 4 m from `x0` to `x1`, 16 m across, grass at both sides of 8 m of tarmac.
fn flat(x0: f32, x1: f32, height: impl Fn(f32) -> f32) -> Road {
    let mut road = Road::default();
    let n = ((x1 - x0) / 4.0).round() as usize;
    for i in 0..n {
        let x = |i: usize| x0 + (x1 - x0) * i as f32 / n as f32;
        for k in 0..4 {
            let z = |k: usize| k as f32 * 4.0 - 8.0;
            let p = |i: usize, k: usize| [x(i), height(x(i)), z(k)];
            let surface = if k == 0 || k == 3 {
                Surface::Grass
            } else {
                Surface::Tarmac
            };
            quad(
                &mut road,
                [p(i, k), p(i + 1, k), p(i, k + 1), p(i + 1, k + 1)],
                surface,
            );
        }
    }
    road
}

/// A wall round the whole of [`flat`], on its edge.
fn round(x0: f32, x1: f32, height: impl Fn(f32) -> f32) -> Vec<Wall> {
    let n = ((x1 - x0) / 4.0).round() as usize;
    let x = |i: usize| x0 + (x1 - x0) * i as f32 / n as f32;
    let mut points: Vec<Point> = (0..=n).map(|i| [x(i), height(x(i)), -8.0]).collect();
    points.extend((0..=n).rev().map(|i| [x(i), height(x(i)), 8.0]));
    vec![Wall {
        points,
        closed: true,
    }]
}

fn level(_: f32) -> f32 {
    0.0
}

fn good() -> (Road, Vec<Wall>) {
    (flat(0.0, 200.0, level), round(0.0, 200.0, level))
}

fn line(a: Point, b: Point) -> Wall {
    Wall {
        points: vec![a, b],
        closed: false,
    }
}

#[track_caller]
fn one(faults: &[Fault], kind: Kind, near: [f32; 2], stops: bool) -> Fault {
    let found: Vec<&Fault> = faults.iter().filter(|f| f.kind == kind).collect();
    assert_eq!(found.len(), 1, "{kind:?} in {faults:?}");
    let f = *found[0];
    let off = (f.place[0] - near[0]).hypot(f.place[2] - near[1]);
    assert!(
        off < 12.0 && f.stops == stops,
        "{f:?}, expected near {near:?}"
    );
    f
}

#[test]
fn a_good_road_has_none() {
    let (road, walls) = good();
    assert_eq!(ground(&road, &walls), []);
    // Corners a few millimetres off and cracks of 2 cm are mended by the maker.
    let mut rough = road.clone();
    let mut chance = Chance(7);
    for p in &mut rough.points {
        p[0] += (chance.part() * 0.008 - 0.004) as f32;
        p[1] += (chance.part() * 0.008 - 0.004) as f32;
    }
    assert_eq!(ground(&rough, &walls), []);
    let mut halves = flat(0.0, 100.0, level);
    append(&mut halves, &flat(100.02, 200.0, level));
    assert_eq!(ground(&halves, &walls), []);
}

fn append(road: &mut Road, more: &Road) {
    let n = road.points.len() as u32;
    road.points.extend(&more.points);
    road.triangles
        .extend(more.triangles.iter().map(|t| Triangle {
            corners: t.corners.map(|c| c + n),
            ..*t
        }));
}

#[test]
fn hole() {
    let (mut road, walls) = good();
    // The two triangles of the square at x 100..104, z 0..4.
    road.triangles.drain((25 * 4 + 2) * 2..(25 * 4 + 3) * 2);
    let found = ground(&road, &walls);
    let f = one(&found, Kind::Hole, [102.0, 2.0], true);
    assert!((f.size - 16.0).abs() < 0.1 && found.len() == 1, "{found:?}");
    // The same in the grass, and an island of 12 × 12 m: said, but the race can be driven.
    let mut grass = road.clone();
    for t in &mut grass.triangles {
        t.surface = Surface::Grass;
    }
    one(&ground(&grass, &walls), Kind::Hole, [102.0, 2.0], false);
    let (mut island, walls) = grid(24, 40);
    let points = island.points.clone();
    island.triangles.retain(|t| {
        !t.corners.iter().all(|c| {
            let p = points[*c as usize];
            (12.0..=24.0).contains(&p[0]) && (12.0..=24.0).contains(&p[2])
        })
    });
    let f = one(&ground(&island, &walls), Kind::Hole, [18.0, 18.0], false);
    assert!((f.size - 144.0).abs() < 0.1, "{f:?}");
    // Ground underneath: nothing to fall through.
    let (_, walls) = good();
    let below = flat(0.0, 200.0, |_| -0.02);
    append(&mut road, &below);
    assert_eq!(ground(&road, &walls), []);
}

#[test]
fn hole_walled_off() {
    let (mut road, mut walls) = good();
    road.triangles.drain((25 * 4 + 2) * 2..(25 * 4 + 3) * 2);
    walls.push(Wall {
        points: vec![
            [100.0, 0.0, 0.0],
            [104.0, 0.0, 0.0],
            [104.0, 0.0, 4.0],
            [100.0, 0.0, 4.0],
        ],
        closed: true,
    });
    assert_eq!(ground(&road, &walls), []);
}

#[test]
fn gap() {
    let (_, walls) = good();
    let mut road = flat(0.0, 100.0, level);
    append(&mut road, &flat(100.2, 200.0, level));
    let found = ground(&road, &walls);
    let f = one(&found, Kind::Gap, [100.0, 0.0], false);
    assert!(
        (0.15..0.35).contains(&f.size) && found.len() == 1,
        "{found:?}"
    );
    // With a wall in the gap, as for a pit wall, no car gets there.
    let mut walls = walls;
    walls.push(line([100.1, 0.0, -8.0], [100.1, 0.0, 8.0]));
    assert_eq!(ground(&road, &walls), []);
}

#[test]
fn crack_that_ends_in_a_corner() {
    // The middle corner of one side is 10 cm short of the other side: too far for the maker to cut there.
    let (mut road, walls) = good();
    for p in &mut road.points {
        if *p == [100.0, 0.0, 0.0] && p[0] == 100.0 {
            *p = [100.0, 0.0, 0.0];
        }
    }
    let moved: Vec<usize> = (26 * 4 * 6..road.points.len())
        .filter(|&i| road.points[i] == [104.0, 0.0, 0.0])
        .collect();
    for i in moved {
        road.points[i][0] += 0.15;
    }
    let found = ground(&road, &walls);
    one(&found, Kind::Gap, [104.0, 0.0], false);
}

#[test]
fn step() {
    for (up, stops) in [(0.2, false), (1.2, true)] {
        let (_, walls) = good();
        let mut road = flat(0.0, 100.0, level);
        append(&mut road, &flat(100.0, 200.0, |_| up));
        let found = ground(&road, &walls);
        let f = one(&found, Kind::Step, [100.0, 0.0], stops);
        assert!((f.size - up).abs() < 0.01 && found.len() == 1, "{found:?}");
    }
}

#[test]
fn upside_down() {
    let (mut road, walls) = good();
    road.triangles[200].corners.swap(1, 2);
    let at = road.points[road.triangles[200].corners[0] as usize];
    let found = ground(&road, &walls);
    one(&found, Kind::UpsideDown, [at[0], at[2]], false);
    assert_eq!(found.len(), 1, "{found:?}");
}

#[test]
fn no_area() {
    let (mut road, walls) = good();
    face(
        &mut road,
        [[50.0, 0.0, 0.0], [52.0, 0.0, 0.0], [54.0, 0.0, 0.0]],
        Surface::Tarmac,
    );
    one(&ground(&road, &walls), Kind::NoArea, [52.0, 0.0], false);
    // A corner that is no place: the maker refuses the road.
    road.points.push([f32::NAN, 0.0, 0.0]);
    road.triangles.push(Triangle {
        corners: [0, 1, road.points.len() as u32 - 1],
        surface: Surface::Tarmac,
    });
    let found = ground(&road, &walls);
    assert!(
        found.iter().any(|f| f.kind == Kind::NoArea && f.stops),
        "{found:?}"
    );
}

/// A road `across` squares of 1.5 m wide.
fn grid(across: usize, long: usize) -> (Road, Vec<Wall>) {
    let mut road = Road::default();
    let p = |i: usize, k: usize| [i as f32 * 1.5, 0.0, k as f32 * 1.5];
    for i in 0..long {
        for k in 0..across {
            quad(
                &mut road,
                [p(i, k), p(i + 1, k), p(i, k + 1), p(i + 1, k + 1)],
                Surface::Tarmac,
            );
        }
    }
    let mut points: Vec<Point> = (0..=long / 4).map(|i| p(i * 4, 0)).collect();
    points.extend((0..=long / 4).rev().map(|i| p(i * 4, across)));
    let walls = vec![Wall {
        points,
        closed: true,
    }];
    (road, walls)
}

#[test]
fn too_many_triangles_and_points() {
    let (road, walls) = grid(8, 4_092);
    assert!(road.triangles.len() <= 65_535);
    assert_eq!(ground(&road, &walls), []);
    let (road, walls) = grid(8, 4_100);
    let found = ground(&road, &walls);
    let f = one(&found, Kind::TooManyTriangles, [0.0, 0.0], true);
    assert_eq!(f.size, 65_600.0);
    // Small triangles of their own: three corners each.
    let mut road = Road::default();
    for i in 0..22_000 {
        let (x, z) = ((i % 200) as f32 * 2.0, (i / 200) as f32 * 2.0);
        face(
            &mut road,
            [[x, 0.0, z], [x + 1.0, 0.0, z], [x, 0.0, z + 1.0]],
            Surface::Tarmac,
        );
    }
    let found = ground(&road, &[]);
    assert!(
        found
            .iter()
            .any(|f| f.kind == Kind::TooManyPoints && f.size == 66_000.0),
        "{:?}",
        &found[..3]
    );
}

#[test]
fn too_many_walls() {
    let (road, _) = good();
    let along = |step: f32, n: usize| Wall {
        points: (0..n).map(|i| [i as f32 * step, 0.0, 8.0]).collect(),
        closed: true,
    };
    let (_, mut walls) = good();
    walls.push(along(0.5, 33_000));
    let found = ground(&road, &walls);
    assert!(
        found
            .iter()
            .any(|f| f.kind == Kind::TooManyWalls && f.size > 33_000.0 && f.stops),
        "{found:?}"
    );
    // Few corners in all, but more than 255 pieces within 8 m of one triangle.
    let (_, mut walls) = good();
    walls.push(Wall {
        points: (0..400)
            .map(|i| [100.0 + i as f32 * 0.05, 0.0, 8.0])
            .collect(),
        closed: false,
    });
    let found = ground(&road, &walls);
    let f = found.iter().find(|f| f.kind == Kind::TooManyWalls).unwrap();
    assert!(
        f.stops && f.size > 255.0 && (f.place[0] - 110.0).abs() < 25.0,
        "{f:?}"
    );
}

#[test]
fn steep() {
    // 4 m up in 4 m.
    let ramp = |x: f32| (x - 100.0).clamp(0.0, 4.0);
    let found = ground(&flat(0.0, 200.0, ramp), &round(0.0, 200.0, ramp));
    let f = one(&found, Kind::Steep, [102.0, 0.0], false);
    assert!((f.size - 45.0).abs() < 0.5 && found.len() == 1, "{found:?}");
    let hill = |x: f32| (x - 100.0).clamp(0.0, 40.0) * 0.6;
    assert_eq!(
        ground(&flat(0.0, 200.0, hill), &round(0.0, 200.0, hill)),
        []
    );
}

#[test]
fn wall_gap_and_crossing() {
    let (road, _) = good();
    // The same wall, open for 3 m in the middle of one side.
    let walls = vec![Wall {
        points: vec![
            [101.5, 0.0, -8.0],
            [200.0, 0.0, -8.0],
            [200.0, 0.0, 8.0],
            [0.0, 0.0, 8.0],
            [0.0, 0.0, -8.0],
            [98.5, 0.0, -8.0],
        ],
        closed: false,
    }];
    let found = ground(&road, &walls);
    let f = one(&found, Kind::WallGap, [100.0, -8.0], false);
    assert!((f.size - 3.0).abs() < 0.01 && found.len() == 1, "{found:?}");

    let (_, mut walls) = good();
    walls.push(line([50.0, 0.0, 6.0], [50.0, 0.0, 11.0]));
    let found = ground(&road, &walls);
    let f = one(&found, Kind::WallCrossing, [50.0, 8.0], false);
    assert!((f.size - 2.0).abs() < 0.01 && found.len() == 1, "{found:?}");
}

#[test]
fn no_wall() {
    let road = flat(0.0, 400.0, level);
    let found = ground(&road, &round(0.0, 200.0, level));
    assert!(
        found
            .iter()
            .all(|f| f.kind == Kind::NoWall && !f.stops && f.place[0] > 290.0),
        "{found:?}"
    );
    assert!(!found.is_empty());
    assert_eq!(
        ground(&flat(0.0, 280.0, level), &round(0.0, 200.0, level)),
        []
    );
}

#[test]
fn start_line() {
    let (road, _) = good();
    assert_eq!(start(&road, [50.0, 0.0, -4.0], [50.0, 0.0, 4.0]), None);
    // Out over the grass to a pit lane beyond.
    assert_eq!(start(&road, [50.0, 0.0, -4.0], [50.0, 0.0, 14.0]), None);
    for (left, right) in [
        ([250.0, 0.0, -4.0], [250.0, 0.0, 4.0]),
        ([50.0, 0.0, 4.5], [50.0, 0.0, 7.5]),
        ([50.0, 9.0, -4.0], [50.0, 9.0, 4.0]),
        ([199.5, 0.0, -4.0], [199.5, 0.0, -3.5]),
        ([f32::NAN, 0.0, 0.0], [50.0, 0.0, 4.0]),
    ] {
        let f = start(&road, left, right).expect("off the road");
        assert!(f.kind == Kind::StartOffRoad && f.stops, "{f:?}");
    }
}

/// A course through `middle`, 10 m wide.
fn through(middle: &[[f64; 3]], open: bool) -> Course {
    let n = middle.len();
    let mut at = 0.0;
    let across = (0..n)
        .map(|i| {
            let (a, b) = (
                middle[if open {
                    i.saturating_sub(1)
                } else {
                    (i + n - 1) % n
                }],
                middle[if open {
                    (i + 1).min(n - 1)
                } else {
                    (i + 1) % n
                }],
            );
            let l = (b[0] - a[0]).hypot(b[2] - a[2]);
            let right = [-(b[2] - a[2]) / l, (b[0] - a[0]) / l];
            if i > 0 {
                at += (0..3)
                    .map(|k| (middle[i][k] - middle[i - 1][k]).powi(2))
                    .sum::<f64>()
                    .sqrt();
            }
            let side = |s: f64| {
                [
                    (middle[i][0] + right[0] * s) as f32,
                    middle[i][1] as f32,
                    (middle[i][2] + right[1] * s) as f32,
                ]
            };
            Cross {
                at: at as f32,
                left: side(-5.0),
                middle: side(0.0),
                right: side(5.0),
            }
        })
        .collect();
    let last = middle[n - 1];
    let back = (0..3)
        .map(|k| (middle[0][k] - last[k]).powi(2))
        .sum::<f64>()
        .sqrt();
    Course {
        open,
        length: (at + if open { 0.0 } else { back }) as f32,
        across,
    }
}

/// Two straights of `straight` metres joined by half circles of `radius`, a point every `step` metres.
fn stadium(straight: f64, radius: f64, step: f64) -> Vec<[f64; 3]> {
    let lap = 2.0 * straight + TAU * radius;
    let n = (lap / step).round() as usize;
    (0..n)
        .map(|i| {
            let s = lap * i as f64 / n as f64;
            let turn = PI * radius;
            if s < straight {
                [s, 0.0, -radius]
            } else if s < straight + turn {
                let a = (s - straight) / radius;
                [straight + radius * a.sin(), 0.0, -radius * a.cos()]
            } else if s < 2.0 * straight + turn {
                [2.0 * straight + turn - s, 0.0, radius]
            } else {
                let a = (s - 2.0 * straight - turn) / radius;
                [-radius * a.sin(), 0.0, radius * a.cos()]
            }
        })
        .collect()
}

fn oval() -> Course {
    through(&stadium(300.0, 40.0, 10.0), false)
}

#[test]
fn a_good_course_has_none() {
    assert_eq!(course(&oval()), []);
}

#[test]
fn length() {
    let found = course(&through(&stadium(100.0, 40.0, 10.0), false));
    let f = one(&found, Kind::Length, [0.0, -40.0], true);
    assert!(found.len() == 1 && f.size < 500.0, "{found:?}");
    one(&course(&Course::default()), Kind::Length, [0.0, 0.0], true);
}

#[test]
fn bend() {
    let found = course(&through(&stadium(300.0, 6.5, 3.0), false));
    let f = found.iter().find(|f| f.kind == Kind::Bend).expect("a bend");
    assert!(!f.stops && (f.size - 1.5).abs() < 0.4, "{found:?}");
    assert_eq!(course(&through(&stadium(300.0, 9.0, 3.0), false)), []);
}

#[test]
fn narrow_and_missing_road() {
    for (half, kind, stops) in [(2.0, Kind::Narrow, false), (1.0, Kind::MissingRoad, true)] {
        let mut c = oval();
        let x = &mut c.across[10];
        x.left[2] = x.middle[2] - half;
        x.right[2] = x.middle[2] + half;
        let at = [x.middle[0], x.middle[2]];
        let found = course(&c);
        one(&found, kind, at, stops);
        assert_eq!(found.len(), 1, "{found:?}");
    }
}

#[test]
fn climb() {
    for (up, stops) in [(2.8, false), (4.5, true)] {
        let mut middle = stadium(300.0, 40.0, 8.0);
        middle[10][1] = up;
        let found = course(&through(&middle, false));
        let at = [middle[10][0] as f32, middle[10][2] as f32];
        one(&found, Kind::Climb, at, stops);
        assert_eq!(found.len(), 1, "{found:?}");
    }
}

#[test]
fn two_places() {
    // Straights 30 m apart; the road of one reaches over to the other.
    let mut c = through(&stadium(300.0, 15.0, 10.0), false);
    assert_eq!(course(&c), []);
    c.across[10].right[2] = c.across[10].middle[2] + 25.0;
    let at = [c.across[10].middle[0], 10.0];
    let found = course(&c);
    one(&found, Kind::TwoPlaces, at, true);
    assert_eq!(found.len(), 1, "{found:?}");
}

#[test]
fn jump() {
    let mut c = oval();
    c.across.drain(10..14);
    let at = [c.across[9].middle[0], c.across[9].middle[2]];
    let found = course(&c);
    let f = one(&found, Kind::Jump, at, false);
    assert!((f.size - 50.0).abs() < 1.0 && found.len() == 1, "{found:?}");
}

/// Ground 10 m wide with walls on both edges, through `middle`.
fn along(middle: &[[f64; 3]], open: bool) -> (Road, Vec<Wall>) {
    let c = through(middle, open);
    let mut road = Road::default();
    let n = c.across.len();
    for i in 0..n - usize::from(open) {
        let (a, b) = (c.across[i], c.across[(i + 1) % n]);
        quad(
            &mut road,
            [a.left, b.left, a.middle, b.middle],
            Surface::Tarmac,
        );
        quad(
            &mut road,
            [a.middle, b.middle, a.right, b.right],
            Surface::Tarmac,
        );
    }
    let mut walls: Vec<Wall> = [
        c.across.iter().map(|a| a.left).collect::<Vec<_>>(),
        c.across.iter().map(|a| a.right).collect(),
    ]
    .into_iter()
    .map(|points| Wall {
        points,
        closed: !open,
    })
    .collect();
    if open {
        for end in [c.across[0], c.across[n - 1]] {
            walls.push(line(end.left, end.right));
        }
    }
    (road, walls)
}

#[track_caller]
fn nothing_wrong(middle: &[[f64; 3]], open: bool) {
    let (road, walls) = along(middle, open);
    assert_eq!(ground(&road, &walls), []);
    assert_eq!(course(&through(middle, open)), []);
}

#[test]
fn bridge_hill_and_spiral_have_none() {
    // A figure of eight: the second time over the middle 9 m higher.
    let eight: Vec<[f64; 3]> = (0..160)
        .map(|i| {
            let t = TAU * i as f64 / 160.0;
            [
                200.0 * t.sin(),
                4.5 * (1.0 - t.cos()),
                100.0 * (2.0 * t).sin(),
            ]
        })
        .collect();
    nothing_wrong(&eight, false);
    // 20 % up and down again on one straight.
    let mut hill = stadium(300.0, 40.0, 5.0);
    for p in &mut hill {
        if p[2] < 0.0 && (0.0..=300.0).contains(&p[0]) {
            p[1] = 0.2 * (100.0 - (p[0] - 150.0).abs()).max(0.0);
        }
    }
    nothing_wrong(&hill, false);
    // Two turns over each other, 8 m apart in height, and off on a straight.
    let mut spiral: Vec<[f64; 3]> = (0..76)
        .map(|i| {
            let a = TAU * i as f64 / 38.0;
            [60.0 * a.cos(), 8.0 * a / TAU, 60.0 * a.sin()]
        })
        .collect();
    let [x, y, z] = spiral[75];
    let before = spiral[74];
    let (dx, dz) = (x - before[0], z - before[2]);
    spiral.extend((1..20).map(|i| [x + dx * i as f64, y, z + dz * i as f64]));
    nothing_wrong(&spiral, true);
}

#[test]
fn the_makers_test_ring_has_nothing_that_stops() {
    for track in [common::ring(), common::a_to_b()] {
        let walls = track.walls();
        let found = ground(&track.road, &walls);
        println!("ground: {found:?}");
        assert!(found.iter().all(|f| !f.stops), "{found:?}");
        let c = trackmake::course::find(&track.road, &walls, track.start, track.finish).unwrap();
        let found = course(&c);
        println!("course: {found:?}");
        assert!(found.iter().all(|f| !f.stops), "{found:?}");
        let gate = track.start;
        assert_eq!(start(&track.road, gate.left, gate.right), None);
    }
}

#[test]
fn the_largest_road_takes_under_a_second() {
    let (road, walls) = grid(8, 4_095);
    assert_eq!(road.triangles.len(), 65_520);
    let began = std::time::Instant::now();
    let found = ground(&road, &walls);
    let took = began.elapsed();
    println!("{} triangles: {took:?}", road.triangles.len());
    // The corners of the walls are beside the point here.
    assert!(
        found
            .iter()
            .all(|f| f.kind != Kind::Hole && f.kind != Kind::Gap)
    );
    if !cfg!(debug_assertions) {
        assert!(took.as_secs_f64() < 1.0, "{took:?}");
    }
}

#[test]
fn broken_meshes_never_panic() {
    let mut chance = Chance(11);
    let mut slowest = std::time::Duration::ZERO;
    for run in 0..10_000 {
        // Slivers of 50 km are the dearest there are: a few are enough.
        let far = if run % 50 == 0 { 49_999.0 } else { 499.0 };
        let value = |chance: &mut Chance| match chance.below(40) {
            0 => f32::NAN,
            1 => f32::INFINITY,
            2 => -1e30,
            3 => far,
            4 => 1e-30,
            _ => (chance.below(40) as f32 - 20.0) * [0.01, 1.0, 7.3][run % 3],
        };
        let point =
            |chance: &mut Chance| -> Point { [value(chance), value(chance) * 0.1, value(chance)] };
        let points: Vec<Point> = (0..chance.below(30)).map(|_| point(&mut chance)).collect();
        let surfaces = [Surface::Tarmac, Surface::Grass, Surface::Dirt];
        let triangles = (0..chance.below(30))
            .map(|_| Triangle {
                corners: std::array::from_fn(|_| chance.below(points.len() + 2) as u32),
                surface: surfaces[chance.below(3)],
            })
            .collect();
        let road = Road { points, triangles };
        let walls: Vec<Wall> = (0..chance.below(4))
            .map(|_| Wall {
                points: (0..chance.below(8)).map(|_| point(&mut chance)).collect(),
                closed: chance.below(2) == 0,
            })
            .collect();
        let c = Course {
            open: chance.below(2) == 0,
            length: value(&mut chance) * 100.0,
            across: (0..chance.below(20))
                .map(|_| Cross {
                    at: value(&mut chance),
                    left: point(&mut chance),
                    middle: point(&mut chance),
                    right: point(&mut chance),
                })
                .collect(),
        };
        let began = std::time::Instant::now();
        let found = [ground(&road, &walls), course(&c)];
        slowest = slowest.max(began.elapsed());
        assert!(found.iter().all(|f| f.len() <= 200));
        start(&road, point(&mut chance), point(&mut chance));
        // The same every time.
        if run % 10 == 0 {
            assert_eq!(found, [ground(&road, &walls), course(&c)], "run {run}");
        }
    }
    println!("slowest: {slowest:?}");
    if !cfg!(debug_assertions) {
        assert!(slowest.as_secs() < 10, "{slowest:?}");
    }
}
