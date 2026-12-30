//! A smooth curve through points: cubic, no jump in its bends, closed or with free ends.

use crate::geom::V3;

pub struct Spline<const N: usize> {
    /// Metres along, one more than there are points when closed.
    at: Vec<f64>,
    points: Vec<[f64; N]>,
    /// Second derivatives.
    bend: Vec<[f64; N]>,
}

impl<const N: usize> Spline<N> {
    /// `points` in their order, none on the one before it.
    pub fn new(mut points: Vec<[f64; N]>, closed: bool) -> Self {
        let gap = |a: &[f64; N], b: &[f64; N]| {
            a.iter()
                .zip(b)
                .map(|(a, b)| (a - b) * (a - b))
                .sum::<f64>()
                .sqrt()
                .max(1e-6)
        };
        if closed {
            points.push(points[0]);
        }
        let mut at = vec![0.0];
        for w in points.windows(2) {
            at.push(at[at.len() - 1] + gap(&w[0], &w[1]));
        }
        let pieces = points.len() - 1;
        let h: Vec<f64> = at.windows(2).map(|w| w[1] - w[0]).collect();
        let rise = |i: usize, k: usize| (points[i + 1][k] - points[i][k]) / h[i];
        let mut bend = vec![[0.0; N]; points.len()];
        // Unknowns are the inner points, and the seam of a ring.
        let first = usize::from(!closed);
        let n = pieces - first;
        if n > 0 && (!closed || n > 2) {
            let before = |i: usize| if i == 0 { pieces - 1 } else { i - 1 };
            let main: Vec<f64> = (first..pieces)
                .map(|i| 2.0 * (h[before(i)] + h[i]))
                .collect();
            let off: Vec<f64> = (first..pieces)
                .map(|i| {
                    if !closed && i + 1 == pieces {
                        0.0
                    } else {
                        h[i]
                    }
                })
                .collect();
            #[allow(clippy::needless_range_loop)] // `k` is an axis of three rows at once
            for k in 0..N {
                let right: Vec<f64> = (first..pieces)
                    .map(|i| 6.0 * (rise(i, k) - rise(before(i), k)))
                    .collect();
                solve_ring(&main, &off, right)
                    .into_iter()
                    .zip(first..)
                    .for_each(|(v, i)| bend[i][k] = v);
            }
            if closed {
                bend[pieces] = bend[0];
            }
        }
        Self { at, points, bend }
    }

    pub fn length(&self) -> f64 {
        self.at[self.at.len() - 1]
    }

    /// Metres to the `i`th point.
    pub fn metre(&self, i: usize) -> f64 {
        self.at[i]
    }

    /// The place at `metre` and the way there, not of length 1.
    pub fn get(&self, metre: f64) -> ([f64; N], [f64; N]) {
        let i = self
            .at
            .partition_point(|a| *a <= metre)
            .clamp(1, self.at.len() - 1)
            - 1;
        let h = self.at[i + 1] - self.at[i];
        let (b, a) = ((metre - self.at[i]) / h, (self.at[i + 1] - metre) / h);
        let (p, q, u, v) = (
            self.points[i],
            self.points[i + 1],
            self.bend[i],
            self.bend[i + 1],
        );
        let place = |k: usize| {
            a * p[k] + b * q[k] + ((a * a * a - a) * u[k] + (b * b * b - b) * v[k]) * h * h / 6.0
        };
        let way = |k: usize| {
            (q[k] - p[k]) / h + ((3.0 * b * b - 1.0) * v[k] - (3.0 * a * a - 1.0) * u[k]) * h / 6.0
        };
        (std::array::from_fn(place), std::array::from_fn(way))
    }
}

/// Solves for x where row i says `off[i-1] x[i-1] + main[i] x[i] + off[i] x[i+1] = right[i]`, the last row beside the
/// first. `main` outweighs the others. With `off[last] == 0` it is a plain row.
pub fn solve_ring(main: &[f64], off: &[f64], right: Vec<f64>) -> Vec<f64> {
    let n = main.len();
    let corner = off[n - 1];
    if n < 3 || corner == 0.0 {
        if n == 2 && corner != 0.0 {
            // Both neighbours are the same one.
            let o = off[0] + off[1];
            let d = main[0] * main[1] - o * o;
            return vec![
                (right[0] * main[1] - o * right[1]) / d,
                (main[0] * right[1] - o * right[0]) / d,
            ];
        }
        return solve_row(main, off, right);
    }
    // The corners are taken out and put back by the way they change the answer (Sherman and Morrison).
    let g = -main[0];
    let mut inner = main.to_vec();
    inner[0] -= g;
    inner[n - 1] -= corner * corner / g;
    let x = solve_row(&inner, off, right);
    let mut u = vec![0.0; n];
    (u[0], u[n - 1]) = (g, corner);
    let z = solve_row(&inner, off, u);
    let f = (x[0] + corner / g * x[n - 1]) / (1.0 + z[0] + corner / g * z[n - 1]);
    x.iter().zip(&z).map(|(x, z)| x - f * z).collect()
}

fn solve_row(main: &[f64], off: &[f64], mut right: Vec<f64>) -> Vec<f64> {
    let n = main.len();
    let mut c = vec![0.0; n];
    let mut d = main[0];
    right[0] /= d;
    for i in 1..n {
        c[i - 1] = off[i - 1] / d;
        d = main[i] - off[i - 1] * c[i - 1];
        right[i] = (right[i] - off[i - 1] * right[i - 1]) / d;
    }
    for i in (0..n - 1).rev() {
        right[i] -= c[i] * right[i + 1];
    }
    right
}

/// The same way with points about `step` metres apart on the smooth curve. An open one keeps its ends.
pub fn finer(points: Vec<V3>, step: f64, closed: bool) -> Vec<V3> {
    let curve = Spline::new(points, closed);
    let n = (curve.length() / step).round().max(4.0) as usize;
    (0..n + usize::from(!closed))
        .map(|i| curve.get(curve.length() * i as f64 / n as f64).0)
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_circle_stays_one() {
        let at = |i: f64, n: f64| {
            let (s, c) = (i * std::f64::consts::TAU / n).sin_cos();
            [50.0 * s, 0.0, 50.0 * c]
        };
        let ring = finer((0..32).map(|i| at(f64::from(i), 32.0)).collect(), 2.0, true);
        assert!(
            ring.iter().all(|p| (p[0].hypot(p[2]) - 50.0).abs() < 0.01),
            "{ring:?}"
        );
        let half = finer(
            (0..=16).map(|i| at(f64::from(i), 32.0)).collect(),
            2.0,
            false,
        );
        assert_eq!(half.len(), 79);
        assert!(half.iter().all(|p| (p[0].hypot(p[2]) - 50.0).abs() < 0.1));
        assert!((half[78][2] + 50.0).abs() < 1e-9);
    }

    #[test]
    fn a_ring_of_sums_comes_out() {
        let (main, off) = (
            vec![5.0, 6.0, 7.0, 8.0, 9.0],
            vec![1.0, -2.0, 1.5, 0.5, 2.0],
        );
        let want = [1.0, -2.0, 3.0, 0.5, 4.0];
        for n in 2..=5usize {
            let right = (0..n)
                .map(|i| {
                    main[i] * want[i]
                        + off[i] * want[(i + 1) % n]
                        + off[(i + n - 1) % n] * want[(i + n - 1) % n]
                })
                .collect();
            // The last number of a shorter ring is its corner.
            let x = solve_ring(&main[..n], &off[..n], right);
            assert!(
                x.iter().zip(want).all(|(a, b)| (a - b).abs() < 1e-9),
                "{n}: {x:?}"
            );
        }
    }
}
