//! The opponents' lines: the game drives straights and arcs that meet without a corner, few and long ones. An opponent
//! brakes for the next of them only.

use crate::geom::{V2, V3, cross, flat, length, sub, turn};
use crate::spline::{Spline, solve_ring};

/// Between a line and its pieces, in metres.
const OFF: f64 = 0.45;
/// And after they are made to meet.
const FARTHEST: f64 = 0.8;
const LONGEST: f64 = 220.0;
/// Wider bends are straights.
const STRAIGHT: f64 = 6000.0;
/// What opponents reach in bends and in braking, in m/s²: measured in the game on sports tyres.
const GRIP: f64 = 14.0;
const BRAKING: f64 = 9.0;
/// Metres a second no car reaches.
const FASTEST: f64 = 90.0;

/// One piece: it begins at `at`, and the next at its end.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Piece {
    pub at: V2,
    /// 0 on a straight, above it a bend to the right of the game (from +z towards +x).
    pub radius: f64,
    /// The way at its beginning, in radians from +z towards +x.
    pub heading: f64,
    pub length: f64,
    /// What the game adds to the speed of the bend in km/h; [`PASSED`]: opponents brake for the one after it.
    pub speed: i8,
}

/// A piece too short to brake on for the one after it is passed over: that one is braked for from farther away.
pub const PASSED: i8 = -128;

/// Pieces of a line whose points are 1 to 10 m apart. `knots` are places a piece must begin at, in points; the first
/// piece begins at the first point. No piece begins in the last `free` metres.
pub fn cut(line: &[V3], closed: bool, knots: &[usize], free: f64) -> Vec<Piece> {
    let curve = Spline::new(line.iter().copied().map(flat).collect(), closed);
    let whole = curve.length();
    let count = whole.ceil() as usize;
    let place = |i: usize| curve.get(i as f64 * whole / count as f64);
    let samples: Vec<(V2, f64)> = (0..count + usize::from(!closed))
        .map(|i| {
            let (p, way) = place(i);
            (p, libm::atan2(way[0], way[1]))
        })
        .collect();
    let forced: Vec<usize> = knots
        .iter()
        .map(|&k| (curve.metre(k) / whole * count as f64).round() as usize)
        .collect();
    let mut at = begin(&samples, &forced, closed, free as usize);
    let mut out = Vec::new();
    for _ in 0..12 {
        out = meet(&samples, &at, closed);
        // A piece that was moved too far from the line becomes two.
        let mut more = Vec::new();
        for (i, p) in out.iter().enumerate() {
            let (from, to) = (at[i], at.get(i + 1).copied().unwrap_or(samples.len()));
            let near = |q: V2| {
                (from.saturating_sub(4)..=(to + 4).min(samples.len() - 1))
                    .map(|k| length(sub(samples[k].0, q)))
                    .fold(f64::INFINITY, f64::min)
            };
            let half = (from + to) / 2;
            let taken = half + free as usize > samples.len();
            if to - from > 12
                && !taken
                && (1..8).any(|k| near(on(p, f64::from(k) / 8.0)) > FARTHEST)
            {
                more.push(half);
            }
        }
        if more.is_empty() {
            break;
        }
        at.extend(more);
        at.sort_unstable();
    }
    pace(&mut out, closed);
    out
}

/// Moves the places `at` a little so that each arc ends in the direction the next begins with.
fn meet(samples: &[(V2, f64)], at: &[usize], closed: bool) -> Vec<Piece> {
    let n = at.len();
    let ends = if closed { n } else { n - 1 };
    let start: Vec<(V2, f64)> = at.iter().map(|&i| samples[i]).collect();
    let side: Vec<V2> = start
        .iter()
        .map(|(_, h)| [-libm::cos(*h), libm::sin(*h)])
        .collect();
    let (mut aside, mut twist) = (vec![0.0; n], vec![0.0; n]);
    const STIFF: f64 = 100.0;
    const STIFF_TURN: f64 = 2500.0;
    let points = |aside: &[f64]| -> Vec<V2> {
        (0..n)
            .map(|i| {
                [
                    start[i].0[0] + side[i][0] * aside[i],
                    start[i].0[1] + side[i][1] * aside[i],
                ]
            })
            .collect()
    };
    for _ in 0..30 {
        let p = points(&aside);
        let mut worst = 0.0f64;
        let mut near = vec![(0.0, 0.0, 0.0); ends];
        for (i, near) in near.iter_mut().enumerate() {
            let j = (i + 1) % n;
            let e = sub(p[j], p[i]);
            let chord = libm::atan2(e[0], e[1]);
            let gap = turn(2.0 * chord - (start[i].1 + twist[i]) - (start[j].1 + twist[j]));
            let d = e[0] * e[0] + e[1] * e[1];
            let by = |k: usize| 2.0 * (e[1] * side[k][0] - e[0] * side[k][1]) / d;
            *near = (-by(i), by(j), gap);
            worst = worst.max(gap.abs());
        }
        if worst < 1e-9 {
            break;
        }
        // The smallest move that closes all gaps, by how much each row leans on the places.
        let main: Vec<f64> = near
            .iter()
            .map(|(a, b, _)| (a * a + b * b) / STIFF + 2.0 / STIFF_TURN + 1e-12)
            .collect();
        let off: Vec<f64> = (0..ends)
            .map(|i| {
                if !closed && i + 1 == ends {
                    0.0
                } else {
                    near[i].1 * near[(i + 1) % ends].0 / STIFF + 1.0 / STIFF_TURN
                }
            })
            .collect();
        let right = (0..ends)
            .map(|i| {
                let j = (i + 1) % n;
                near[i].2 - (near[i].0 * aside[i] + near[i].1 * aside[j] - twist[i] - twist[j])
            })
            .collect();
        let pull = solve_ring(&main, &off, right);
        let (mut new_aside, mut new_twist) = (vec![0.0; n], vec![0.0; n]);
        for (i, pull) in pull.iter().enumerate() {
            let j = (i + 1) % n;
            new_aside[i] -= near[i].0 * pull / STIFF;
            new_aside[j] -= near[i].1 * pull / STIFF;
            new_twist[i] += pull / STIFF_TURN;
            new_twist[j] += pull / STIFF_TURN;
        }
        (aside, twist) = (new_aside, new_twist);
    }
    let p = points(&aside);
    (0..ends)
        .map(|i| {
            let e = sub(p[(i + 1) % n], p[i]);
            let heading = turn(start[i].1 + twist[i]);
            piece(p[i], heading, e)
        })
        .collect()
}

/// The piece from `at` that begins with `heading` and ends `way` farther.
fn piece(at: V2, heading: f64, way: V2) -> Piece {
    let chord = length(way);
    let straight = libm::atan2(way[0], way[1]);
    let bend = 2.0 * turn(straight - heading);
    let radius = if bend.abs() > 1e-9 {
        chord / (2.0 * libm::sin(bend / 2.0))
    } else {
        f64::INFINITY
    };
    if radius.abs() > STRAIGHT {
        return Piece {
            at,
            radius: 0.0,
            heading: straight,
            length: chord,
            speed: 0,
        };
    }
    Piece {
        at,
        radius,
        heading,
        length: (radius * bend).abs(),
        speed: 0,
    }
}

/// Where pieces begin: each goes on as long as an arc stays within [`OFF`] of the line.
fn begin(samples: &[(V2, f64)], forced: &[usize], closed: bool, free: usize) -> Vec<usize> {
    let n = samples.len();
    let end = if closed { n } else { n - 1 };
    let sample = |i: usize| samples[i % n];
    let mut out = vec![0];
    let mut i = 0;
    while i < end {
        let stop = forced
            .iter()
            .copied()
            .filter(|&f| f > i)
            .min()
            .unwrap_or(end)
            .min(end)
            .min(i + LONGEST as usize);
        let mut best = (i + 4).min(stop);
        let mut j = i + 6;
        while j <= stop {
            let ((p, heading), (q, ends)) = (sample(i), sample(j));
            let way = sub(q, p);
            let bend = 2.0 * turn(libm::atan2(way[0], way[1]) - heading);
            let chord = length(way);
            // What is missing in direction at its end is made up by moving places sideways.
            if bend.abs() > 1.35 || turn(heading + bend - ends).abs() > (2.0 / chord).min(0.16) {
                break;
            }
            let fits = (i + 1..j).all(|k| {
                let d = sub(sample(k).0, p);
                if bend.abs() < 1e-6 {
                    return cross(d, way).abs() / chord <= OFF;
                }
                let r = chord / (2.0 * libm::sin(bend / 2.0));
                let centre = [r * libm::cos(heading), -r * libm::sin(heading)];
                (length(sub(d, centre)) - r.abs()).abs() <= OFF
            });
            if !fits {
                break;
            }
            best = j;
            j += 2;
        }
        // Nothing short is left over before a place that must be one.
        let rest = stop - best;
        i = match rest {
            1..=2 => stop,
            3..8 if best > i + 16 => stop - 8,
            3..8 => stop,
            _ if best < end && end - best < free => end,
            _ => best,
        };
        out.push(i);
    }
    if closed {
        out.pop();
    }
    out
}

/// What a bend lets one drive, in m/s.
fn most(piece: &Piece) -> f64 {
    if piece.radius == 0.0 {
        FASTEST
    } else {
        (GRIP * piece.radius.abs()).sqrt().min(FASTEST)
    }
}

fn pace(pieces: &mut [Piece], closed: bool) {
    let n = pieces.len();
    let top: Vec<f64> = pieces.iter().map(most).collect();
    let mut speed = top.clone();
    // Twice round, for what a ring's beginning asks of its end.
    for i in (0..2 * n).rev() {
        let i = i % n;
        if i + 1 < n || closed {
            let next = speed[(i + 1) % n];
            speed[i] = speed[i].min((next * next + 2.0 * BRAKING * pieces[i].length).sqrt());
        }
    }
    for i in 0..n {
        if speed[i] < top[i] - 1.0 {
            pieces[i].speed = PASSED;
        }
    }
}

/// Where a piece is after `part` (0 to 1) of its length.
pub fn on(piece: &Piece, part: f64) -> V2 {
    let l = piece.length * part;
    if piece.radius == 0.0 {
        return [
            piece.at[0] + libm::sin(piece.heading) * l,
            piece.at[1] + libm::cos(piece.heading) * l,
        ];
    }
    let to = piece.heading + l / piece.radius.abs() * piece.radius.signum();
    [
        piece.at[0] + piece.radius * (libm::cos(piece.heading) - libm::cos(to)),
        piece.at[1] - piece.radius * (libm::sin(piece.heading) - libm::sin(to)),
    ]
}

/// Lets opponents drive no faster than `speed` m/s on a bend. Below nothing the game forgets it: what is asked for has
/// to stay well above what is taken off.
pub fn slow(piece: &mut Piece, speed: f64) {
    piece.speed = ((speed - most(piece)) * 3.6).clamp(-120.0, 0.0) as i8;
}

#[cfg(test)]
mod tests {
    use super::*;

    /// Two straights of 300 m and two bends of `r`.
    fn oval(r: f64) -> Vec<V3> {
        let mut out = Vec::new();
        let round = std::f64::consts::PI * r;
        let whole = 600.0 + 2.0 * round;
        let n = (whole / 2.0) as usize;
        for i in 0..n {
            let s = whole * i as f64 / n as f64;
            let (half, back) = if s < whole / 2.0 {
                (s, 1.0)
            } else {
                (s - whole / 2.0, -1.0)
            };
            let (x, z) = if half < 300.0 {
                (0.0, half - 150.0)
            } else {
                let a = (half - 300.0) / r;
                (r - r * a.cos(), 150.0 + r * a.sin())
            };
            out.push([(x - r) * back + r, 0.0, z * back]);
        }
        // As a racing line is: no bend begins at once.
        crate::geom::smooth_points(&out, 3.0, true)
    }

    #[test]
    fn pieces_meet_without_a_corner_and_stay_on_the_line() {
        for r in [15.0, 40.0, 120.0] {
            let line = oval(r);
            let pieces = cut(&line, true, &[], 16.0);
            for (i, p) in pieces.iter().enumerate() {
                let next = &pieces[(i + 1) % pieces.len()];
                assert!(length(sub(on(p, 1.0), next.at)) < 1e-6, "{r} {i}");
                let end = if p.radius == 0.0 {
                    p.heading
                } else {
                    p.heading + p.length / p.radius
                };
                assert!(
                    turn(end - next.heading).abs() < 0.02,
                    "{r} {i}: {end} {}",
                    next.heading
                );
                for k in 0..=20 {
                    let at = on(p, f64::from(k) / 20.0);
                    let off = line
                        .iter()
                        .map(|q| length(sub(flat(*q), at)))
                        .fold(f64::INFINITY, f64::min);
                    assert!(off < 1.1, "{r} {i}: {off}");
                }
            }
            assert!(pieces.len() < 30, "{r}: {}", pieces.len());
        }
    }

    #[test]
    fn what_is_too_short_to_brake_on_is_passed_over() {
        let piece = |radius: f64, length: f64| Piece {
            at: [0.0; 2],
            radius,
            heading: 0.0,
            length,
            speed: 0,
        };
        // A fast bend of 40 m before one of 20 m radius: opponents have to brake on the straight already.
        let mut pieces = vec![
            piece(0.0, 600.0),
            piece(290.0, 40.0),
            piece(20.0, 30.0),
            piece(0.0, 300.0),
        ];
        pace(&mut pieces, true);
        assert_eq!(
            pieces.iter().map(|p| p.speed).collect::<Vec<_>>(),
            [0, PASSED, 0, 0]
        );
        pieces[1].length = 250.0;
        pieces[1].speed = 0;
        pace(&mut pieces, true);
        assert_eq!(pieces[1].speed, 0);
    }
}
