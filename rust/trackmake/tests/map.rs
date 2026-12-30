//! The map of made-up courses.

use std::f32::consts::TAU;
use trackmake::map::{draw, points};
use trackmake::road::{Course, Cross};

fn course(open: bool, middles: &[(f32, f32)]) -> Course {
    let mut at = 0.0;
    let mut before = middles.first().copied().unwrap_or_default();
    let across: Vec<Cross> = middles
        .iter()
        .map(|&(x, z)| {
            at += (x - before.0).hypot(z - before.1);
            before = (x, z);
            Cross {
                at,
                left: [x, 0.0, z],
                middle: [x, 0.0, z],
                right: [x, 0.0, z],
            }
        })
        .collect();
    let back = middles
        .first()
        .map_or(0.0, |f| (f.0 - before.0).hypot(f.1 - before.1));
    Course {
        open,
        length: if open { at } else { at + back },
        across,
    }
}

/// A ring of `wide` x `deep` metres cut every 10 m or so.
fn ring(wide: f32, deep: f32) -> Course {
    let n = ((wide + deep) * 1.6 / 10.0) as usize;
    let at = |i: usize| {
        let a = i as f32 / n as f32 * TAU;
        (wide / 2.0 * a.cos(), deep / 2.0 * a.sin())
    };
    course(false, &(0..n).map(at).collect::<Vec<_>>())
}

/// The box of what is drawn: (left, top, right, bottom), the last two beyond it.
fn drawn(picture: &[u8], width: usize) -> (usize, usize, usize, usize) {
    let at = (picture.chunks(4).enumerate())
        .filter(|(_, p)| p[3] > 127)
        .map(|(i, _)| (i % width, i / width));
    at.fold((usize::MAX, usize::MAX, 0, 0), |b, (x, y)| {
        (b.0.min(x), b.1.min(y), b.2.max(x + 1), b.3.max(y + 1))
    })
}

fn red(p: &[u8]) -> bool {
    p[3] > 200 && p[0] > 200 && p[1] < 100
}

fn apart(a: [f32; 2], b: [f32; 2]) -> f32 {
    (a[0] - b[0]).hypot(a[1] - b[1])
}

#[test]
fn a_ring_is_never_stretched_and_keeps_a_margin() {
    let course = ring(600.0, 200.0);
    for (width, height) in [(256, 144), (144, 256), (300, 300), (1024, 128)] {
        let picture = draw(&course, width, height);
        assert_eq!(picture.len(), width * height * 4);
        let (left, top, right, bottom) = drawn(&picture, width);
        assert!(left >= 2 && top >= 2 && right <= width - 2 && bottom <= height - 2);
        // Three times as wide as deep, but for the width of the line and the start's mark.
        let line = width.min(height) as f32 / 100.0 * 4.4;
        let shape = ((right - left) as f32 - line) / ((bottom - top) as f32 - line);
        assert!((shape - 3.0).abs() < 0.25, "{width}x{height}: {shape}");
        // And in the middle.
        assert!((left as isize - (width - right) as isize).abs() <= 8);
        assert!((top as isize - (height - bottom) as isize).abs() <= 2);
        assert!(picture.chunks(4).any(red));
    }
    assert_eq!(draw(&course, 256, 144), draw(&course, 256, 144));
}

#[test]
fn the_places_of_the_games_map_lie_evenly_from_the_start() {
    let course = ring(400.0, 400.0);
    let places = points(&course);
    assert_eq!(places.len(), 255);
    assert!(apart(places[0], [200.0, 0.0]) < 0.01);
    let step = 200.0 * TAU / 255.0;
    for i in 0..255 {
        let a = i as f32 / 255.0 * TAU;
        assert!(
            apart(places[i], [200.0 * a.cos(), 200.0 * a.sin()]) < 0.3,
            "{i}"
        );
        assert!((apart(places[i], places[(i + 1) % 255]) - step).abs() < 0.05);
    }
}

#[test]
fn a_figure_of_eight_crosses_itself() {
    let eight: Vec<(f32, f32)> = (0..120)
        .map(|i| {
            let a = (i + 15) as f32 / 120.0 * TAU; // the start away from the crossing
            (300.0 * a.sin(), 150.0 * (2.0 * a).sin())
        })
        .collect();
    let course = course(false, &eight);
    let picture = draw(&course, 256, 160);
    let white = |x: usize, y: usize| picture[(y * 256 + x) * 4..][..4] == [250, 250, 250, 255];
    assert!(white(128, 80));
    // Two ways through the middle, none straight up or along.
    assert!(!white(128, 66) && !white(146, 80));
    assert!(white(140, 67) && white(140, 92));
    assert_eq!(points(&course).len(), 255);
}

#[test]
fn an_open_road_runs_from_its_start_line_to_its_finish() {
    // Straight east, then south: 60 m before the start line and 400 m behind the finish are not of the race.
    let mut road = course(
        true,
        &(0..=116)
            .map(|i| {
                let d = i as f32 * 10.0 - 60.0;
                if d <= 500.0 {
                    (d, 0.0)
                } else {
                    (500.0, d - 500.0)
                }
            })
            .collect::<Vec<_>>(),
    );
    for c in &mut road.across {
        c.at -= 60.0;
    }
    road.length = 705.0;
    let places = points(&road);
    assert_eq!(places.len(), 255);
    assert!(apart(places[0], [0.0, 0.0]) < 0.1, "{:?}", places[0]);
    assert!(
        apart(places[254], [500.0, 205.0]) < 0.3,
        "{:?}",
        places[254]
    );

    let picture = draw(&road, 300, 200);
    let chequered = |p: &[u8]| p == [16, 16, 16, 255];
    // The finish is at the bottom right, the start at the top left with the red mark.
    let count = |f: &dyn Fn(&[u8]) -> bool, right: bool| {
        (picture.chunks(4).enumerate())
            .filter(|(i, p)| (i % 300 > 150) == right && f(p))
            .count()
    };
    assert!(count(&red, false) > 20 && count(&red, true) == 0);
    assert!(count(&chequered, true) > count(&chequered, false));
    let (_, top, _, bottom) = drawn(&picture, 300);
    assert!(top > 0 && bottom < 200);
}

#[test]
fn two_points_are_a_straight_road() {
    let road = course(true, &[(0.0, 0.0), (0.0, 500.0)]);
    let places = points(&road);
    assert_eq!(places.len(), 255);
    assert!(apart(places[127], [0.0, 250.0]) < 0.01);
    let (left, top, right, bottom) = drawn(&draw(&road, 200, 100), 200);
    assert!(bottom - top > 4 * (right - left) && top > 0 && bottom < 100);
    // A ring of two points is drawn as the line between them.
    let ring = course(false, &[(0.0, 0.0), (500.0, 0.0)]);
    assert!(apart(points(&ring)[254], [500.0, 0.0]) < 0.01);
}

#[test]
fn nothing_to_draw_is_a_clear_picture() {
    let nan = f32::NAN;
    for nothing in [
        Course::default(),
        course(false, &[(1.0, 1.0)]),
        course(true, &[(1.0, 1.0), (1.0, 1.0), (1.0, 1.0)]),
        course(false, &[(nan, 0.0), (0.0, nan), (1e30, 0.0)]),
    ] {
        assert!(points(&nothing).is_empty());
        assert_eq!(draw(&nothing, 32, 16), vec![0; 32 * 16 * 4]);
    }
}

#[test]
fn what_is_wild_neither_panics_nor_takes_long() {
    let course = ring(600.0, 200.0);
    for (width, height) in [(0, 10), (10, 0), (4097, 1), (usize::MAX, 2)] {
        assert!(draw(&course, width, height).is_empty());
    }
    for (width, height) in [(1, 1), (3, 40), (4096, 1)] {
        assert_eq!(draw(&course, width, height).len(), width * height * 4);
    }
    // Sixteen thousand crossings of the whole picture, and more cuts than any course has.
    let zigzag: Vec<(f32, f32)> = (0..16_000)
        .map(|i| ((i % 2) as f32 * 9e6, (i % 3) as f32 * 9e6))
        .collect();
    assert_eq!(
        draw(&self::course(false, &zigzag), 2048, 2048).len(),
        2048 * 2048 * 4
    );
    let endless = self::course(false, &vec![(0.0, 0.0); 100_000]);
    assert!(points(&endless).is_empty());
    let mut lying = self::course(true, &[(0.0, 0.0), (10.0, 0.0), (20.0, 0.0)]);
    for (i, c) in lying.across.iter_mut().enumerate() {
        c.at = [f32::INFINITY, -5.0, 5.0][i];
    }
    lying.length = f32::MAX;
    assert_eq!(points(&lying).len(), 255);
}
