//! The way of a road, found from loose triangles.

mod common;

use common::{HALF, a_to_b, ring};
use trackmake::road::{Course, Cross, Fault, Surface};
use trackmake::{course, join};

fn off(p: [f32; 3], q: [f64; 3]) -> f64 {
    (0..3)
        .map(|i| (f64::from(p[i]) - q[i]).powi(2))
        .sum::<f64>()
        .sqrt()
}

fn check(course: &Course, middle: &[[f64; 3]]) {
    for c in &course.across {
        let near = middle
            .iter()
            .map(|m| off(c.middle, *m))
            .fold(f64::INFINITY, f64::min);
        assert!(near < 2.6, "{} m: the middle is {near:.1} m off", c.at);
        for (end, half) in [(c.left, HALF), (c.right, HALF)] {
            let to = off(end, c.middle.map(f64::from));
            assert!(
                (half - 1.2..half + 3.5).contains(&to),
                "{} m: {to:.1} m to the side",
                c.at
            );
        }
    }
    assert!(
        course
            .across
            .windows(2)
            .all(|w| (5.0..15.0).contains(&(w[1].at - w[0].at)))
    );
}

#[test]
fn a_ring_goes_round_to_its_start_line() {
    let track = ring();
    let course = course::find(&track.road, &track.walls(), track.start, None).unwrap();
    let whole: f64 = (0..track.middle.len())
        .map(|i| {
            off(
                track.middle[i].map(|v| v as f32),
                track.middle[(i + 1) % track.middle.len()],
            )
        })
        .sum();
    assert!(
        (f64::from(course.length) - whole).abs() < whole * 0.004,
        "{} for {whole}",
        course.length
    );
    assert!(!course.open && course.across[0].at == 0.0);
    // On the start line, right way round.
    let Cross { left, middle, .. } = course.across[0];
    assert!(off(middle, track.middle[45]) < 1.0);
    assert!(
        off(left, track.start.left.map(f64::from)) < off(left, track.start.right.map(f64::from))
    );
    check(&course, &track.middle);
}

#[test]
fn the_other_way_round_is_the_same_way() {
    let track = ring();
    let back = trackmake::road::Gate {
        left: track.start.right,
        right: track.start.left,
    };
    let there = course::find(&track.road, &track.walls(), track.start, None).unwrap();
    let again = course::find(&track.road, &track.walls(), back, None).unwrap();
    assert!(
        (there.length - again.length).abs() < 3.0,
        "{} {}",
        there.length,
        again.length
    );
    let (a, b) = (
        there.across[there.across.len() / 4].middle,
        again.across[again.across.len() * 3 / 4].middle,
    );
    assert!(off(a, b.map(f64::from)) < 12.0);
}

#[test]
fn an_open_road_counts_from_start_to_finish() {
    let track = a_to_b();
    let course = course::find(&track.road, &track.walls(), track.start, track.finish).unwrap();
    check(&course, &track.middle);
    let on = |at: f32| {
        *course
            .across
            .iter()
            .min_by(|a, b| (a.at - at).abs().total_cmp(&(b.at - at).abs()))
            .unwrap()
    };
    assert!(course.open);
    assert_eq!((on(0.0).at, on(course.length).at), (0.0, course.length));
    assert!(off(on(0.0).middle, track.middle[20]) < 1.0);
    assert!(
        off(
            on(course.length).middle,
            track.middle[track.middle.len() - 111]
        ) < 1.0
    );
    assert!(
        course.across[0].at < -60.0 && course.across.last().unwrap().at > course.length + 420.0
    );
}

#[test]
fn roads_without_a_way_are_named_with_a_place() {
    let fault = |f: Result<Course, Fault>| f.unwrap_err();
    // Forty metres of road and grass are missing.
    let mut track = ring();
    let hole = track.middle[400];
    let road = &mut track.road;
    road.triangles.retain(|t| {
        t.corners
            .iter()
            .all(|&c| off(road.points[c as usize], hole) > 20.0)
    });
    let found = fault(course::find(&track.road, &track.walls(), track.start, None));
    assert!(found.text.contains("come back"), "{found}");
    assert_eq!(found.code, "no_ring");
    assert!(
        (15.0..30.0).contains(&off(found.at.unwrap(), hole)),
        "{found}"
    );

    let track = ring();
    let away = trackmake::road::Gate {
        left: [900.0, 0.0, 0.0],
        right: [890.0, 0.0, 0.0],
    };
    assert!(
        fault(course::find(&track.road, &[], away, None))
            .text
            .contains("no road")
    );

    let short = common::track(
        &[[0.0, 0.0, 0.0], [0.0, 400.0, 0.0], [0.0, 1100.0, 0.0]],
        false,
        25,
        Some(200),
        |_| Surface::Tarmac,
    );
    let found = fault(course::find(
        &short.road,
        &short.walls(),
        short.start,
        short.finish,
    ));
    assert!(found.text.contains("400 m behind"), "{found}");
    assert_eq!(found.code, "run_off");
    let near = common::track(
        &[[0.0, 0.0, 0.0], [0.0, 400.0, 0.0], [0.0, 1500.0, 0.0]],
        false,
        5,
        Some(200),
        |_| Surface::Tarmac,
    );
    assert!(
        fault(course::find(
            &near.road,
            &near.walls(),
            near.start,
            near.finish
        ))
        .text
        .contains("60 m before")
    );
}

#[test]
fn a_joined_mesh_is_one_piece() {
    let track = ring();
    let joined = join::mesh(&track.road);
    assert_eq!(joined.triangles.len(), track.road.triangles.len());
    // Seven rows of corners, each used by all its triangles.
    assert_eq!(joined.points.len(), track.middle.len() * 7);
    assert_eq!(join::mesh(&joined), joined);
    let walls = track.walls();
    assert_eq!(walls.len(), 2);
    assert!(
        walls
            .iter()
            .all(|w| w.closed && w.points.len() == track.middle.len())
    );
}

/// Drawn far over one side, as across a pit lane: its middle then lies on no ground.
#[test]
fn a_start_line_may_reach_over_more_than_the_road() {
    let track = common::ring();
    let (road, walls) = (join::mesh(&track.road), track.walls());
    let mut start = track.start;
    let near = course::find(&road, &walls, start, None).unwrap();
    for k in [0, 2] {
        start.right[k] += 5.0 * (start.right[k] - start.left[k]);
    }
    let far = course::find(&road, &walls, start, None).unwrap();
    assert!((far.length - near.length).abs() < 5.0, "{} m", far.length);
}
