//! The racing line on bends, a fixed point, rings, speed and broken input.

use trackmake::line::{Fixed, Grip, LinePoint, solve};
use trackmake::road::{Course, Cross};

fn make_course(
    segments: &[(&str, f32, f32)],
    step: f32,
    half: &dyn Fn(f32) -> f32,
    open: bool,
) -> Course {
    let mut total = 0.0f64;
    for s in segments {
        total += if s.0 == "s" {
            s.1 as f64
        } else {
            (s.1 * s.2) as f64
        };
    }
    let pos = |d: f64| -> (f64, f64, f64) {
        let (mut x, mut z, mut h, mut acc) = (0.0f64, 0.0f64, 0.0f64, 0.0f64);
        for (k, s) in segments.iter().enumerate() {
            if s.0 == "s" {
                let l = s.1 as f64;
                let u = (d - acc).clamp(0.0, l);
                let x2 = x + u * h.sin();
                let z2 = z + u * h.cos();
                if d <= acc + l + 1e-9 || k + 1 == segments.len() {
                    return (x2, z2, h);
                }
                x = x2;
                z = z2;
                acc += l;
            } else {
                let r = s.1 as f64;
                let ang = s.2 as f64;
                let la = (r * ang).abs();
                let rs = if ang >= 0.0 { r } else { -r };
                if d <= acc + la + 1e-9 || k + 1 == segments.len() {
                    let aa = ang * ((d - acc).clamp(0.0, la) / la);
                    return (
                        x + rs * (h.cos() - (h + aa).cos()),
                        z - rs * (h.sin() - (h + aa).sin()),
                        h + aa,
                    );
                }
                x += rs * (h.cos() - (h + ang).cos());
                z -= rs * (h.sin() - (h + ang).sin());
                h += ang;
                acc += la;
            }
        }
        (x, z, h)
    };
    let n = (total / step as f64).ceil().max(1.0) as usize;
    let count = if open { n + 1 } else { n };
    let mut across = Vec::with_capacity(count);
    for i in 0..count {
        let d = total * i as f64 / n as f64;
        let (x, z, h) = pos(d);
        let hw = half(d as f32) as f64;
        let lx = h.cos();
        let lz = -h.sin();
        let left = [(x + hw * lx) as f32, 0.0, (z + hw * lz) as f32];
        let right = [(x - hw * lx) as f32, 0.0, (z - hw * lz) as f32];
        let mid = [x as f32, 0.0, z as f32];
        let _ = mid;
        across.push(Cross {
            at: d as f32,
            left,
            middle: mid,
            right,
        });
    }
    Course {
        open,
        length: total as f32,
        across,
    }
}

fn sides(course: &Course, line: &[LinePoint]) -> Vec<f32> {
    line.iter()
        .enumerate()
        .map(|(i, p)| {
            let c = course.across[i];
            let dx = c.right[0] - c.left[0];
            let dz = c.right[2] - c.left[2];
            let l2 = dx * dx + dz * dz;
            if l2 < 1e-9 {
                0.5
            } else {
                ((p.place[0] - c.left[0]) * dx + (p.place[2] - c.left[2]) * dz) / l2
            }
        })
        .collect()
}

fn width(c: &Cross) -> f32 {
    ((c.right[0] - c.left[0]).powi(2) + (c.right[2] - c.left[2]).powi(2)).sqrt()
}

fn check_margins(course: &Course, line: &[LinePoint]) {
    for (i, p) in line.iter().enumerate() {
        let c = course.across[i];
        let w = width(&c);
        if w >= 2.4 + 1e-3 {
            let s = sides(course, line)[i];
            assert!(s * w >= 1.2 - 2e-3, "cross {i} side {s} width {w}");
            assert!((1.0 - s) * w >= 1.2 - 2e-3, "cross {i} side {s} width {w}");
        } else if w <= 2.4 - 1e-3 {
            let dx = p.place[0] - c.middle[0];
            let dz = p.place[2] - c.middle[2];
            assert!((dx * dx + dz * dz).sqrt() < 1e-3, "cross {i} not middle");
        }
    }
}

fn turn_radii(line: &[LinePoint], ring: bool) -> Vec<f32> {
    let n = line.len();
    (0..n)
        .map(|i| {
            let (a, b, c) = if ring {
                ((i + n - 1) % n, i, (i + 1) % n)
            } else if i == 0 {
                (0, 1, 2)
            } else if i == n - 1 {
                (n - 3, n - 2, n - 1)
            } else {
                (i - 1, i, i + 1)
            };
            let ux = line[b].place[0] - line[a].place[0];
            let uz = line[b].place[2] - line[a].place[2];
            let vx = line[c].place[0] - line[b].place[0];
            let vz = line[c].place[2] - line[b].place[2];
            let lu = (ux * ux + uz * uz).sqrt();
            let lv = (vx * vx + vz * vz).sqrt();
            let wx = line[c].place[0] - line[a].place[0];
            let wz = line[c].place[2] - line[a].place[2];
            let lw = (wx * wx + wz * wz).sqrt();
            let cross = ux * vz - uz * vx;
            if cross.abs() < 1e-7 || lu < 1e-5 || lv < 1e-5 || lw < 1e-5 {
                f32::INFINITY
            } else {
                -lu * lv * lw / (2.0 * cross)
            }
        })
        .collect()
}

#[test]
fn outside_inside_outside_in_a_ninety_degree_bend() {
    let half = |_d: f32| 8.0;
    let course = make_course(
        &[
            ("s", 60.0, 0.0),
            ("a", 30.0, std::f32::consts::FRAC_PI_2),
            ("s", 60.0, 0.0),
        ],
        5.0,
        &half,
        true,
    );
    let line = solve(&course, &[], &Grip::default());
    assert_eq!(line.len(), course.across.len());
    let s = sides(&course, &line);
    check_margins(&course, &line);
    // left turn: right edge is outside; entry wide right, apex left, exit wide right.
    let idx = |at: f32| course.across.iter().position(|c| c.at >= at).unwrap();
    let entry = idx(10.0);
    let apex = idx(60.0 + 30.0 * std::f32::consts::FRAC_PI_4);
    let exit = idx(60.0 + 30.0 * std::f32::consts::FRAC_PI_2 + 15.0);
    assert!(s[entry] > 0.6, "entry side {}", s[entry]);
    assert!(s[apex] < 0.4, "apex side {}", s[apex]);
    assert!(s[exit] > 0.6, "exit side {}", s[exit]);
}

#[test]
fn a_hairpin_turns_wide_then_tight_and_brakes_before_it() {
    let course = make_course(
        &[
            ("s", 80.0, 0.0),
            ("a", 18.0, std::f32::consts::PI),
            ("s", 80.0, 0.0),
        ],
        5.0,
        &|_| 8.0,
        true,
    );
    let line = solve(&course, &[], &Grip::default());
    let s = sides(&course, &line);
    check_margins(&course, &line);
    let apex_at = 80.0 + 18.0 * std::f32::consts::PI;
    let apex = course
        .across
        .iter()
        .position(|c| c.at >= apex_at - 6.0)
        .unwrap();
    let wide = s[..apex - 2].iter().cloned().fold(0.0f32, f32::max);
    assert!(wide > 0.75, "hairpin approach never wide: {wide}");
    assert!(s[apex] < 0.3, "hairpin apex {}", s[apex]);
    let min_side = s.iter().cloned().fold(1.0f32, f32::min);
    assert!(min_side < 0.12, "hairpin never hugs the inside: {min_side}");
    // it cuts in before the arc: the line is already moving left coming into the hairpin
    let some_in = s[..apex].iter().any(|v| *v < 0.5);
    assert!(some_in, "line never cuts in before the apex");
    // speed drops before the hairpin, lowest near the apex.
    let vmin_idx = line
        .iter()
        .enumerate()
        .min_by(|a, b| a.1.speed.total_cmp(&b.1.speed))
        .unwrap()
        .0;
    let vmin = line[vmin_idx].speed;
    let before = line[0].speed;
    assert!(vmin < 0.5 * before, "vmin {vmin} before {before}");
    let entry_v = line[apex].speed;
    let mut braking = false;
    for i in 1..=vmin_idx {
        if line[i].speed < line[i - 1].speed - 1e-3 {
            braking = true;
            break;
        }
    }
    assert!(braking, "no braking before the hairpin");
    assert!(
        line[line.len() - 1].speed > entry_v,
        "does not speed up after"
    );
}

#[test]
fn an_s_bend_swings_from_side_to_side() {
    let course = make_course(
        &[
            ("s", 50.0, 0.0),
            ("a", 40.0, std::f32::consts::FRAC_PI_3),
            ("a", 40.0, -std::f32::consts::FRAC_PI_3),
            ("s", 50.0, 0.0),
        ],
        5.0,
        &|_| 8.0,
        true,
    );
    let line = solve(&course, &[], &Grip::default());
    let s = sides(&course, &line);
    check_margins(&course, &line);
    let r = turn_radii(&line, false);
    assert!(r.iter().any(|v| *v > 0.0), "left bend missing");
    assert!(r.iter().any(|v| *v < 0.0), "right bend missing");
    // left bend apex: side < 0.5; right bend apex: side > 0.5.
    let i_left = r
        .iter()
        .enumerate()
        .filter(|(_, v)| **v > 0.0 && v.is_finite())
        .min_by(|a, b| a.1.abs().total_cmp(&b.1.abs()))
        .unwrap()
        .0;
    let i_right = r
        .iter()
        .enumerate()
        .filter(|(_, v)| **v < 0.0 && v.is_finite())
        .min_by(|a, b| a.1.abs().total_cmp(&b.1.abs()))
        .unwrap()
        .0;
    assert!(s[i_left] < 0.45, "left apex side {}", s[i_left]);
    assert!(s[i_right] > 0.55, "right apex side {}", s[i_right]);
}

#[test]
fn middle_where_the_road_is_narrow() {
    let half = |d: f32| {
        if (40.0..=120.0).contains(&d) {
            1.0
        } else {
            8.0
        }
    };
    let course = make_course(
        &[
            ("s", 60.0, 0.0),
            ("a", 30.0, std::f32::consts::FRAC_PI_2),
            ("s", 60.0, 0.0),
        ],
        5.0,
        &half,
        true,
    );
    let line = solve(&course, &[], &Grip::default());
    check_margins(&course, &line);
    let s = sides(&course, &line);
    for i in 0..course.across.len() {
        if width(&course.across[i]) <= 2.4 - 1e-3 {
            assert!((s[i] - 0.5).abs() < 1e-5, "cross {i} side {}", s[i]);
        }
    }
}

#[test]
fn a_fixed_point_is_met_and_the_line_stays_smooth() {
    let course = make_course(
        &[
            ("s", 60.0, 0.0),
            ("a", 30.0, std::f32::consts::FRAC_PI_2),
            ("s", 60.0, 0.0),
        ],
        5.0,
        &|_| 8.0,
        true,
    );
    let k = course.across.len() / 3;
    let fixed = [Fixed {
        at: course.across[k].at,
        side: 0.2,
    }];
    let line = solve(&course, &fixed, &Grip::default());
    let want = [
        course.across[k].left[0] + 0.2 * (course.across[k].right[0] - course.across[k].left[0]),
        course.across[k].left[1] + 0.2 * (course.across[k].right[1] - course.across[k].left[1]),
        course.across[k].left[2] + 0.2 * (course.across[k].right[2] - course.across[k].left[2]),
    ];
    let d = ((line[k].place[0] - want[0]).powi(2)
        + (line[k].place[1] - want[1]).powi(2)
        + (line[k].place[2] - want[2]).powi(2))
    .sqrt();
    assert!(d < 0.01, "fixed missed by {d}");
    let free = solve(&course, &[], &Grip::default());
    let radii = turn_radii(&line, false);
    assert!(
        radii[k - 2..=k + 2]
            .iter()
            .all(|r| r.is_finite() && r.abs() > 2.0),
        "kink at fixed point: {:?}",
        &radii[k - 2..=k + 2]
    );
    let s = sides(&course, &line);
    assert!((s[k] - 0.2).abs() < 1e-3);
    // smooth means no jump in the lateral charge next to the fixed point
    assert!((s[k] - s[k - 1]).abs() < 0.15 && (s[k] - s[k + 1]).abs() < 0.15);
    assert!(
        s.iter()
            .zip(sides(&course, &free))
            .any(|(a, b)| (a - b).abs() > 0.05)
    );
}

#[test]
fn the_same_input_gives_the_same_bits() {
    let course = make_course(
        &[
            ("s", 60.0, 0.0),
            ("a", 30.0, std::f32::consts::FRAC_PI_2),
            ("s", 60.0, 0.0),
        ],
        5.0,
        &|_| 8.0,
        true,
    );
    let a = solve(&course, &[], &Grip::default());
    let b = solve(&course, &[], &Grip::default());
    assert_eq!(a.len(), b.len());
    for (p, q) in a.iter().zip(&b) {
        assert_eq!(p.at.to_bits(), q.at.to_bits());
        for k in 0..3 {
            assert_eq!(p.place[k].to_bits(), q.place[k].to_bits());
        }
        assert_eq!(p.radius.to_bits(), q.radius.to_bits());
        assert_eq!(p.speed.to_bits(), q.speed.to_bits());
    }
}

#[test]
fn a_ring_is_as_smooth_across_the_start_line() {
    let course = make_course(
        &[
            ("s", 80.0, 0.0),
            ("a", 25.0, std::f32::consts::FRAC_PI_2),
            ("s", 80.0, 0.0),
            ("a", 25.0, std::f32::consts::FRAC_PI_2),
            ("s", 80.0, 0.0),
            ("a", 25.0, std::f32::consts::FRAC_PI_2),
            ("s", 80.0, 0.0),
            ("a", 25.0, std::f32::consts::FRAC_PI_2),
        ],
        5.0,
        &|_| 8.0,
        false,
    );
    let line = solve(&course, &[], &Grip::default());
    let n = line.len();
    let shift = course
        .across
        .iter()
        .position(|c| c.at >= 80.0 + 10.0)
        .unwrap();
    let rotated: Vec<Cross> = (0..n).map(|i| course.across[(i + shift) % n]).collect();
    let rcourse = Course {
        open: false,
        length: course.length,
        across: rotated,
    };
    let rline = solve(&rcourse, &[], &Grip::default());
    let a = turn_radii(&line, true);
    let b = turn_radii(&rline, true);
    // the same bend point seen from two start lines has the same radius, including when it is the start line
    for (i, rb) in b.iter().enumerate().take(8) {
        let p = (i + shift) % n;
        if a[p].is_finite() && a[p].abs() < 50.0 && rb.is_finite() && rb.abs() < 50.0 {
            assert!(
                (a[p] - rb).abs() < 1.0 + 0.02 * a[p].abs(),
                "bend {p} radius {} vs {}",
                a[p],
                rb
            );
        }
    }
    // the seam cross itself (inside the first bend after the shift) is no sharper than neighbouring bend points
    assert!(b[0].is_finite(), "seam radius {}", b[0]);
    let seam_abs = b[0].abs();
    assert!(seam_abs < 60.0, "seam radius {}", b[0]);
    for (i, r) in b
        .iter()
        .enumerate()
        .take(8)
        .skip(1)
        .chain(b.iter().enumerate().skip(n - 2))
    {
        let v = r.abs();
        if v.is_finite() && v < 1e4 {
            assert!(
                seam_abs < 2.0 * v.max(10.0),
                "seam {seam_abs} sharper than {v} at {i}"
            );
        }
    }
    check_margins(&course, &line);
}

#[test]
fn braking_starts_before_a_hairpin_on_a_ring_too() {
    let course = make_course(
        &[
            ("s", 120.0, 0.0),
            ("a", 18.0, std::f32::consts::PI),
            ("s", 120.0, 0.0),
        ],
        5.0,
        &|_| 8.0,
        true,
    );
    let line = solve(&course, &[], &Grip::default());
    let vmin = line.iter().map(|p| p.speed).fold(f32::INFINITY, f32::min);
    let imin = line.iter().position(|p| p.speed == vmin).unwrap();
    assert!(line[0].speed > vmin * 1.5, "no speed away from the hairpin");
    // the half before the apex must include a descending stretch reaching the low speed
    let n = line.len();
    let mut i = imin;
    let mut steps = 0;
    while line[i].speed < line[0].speed * 0.85 && steps < n / 2 {
        let prev = (i + n - 1) % n;
        assert!(
            line[prev].speed >= line[i].speed - 1e-3,
            "speed rises on the way into the apex"
        );
        i = prev;
        steps += 1;
    }
    assert!(
        steps > 2 && line[i].speed > line[(i + 1) % n].speed,
        "braking starts before the hairpin"
    );
}

#[test]
fn empty_two_point_zero_width_and_nan_input() {
    let empty = Course {
        open: true,
        length: 0.0,
        across: vec![],
    };
    assert!(solve(&empty, &[], &Grip::default()).is_empty());
    // two points
    let two = Course {
        open: true,
        length: 10.0,
        across: vec![
            Cross {
                at: 0.0,
                left: [8.0, 0.0, 0.0],
                middle: [0.0, 0.0, 0.0],
                right: [-8.0, 0.0, 0.0],
            },
            Cross {
                at: 10.0,
                left: [8.0, 0.0, 10.0],
                middle: [0.0, 0.0, 10.0],
                right: [-8.0, 0.0, 10.0],
            },
        ],
    };
    let l2 = solve(&two, &[], &Grip::default());
    assert_eq!(l2.len(), 2);
    assert!(l2.iter().all(|p| p.place.iter().all(|v| v.is_finite())
        && p.speed.is_finite()
        && p.radius.is_infinite()));
    assert_eq!(l2[0].speed, Grip::default().top);
    // zero width
    let zero = Course {
        open: true,
        length: 10.0,
        across: vec![
            Cross {
                at: 0.0,
                left: [0.0, 0.0, 0.0],
                middle: [0.0, 0.0, 0.0],
                right: [0.0, 0.0, 0.0],
            },
            Cross {
                at: 5.0,
                left: [0.0, 0.0, 5.0],
                middle: [0.0, 0.0, 5.0],
                right: [0.0, 0.0, 5.0],
            },
            Cross {
                at: 10.0,
                left: [0.0, 0.0, 10.0],
                middle: [0.0, 0.0, 10.0],
                right: [0.0, 0.0, 10.0],
            },
        ],
    };
    let lz = solve(&zero, &[], &Grip::default());
    assert_eq!(lz.len(), 3);
    for p in &lz {
        assert!(p.place.iter().all(|v| v.is_finite()));
        assert!(p.speed.is_finite());
    }
    // NaN everywhere
    let nan = f32::NAN;
    let bad = Course {
        open: false,
        length: nan,
        across: vec![
            Cross {
                at: nan,
                left: [nan, nan, nan],
                middle: [nan, nan, nan],
                right: [nan, nan, nan],
            },
            Cross {
                at: 5.0,
                left: [8.0, 0.0, 5.0],
                middle: [0.0, 0.0, 5.0],
                right: [-8.0, 0.0, 5.0],
            },
            Cross {
                at: 10.0,
                left: [8.0, 0.0, nan],
                middle: [nan, 0.0, 0.0],
                right: [nan, nan, nan],
            },
        ],
    };
    let lb = solve(
        &bad,
        &[Fixed { at: nan, side: nan }, Fixed { at: 5.0, side: 0.5 }],
        &Grip {
            sideways: nan,
            brake: nan,
            drive: nan,
            top: nan,
        },
    );
    assert_eq!(lb.len(), 3);
    assert!(lb.iter().all(|p| p.place.iter().all(|v| v.is_finite())
        && p.speed.is_finite()
        && (p.radius.is_finite() || p.radius.is_infinite())));
    assert!(lb.iter().all(|p| p.speed >= 0.0));
}

#[test]
fn three_thousand_crosses_quickly() {
    let course = make_course(
        &[
            ("s", 9000.0, 0.0),
            ("a", 40.0, std::f32::consts::FRAC_PI_2),
            ("s", 100.0, 0.0),
            ("a", 40.0, std::f32::consts::FRAC_PI_2),
            ("s", 100.0, 0.0),
            ("a", 40.0, std::f32::consts::FRAC_PI_2),
            ("s", 100.0, 0.0),
            ("a", 40.0, std::f32::consts::FRAC_PI_2),
        ],
        2.5,
        &|_| 10.0,
        false,
    );
    assert!(
        course.across.len() >= 2900,
        "only {} crosses",
        course.across.len()
    );
    let start = std::time::Instant::now();
    let line = solve(&course, &[], &Grip::default());
    let elapsed = start.elapsed();
    assert_eq!(line.len(), course.across.len());
    assert!(
        line.iter()
            .all(|p| p.speed.is_finite() && p.place.iter().all(|v| v.is_finite()))
    );
    if !cfg!(debug_assertions) {
        assert!(elapsed.as_secs_f32() < 1.0, "took {elapsed:?}");
    }
}

#[test]
fn left_and_right_parts_stay_in_their_halves() {
    use trackmake::line::{Part, solve_part};
    let course = make_course(
        &[
            ("s", 60.0, 0.0),
            ("a", 30.0, std::f32::consts::FRAC_PI_2),
            ("s", 60.0, 0.0),
        ],
        5.0,
        &|_| 8.0,
        true,
    );
    let left = solve_part(&course, &[], &Grip::default(), Part::Left);
    let right = solve_part(&course, &[], &Grip::default(), Part::Right);
    let whole = solve(&course, &[], &Grip::default());
    for i in 0..course.across.len() {
        let w = width(&course.across[i]);
        let sl = sides(&course, &left)[i];
        let sr = sides(&course, &right)[i];
        if w > 3.4 + 1e-3 {
            assert!(
                sl * w >= 1.7 - 1e-3 && sl <= 0.5 + 1e-4,
                "cross {i} left side {sl} width {w}"
            );
            assert!(
                (1.0 - sr) * w >= 1.7 - 1e-3 && sr >= 0.5 - 1e-4,
                "cross {i} right side {sr} width {w}"
            );
        } else {
            assert!(
                (sl - 0.5).abs() < 1e-4 && (sr - 0.5).abs() < 1e-4,
                "cross {i} narrow parts {sl} {sr}"
            );
        }
        assert!(
            left[i].speed.is_finite() && right[i].speed.is_finite() && whole[i].speed.is_finite()
        );
    }
    // in the bend, part lines sit either side of the midpoint at their offset
    let apex = course
        .across
        .iter()
        .position(|c| c.at >= 60.0 + 30.0 * 0.78)
        .unwrap();
    let sl = sides(&course, &left)[apex];
    let sr = sides(&course, &right)[apex];
    assert!(
        sl < 0.3 && (0.5 - 1e-4..0.6).contains(&sr),
        "apex parts {sl} {sr}"
    );
    assert!(
        sides(&course, &left)[0] <= 0.5 && sides(&course, &right)[0] > 0.7,
        "straights parts"
    );
}
