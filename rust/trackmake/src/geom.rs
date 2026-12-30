//! Small sums the other parts share. Seen from above a place is `[x, z]`.

pub type V2 = [f64; 2];
pub type V3 = [f64; 3];

pub fn flat(p: V3) -> V2 {
    [p[0], p[2]]
}

pub fn wide(p: [f32; 3]) -> V3 {
    p.map(f64::from)
}

pub fn sub(a: V2, b: V2) -> V2 {
    [a[0] - b[0], a[1] - b[1]]
}

pub fn dot(a: V2, b: V2) -> f64 {
    a[0] * b[0] + a[1] * b[1]
}

/// Above zero when `b` turns from `a` as z turns from x.
pub fn cross(a: V2, b: V2) -> f64 {
    a[0] * b[1] - a[1] * b[0]
}

pub fn length(a: V2) -> f64 {
    dot(a, a).sqrt()
}

pub fn distance(a: V3, b: V3) -> f64 {
    a.iter()
        .zip(b)
        .map(|(a, b)| (a - b) * (a - b))
        .sum::<f64>()
        .sqrt()
}

pub fn between(a: V3, b: V3, t: f64) -> V3 {
    std::array::from_fn(|i| a[i] + (b[i] - a[i]) * t)
}

/// To -π..π.
pub fn turn(angle: f64) -> f64 {
    use std::f64::consts::{PI, TAU};
    (angle + PI).rem_euclid(TAU) - PI
}

/// Above zero for a triangle that is counter-clockwise from above, so faces up; twice its size seen from there.
pub fn facing_up(t: &[V3; 3]) -> f64 {
    -cross(sub(flat(t[1]), flat(t[0])), sub(flat(t[2]), flat(t[0])))
}

/// How far `p` is from the piece `a`..`b`, and where on it the nearest point is, 0 to 1.
pub fn to_piece(p: V2, a: V2, b: V2) -> (f64, f64) {
    let along = sub(b, a);
    let t = (dot(sub(p, a), along) / dot(along, along).max(1e-12)).clamp(0.0, 1.0);
    (
        length(sub(p, [a[0] + along[0] * t, a[1] + along[1] * t])),
        t,
    )
}

/// Gives every value the weighted mean of those around it (a bell curve of width `sigma` places). At the ends of an
/// open row the last value goes on.
pub fn smooth(values: &[f64], sigma: f64, closed: bool) -> Vec<f64> {
    let reach = (4.0 * sigma + 0.5) as isize;
    let mut weights: Vec<f64> = (-reach..=reach)
        .map(|i| libm::exp(-0.5 * (i * i) as f64 / (sigma * sigma)))
        .collect();
    let sum: f64 = weights.iter().sum();
    weights.iter_mut().for_each(|w| *w /= sum);
    let n = values.len() as isize;
    let place = |i: isize| {
        (if closed {
            i.rem_euclid(n)
        } else {
            i.clamp(0, n - 1)
        }) as usize
    };
    (0..n)
        .map(|i| {
            weights
                .iter()
                .zip(i - reach..)
                .map(|(w, j)| w * values[place(j)])
                .sum()
        })
        .collect()
}

/// [`smooth`] for each of the three numbers of a point.
pub fn smooth_points(points: &[V3], sigma: f64, closed: bool) -> Vec<V3> {
    let axes: [Vec<f64>; 3] = std::array::from_fn(|a| {
        smooth(
            &points.iter().map(|p| p[a]).collect::<Vec<_>>(),
            sigma,
            closed,
        )
    });
    (0..points.len())
        .map(|i| std::array::from_fn(|a| axes[a][i]))
        .collect()
}

/// Metres from the first point to each, and the whole way (back to the first point when closed).
pub fn along(points: &[V3], closed: bool) -> (Vec<f64>, f64) {
    let mut at = Vec::with_capacity(points.len());
    let mut sum = 0.0;
    for (i, p) in points.iter().enumerate() {
        if i > 0 {
            sum += distance(points[i - 1], *p);
        }
        at.push(sum);
    }
    if closed && points.len() > 1 {
        sum += distance(points[points.len() - 1], points[0]);
    }
    (at, sum)
}

/// The same way with points `step` metres apart, near enough. An open way keeps both its ends.
pub fn resample(points: &[V3], step: f64, closed: bool) -> Vec<V3> {
    let (at, whole) = along(points, closed);
    let n = ((whole / step).round() as usize).max(8);
    let count = if closed { n } else { n + 1 };
    let mut out = Vec::with_capacity(count);
    let mut i = 0;
    for k in 0..count {
        let want = whole * k as f64 / n as f64;
        while i + 1 < at.len() && at[i + 1] <= want {
            i += 1;
        }
        let (next, end) = if i + 1 < at.len() {
            (points[i + 1], at[i + 1])
        } else if closed {
            (points[0], whole)
        } else {
            out.push(points[i]);
            continue;
        };
        let piece = end - at[i];
        out.push(between(
            points[i],
            next,
            if piece > 0.0 {
                (want - at[i]) / piece
            } else {
                0.0
            },
        ));
    }
    out
}

/// The way driven at each point, as unit vectors seen from above.
pub fn ahead(points: &[V3], closed: bool) -> Vec<V2> {
    let n = points.len();
    let mut last = [0.0, 1.0];
    (0..n)
        .map(|i| {
            let (before, after) = if closed {
                ((i + n - 1) % n, (i + 1) % n)
            } else {
                (i.saturating_sub(1), (i + 1).min(n - 1))
            };
            let way = sub(flat(points[after]), flat(points[before]));
            let l = length(way);
            if l > 1e-9 {
                last = [way[0] / l, way[1] / l];
            }
            last
        })
        .collect()
}

/// To the right of a way driven.
pub fn right_of(ahead: V2) -> V2 {
    [-ahead[1], ahead[0]]
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn right_is_right() {
        // +Z ahead, +Y up: +X is to the left (the game's own way round, and glTF's).
        assert_eq!(right_of([0.0, 1.0]), [-1.0, 0.0]);
        assert!(facing_up(&[[0.0, 0.0, 0.0], [0.0, 0.0, 1.0], [1.0, 0.0, 0.0]]) > 0.0);
    }

    #[test]
    fn a_way_keeps_its_length() {
        let ring: Vec<V3> = (0..400)
            .map(|i| (i as f64 * std::f64::consts::TAU / 400.0).sin_cos())
            .map(|(s, c)| [s * 50.0, 1.0, c * 50.0])
            .collect();
        let again = resample(&ring, 2.0, true);
        assert_eq!(again.len(), 157);
        assert!((along(&again, true).1 - along(&ring, true).1).abs() < 0.1);
        let open = resample(&ring[..100], 3.0, false);
        assert_eq!((open[0], open[open.len() - 1]), (ring[0], ring[99]));
    }
}
