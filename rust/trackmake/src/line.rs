//! The racing line.

use crate::road::{Course, Cross, Point};

/// A point of the line every `Cross` of a course gets.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct LinePoint {
    /// Metres along the road, as `Cross::at`.
    pub at: f32,
    /// Where on the road, `y` on the road.
    pub place: Point,
    /// Signed radius in metres, positive turning left, infinite on a straight.
    pub radius: f32,
    /// Metres a second.
    pub speed: f32,
}

/// A point the author put across the road: `side` 0 is the left edge, 1 the right edge.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Fixed {
    /// Metres along the road, as `Cross::at`; the nearest `Cross` takes it.
    pub at: f32,
    pub side: f32,
}

/// What the car can do, to work out speed.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Grip {
    /// Metres a second squared round a bend.
    pub sideways: f32,
    /// Metres a second squared braking.
    pub brake: f32,
    /// Metres a second squared driving.
    pub drive: f32,
    /// Metres a second, never more.
    pub top: f32,
}

impl Default for Grip {
    /// An ordinary road car: 0.97 g sideways, 0.92 g braking, 0.46 g driving, 216 km/h.
    fn default() -> Self {
        Self {
            sideways: 9.5,
            brake: 9.0,
            drive: 4.5,
            top: 60.0,
        }
    }
}

/// Metres kept from each edge where the road is wide enough.
const EDGE: f32 = 1.2;
/// Metres kept from an edge for a passing line (`Part::Left`, `Part::Right`).
const PASS_EDGE: f32 = 1.7;
/// Weight of the shortest way against squared curvature.
const LAMBDA: f32 = 0.001;
/// Tiny pull to the middle of the allowed band, so a straight does not drift to one side.
const CENTRE_PULL: f32 = 1e-4;
/// Bound on active-set rounds.
const ROUNDS: usize = 32;

/// Which part of the road a line is worked out in: the whole road, the left half or the right half, after
/// keeping clear of the edges.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Part {
    Whole,
    Left,
    Right,
}

/// Solve the line across the road for each `Cross`, then its speed.
pub fn solve(course: &Course, fixed: &[Fixed], grip: &Grip) -> Vec<LinePoint> {
    solve_part(course, fixed, grip, Part::Whole)
}

/// As [`solve`], in one part of the road: `Part::Left` lives between the left edge and the middle, `Part::Right`
/// between the middle and the right edge (each kept [`PASS_EDGE`] metres from its edge where wide enough);
/// `Part::Whole` keeps [`EDGE`] from both edges.
pub fn solve_part(course: &Course, fixed: &[Fixed], grip: &Grip, part: Part) -> Vec<LinePoint> {
    let n = course.across.len();
    if n == 0 {
        return Vec::new();
    }
    let ring = !course.open;
    let bounds: Vec<(f32, f32)> = course.across.iter().map(|c| bounds_part(c, part)).collect();
    let mut s: Vec<f32> = vec![0.5; n];
    let mut locked = vec![false; n];
    for f in fixed {
        if !f.at.is_finite() || !f.side.is_finite() {
            continue;
        }
        if let Some(i) = nearest(course, f.at)
            && !locked[i]
        {
            locked[i] = true;
            s[i] = f.side.clamp(0.0, 1.0);
        }
    }
    line_solve(&course.across, &bounds, &locked, ring, &mut s);
    let places: Vec<Point> = course
        .across
        .iter()
        .enumerate()
        .map(|(i, c)| place(c, s[i]))
        .collect();
    let radii = radii(&places, ring);
    let speeds = speeds(&places, &radii, ring, grip);
    (0..n)
        .map(|i| LinePoint {
            at: course.across[i].at,
            place: places[i],
            radius: radii[i],
            speed: speeds[i],
        })
        .collect()
}

/// Nearest cross to `at`; the first on a tie.
fn nearest(course: &Course, at: f32) -> Option<usize> {
    let mut best: Option<(f32, usize)> = None;
    for (i, c) in course.across.iter().enumerate() {
        if !c.at.is_finite() {
            continue;
        }
        let d = (c.at - at).abs();
        if best.is_none_or(|(b, _)| d < b) {
            best = Some((d, i));
        }
    }
    best.map(|(_, i)| i)
}

fn finite_point(p: &Point) -> bool {
    p.iter().all(|v| v.is_finite())
}

/// Width between the cross edges, zero when either is not a number.
fn width(c: &Cross) -> f32 {
    if !finite_point(&c.left) || !finite_point(&c.right) {
        return 0.0;
    }
    let dx = c.right[0] - c.left[0];
    let dz = c.right[2] - c.left[2];
    libm::hypotf(dx, dz)
}

/// Bounds of `side` for a cross in `part`: clear of the edges, else the middle.
fn bounds_part(c: &Cross, part: Part) -> (f32, f32) {
    let w = width(c);
    if w < 2.0 * EDGE + 1e-3 {
        return (0.5, 0.5);
    }
    match part {
        Part::Whole => {
            let m = EDGE / w;
            (m, 1.0 - m)
        }
        Part::Left => {
            if w > 2.0 * PASS_EDGE + 1e-3 {
                (PASS_EDGE / w, 0.5)
            } else {
                (0.5, 0.5)
            }
        }
        Part::Right => {
            if w > 2.0 * PASS_EDGE + 1e-3 {
                (0.5, 1.0 - PASS_EDGE / w)
            } else {
                (0.5, 0.5)
            }
        }
    }
}

/// Place on the cross at `side`, linear between left and right; the middle when there is no width.
fn place(c: &Cross, side: f32) -> Point {
    let (a, v) = anchor(c);
    [a[0] + side * v[0], a[1] + side * v[1], a[2] + side * v[2]]
}

/// Anchor and across vector of a cross, safe on broken input.
fn anchor(c: &Cross) -> ([f32; 3], [f32; 3]) {
    if finite_point(&c.left) && finite_point(&c.right) {
        let v = [
            c.right[0] - c.left[0],
            c.right[1] - c.left[1],
            c.right[2] - c.left[2],
        ];
        return (c.left, v);
    }
    let m = if finite_point(&c.middle) {
        c.middle
    } else if finite_point(&c.left) {
        c.left
    } else if finite_point(&c.right) {
        c.right
    } else {
        [0.0, 0.0, 0.0]
    };
    (m, [0.0, 0.0, 0.0])
}

/// Mid point of a cross for spacing, safe on broken input.
fn mid(c: &Cross) -> [f32; 2] {
    let p = if finite_point(&c.middle) {
        c.middle
    } else {
        anchor(c).0
    };
    [p[0], p[2]]
}

fn spacing(crosses: &[Cross], i: usize, j: usize) -> f32 {
    let a = mid(&crosses[i]);
    let b = mid(&crosses[j]);
    let dx = b[0] - a[0];
    let dz = b[1] - a[1];
    libm::hypotf(dx, dz).max(1e-6)
}

/// One row of the energy: indices and coefficients of a linear difference.
struct Row {
    idx: Vec<usize>,
    coeff: Vec<f32>,
}

/// Minimise summed squared curvature (scaled by spacing) plus a little segment smoothing, inside the bounds
/// and with fixed crosses held, by active-set Newton on a banded symmetric system.
fn line_solve(
    crosses: &[Cross],
    bounds: &[(f32, f32)],
    locked: &[bool],
    ring: bool,
    s: &mut [f32],
) {
    let n = crosses.len();
    let ring = ring && n >= 3;
    let mut rows: Vec<Row> = Vec::new();
    if n >= 3 {
        if ring {
            for i in 0..n {
                let (a, b, c) = ((i + n - 1) % n, i, (i + 1) % n);
                let h = 0.5 * (spacing(crosses, a, b) + spacing(crosses, b, c));
                let w = 1.0 / h;
                rows.push(Row {
                    idx: vec![a, b, c],
                    coeff: vec![w, -2.0 * w, w],
                });
            }
        } else {
            for i in 1..n - 1 {
                let h = 0.5 * (spacing(crosses, i, i - 1) + spacing(crosses, i, i + 1));
                let w = 1.0 / h;
                rows.push(Row {
                    idx: vec![i - 1, i, i + 1],
                    coeff: vec![w, -2.0 * w, w],
                });
            }
        }
    }
    let lw = libm::sqrtf(LAMBDA);
    for i in 0..n {
        let j = i + 1;
        let pair = if j < n {
            Some((i, j))
        } else if ring {
            Some((i, 0))
        } else {
            None
        };
        if let Some((a, b)) = pair {
            let w = lw / spacing(crosses, a, b);
            rows.push(Row {
                idx: vec![a, b],
                coeff: vec![-w, w],
            });
        }
    }
    // Normal equations H s = -c, with symmetric banded H (cyclic within 2 for a ring).
    let basis: Vec<([f32; 2], [f32; 2])> = crosses
        .iter()
        .map(|c| {
            let (a, v) = anchor(c);
            ([a[0], a[2]], [v[0], v[2]])
        })
        .collect();
    let mut h = vec![[0.0f64; 3]; n]; // h[i][0] H(i,i), [1] H(i,i-1), [2] H(i,i-2)
    let mut wrap = [[0.0f64; 4]; 4]; // cyclic pairs among {0,1,n-2,n-1}
    let mut cterm = vec![0.0f64; n];
    let add_h = |j: usize, l: usize, val: f64, h: &mut Vec<[f64; 3]>, wrap: &mut [[f64; 4]; 4]| {
        let (hi, lo) = if j >= l { (j, l) } else { (l, j) };
        let d = hi - lo;
        if d <= 2 {
            h[hi][d] += val;
        } else if ring && n >= 4 {
            // only pairs across the start line reach here, at cyclic distance 1 or 2
            let map = |x: usize| -> usize {
                if x == 0 {
                    0
                } else if x == 1 {
                    1
                } else if x + 2 == n {
                    2
                } else {
                    3
                }
            };
            let a = map(hi);
            let b = map(lo);
            wrap[a][b] += val;
            if a != b {
                wrap[b][a] += val;
            }
        }
    };
    for row in &rows {
        let mut bx = 0.0f64;
        let mut bz = 0.0f64;
        for (m, &j) in row.idx.iter().enumerate() {
            let cj = row.coeff[m] as f64;
            bx += cj * basis[j].0[0] as f64;
            bz += cj * basis[j].0[1] as f64;
        }
        for (m, &j) in row.idx.iter().enumerate() {
            let cj = row.coeff[m] as f64;
            cterm[j] += cj * (basis[j].1[0] as f64 * bx + basis[j].1[1] as f64 * bz);
            for (k, &l) in row.idx.iter().enumerate() {
                let ck = row.coeff[k] as f64;
                let val = cj
                    * ck
                    * (basis[j].1[0] as f64 * basis[l].1[0] as f64
                        + basis[j].1[1] as f64 * basis[l].1[1] as f64);
                if j <= l {
                    add_h(j, l, val, &mut h, &mut wrap);
                }
            }
        }
    }
    for row in &mut h {
        row[0] += 1e-7;
    }
    for i in 0..n {
        let target = 0.5 * (bounds[i].0 + bounds[i].1);
        h[i][0] += CENTRE_PULL as f64;
        cterm[i] -= CENTRE_PULL as f64 * target as f64;
    }
    let ring_n = ring && n >= 4;
    let mut active = locked.to_vec();
    for _ in 0..ROUNDS {
        // gradient H s + c
        let mut grad = cterm.clone();
        for i in 0..n {
            let mut sum = grad[i];
            sum += h[i][0] * s[i] as f64;
            for d in 1..=2usize {
                if i >= d {
                    sum += h[i][d] * s[i - d] as f64;
                } else if ring_n {
                    let j = n - (d - i);
                    sum += wrap[border_map(i, n)][border_map(j, n)] * s[j] as f64;
                }
                let j = i + d;
                if j < n {
                    sum += h[j][d] * s[j] as f64;
                } else if ring_n {
                    let jw = j - n;
                    sum += wrap[border_map(i, n)][border_map(jw, n)] * s[jw] as f64;
                }
            }
            grad[i] = sum;
        }
        let mut next_active = locked.to_vec();
        for i in 0..n {
            if locked[i] {
                continue;
            }
            let at_low = s[i] <= bounds[i].0 && grad[i] > 0.0;
            let at_high = s[i] >= bounds[i].1 && grad[i] < 0.0;
            if at_low || at_high {
                next_active[i] = true;
            }
        }
        let active_changed = next_active != active;
        active = next_active;
        // RHS for free rows: -c - H_{i,k} s_k (known: active)
        let mut rhs = vec![0.0f64; n];
        for i in 0..n {
            if active[i] {
                continue;
            }
            let mut v = -cterm[i];
            for (j, hv) in neighbors(i, n, ring_n, &h, &wrap) {
                if active[j] {
                    v -= hv * s[j] as f64;
                }
            }
            rhs[i] = v;
        }
        // Free variables; for a ring the border free indices are eliminated densely around a banded interior.
        let mut border: Vec<usize> = Vec::new();
        if ring_n {
            for &b in &[0usize, 1, n - 2, n - 1] {
                if !active[b] && !border.contains(&b) {
                    border.push(b);
                }
            }
        }
        let mut solve_mask = active.clone();
        for &b in &border {
            solve_mask[b] = true;
        }
        let x0 = band_solve(n, &h, &solve_mask, &rhs);
        let mut x = x0.clone();
        if !border.is_empty() {
            let m = border.len();
            let mut cols: Vec<Vec<f64>> = Vec::with_capacity(m);
            let mut vecs: Vec<Vec<(usize, f64)>> = Vec::with_capacity(m);
            for &b in &border {
                let mut v = vec![0.0f64; n];
                let mut entries = Vec::new();
                for (j, hv) in neighbors(b, n, ring_n, &h, &wrap) {
                    if !solve_mask[j] {
                        v[j] = hv;
                        entries.push((j, hv));
                    }
                }
                vecs.push(entries);
                cols.push(band_solve(n, &h, &solve_mask, &v));
            }
            let mut schur = vec![vec![0.0f64; m]; m];
            let mut brhs = vec![0.0f64; m];
            for a in 0..m {
                let ba = border[a];
                brhs[a] = rhs[ba];
                for (j, hv) in &vecs[a] {
                    brhs[a] -= hv * x0[*j];
                }
                for c in 0..m {
                    let bc = border[c];
                    let mut val = get_h(ba, bc, n, ring_n, &h, &wrap);
                    for (j, hv) in &vecs[a] {
                        val -= hv * cols[c][*j];
                    }
                    schur[a][c] = val;
                }
            }
            let xb = dense_solve(&mut schur, &mut brhs);
            for a in 0..m {
                x[border[a]] = xb[a];
                for j in 0..n {
                    if !solve_mask[j] {
                        x[j] -= xb[a] * cols[a][j];
                    }
                }
            }
        }
        let mut max_step = 0.0f32;
        let mut clamped = false;
        for i in 0..n {
            if active[i] {
                continue;
            }
            let ns = (x[i] as f32).clamp(bounds[i].0, bounds[i].1);
            if (ns - x[i] as f32).abs() > 1e-6 {
                clamped = true;
            }
            max_step = max_step.max((ns - s[i]).abs());
            s[i] = ns;
        }
        if !active_changed && !clamped && max_step < 1e-6 {
            break;
        }
    }
}

/// Map an index near the start line to the 4-entry border block.
fn border_map(i: usize, n: usize) -> usize {
    if i == 0 {
        0
    } else if i == 1 {
        1
    } else if i + 2 == n {
        2
    } else {
        3
    }
}

/// Neighbors of `i` with nonzero H entries, cyclic within 2 when ring.
fn neighbors(
    i: usize,
    n: usize,
    ring: bool,
    h: &[[f64; 3]],
    wrap: &[[f64; 4]; 4],
) -> Vec<(usize, f64)> {
    let mut out = Vec::with_capacity(4);
    for d in 1..=2usize {
        if i >= d {
            let j = i - d;
            if h[i][d] != 0.0 {
                out.push((j, h[i][d]));
            }
        } else if ring {
            let j = n - (d - i);
            let v = wrap[border_map(i, n)][border_map(j, n)];
            if v != 0.0 {
                out.push((j, v));
            }
        }
        let j = i + d;
        if j < n {
            if h[j][d] != 0.0 {
                out.push((j, h[j][d]));
            }
        } else if ring {
            let jw = j - n;
            let v = wrap[border_map(i, n)][border_map(jw, n)];
            if v != 0.0 {
                out.push((jw, v));
            }
        }
    }
    out
}

fn get_h(i: usize, j: usize, n: usize, ring: bool, h: &[[f64; 3]], wrap: &[[f64; 4]; 4]) -> f64 {
    let (hi, lo) = if i >= j { (i, j) } else { (j, i) };
    let d = hi - lo;
    if d <= 2 {
        h[hi][d]
    } else if ring && n >= 4 {
        wrap[border_map(hi, n)][border_map(lo, n)]
    } else {
        0.0
    }
}

/// Solve on the free rows (`!mask[i]`) of the banded symmetric matrix, zero on masked rows.
fn band_solve(n: usize, h: &[[f64; 3]], mask: &[bool], rhs: &[f64]) -> Vec<f64> {
    let mut l0 = vec![0.0f64; n];
    let mut l1 = vec![0.0f64; n];
    let mut l2 = vec![0.0f64; n];
    let mut y = vec![0.0f64; n];
    let mut x = vec![0.0f64; n];
    for i in 0..n {
        if mask[i] {
            l0[i] = 1.0;
            continue;
        }
        let has1 = i >= 1 && !mask[i - 1];
        let has2 = i >= 2 && !mask[i - 2];
        if has2 {
            l2[i] = h[i][2] / l0[i - 2];
        }
        if has1 {
            let d1 = h[i][1] - if has2 { l2[i] * l1[i - 1] } else { 0.0 };
            l1[i] = d1 / l0[i - 1];
        }
        let mut d0 = h[i][0] - l1[i] * l1[i] - l2[i] * l2[i];
        if d0 < 1e-12 {
            d0 = 1e-12;
        }
        l0[i] = libm::sqrt(d0);
    }
    for i in 0..n {
        if mask[i] {
            continue;
        }
        let mut v = rhs[i];
        if i >= 1 && !mask[i - 1] {
            v -= l1[i] * y[i - 1];
        }
        if i >= 2 && !mask[i - 2] {
            v -= l2[i] * y[i - 2];
        }
        y[i] = v / l0[i];
    }
    for i in (0..n).rev() {
        if mask[i] {
            continue;
        }
        let mut v = y[i];
        if i + 1 < n && !mask[i + 1] {
            v -= l1[i + 1] * x[i + 1];
        }
        if i + 2 < n && !mask[i + 2] {
            v -= l2[i + 2] * x[i + 2];
        }
        x[i] = v / l0[i];
    }
    x
}

/// Small dense symmetric system by Gaussian elimination without row scaling.
fn dense_solve(a: &mut [Vec<f64>], b: &mut [f64]) -> Vec<f64> {
    let m = b.len();
    for c in 0..m {
        let mut p = c;
        for r in c + 1..m {
            if a[r][c].abs() > a[p][c].abs() {
                p = r;
            }
        }
        if p != c {
            a.swap(c, p);
            b.swap(c, p);
        }
        let pv = a[c][c];
        if pv.abs() < 1e-18 {
            continue;
        }
        for r in c + 1..m {
            let f = a[r][c] / pv;
            if f == 0.0 {
                continue;
            }
            for k in c..m {
                a[r][k] -= f * a[c][k];
            }
            b[r] -= f * b[c];
        }
    }
    let mut x = vec![0.0f64; m];
    for i in (0..m).rev() {
        if a[i][i].abs() < 1e-18 {
            continue;
        }
        let mut sum = b[i];
        for k in i + 1..m {
            sum -= a[i][k] * x[k];
        }
        x[i] = sum / a[i][i];
    }
    x
}

fn radii(places: &[Point], ring: bool) -> Vec<f32> {
    let n = places.len();
    let mut out = vec![f32::INFINITY; n];
    if n < 3 {
        return out;
    }
    for (i, slot) in out.iter_mut().enumerate().take(n) {
        let (a, b, c) = if ring {
            ((i + n - 1) % n, i, (i + 1) % n)
        } else if i == 0 {
            (0, 1, 2)
        } else if i == n - 1 {
            (n - 3, n - 2, n - 1)
        } else {
            (i - 1, i, i + 1)
        };
        if !finite_point(&places[a]) || !finite_point(&places[b]) || !finite_point(&places[c]) {
            continue;
        }
        let ux = places[b][0] - places[a][0];
        let uz = places[b][2] - places[a][2];
        let vx = places[c][0] - places[b][0];
        let vz = places[c][2] - places[b][2];
        let wx = places[c][0] - places[a][0];
        let wz = places[c][2] - places[a][2];
        let lu = libm::hypotf(ux, uz);
        let lv = libm::hypotf(vx, vz);
        let lw = libm::hypotf(wx, wz);
        if lu < 1e-4 || lv < 1e-4 || lw < 1e-4 {
            continue;
        }
        let cross = ux * vz - uz * vx;
        if cross.abs() <= 1e-6 * lu * lv {
            continue;
        }
        *slot = -lu * lv * lw / (2.0 * cross);
    }
    out
}

fn speeds(places: &[Point], radii: &[f32], ring: bool, grip: &Grip) -> Vec<f32> {
    let n = places.len();
    let top = if grip.top.is_finite() && grip.top > 0.0 {
        grip.top
    } else {
        0.0
    };
    let side = if grip.sideways.is_finite() && grip.sideways > 0.0 {
        grip.sideways
    } else {
        0.0
    };
    let brake = if grip.brake.is_finite() && grip.brake >= 0.0 {
        grip.brake
    } else {
        0.0
    };
    let drive = if grip.drive.is_finite() && grip.drive >= 0.0 {
        grip.drive
    } else {
        0.0
    };
    let g = 9.81f32;
    let mut lim = vec![0.0f32; n];
    for i in 0..n {
        let r = radii[i];
        lim[i] = if r.is_infinite() || !r.is_finite() || r == 0.0 {
            top
        } else {
            libm::sqrtf(side * r.abs()).min(top)
        };
    }
    if n < 2 {
        return lim;
    }
    let mut ds = vec![0.0f32; n];
    let mut slope = vec![0.0f32; n];
    for i in 0..n {
        let j = i + 1;
        let (a, b) = if j < n {
            (i, j)
        } else if ring {
            (i, 0)
        } else {
            break;
        };
        if !finite_point(&places[a]) || !finite_point(&places[b]) {
            ds[i] = 1e-6;
            slope[i] = 0.0;
            continue;
        }
        let dx = places[b][0] - places[a][0];
        let dz = places[b][2] - places[a][2];
        let d = libm::hypotf(dx, dz).max(1e-6);
        ds[i] = d;
        slope[i] = (places[b][1] - places[a][1]) / d;
    }
    let mut v = lim.clone();
    if ring {
        for _ in 0..64 {
            let mut change = 0.0f32;
            for i in 0..n {
                let j = (i + 1) % n;
                let a = (drive - g * slope[i]).max(0.0);
                let vn = libm::sqrtf(v[i] * v[i] + 2.0 * a * ds[i]).min(lim[j]);
                if vn < v[j] {
                    change = change.max(v[j] - vn);
                    v[j] = vn;
                }
            }
            for i in (0..n).rev() {
                let j = (i + 1) % n;
                let b = (brake + g * slope[i]).max(0.0);
                let vp = libm::sqrtf(v[j] * v[j] + 2.0 * b * ds[i]).min(lim[i]);
                if vp < v[i] {
                    change = change.max(v[i] - vp);
                    v[i] = vp;
                }
            }
            if change < 1e-4 {
                break;
            }
        }
    } else {
        for i in 0..n - 1 {
            let a = (drive - g * slope[i]).max(0.0);
            let vn = libm::sqrtf(v[i] * v[i] + 2.0 * a * ds[i]).min(lim[i + 1]);
            v[i + 1] = vn;
        }
        for i in (0..n - 1).rev() {
            let b = (brake + g * slope[i]).max(0.0);
            let vp = libm::sqrtf(v[i + 1] * v[i + 1] + 2.0 * b * ds[i]).min(lim[i]);
            v[i] = vp;
        }
    }
    v
}
