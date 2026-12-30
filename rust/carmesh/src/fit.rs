//! Fit a car model into finished space: real length, +Y up, +Z forward, origin on the ground
//! in the middle between the four wheels. Works for models turned about any axis and for
//! wheels split into several parts (rim, tyre, brake disc ...; the brake caliper is not a
//! spinning wheel part). The result is a [`Fit`] transform (scale, turn, move) — the GLB
//! itself is not changed. Also guesses the four wheels.

use std::collections::HashMap;

use serde::{Deserialize, Serialize};

use crate::model::{Model, bounds, weld_eps};

/// Length in metres used when the caller gives none.
pub const DEFAULT_LENGTH_M: f32 = 4.5;

/// What the author (or the Studio) wishes for the fit: the real length of the car.
#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct FitWish {
    #[serde(default = "default_length")]
    pub length: f32,
}

fn default_length() -> f32 {
    DEFAULT_LENGTH_M
}

impl Default for FitWish {
    fn default() -> Self {
        Self { length: DEFAULT_LENGTH_M }
    }
}

/// Transform from the model's own space to the finished space:
/// `finished = Rz(turn[2]) * Ry(turn[1]) * Rx(turn[0]) * (scale * p) + move`.
/// `turn` is in degrees, `move` in metres.
#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct Fit {
    pub scale: f32,
    pub turn: [f32; 3],
    #[serde(rename = "move")]
    pub r#move: [f32; 3],
}

impl Default for Fit {
    fn default() -> Self {
        // Identity: the GLB is already in finished space.
        Self { scale: 1.0, turn: [0.0, 0.0, 0.0], r#move: [0.0, 0.0, 0.0] }
    }
}

impl Fit {
    /// Apply this transform to a point exactly as the Studio's view and build do.
    pub fn apply_point(&self, p: [f32; 3]) -> [f32; 3] {
        let s = if self.scale.is_finite() { self.scale as f64 } else { 1.0 };
        let mut x = p[0] as f64 * s;
        let mut y = p[1] as f64 * s;
        let mut z = p[2] as f64 * s;
        let rx = (self.turn[0] as f64).to_radians();
        let ry = (self.turn[1] as f64).to_radians();
        let rz = (self.turn[2] as f64).to_radians();
        let (sx, cx) = rx.sin_cos();
        let ny = y * cx - z * sx;
        let nz = y * sx + z * cx;
        y = ny;
        z = nz;
        let (sy, cy) = ry.sin_cos();
        let nx = x * cy + z * sy;
        let nz = -x * sy + z * cy;
        x = nx;
        z = nz;
        let (sz, cz) = rz.sin_cos();
        let nx = x * cz - y * sz;
        let ny = x * sz + y * cz;
        x = nx;
        y = ny;
        [
            (x + self.r#move[0] as f64) as f32,
            (y + self.r#move[1] as f64) as f32,
            (z + self.r#move[2] as f64) as f32,
        ]
    }
}

/// One guessed wheel in finished space.
#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct Wheel {
    pub centre: [f32; 3],
    pub radius: f32,
    pub width: f32,
    /// Node names of the source GLB that make up this wheel (tyre, rim, brake disc ...;
    /// stationary parts such as the brake caliper are left out).
    pub parts: Vec<String>,
}

/// The four guessed wheels, in finished space (+X is the car's left).
#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct Wheels {
    pub fl: Wheel,
    pub fr: Wheel,
    pub rl: Wheel,
    pub rr: Wheel,
    /// How sure the guess is, 0..=1.
    pub confidence: f32,
}

// ----------------------------- names -----------------------------

pub(crate) fn tokens(name: &str) -> Vec<String> {
    let mut out = Vec::new();
    let mut cur = String::new();
    let mut prev_lower = false;
    for ch in name.chars() {
        if ch.is_alphanumeric() {
            if ch.is_uppercase() && prev_lower && !cur.is_empty() {
                out.push(cur.to_lowercase());
                cur.clear();
            }
            cur.push(ch);
            prev_lower = ch.is_lowercase() || ch.is_ascii_digit();
        } else if !cur.is_empty() {
            out.push(cur.to_lowercase());
            cur.clear();
            prev_lower = false;
        } else {
            prev_lower = false;
        }
    }
    if !cur.is_empty() {
        out.push(cur.to_lowercase());
    }
    out
}

/// `(is_wheel_name, front?, left?)` from a node name.
pub(crate) fn wheel_name_hints(name: &str) -> (bool, Option<bool>, Option<bool>) {
    let lowered = name.to_lowercase();
    if lowered.contains("steering") || lowered.contains("spare") {
        return (false, None, None);
    }
    let toks = tokens(name);
    let mut hinted = false;
    let mut front = None;
    let mut left = None;
    for t in &toks {
        match t.as_str() {
            "wheel" | "wheels" | "tire" | "tires" | "tyre" | "tyres" | "rim" | "rims" | "rubber"
            | "hub" | "hubs" => hinted = true,
            "front" | "fore" => front = Some(true),
            "rear" | "back" | "aft" => front = Some(false),
            "fl" => {
                front = Some(true);
                left = Some(true);
            }
            "fr" => {
                front = Some(true);
                left = Some(false);
            }
            "rl" => {
                front = Some(false);
                left = Some(true);
            }
            "rr" => {
                front = Some(false);
                left = Some(false);
            }
            "left" => left = Some(true),
            "right" => left = Some(false),
            "l" => {
                if left.is_none() {
                    left = Some(true);
                }
            }
            "r" => {
                if left.is_none() {
                    left = Some(false);
                }
            }
            _ => {}
        }
    }
    if !hinted && (lowered.contains("wheel") || lowered.contains("tire") || lowered.contains("tyre")) {
        hinted = true;
    }
    (hinted, front, left)
}

/// Parts inside a wheel assembly that must not be part of the spinning wheel (brake caliper
/// pad, axle shaft).
fn is_wheel_excluded(name: &str) -> bool {
    let toks = tokens(name);
    for t in &toks {
        match t.as_str() {
            "caliper" | "calipers" | "pad" | "pads" | "axle" | "axles" => return true,
            _ => {}
        }
    }
    let lowered = name.to_lowercase();
    lowered.contains("caliper")
}

// ----------------------------- linear algebra -----------------------------

fn dotf(a: [f64; 3], b: [f64; 3]) -> f64 {
    a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
}

fn crossf(a: [f64; 3], b: [f64; 3]) -> [f64; 3] {
    [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
}

fn normf(a: [f64; 3]) -> f64 {
    dotf(a, a).sqrt()
}

fn normalize(a: [f64; 3]) -> Option<[f64; 3]> {
    let l = normf(a);
    if l.is_finite() && l > 1e-30 {
        Some([a[0] / l, a[1] / l, a[2] / l])
    } else {
        None
    }
}

fn canonical_sign(v: [f64; 3]) -> [f64; 3] {
    let mut idx = 0;
    for i in 1..3 {
        if v[i].abs() > v[idx].abs() {
            idx = i;
        }
    }
    if v[idx] < 0.0 {
        [-v[0], -v[1], -v[2]]
    } else {
        v
    }
}

/// Jacobi eigendecomposition of a symmetric 3x3 matrix. Returns eigenvalues ascending and
/// orthonormal eigenvectors (columns of `vecs`).
fn jacobi3(mut a: [[f64; 3]; 3]) -> ([f64; 3], [[f64; 3]; 3]) {
    let mut v = [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]];
    for _ in 0..32 {
        let mut p = 0usize;
        let mut q = 1usize;
        let mut max = a[0][1].abs();
        for (i, j) in [(0usize, 2usize), (1usize, 2usize)] {
            if a[i][j].abs() > max {
                max = a[i][j].abs();
                p = i;
                q = j;
            }
        }
        let scale = a[0][0].abs() + a[1][1].abs() + a[2][2].abs() + 1e-300;
        if max <= 1e-15 * scale {
            break;
        }
        let theta = (a[q][q] - a[p][p]) / (2.0 * a[p][q]);
        let t = if theta >= 0.0 {
            1.0 / (theta + (theta * theta + 1.0).sqrt())
        } else {
            -1.0 / (-theta + (theta * theta + 1.0).sqrt())
        };
        let c = 1.0 / (t * t + 1.0).sqrt();
        let s = t * c;
        let app = a[p][p];
        let aqq = a[q][q];
        let apq = a[p][q];
        a[p][p] = c * c * app - 2.0 * s * c * apq + s * s * aqq;
        a[q][q] = s * s * app + 2.0 * s * c * apq + c * c * aqq;
        a[p][q] = 0.0;
        a[q][p] = 0.0;
        for k in 0..3 {
            if k != p && k != q {
                let akp = a[k][p];
                let akq = a[k][q];
                a[k][p] = c * akp - s * akq;
                a[p][k] = a[k][p];
                a[k][q] = s * akp + c * akq;
                a[q][k] = a[k][q];
            }
        }
        for k in 0..3 {
            let vkp = v[k][p];
            let vkq = v[k][q];
            v[k][p] = c * vkp - s * vkq;
            v[k][q] = s * vkp + c * vkq;
        }
    }
    let mut vals = [a[0][0], a[1][1], a[2][2]];
    let mut vecs = [
        [v[0][0], v[1][0], v[2][0]],
        [v[0][1], v[1][1], v[2][1]],
        [v[0][2], v[1][2], v[2][2]],
    ];
    // Sort ascending by eigenvalue.
    let mut order = [0usize, 1, 2];
    order.sort_by(|&i, &j| vals[i].total_cmp(&vals[j]));
    let sorted_vals = [vals[order[0]], vals[order[1]], vals[order[2]]];
    let sorted_vecs = [vecs[order[0]], vecs[order[1]], vecs[order[2]]];
    vals = sorted_vals;
    vecs = sorted_vecs;
    (vals, vecs)
}

// ----------------------------- wheel guessing -----------------------------

#[derive(Debug, Clone)]
pub(crate) struct WheelCandidate {
    pub part_idx: usize,
    pub center: [f32; 3],
    /// The wheel's axle direction (unit vector in model space).
    pub axis: [f32; 3],
    pub radius: f32,
    pub width: f32,
    pub score: f32,
    pub hinted: bool,
    pub front: Option<bool>,
    pub left: Option<bool>,
    pub parts: Vec<String>,
}

pub(crate) struct RawWheel {
    pub centre: [f32; 3],
    pub radius: f32,
    pub width: f32,
    pub parts: Vec<String>,
}

pub(crate) struct RawWheels {
    pub wheels: [RawWheel; 4],
    pub confidence: f32,
}

struct CompStats {
    center: [f32; 3],
    axis: [f32; 3],
    radius: f32,
    width: f32,
    ratio: f32,
    spectral_sym: f32,
    mid_large: f32,
    thin_large: f32,
}

/// Fit a wheel-like frame to a connected piece: PCA gives the axle for a piece turned any
/// way, and a projected-width fallback works even for steered wheels.
fn comp_stats(part: &crate::model::Part, comp: &[u32], eps: f32) -> Option<CompStats> {
    // Unique finite points of the piece.
    let mut seen: HashMap<[i64; 3], [f32; 3]> = HashMap::new();
    let mut pts: Vec<[f32; 3]> = Vec::new();
    let mut tris: Vec<([f32; 3], [f32; 3], [f32; 3])> = Vec::new();
    for &ti in comp {
        let Some(t) = part.triangles.get(ti as usize) else { continue };
        let (Some(p0), Some(p1), Some(p2)) = (
            part.positions.get(t.v[0] as usize),
            part.positions.get(t.v[1] as usize),
            part.positions.get(t.v[2] as usize),
        ) else {
            continue;
        };
        if !p0.iter().chain(p1.iter()).chain(p2.iter()).all(|c| c.is_finite()) {
            continue;
        }
        tris.push((*p0, *p1, *p2));
        for p in [p0, p1, p2] {
            let k = crate::model::qpos(*p, eps);
            if !seen.contains_key(&k) {
                seen.insert(k, *p);
                pts.push(*p);
            }
        }
    }
    if pts.len() < 4 {
        return None;
    }
    let n = pts.len() as f64;
    let mut mean = [0.0f64; 3];
    for p in &pts {
        for a in 0..3 {
            mean[a] += p[a] as f64;
        }
    }
    for a in &mut mean {
        *a /= n;
    }
    let mut cov = [[0.0f64; 3]; 3];
    for p in &pts {
        let d = [p[0] as f64 - mean[0], p[1] as f64 - mean[1], p[2] as f64 - mean[2]];
        for i in 0..3 {
            for j in 0..3 {
                cov[i][j] += d[i] * d[j];
            }
        }
    }
    for row in &mut cov {
        for x in row.iter_mut() {
            *x /= n;
        }
    }
    let (vals, vecs) = jacobi3(cov);
    if !vals.iter().all(|v| v.is_finite()) || vals[0..3].iter().any(|v| *v < -1e-9) {
        return None;
    }
    if vals[2] <= 1e-24 {
        return None;
    }
    let axis = canonical_sign(vecs[0]);
    let e1 = vecs[1];
    let e2 = vecs[2];
    // Project the points onto the eigenframe and take extents.
    let mut mn = [f64::INFINITY; 3];
    let mut mx = [f64::NEG_INFINITY; 3];
    for p in &pts {
        let q = [p[0] as f64, p[1] as f64, p[2] as f64];
        for (a, e) in [axis, e1, e2].iter().enumerate() {
            let t = dotf(q, *e);
            mn[a] = mn[a].min(t);
            mx[a] = mx[a].max(t);
        }
    }
    if !mn.iter().chain(mx.iter()).all(|v| v.is_finite()) {
        return None;
    }
    let ext = [mx[0] - mn[0], mx[1] - mn[1], mx[2] - mn[2]];
    if !(ext[0] > 0.0 && ext[1] > 0.0 && ext[2] > 0.0) {
        return None;
    }
    let large = ext[1].max(ext[2]);
    let mid = ext[1].min(ext[2]);
    let thin = ext[0];
    // Projected cross-section area against the bounding rectangle (cylinder ~0.785, box 1.0).
    let mut sum = 0.0f64;
    for (p0, p1, p2) in &tris {
        let u = [p1[0] as f64 - p0[0] as f64, p1[1] as f64 - p0[1] as f64, p1[2] as f64 - p0[2] as f64];
        let v = [p2[0] as f64 - p0[0] as f64, p2[1] as f64 - p0[1] as f64, p2[2] as f64 - p0[2] as f64];
        let c = crossf(u, v);
        sum += (0.5 * dotf(c, axis)).abs();
    }
    let cross_section = 0.5 * sum;
    let bbox_area = ext[1] * ext[2];
    if !(bbox_area > 0.0) {
        return None;
    }
    let ratio = cross_section / bbox_area;
    // Centre and radius in the plane perpendicular to the axle.
    let mut c = [
        axis[0] * (mn[0] + mx[0]) * 0.5 + e1[0] * (mn[1] + mx[1]) * 0.5 + e2[0] * (mn[2] + mx[2]) * 0.5,
        axis[1] * (mn[0] + mx[0]) * 0.5 + e1[1] * (mn[1] + mx[1]) * 0.5 + e2[1] * (mn[2] + mx[2]) * 0.5,
        axis[2] * (mn[0] + mx[0]) * 0.5 + e1[2] * (mn[1] + mx[1]) * 0.5 + e2[2] * (mn[2] + mx[2]) * 0.5,
    ];
    let mut rmax = 0.0f64;
    for p in &pts {
        let d = [p[0] as f64 - c[0], p[1] as f64 - c[1], p[2] as f64 - c[2]];
        let r = (dotf(d, e1).powi(2) + dotf(d, e2).powi(2)).sqrt();
        rmax = rmax.max(r);
    }
    if !(rmax > 0.0) {
        return None;
    }
    // Refine the radial centre with the average of the outer ring of points.
    let mut su = 0.0f64;
    let mut sv = 0.0f64;
    let mut cnt = 0usize;
    for p in &pts {
        let d = [p[0] as f64 - c[0], p[1] as f64 - c[1], p[2] as f64 - c[2]];
        let u = dotf(d, e1);
        let v = dotf(d, e2);
        let r = (u * u + v * v).sqrt();
        if r >= 0.55 * rmax {
            su += u;
            sv += v;
            cnt += 1;
        }
    }
    if cnt > 0 {
        let mu = su / cnt as f64;
        let mv = sv / cnt as f64;
        for k in 0..3 {
            c[k] += e1[k] * mu + e2[k] * mv;
        }
    }
    let mut rsum = 0.0f64;
    let mut rcount = 0usize;
    for p in &pts {
        let d = [p[0] as f64 - c[0], p[1] as f64 - c[1], p[2] as f64 - c[2]];
        let r = (dotf(d, e1).powi(2) + dotf(d, e2).powi(2)).sqrt();
        if r >= 0.55 * rmax {
            rsum += r;
            rcount += 1;
        }
    }
    let radius = if rcount > 0 { rsum / rcount as f64 } else { rmax };
    if !(radius > 0.0) || !radius.is_finite() {
        return None;
    }
    let spectral_sym = (vals[1] / vals[2]).max(0.0).sqrt();
    Some(CompStats {
        center: [c[0] as f32, c[1] as f32, c[2] as f32],
        axis: [axis[0] as f32, axis[1] as f32, axis[2] as f32],
        radius: radius as f32,
        width: thin as f32,
        ratio: ratio as f32,
        spectral_sym: spectral_sym as f32,
        mid_large: (mid / large) as f32,
        thin_large: (thin / large) as f32,
    })
}

fn make_candidate(part_idx: usize, part: &crate::model::Part, comp: &[u32], eps: f32) -> Option<WheelCandidate> {
    if is_wheel_excluded(&part.name) {
        return None;
    }
    let (hinted, front, left) = wheel_name_hints(&part.name);
    let st = comp_stats(part, comp, eps)?;
    if st.mid_large < 0.7
        || st.thin_large > 0.85
        || st.thin_large <= 0.0
        || st.spectral_sym < 0.7
        || !(0.35..=0.93).contains(&st.ratio)
    {
        return None;
    }
    let round = (1.0 - (st.ratio - 0.785).abs() / 0.35).clamp(0.0, 1.0) as f32;
    let sym = st.mid_large.min(st.spectral_sym).clamp(0.0, 1.0) as f32;
    let score = 0.55 * round + 0.25 * sym + if hinted { 0.20 } else { 0.0 };
    Some(WheelCandidate {
        part_idx,
        center: st.center,
        axis: st.axis,
        radius: st.radius,
        width: st.width,
        score,
        hinted,
        front,
        left,
        parts: if part.name.is_empty() { Vec::new() } else { vec![part.name.clone()] },
    })
}

/// Round connected pieces that could be wheels, and the number of connected pieces per part.
pub(crate) fn analyze_wheels(model: &Model) -> (Vec<WheelCandidate>, Vec<usize>) {
    let eps = weld_eps(model);
    // A road wheel is a plain fraction of the whole car; tiny washers, wiper pins and
    // buttons are round too and must not win the guess.
    let min_radius = (crate::model::model_scale(model) * 0.02).max(eps * 10.0);
    let mut out = Vec::new();
    let mut comp_counts = Vec::with_capacity(model.parts.len());
    for (pi, part) in model.parts.iter().enumerate() {
        let comps = crate::split::components_of_part(part, eps);
        comp_counts.push(comps.len());
        for comp in comps.iter() {
            if let Some(c) = make_candidate(pi, part, comp, eps) {
                if c.radius >= min_radius {
                    out.push(c);
                }
            }
        }
    }
    (out, comp_counts)
}

fn dist(a: [f32; 3], b: [f32; 3]) -> f32 {
    let dx = a[0] as f64 - b[0] as f64;
    let dy = a[1] as f64 - b[1] as f64;
    let dz = a[2] as f64 - b[2] as f64;
    (dx * dx + dy * dy + dz * dz).sqrt() as f32
}

fn merge_concentric(cands: Vec<WheelCandidate>) -> Vec<WheelCandidate> {
    let mut merged: Vec<WheelCandidate> = Vec::new();
    for mut c in cands {
        let mut found = None;
        for (i, m) in merged.iter().enumerate() {
            let ax = dotf(
                [m.axis[0] as f64, m.axis[1] as f64, m.axis[2] as f64],
                [c.axis[0] as f64, c.axis[1] as f64, c.axis[2] as f64],
            )
            .abs();
            if ax >= 0.85 {
                let r = m.radius.max(c.radius);
                if r > 0.0 && dist(m.center, c.center) <= 0.35 * r {
                    found = Some(i);
                    break;
                }
            }
        }
        if let Some(i) = found {
            let m = &mut merged[i];
            if c.radius > m.radius {
                m.center = c.center;
                m.radius = c.radius;
                m.axis = c.axis;
            }
            m.width = m.width.max(c.width);
            m.score = m.score.max(c.score);
            m.hinted |= c.hinted;
            if m.front.is_none() {
                m.front = c.front;
            }
            if m.left.is_none() {
                m.left = c.left;
            }
            for p in c.parts.drain(..) {
                if !m.parts.contains(&p) {
                    m.parts.push(p);
                }
            }
        } else {
            merged.push(c);
        }
    }
    merged
}

struct Selected {
    ordered: [usize; 4],
    confidence: f32,
}

struct Arrangement {
    ordered: [usize; 4],
    score: f32,
    residual: f32,
    vspread: f32,
    radius_ratio: f32,
    hinted_count: usize,
    dir_hints: bool,
    avg_radius: f32,
}

fn evaluate(cands: &[WheelCandidate], combo: [usize; 4], model_center: [f32; 3]) -> Option<Arrangement> {
    let mut mean = [0.0f64; 3];
    let mut centers = [[0.0f64; 3]; 4];
    for (idx, &i) in combo.iter().enumerate() {
        let c = &cands[i];
        for k in 0..3 {
            centers[idx][k] = c.center[k] as f64;
            mean[k] += centers[idx][k] * 0.25;
        }
    }
    let mut cov = [[0.0f64; 3]; 3];
    for c in &centers {
        let d = [c[0] - mean[0], c[1] - mean[1], c[2] - mean[2]];
        for i in 0..3 {
            for j in 0..3 {
                cov[i][j] += d[i] * d[j] * 0.25;
            }
        }
    }
    let (vals, vecs) = jacobi3(cov);
    if vals[2] <= 1e-20 || vals.iter().any(|v| !v.is_finite()) {
        return None;
    }
    // Normal of the wheel plane becomes up.
    let n = normalize(vecs[0])?;
    let to_body = [
        model_center[0] as f64 - mean[0],
        model_center[1] as f64 - mean[1],
        model_center[2] as f64 - mean[2],
    ];
    let up = if dotf(to_body, n) >= 0.0 { n } else { [-n[0], -n[1], -n[2]] };

    // Radius / width evidence.
    let mut r_min = f32::INFINITY;
    let mut r_max: f32 = 0.0;
    let mut r_sum = 0.0f64;
    let mut hinted_count = 0usize;
    let mut front_hints = 0usize;
    let mut rear_hints = 0usize;
    let mut front_mean = [0.0f64; 3];
    let mut rear_mean = [0.0f64; 3];
    for &i in &combo {
        let c = &cands[i];
        r_min = r_min.min(c.radius);
        r_max = r_max.max(c.radius);
        r_sum += c.radius as f64;
        if c.hinted {
            hinted_count += 1;
        }
        match c.front {
            Some(true) => {
                front_hints += 1;
                for k in 0..3 {
                    front_mean[k] += c.center[k] as f64;
                }
            }
            Some(false) => {
                rear_hints += 1;
                for k in 0..3 {
                    rear_mean[k] += c.center[k] as f64;
                }
            }
            None => {}
        }
    }
    let r_avg = (r_sum * 0.25) as f32;
    if r_avg <= 0.0 || !r_min.is_finite() {
        return None;
    }
    let dir_hints = front_hints == 2 && rear_hints == 2;
    // Forward: hints decide the axis and its sign; else the longer rectangle direction.
    let mut fwd = if dir_hints {
        let mut delta = [
            front_mean[0] / 2.0 - rear_mean[0] / 2.0,
            front_mean[1] / 2.0 - rear_mean[1] / 2.0,
            front_mean[2] / 2.0 - rear_mean[2] / 2.0,
        ];
        let d_up = dotf(delta, up);
        for k in 0..3 {
            delta[k] -= up[k] * d_up;
        }
        normalize(delta)
    } else {
        None
    };
    if fwd.is_none() {
        fwd = Some(canonical_sign(vecs[2]));
    }
    let fwd = fwd?;
    // Re-orthogonalise forward against up.
    let df = dotf(fwd, up);
    let fwd = normalize([fwd[0] - up[0] * df, fwd[1] - up[1] * df, fwd[2] - up[2] * df])?;
    let left = crossf(up, fwd);

    // Project the centres; rectangle arrangement and plane spread.
    let mut fvals = [0.0f64; 4];
    let mut lvals = [0.0f64; 4];
    let mut up_dev = 0.0f64;
    let mut fmin = f64::INFINITY;
    let mut fmax = f64::NEG_INFINITY;
    let mut lmin = f64::INFINITY;
    let mut lmax = f64::NEG_INFINITY;
    for (idx, c) in centers.iter().enumerate() {
        let rel = [c[0] - mean[0], c[1] - mean[1], c[2] - mean[2]];
        fvals[idx] = dotf(rel, fwd);
        lvals[idx] = dotf(rel, left);
        up_dev = up_dev.max(dotf(rel, up).abs());
        fmin = fmin.min(fvals[idx]);
        fmax = fmax.max(fvals[idx]);
        lmin = lmin.min(lvals[idx]);
        lmax = lmax.max(lvals[idx]);
    }
    let fspread = (fmax - fmin) as f32;
    let lspread = (lmax - lmin) as f32;
    let vspread = up_dev as f32;
    if fspread < 0.8 * r_avg || lspread < 0.5 * r_avg {
        return None;
    }
    if vspread > (0.5 * r_avg).max(0.25 * fspread) {
        return None;
    }
    let f_pos = fvals.iter().filter(|v| **v > 0.0).count();
    let l_pos = lvals.iter().filter(|v| **v > 0.0).count();
    if f_pos != 2 || l_pos != 2 {
        // Allow a tiny translation of the mean on uneven rectangles: recheck by midpoint.
        let fmid = (fmin + fmax) * 0.5;
        let lmid = (lmin + lmax) * 0.5;
        let fp = fvals.iter().filter(|v| **v > fmid).count();
        let lp = lvals.iter().filter(|v| **v > lmid).count();
        if fp != 2 || lp != 2 {
            return None;
        }
    }
    let fmid = if f_pos == 2 { 0.0 } else { (fmin + fmax) * 0.5 };
    let lmid = if l_pos == 2 { 0.0 } else { (lmin + lmax) * 0.5 };
    let mut residual = 0.0f64;
    for idx in 0..4 {
        let sf = [fvals[idx], fmid];
        let sl = [lvals[idx], lmid];
        let mut fsum = 0.0;
        let mut fcnt = 0;
        let mut lsum = 0.0;
        let mut lcnt = 0;
        for j in 0..4 {
            if (fvals[j] > fmid) == (sf[0] > fmid) {
                fsum += fvals[j];
                fcnt += 1;
            }
            if (lvals[j] > lmid) == (sl[0] > lmid) {
                lsum += lvals[j];
                lcnt += 1;
            }
        }
        let fgroup = fsum / fcnt.max(1) as f64;
        let lgroup = lsum / lcnt.max(1) as f64;
        let rf = (fvals[idx] - fgroup).abs() / fspread.max(1e-9) as f64;
        let rl = (lvals[idx] - lgroup).abs() / lspread.max(1e-9) as f64;
        residual = residual.max(rf.max(rl));
    }
    if residual > 0.6 {
        return None;
    }
    // Assign the four quadrant slots.
    let mut slots: [Option<usize>; 4] = [None; 4];
    for (idx, &i) in combo.iter().enumerate() {
        let is_front = fvals[idx] > fmid;
        let is_left = lvals[idx] > lmid;
        let slot = match (is_front, is_left) {
            (true, true) => 0,
            (true, false) => 1,
            (false, true) => 2,
            (false, false) => 3,
        };
        if slots[slot].is_some() {
            return None;
        }
        slots[slot] = Some(i);
    }
    let ordered = [slots[0]?, slots[1]?, slots[2]?, slots[3]?];
    let radius_ratio = if r_min > 0.0 { r_max / r_min } else { 99.0 };
    let arr_score = (1.0 - residual as f32 * 1.5).clamp(0.0, 1.0);
    let avg_score = combo.iter().map(|&i| cands[i].score).sum::<f32>() / 4.0;
    let vpen = (vspread / (0.5 * r_avg).max(1e-9)).clamp(0.0, 1.0);
    let rpen = ((radius_ratio - 1.0) / 0.5).clamp(0.0, 1.0);
    let score = 0.5 * avg_score + 0.5 * arr_score - 0.1 * vpen - 0.15 * rpen;
    Some(Arrangement {
        ordered,
        score,
        residual: residual as f32,
        vspread,
        radius_ratio,
        hinted_count,
        dir_hints,
        avg_radius: r_avg,
    })
}

fn confidence_of(arr: &Arrangement) -> f32 {
    let mut conf = 0.20f32;
    conf += 0.20; // every chosen candidate passed the round geometry test
    if arr.radius_ratio <= 1.1 {
        conf += 0.15;
    } else if arr.radius_ratio <= 1.2 {
        conf += 0.07;
    }
    if arr.residual <= 0.15 {
        conf += 0.15;
    } else if arr.residual <= 0.3 {
        conf += 0.07;
    }
    if arr.hinted_count >= 4 {
        conf += 0.15;
    } else if arr.hinted_count >= 2 {
        conf += 0.07;
    }
    if arr.dir_hints {
        conf += 0.05;
    }
    if arr.vspread <= 0.1 * arr.avg_radius {
        conf += 0.05;
    }
    conf.clamp(0.0, 1.0)
}

fn select_four(cands: &[WheelCandidate], model_center: [f32; 3]) -> Option<Selected> {
    if cands.len() < 4 {
        return None;
    }
    let mut order: Vec<usize> = (0..cands.len()).collect();
    order.sort_by(|&a, &b| cands[b].score.total_cmp(&cands[a].score).then(a.cmp(&b)));
    let mut best: Option<Selected> = None;
    let mut best_score = f32::NEG_INFINITY;
    let mut seeds_tried = 0usize;
    for &seed in &order {
        let r0 = cands[seed].radius;
        let mut cluster: Vec<usize> = order
            .iter()
            .copied()
            .filter(|&i| i == seed || (cands[i].radius - r0).abs() <= 0.25 * r0)
            .collect();
        if cluster.len() < 4 || !cluster.contains(&seed) {
            continue;
        }
        if cluster.len() > 12 {
            cluster.truncate(12);
            if !cluster.contains(&seed) {
                continue;
            }
        }
        seeds_tried += 1;
        if seeds_tried > 16 {
            break;
        }
        let m = cluster.len();
        for a in 0..m {
            for b in a + 1..m {
                for c in b + 1..m {
                    for d in c + 1..m {
                        let combo = [cluster[a], cluster[b], cluster[c], cluster[d]];
                        if let Some(arr) = evaluate(cands, combo, model_center) {
                            if arr.score > best_score {
                                best_score = arr.score;
                                best = Some(Selected { ordered: arr.ordered, confidence: confidence_of(&arr) });
                            }
                        }
                    }
                }
            }
        }
    }
    best
}

/// Fallback when geometry is not round enough but names mark the wheels.
fn named_candidates(model: &Model) -> Vec<WheelCandidate> {
    let eps = weld_eps(model);
    let mut out = Vec::new();
    for (pi, part) in model.parts.iter().enumerate() {
        let (hinted, front, left) = wheel_name_hints(&part.name);
        if !hinted || is_wheel_excluded(&part.name) {
            continue;
        }
        let comps = crate::split::components_of_part(part, eps);
        for comp in comps.iter() {
            let Some(st) = comp_stats(part, comp, eps) else { continue };
            out.push(WheelCandidate {
                part_idx: pi,
                center: st.center,
                axis: st.axis,
                radius: st.radius,
                width: st.width,
                score: 0.4,
                hinted: true,
                front,
                left,
                parts: if part.name.is_empty() { Vec::new() } else { vec![part.name.clone()] },
            });
        }
    }
    out
}

fn select_by_hints(cands: &[WheelCandidate]) -> Option<Selected> {
    let mut order: Vec<usize> = (0..cands.len()).collect();
    order.sort_by(|&a, &b| cands[b].score.total_cmp(&cands[a].score).then(a.cmp(&b)));
    let mut slots: [Option<usize>; 4] = [None; 4];
    let mut chosen = 0;
    for i in order {
        let c = &cands[i];
        let (Some(front), Some(left)) = (c.front, c.left) else { continue };
        let slot = match (front, left) {
            (true, true) => 0,
            (true, false) => 1,
            (false, true) => 2,
            (false, false) => 3,
        };
        if slots[slot].is_none() {
            slots[slot] = Some(i);
            chosen += 1;
            if chosen == 4 {
                break;
            }
        }
    }
    if chosen == 4 {
        Some(Selected { ordered: [slots[0]?, slots[1]?, slots[2]?, slots[3]?], confidence: 0.35 })
    } else {
        None
    }
}

fn bounds_center(model: &Model) -> Option<[f32; 3]> {
    bounds(model).map(|(mn, mx)| {
        [
            ((mn[0] as f64 + mx[0] as f64) * 0.5) as f32,
            ((mn[1] as f64 + mx[1] as f64) * 0.5) as f32,
            ((mn[2] as f64 + mx[2] as f64) * 0.5) as f32,
        ]
    })
}

/// Surface-area-weighted centroid of all triangles: the body dwarfs the wheels, so this
/// lies well above the wheel plane in any rotation.
fn model_centroid(model: &Model) -> Option<[f32; 3]> {
    let mut sum = [0.0f64; 3];
    let mut total = 0.0f64;
    for part in &model.parts {
        for t in &part.triangles {
            let (Some(p0), Some(p1), Some(p2)) = (
                part.positions.get(t.v[0] as usize),
                part.positions.get(t.v[1] as usize),
                part.positions.get(t.v[2] as usize),
            ) else {
                continue;
            };
            if !p0.iter().chain(p1.iter()).chain(p2.iter()).all(|c| c.is_finite()) {
                continue;
            }
            let u = [p1[0] as f64 - p0[0] as f64, p1[1] as f64 - p0[1] as f64, p1[2] as f64 - p0[2] as f64];
            let v = [p2[0] as f64 - p0[0] as f64, p2[1] as f64 - p0[1] as f64, p2[2] as f64 - p0[2] as f64];
            let c = crossf(u, v);
            let area = 0.5 * normf(c);
            if !(area > 0.0 && area.is_finite()) {
                continue;
            }
            let cx = (p0[0] as f64 + p1[0] as f64 + p2[0] as f64) / 3.0;
            let cy = (p0[1] as f64 + p1[1] as f64 + p2[1] as f64) / 3.0;
            let cz = (p0[2] as f64 + p1[2] as f64 + p2[2] as f64) / 3.0;
            sum[0] += cx * area;
            sum[1] += cy * area;
            sum[2] += cz * area;
            total += area;
        }
    }
    if total > 0.0 && total.is_finite() {
        Some([(sum[0] / total) as f32, (sum[1] / total) as f32, (sum[2] / total) as f32])
    } else {
        bounds_center(model)
    }
}

pub(crate) fn guess_wheels_raw(model: &Model) -> Option<RawWheels> {
    let model_center = model_centroid(model)?;
    let (cands, _) = analyze_wheels(model);
    let merged = merge_concentric(cands);
    let hinted: Vec<WheelCandidate> = merged.iter().filter(|c| c.hinted).cloned().collect();
    let (selected, pool) = if let Some(s) = select_four(&hinted, model_center) {
        (s, hinted)
    } else if let Some(s) = select_four(&merged, model_center) {
        (s, merged)
    } else {
        let named = merge_concentric(named_candidates(model));
        let sel = select_four(&named, model_center).or_else(|| select_by_hints(&named))?;
        (sel, named)
    };
    let mut wheels: Vec<RawWheel> = Vec::with_capacity(4);
    for &i in &selected.ordered {
        let c = &pool[i];
        wheels.push(RawWheel {
            centre: c.center,
            radius: c.radius,
            width: c.width,
            parts: c.parts.clone(),
        });
    }
    let mut wheels = <[RawWheel; 4]>::try_from(wheels).ok()?;
    // A steered front wheel can look wider in a sloppy box; trust the rear ones when the
    // four widths disagree by more than a third.
    let wmin = wheels.iter().map(|w| w.width).fold(f32::INFINITY, f32::min);
    let wmax = wheels.iter().map(|w| w.width).fold(0.0f32, f32::max);
    if wmin > 0.0 && wmax > wmin * 1.333 {
        let rear = (wheels[2].width + wheels[3].width) * 0.5;
        for w in &mut wheels {
            w.width = rear;
        }
    }
    Some(RawWheels { wheels, confidence: selected.confidence })
}

// ----------------------------- fit -----------------------------

pub(crate) struct Basis {
    /// Old-space directions of the new +X (left), +Y (up), +Z (forward) axes.
    pub(crate) x: [f64; 3],
    pub(crate) y: [f64; 3],
    pub(crate) z: [f64; 3],
}

impl Basis {
    fn rotate(&self, p: [f64; 3]) -> [f64; 3] {
        [
            p[0] * self.x[0] + p[1] * self.x[1] + p[2] * self.x[2],
            p[0] * self.y[0] + p[1] * self.y[1] + p[2] * self.y[2],
            p[0] * self.z[0] + p[1] * self.z[1] + p[2] * self.z[2],
        ]
    }
}

/// Orientation basis: from wheel centres (plane normal = up; front/rear hints or the longer
/// rectangle side = forward) when known, else from the model's own principal axes.
pub(crate) fn orientation_from(model: &Model, raw: Option<&RawWheels>) -> Option<Basis> {
    let center = model_centroid(model)?;
    if let Some(raw_wheels) = raw {
        let cs: Vec<[f64; 3]> = raw_wheels
            .wheels
            .iter()
            .map(|w| [w.centre[0] as f64, w.centre[1] as f64, w.centre[2] as f64])
            .collect();
        let mut mean = [0.0f64; 3];
        for c in &cs {
            for k in 0..3 {
                mean[k] += c[k] * 0.25;
            }
        }
        let mut cov = [[0.0f64; 3]; 3];
        for c in &cs {
            let d = [c[0] - mean[0], c[1] - mean[1], c[2] - mean[2]];
            for i in 0..3 {
                for j in 0..3 {
                    cov[i][j] += d[i] * d[j] * 0.25;
                }
            }
        }
        let (_, vecs) = jacobi3(cov);
        let n = normalize(vecs[0])?;
        let to_body = [center[0] as f64 - mean[0], center[1] as f64 - mean[1], center[2] as f64 - mean[2]];
        let up = if dotf(to_body, n) >= 0.0 { n } else { [-n[0], -n[1], -n[2]] };
        let front = [
            (cs[0][0] + cs[1][0]) * 0.5,
            (cs[0][1] + cs[1][1]) * 0.5,
            (cs[0][2] + cs[1][2]) * 0.5,
        ];
        let rear = [
            (cs[2][0] + cs[3][0]) * 0.5,
            (cs[2][1] + cs[3][1]) * 0.5,
            (cs[2][2] + cs[3][2]) * 0.5,
        ];
        let mut delta = [front[0] - rear[0], front[1] - rear[1], front[2] - rear[2]];
        let du = dotf(delta, up);
        for k in 0..3 {
            delta[k] -= up[k] * du;
        }
        let fwd = match normalize(delta) {
            Some(f) => f,
            None => canonical_sign(vecs[2]),
        };
        let left = crossf(up, fwd);
        return Some(Basis { x: left, y: up, z: fwd });
    }
    // No wheels: principal axes of all points (largest = length, smallest = height).
    let (mn, mx) = bounds(model)?;
    let diag = ((mx[0] - mn[0]) as f64).powi(2)
        + ((mx[1] - mn[1]) as f64).powi(2)
        + ((mx[2] - mn[2]) as f64).powi(2);
    if !(diag > 1e-24) {
        return None;
    }
    let eps = (diag.sqrt() as f32 * 1e-6).max(1e-7);
    let mut seen: HashMap<[i64; 3], [f32; 3]> = HashMap::new();
    for part in &model.parts {
        for p in &part.positions {
            if p.iter().all(|c| c.is_finite()) {
                seen.insert(crate::model::qpos(*p, eps), *p);
            }
        }
    }
    if seen.len() < 4 {
        return None;
    }
    let n = seen.len() as f64;
    let mut mean = [0.0f64; 3];
    for p in seen.values() {
        for a in 0..3 {
            mean[a] += p[a] as f64;
        }
    }
    for a in &mut mean {
        *a /= n;
    }
    let mut cov = [[0.0f64; 3]; 3];
    for p in seen.values() {
        let d = [p[0] as f64 - mean[0], p[1] as f64 - mean[1], p[2] as f64 - mean[2]];
        for i in 0..3 {
            for j in 0..3 {
                cov[i][j] += d[i] * d[j];
            }
        }
    }
    for row in &mut cov {
        for x in row.iter_mut() {
            *x /= n;
        }
    }
    let (_, vecs) = jacobi3(cov);
    let mut up = canonical_sign(vecs[0]);
    // Prefer the model's own +Y for the up direction when it has a clear component.
    if up[1] < -1e-6 && up[1].abs() > 0.05 {
        up = [-up[0], -up[1], -up[2]];
    }
    let fwd = canonical_sign(vecs[2]);
    // Re-orthogonalise (eigenvectors are orthonormal; safe against numeric drift).
    let du = dotf(fwd, up);
    let fwd = normalize([fwd[0] - up[0] * du, fwd[1] - up[1] * du, fwd[2] - up[2] * du])?;
    let left = crossf(up, fwd);
    Some(Basis { x: left, y: up, z: fwd })
}

fn euler_degrees(basis: &Basis) -> [f32; 3] {
    // Rotation matrix rows are the new axes in old coordinates: p' = R p.
    let r = [basis.x, basis.y, basis.z];
    let sy = -r[2][0];
    let cy = (r[0][0] * r[0][0] + r[1][0] * r[1][0]).sqrt();
    let (x, y, z) = if cy > 1e-9 {
        (r[2][1].atan2(r[2][2]), (-r[2][0]).atan2(cy), r[1][0].atan2(r[0][0]))
    } else {
        let yy = if sy >= 0.0 { std::f64::consts::FRAC_PI_2 } else { -std::f64::consts::FRAC_PI_2 };
        ((-r[1][2]).atan2(r[1][1]), yy, 0.0)
    };
    let mut out = [x.to_degrees() as f32, y.to_degrees() as f32, z.to_degrees() as f32];
    for a in &mut out {
        if !a.is_finite() {
            *a = 0.0;
        }
        let snapped = (*a / 90.0).round() * 90.0;
        if (snapped - *a).abs() < 1e-4 {
            *a = if snapped == 0.0 { 0.0 } else { snapped };
        }
    }
    out
}

/// Bounding box of every finite point in the rotated frame.
fn rotated_bounds(model: &Model, basis: &Basis) -> Option<([f64; 3], [f64; 3])> {
    let mut mn = [f64::INFINITY; 3];
    let mut mx = [f64::NEG_INFINITY; 3];
    let mut any = false;
    for part in &model.parts {
        for p in &part.positions {
            if p.iter().all(|c| c.is_finite()) {
                any = true;
                let q = basis.rotate([p[0] as f64, p[1] as f64, p[2] as f64]);
                for a in 0..3 {
                    mn[a] = mn[a].min(q[a]);
                    mx[a] = mx[a].max(q[a]);
                }
            }
        }
    }
    any.then_some((mn, mx))
}

/// Fit the model into finished space and return the transform (the model is not modified).
pub fn fit_model(model: &Model, wish: &FitWish) -> Fit {
    let target = if wish.length.is_finite() && wish.length > 0.0 { wish.length } else { DEFAULT_LENGTH_M };
    let raw = guess_wheels_raw(model);
    let Some(basis) = orientation_from(model, raw.as_ref()) else { return Fit::default() };
    let Some((rmin, rmax)) = rotated_bounds(model, &basis) else { return Fit::default() };
    let length = rmax[2] - rmin[2];
    let scale = if length.is_finite() && length > 1e-9 { (target as f64 / length) as f32 } else { 1.0 };
    let (center_x, center_z, ground_y) = if let Some(raw) = &raw {
        let mut wheel_x = 0.0f64;
        let mut wheel_z = 0.0f64;
        let mut ground = f64::INFINITY;
        for w in &raw.wheels {
            let p = basis.rotate([w.centre[0] as f64, w.centre[1] as f64, w.centre[2] as f64]);
            wheel_x += p[0] * 0.25;
            wheel_z += p[2] * 0.25;
            ground = ground.min(p[1] - w.radius as f64);
        }
        (wheel_x * scale as f64, wheel_z * scale as f64, ground * scale as f64)
    } else {
        ((rmin[0] + rmax[0]) * 0.5 * scale as f64, (rmin[2] + rmax[2]) * 0.5 * scale as f64, rmin[1] * scale as f64)
    };
    Fit {
        scale,
        turn: euler_degrees(&basis),
        r#move: [(-center_x) as f32, (-ground_y) as f32, (-center_z) as f32],
    }
}

/// Guess the wheels of the model, in finished space after applying `fit`.
pub fn guess_wheels_model(model: &Model, fit: &Fit) -> Option<Wheels> {
    let raw = guess_wheels_raw(model)?;
    let scale = if fit.scale.is_finite() { fit.scale } else { 1.0 };
    let conv = |w: &RawWheel| Wheel {
        centre: fit.apply_point(w.centre),
        radius: w.radius * scale,
        width: w.width * scale,
        parts: w.parts.clone(),
    };
    Some(Wheels {
        fl: conv(&raw.wheels[0]),
        fr: conv(&raw.wheels[1]),
        rl: conv(&raw.wheels[2]),
        rr: conv(&raw.wheels[3]),
        confidence: raw.confidence,
    })
}

/// Used by part guessing: is this part a road wheel by its geometry?
pub(crate) fn wheel_part_flags(model: &Model) -> Vec<bool> {
    let (cands, counts) = analyze_wheels(model);
    let mut flags = vec![false; model.parts.len()];
    let mut per_part: HashMap<usize, usize> = HashMap::new();
    for c in &cands {
        *per_part.entry(c.part_idx).or_insert(0) += 1;
    }
    for (pi, &cnt) in per_part.iter() {
        if *pi < flags.len() && counts.get(*pi).copied().unwrap_or(0) > 0 && cnt == counts[*pi] {
            flags[*pi] = true;
        }
    }
    flags
}
