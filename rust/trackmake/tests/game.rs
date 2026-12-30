//! The game's files, asked as the game asks them.

mod common;

use common::{Chance, Track, a_to_b, ring};
use std::sync::atomic::AtomicBool;
use trackmake::query::Query;
use trackmake::road::Surface;
use trackmake::{GameFiles, Input, Scenery, Time, course, make};

fn input(track: &Track) -> Input {
    let walls = track.walls();
    let course = course::find(&track.road, &walls, track.start, track.finish).unwrap();
    Input {
        road: track.road.clone(),
        walls,
        course,
        ..Input::default()
    }
}

fn files(input: &Input) -> GameFiles {
    make(input, &Time::DAY, Scenery::Plain, &AtomicBool::new(false)).unwrap()
}

fn u32_at(b: &[u8], at: usize) -> usize {
    u32::from_le_bytes(b[at..at + 4].try_into().unwrap()) as usize
}

fn float(b: &[u8], at: usize) -> f64 {
    f64::from(f32::from_le_bytes(b[at..at + 4].try_into().unwrap()))
}

/// The road in a pack.
fn road(pack: &[u8]) -> &[u8] {
    let first = u32_at(pack, 0x48);
    let at = first + u32_at(pack, first + 0x74);
    &pack[at..at + u32_at(pack, at + 8)]
}

/// Line 6 of an `.ad`: x, z, radius, heading, speed byte.
fn line(ad: &[u8], which: usize) -> Vec<([f64; 2], f64, f64, i8)> {
    let at = 0x80 + u32_at(ad, 0x80 + 0x30 + 4 * which);
    (0..u32_at(ad, at))
        .map(|i| at + 64 + 64 * i)
        .map(|p| {
            (
                [-float(ad, p + 4), float(ad, p + 8)],
                float(ad, p + 24),
                float(ad, p + 36),
                ad[p + 2] as i8,
            )
        })
        .collect()
}

fn check(track: &Track, made: &GameFiles) {
    let q = Query::new(road(&made.lit.pack)).unwrap();
    // The ground is found below any point of the road.
    let mut chance = Chance(9);
    let roads: Vec<_> = track
        .road
        .triangles
        .iter()
        .filter(|t| t.surface.is_road())
        .collect();
    for _ in 0..10_000 {
        let t = roads[chance.below(roads.len())];
        let (mut u, mut v) = (chance.part(), chance.part());
        if u + v > 1.0 {
            (u, v) = (1.0 - u, 1.0 - v);
        }
        let [a, b, c] = t
            .corners
            .map(|c| track.road.points[c as usize].map(f64::from));
        let p: [f64; 3] = std::array::from_fn(|i| a[i] + u * (b[i] - a[i]) + v * (c[i] - a[i]));
        let below = q
            .below([p[0], p[1] + 0.5, p[2]])
            .unwrap_or_else(|| panic!("no ground at {p:?}"));
        assert!((below.y - p[1]).abs() < 0.02, "{p:?}: {}", below.y);
        assert_eq!(q.surface[usize::from(below.triangle)], t.surface as u8);
        // The way of an open road ends within a step of its ends.
        let end = |i: usize| {
            (0..3)
                .map(|k| (track.middle[i][k] - p[k]).powi(2))
                .sum::<f64>()
                < 100.0
        };
        let at_end = track.finish.is_some() && (end(0) || end(track.middle.len() - 1));
        assert!(
            at_end || q.metre([p[0], below.y, p[2]], below.leaf).is_some(),
            "no metre at {p:?}"
        );
    }
    // Checkpoints go round once, and no point of the middle lies in two far stretches.
    assert!(q.checks.windows(2).all(|w| w[0].1 < w[1].1) && q.checks[0].1 == 0.0);
    assert!(q.checks[q.checks.len() - 1].1 < q.length);
    // Walls are closed, each with the road on its right.
    let mut i = 0;
    while i < q.walls.len() {
        let n = q.walls[i].1 as usize;
        assert_eq!(q.walls[i + n - 1].1, -(n as i16));
        for k in 0..n {
            let (a, b) = (q.walls[i + k].0, q.walls[i + (k + 1) % n].0);
            let l = (b[0] - a[0]).hypot(b[2] - a[2]);
            let at = [
                (a[0] + b[0]) / 2.0 + (b[2] - a[2]) / l * 1.5,
                a[1] + 2.0,
                (a[2] + b[2]) / 2.0 - (b[0] - a[0]) / l * 1.5,
            ];
            assert!(q.below(at).is_some(), "no road beside the wall at {a:?}");
        }
        i += n;
    }
    assert_eq!(i, q.walls.len());
    // The grid stands on the road, behind each other.
    assert_eq!(q.grid.len(), 6);
    for (p, _) in &q.grid {
        assert!((q.below([p[0], p[1] + 0.3, p[2]]).unwrap().y - p[1]).abs() < 0.1);
    }
    // Lines as the game loads them.
    for which in [1, 2, 6] {
        let points = line(&made.course.ad, which);
        assert!(
            (10..90).contains(&points.len()),
            "{which}: {}",
            points.len()
        );
        // Its points are looked for by the height of the one before, the first from above.
        let mut before: Option<([f64; 2], f64, f64)> = None;
        for (p, radius, _, _) in &points {
            let from = before.map_or(1000.0, |(q, y, _)| {
                y + 0.1 * (p[0] - q[0]).hypot(p[1] - q[1]) + 1.0
            });
            let below = q
                .below([p[0], from, p[1]])
                .unwrap_or_else(|| panic!("line {which} leaves the road at {p:?}"));
            let metre = q.metre([p[0], below.y, p[1]], below.leaf).unwrap();
            assert!(
                before.is_none_or(|b| b.2 < metre),
                "line {which} loses its way at {p:?}: {before:?}, {metre}"
            );
            before = Some((*p, below.y, metre));
            assert!(radius.abs() == 0.0 || (8.0..6001.0).contains(&radius.abs()));
        }
    }
}

#[test]
fn a_ring_forward_and_in_reverse() {
    let track = ring();
    let there = input(&track);
    let made = files(&there);
    check(&track, &made);
    let q = Query::new(road(&made.lit.pack)).unwrap();
    assert!((q.length - f64::from(there.course.length)).abs() < 8.0);
    let back = there.reversed();
    for (a, b) in back
        .reversed()
        .course
        .across
        .iter()
        .zip(&there.course.across)
    {
        assert!(
            (a.at - b.at).abs() < 0.01
                && (a.left, a.middle, a.right) == (b.left, b.middle, b.right)
        );
    }
    let made = files(&back);
    check(&track, &made);
    let r = Query::new(road(&made.lit.pack)).unwrap();
    assert!((r.length - q.length).abs() < 5.0);
    // On the other side of the same line, looking the other way.
    let turn = (r.grid[0].1 - q.grid[0].1).rem_euclid(std::f64::consts::TAU);
    assert!((turn - std::f64::consts::PI).abs() < 0.3, "{turn}");
}

#[test]
fn from_a_to_b_the_finish_is_metre_0() {
    let track = a_to_b();
    let there = input(&track);
    let made = files(&there);
    check(&track, &made);
    let bytes = road(&made.lit.pack);
    let q = Query::new(bytes).unwrap();
    let metre = |p: [f64; 3]| {
        q.below([p[0], p[1] + 1.0, p[2]])
            .and_then(|b| q.metre(p, b.leaf))
            .unwrap()
    };
    let finish = track.middle[track.middle.len() - 111];
    assert!(
        metre(finish).min(q.length - metre(finish)) < 1.5,
        "{}",
        metre(finish)
    );
    // The run-off comes first, then the road from its beginning. Whoever stands on the grid is on lap 1.
    let start = metre(track.middle[20]);
    assert!((q.length - start - f64::from(there.course.length)).abs() < 6.0);
    assert!(
        q.grid
            .iter()
            .all(|(p, _)| metre(*p) > float(bytes, 0x18) && metre(*p) < start)
    );
    // Opponents slow down behind the finish, and stop before the end of the road.
    let main = line(&made.course.ad, 6);
    let slow: Vec<_> = main
        .iter()
        .filter(|p| p.3 < 0 && p.3 != -128)
        .map(|p| (metre([p.0[0], 1e3, p.0[1]]), p.3))
        .collect();
    assert!(
        slow.iter().all(|(m, _)| (230.0..460.0).contains(m)),
        "{slow:?}"
    );
    assert!(
        slow.len() > 12 && slow.iter().all(|s| s.1 > -70),
        "{slow:?}"
    );
}

#[test]
fn an_open_road_is_driven_back() {
    let track = common::two_way();
    let there = input(&track);
    let back = there.reversed();
    let made = files(&back);
    check(&track, &made);
    let q = Query::new(road(&made.lit.pack)).unwrap();
    // Its finish is where the other way begins.
    let p = track.middle[105];
    let metre = q
        .metre(p, q.below([p[0], p[1] + 1.0, p[2]]).unwrap().leaf)
        .unwrap();
    assert!(metre.min(q.length - metre) < 1.5, "{metre}");
}

#[test]
fn a_start_line_below_a_bridge_holds() {
    let mut track = ring();
    // Where the ring crosses under itself: 45 + 45 places on.
    let under = (0..track.middle.len())
        .filter(|&i| track.middle[i][0].abs() < 8.0 && track.middle[i][1] < 9.0)
        .min_by(|&a, &b| {
            (track.middle[a][2] - 7.0)
                .abs()
                .total_cmp(&(track.middle[b][2] - 7.0).abs())
        })
        .unwrap();
    let p = track.middle[under].map(|v| v as f32);
    track.start = trackmake::road::Gate {
        left: [p[0] + 13.0, p[1], p[2]],
        right: [p[0] - 13.0, p[1], p[2]],
    };
    check(&track, &files(&input(&track)));
}

/// Run-up and sections of a drift trial, in metres of the lap.
fn sections(cinf: &[u8]) -> Vec<[f32; 2]> {
    let u = |at: usize| u32::from_be_bytes(cinf[at..at + 4].try_into().unwrap());
    let pair = |at: usize| [f32::from_bits(u(at)), f32::from_bits(u(at + 4))];
    let mut out = vec![pair(0xc8)];
    out.extend((0..u(0xc0) as usize).map(|i| pair(u(u(0xc4) as usize + 4 * i) as usize)));
    out
}

#[test]
fn a_drift_trial_has_a_run_up_and_three_bends() {
    for track in [ring(), a_to_b()] {
        let made = files(&input(&track));
        let q = Query::new(road(&made.lit.pack)).unwrap();
        let all = sections(&made.course.cinf);
        assert_eq!(all.len(), 4, "{all:?}");
        // One after the other, on the lap, the run-up behind the start of an open road.
        let whole = if track.finish.is_some() {
            q.length as f32 - made.course.length
        } else {
            0.0
        };
        assert!(all.concat().is_sorted(), "{all:?}");
        assert!(all[0][0] >= whole && all[3][1] < q.length as f32, "{all:?}");
    }
}

#[test]
fn the_light_of_a_sky_picture_reaches_cars_and_track() {
    let input = input(&ring());
    let made = |time: &Time| make(&input, time, Scenery::Ours, &AtomicBool::new(false)).unwrap();
    let (day, evening) = (made(&Time::DAY), made(&common::evening()));
    assert!(day.lit.light.is_none());
    assert!(
        evening
            .lit
            .light
            .is_some_and(|l| l.len() == 144 && l.starts_with(b"gtlight1"))
    );
    assert_ne!(day.lit.envptr, evening.lit.envptr);
    // The balls cars mirror: more red than blue in the evening, the other way by day. Two pixels a block, 5 6 5 bits.
    let warm = |pack: &[u8]| {
        let at = pack.windows(4).position(|w| w == b"DDS ").unwrap() + 128;
        (pack[at..at + 4096].chunks(8))
            .map(|b| i32::from(u16::from_le_bytes([b[0], b[1]])))
            .map(|c| (c >> 11) - (c & 31))
            .sum::<i32>()
    };
    assert!(warm(&day.lit.pack) < 0 && warm(&evening.lit.pack) > 0);
}

#[test]
fn an_open_road_needs_room_at_both_ends_to_be_driven_back() {
    let track = a_to_b();
    let back = input(&track).reversed();
    let fault = make(&back, &Time::DAY, Scenery::Ours, &AtomicBool::new(false))
        .err()
        .unwrap();
    assert!(fault.text.contains("400 m behind the finish"), "{fault}");
}

#[test]
fn the_same_road_gives_the_same_files() {
    let track = ring();
    let one = input(&track);
    let (a, b) = (files(&one), files(&one));
    assert!(
        a.lit.pack == b.lit.pack
            && a.course.ad == b.course.ad
            && a.course.cam == b.course.cam
            && a.course.map_picture == b.course.map_picture
    );
}

#[test]
fn faults_of_the_mesh_are_named_with_their_place() {
    let fault = |input: &Input| {
        make(input, &Time::DAY, Scenery::Ours, &AtomicBool::new(false))
            .err()
            .unwrap()
    };
    let whole = input(&ring());
    let near = |p: [f32; 3], q: [f32; 3]| (0..3).map(|i| (p[i] - q[i]).powi(2)).sum::<f32>().sqrt();

    let mut hole = whole.clone();
    let at = hole.course.across[120].middle;
    hole.road
        .triangles
        .retain(|t| near(hole.road.points[t.corners[0] as usize], at) > 7.0);
    let found = fault(&hole);
    assert!(
        found.text.contains("hole") && near(found.at.unwrap(), at) < 10.0,
        "{found}"
    );

    let mut step = whole.clone();
    for p in &mut step.road.points {
        if near(*p, at) < 14.0 {
            p[1] -= 2.0;
        }
    }
    let found = fault(&step);
    assert!(
        found.text.contains("step") && near(found.at.unwrap(), at) < 20.0,
        "{found}"
    );

    let stopped = make(&whole, &Time::DAY, Scenery::Ours, &AtomicBool::new(true));
    assert_eq!(stopped.err().unwrap().text, "Stopped.");
}

#[test]
fn sloppy_meshes_hold() {
    let clean = ring();
    let mut chance = Chance(1);
    let mut track = ring();
    let mut points = std::mem::take(&mut track.road.points);
    // Corners up to 8 mm off, a tenth of the triangles cut at a side whose neighbour is not, some lie twice.
    for p in &mut points {
        p.iter_mut()
            .for_each(|v| *v += (chance.part() as f32 - 0.5) * 0.016);
    }
    let mut triangles = Vec::new();
    for t in &track.road.triangles {
        let [a, b, c] = t.corners;
        match chance.below(20) {
            0 | 1 => {
                let middle =
                    std::array::from_fn(|i| (points[a as usize][i] + points[b as usize][i]) / 2.0);
                points.push(middle);
                let m = points.len() as u32 - 1;
                triangles.extend(
                    [[a, m, c], [m, b, c]]
                        .map(|corners| trackmake::road::Triangle { corners, ..*t }),
                );
            }
            2 => triangles.extend([*t, *t]),
            _ => triangles.push(*t),
        }
    }
    track.road = trackmake::road::Road { points, triangles };
    let made = files(&input(&track));
    let q = Query::new(road(&made.lit.pack)).unwrap();
    let lost = (0..20_000)
        .filter(|_| {
            let t = &clean.road.triangles[chance.below(clean.road.triangles.len())];
            let (u, v) = (chance.part(), chance.part());
            let (u, v) = if u + v > 1.0 {
                (1.0 - u, 1.0 - v)
            } else {
                (u, v)
            };
            let [a, b, c] = t
                .corners
                .map(|c| clean.road.points[c as usize].map(f64::from));
            let p: [f64; 3] = std::array::from_fn(|i| a[i] + u * (b[i] - a[i]) + v * (c[i] - a[i]));
            t.surface != Surface::Grass
                && q.below([p[0], p[1] + 0.5, p[2]])
                    .is_none_or(|b| p[1] - b.y > 0.2)
        })
        .count();
    assert_eq!(lost, 0);
}
