//! Quadric-error simplification that keeps outlines, uv seams and material borders, plus
//! the three automatic levels of detail.

use std::cmp::Ordering;
use std::collections::BinaryHeap;

use crate::model::{Model, Part, Triangle, weld_eps};

const BOUNDARY_WEIGHT: f64 = 1000.0;

/// Simplify the whole model to at most `target_triangles` (proportionally per part).
pub fn simplify_model(model: &Model, target_triangles: usize) -> Model {
    let total = model.triangle_count();
    if total == 0 || target_triangles >= total {
        return model.clone();
    }
    let eps = weld_eps(model);
    let counts: Vec<usize> = model.parts.iter().map(|p| p.triangles.len()).collect();
    // Small detail parts (lights, badges, needles) are kept whole; never let an aggressive
    // LOD make them disappear. Larger parts share the rest of the budget by triangle count.
    const MIN_PART_TRIS: usize = 64;
    let mut quotas: Vec<usize> = counts.clone();
    let protected: usize = counts.iter().filter(|&&c| c <= MIN_PART_TRIS).sum();
    let budgets: usize = target_triangles.saturating_sub(protected);
    let big: Vec<usize> = (0..counts.len()).filter(|&i| counts[i] > MIN_PART_TRIS).collect();
    let big_total: usize = big.iter().map(|&i| counts[i]).sum();
    if big_total > 0 {
        let mut sums: Vec<(usize, u128, u128)> = Vec::with_capacity(big.len());
        let mut allocated = 0usize;
        for &i in &big {
            let c = counts[i];
            let num = c as u128 * budgets as u128;
            let q = (num / big_total as u128) as usize;
            let rem = num % big_total as u128;
            quotas[i] = q.min(c);
            allocated += quotas[i];
            sums.push((i, rem, q as u128));
        }
        let mut leftover = budgets.saturating_sub(allocated);
        sums.sort_by(|a, b| b.1.cmp(&a.1).then(a.0.cmp(&b.0)));
        for (i, _, _) in sums {
            if leftover == 0 {
                break;
            }
            if quotas[i] < counts[i] {
                quotas[i] += 1;
                leftover -= 1;
            }
        }
    }

    let mut out = Model {
        parts: Vec::with_capacity(model.parts.len()),
        materials: model.materials.clone(),
        glb: model.glb.clone(),
    };
    for (part, &quota) in model.parts.iter().zip(quotas.iter()) {
        if quota >= part.triangles.len() {
            out.parts.push(part.clone());
        } else {
            out.parts.push(simplify_part(part, quota, eps));
        }
    }
    out
}

/// Three simpler versions made automatically from the original: half, quarter and eighth
/// of the triangles.
pub fn make_lods_model(model: &Model) -> [Model; 3] {
    let n = model.triangle_count();
    [simplify_model(model, n / 2), simplify_model(model, n / 4), simplify_model(model, n / 8)]
}

#[derive(Clone, Copy)]
struct EdgeEntry {
    cost: f64,
    key: u64,
    sa: u32,
    sb: u32,
}

impl PartialEq for EdgeEntry {
    fn eq(&self, other: &Self) -> bool {
        self.cmp(other) == Ordering::Equal
    }
}
impl Eq for EdgeEntry {}
impl PartialOrd for EdgeEntry {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}
impl Ord for EdgeEntry {
    fn cmp(&self, other: &Self) -> Ordering {
        // Min-heap by cost, then by edge key: smaller cost/key is "greater" and pops first.
        other
            .cost
            .total_cmp(&self.cost)
            .then_with(|| other.key.cmp(&self.key))
    }
}

fn key_of(a: u32, b: u32) -> u64 {
    let (lo, hi) = if a < b { (a, b) } else { (b, a) };
    ((lo as u64) << 32) | hi as u64
}

fn key_ends(key: u64) -> (u32, u32) {
    ((key >> 32) as u32, (key & 0xffff_ffff) as u32)
}

#[inline]
fn plane_add(q: &mut [f64; 10], n: [f64; 3], d: f64, w: f64) {
    let (a, b, c) = (n[0], n[1], n[2]);
    q[0] += w * a * a;
    q[1] += w * a * b;
    q[2] += w * a * c;
    q[3] += w * a * d;
    q[4] += w * b * b;
    q[5] += w * b * c;
    q[6] += w * b * d;
    q[7] += w * c * c;
    q[8] += w * c * d;
    q[9] += w * d * d;
}

#[inline]
fn quadric_eval(q: &[f64; 10], p: [f32; 3]) -> f64 {
    let (x, y, z) = (p[0] as f64, p[1] as f64, p[2] as f64);
    q[0] * x * x
        + 2.0 * q[1] * x * y
        + 2.0 * q[2] * x * z
        + 2.0 * q[3] * x
        + q[4] * y * y
        + 2.0 * q[5] * y * z
        + 2.0 * q[6] * y
        + q[7] * z * z
        + 2.0 * q[8] * z
        + q[9]
}

fn det3(m: [[f64; 3]; 3]) -> f64 {
    m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
        - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
        + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0])
}

/// Best collapse position and its quadric cost for edge (a,b).
fn optimum(qa: &[f64; 10], qb: &[f64; 10], pa: [f32; 3], pb: [f32; 3]) -> ([f32; 3], f64) {
    let mut q = [0.0f64; 10];
    for i in 0..10 {
        q[i] = qa[i] + qb[i];
    }
    let mid = [
        (pa[0] as f64 + pb[0] as f64) * 0.5,
        (pa[1] as f64 + pb[1] as f64) * 0.5,
        (pa[2] as f64 + pb[2] as f64) * 0.5,
    ];
    let mut best_pos = pa;
    let mut best_cost = quadric_eval(&q, pa);
    let cb = quadric_eval(&q, pb);
    if cb < best_cost {
        best_cost = cb;
        best_pos = pb;
    }
    let mid32 = [mid[0] as f32, mid[1] as f32, mid[2] as f32];
    let cm = quadric_eval(&q, mid32);
    if cm < best_cost {
        best_cost = cm;
        best_pos = mid32;
    }
    let a = [[q[0], q[1], q[2]], [q[1], q[4], q[5]], [q[2], q[5], q[7]]];
    let d = det3(a);
    let mag = (q[0].abs() + q[4].abs() + q[7].abs()) / 3.0;
    if mag > 0.0 && d.abs() > 1e-10 * mag * mag * mag {
        let rhs = [-q[3], -q[6], -q[8]];
        let x = det3([[rhs[0], a[0][1], a[0][2]], [rhs[1], a[1][1], a[1][2]], [rhs[2], a[2][1], a[2][2]]]) / d;
        let y = det3([[a[0][0], rhs[0], a[0][2]], [a[1][0], rhs[1], a[1][2]], [a[2][0], rhs[2], a[2][2]]]) / d;
        let z = det3([[a[0][0], a[0][1], rhs[0]], [a[1][0], a[1][1], rhs[1]], [a[2][0], a[2][1], rhs[2]]]) / d;
        if x.is_finite() && y.is_finite() && z.is_finite() {
            let sol = [x as f32, y as f32, z as f32];
            // Do not move a vertex wildly far from the edge it collapses.
            let dx = x - mid[0];
            let dy = y - mid[1];
            let dz = z - mid[2];
            let edge2 = (pa[0] as f64 - pb[0] as f64).powi(2)
                + (pa[1] as f64 - pb[1] as f64).powi(2)
                + (pa[2] as f64 - pb[2] as f64).powi(2);
            let limit = edge2 * 0.25 + 1e-24;
            if dx * dx + dy * dy + dz * dz <= limit {
                let cs = quadric_eval(&q, sol);
                if cs.is_finite() && cs < best_cost {
                    best_cost = cs;
                    best_pos = sol;
                }
            }
        }
    }
    if !best_cost.is_finite() {
        best_cost = 1e300;
    }
    (best_pos, best_cost)
}

fn simplify_part(part: &Part, target: usize, eps: f32) -> Part {
    let npos = part.positions.len();
    if npos < 3 || part.triangles.is_empty() {
        return part.clone();
    }
    let has_uv = part.uvs.len() == npos;
    let has_nrm = part.normals.len() == npos;
    let has_uv1 = part.uvs1.len() == npos && part.uvs1.iter().all(|v| v.iter().all(|c| c.is_finite()));
    let has_uv2 = part.uvs2.len() == npos && part.uvs2.iter().all(|v| v.iter().all(|c| c.is_finite()));
    let has_tan = part.tangents.len() == npos && part.tangents.iter().all(|v| v.iter().all(|c| c.is_finite()));

    // Keep valid triangles over finite positions, compacting to used vertices.
    let mut used = vec![false; npos];
    let mut kept_old: Vec<Triangle> = Vec::with_capacity(part.triangles.len());
    for t in &part.triangles {
        let ok = t.v.iter().all(|&i| {
            (i as usize) < npos && part.positions[i as usize].iter().all(|c| c.is_finite())
        });
        if ok {
            for &i in &t.v {
                used[i as usize] = true;
            }
            kept_old.push(*t);
        }
    }
    if kept_old.len() <= target {
        return part.clone();
    }
    let mut remap = vec![u32::MAX; npos];
    let mut pos: Vec<[f32; 3]> = Vec::new();
    let mut uv: Vec<[f32; 2]> = Vec::new();
    let mut uv1: Vec<[f32; 2]> = Vec::new();
    let mut uv2: Vec<[f32; 2]> = Vec::new();
    let mut nrm: Vec<[f32; 3]> = Vec::new();
    let mut tan: Vec<[f32; 4]> = Vec::new();
    for i in 0..npos {
        if used[i] {
            remap[i] = pos.len() as u32;
            pos.push(part.positions[i]);
            if has_uv {
                uv.push(part.uvs[i]);
            }
            if has_uv1 {
                uv1.push(part.uvs1[i]);
            }
            if has_uv2 {
                uv2.push(part.uvs2[i]);
            }
            if has_nrm {
                nrm.push(part.normals[i]);
            }
            if has_tan {
                tan.push(part.tangents[i]);
            }
        }
    }
    let mut tris: Vec<[u32; 3]> = Vec::with_capacity(kept_old.len());
    let mut mats: Vec<Option<u32>> = Vec::with_capacity(kept_old.len());
    for t in &kept_old {
        tris.push([remap[t.v[0] as usize], remap[t.v[1] as usize], remap[t.v[2] as usize]]);
        mats.push(t.material);
    }
    // Weld by point + UV0 only: split normals/tangents at hard edges and extra UV sets are
    // not separate geometry. Normals are averaged; extra UV sets and tangents are taken
    // over from the first merged vertex and interpolated on collapse.
    let mut wmap = std::collections::HashMap::<([i64; 3], [i64; 2]), u32>::new();
    let uv_eps = 1e-5f32;
    let mut w_pos: Vec<[f32; 3]> = Vec::new();
    let mut w_uv: Vec<[f32; 2]> = Vec::new();
    let mut w_uv1: Vec<[f32; 2]> = Vec::new();
    let mut w_uv2: Vec<[f32; 2]> = Vec::new();
    let mut w_tan: Vec<[f32; 4]> = Vec::new();
    let mut w_nrm_sum: Vec<[f64; 3]> = Vec::new();
    let mut w_nrm_count: Vec<u32> = Vec::new();
    let mut remap_w = vec![u32::MAX; pos.len()];
    for i in 0..pos.len() {
        let pk = crate::model::qpos(pos[i], eps);
        let q2 = |arr: &[[f32; 2]], present: bool| -> [i64; 2] {
            if present {
                [crate::model::quantize(arr[i][0], uv_eps), crate::model::quantize(arr[i][1], uv_eps)]
            } else {
                [0, 0]
            }
        };
        let uk = q2(&uv, has_uv);
        let wi = match wmap.get(&(pk, uk)) {
            Some(&w) => w,
            None => {
                let w = w_pos.len() as u32;
                wmap.insert((pk, uk), w);
                w_pos.push(pos[i]);
                if has_uv {
                    w_uv.push(uv[i]);
                }
                if has_uv1 {
                    w_uv1.push(uv1[i]);
                }
                if has_uv2 {
                    w_uv2.push(uv2[i]);
                }
                if has_tan {
                    w_tan.push(tan[i]);
                }
                w_nrm_sum.push([0.0; 3]);
                w_nrm_count.push(0);
                w
            }
        };
        remap_w[i] = wi;
        if has_nrm {
            let n = nrm[i];
            w_nrm_sum[wi as usize][0] += n[0] as f64;
            w_nrm_sum[wi as usize][1] += n[1] as f64;
            w_nrm_sum[wi as usize][2] += n[2] as f64;
            w_nrm_count[wi as usize] += 1;
        }
    }
    let mut wtris: Vec<[u32; 3]> = Vec::with_capacity(tris.len());
    let mut wmats: Vec<Option<u32>> = Vec::with_capacity(tris.len());
    for (ti, t) in tris.iter().enumerate() {
        let a = remap_w[t[0] as usize];
        let b = remap_w[t[1] as usize];
        let c = remap_w[t[2] as usize];
        if a == b || b == c || a == c {
            continue;
        }
        wtris.push([a, b, c]);
        wmats.push(mats[ti]);
    }
    let mut pos = w_pos;
    let mut uv = w_uv;
    let mut uv1 = w_uv1;
    let mut uv2 = w_uv2;
    let mut tan = w_tan;
    let mut nrm: Vec<[f32; 3]> = Vec::with_capacity(pos.len());
    if has_nrm {
        for i in 0..pos.len() {
            let s = w_nrm_sum[i];
            let cnt = w_nrm_count[i].max(1) as f64;
            let v = [s[0] / cnt, s[1] / cnt, s[2] / cnt];
            let l = (v[0] * v[0] + v[1] * v[1] + v[2] * v[2]).sqrt();
            nrm.push(if l > 1e-12 {
                [(v[0] / l) as f32, (v[1] / l) as f32, (v[2] / l) as f32]
            } else {
                [0.0, 0.0, 0.0]
            });
        }
    }
    let mut tris = wtris;
    let mats = wmats;
    let vcount = pos.len();
    let tcount = tris.len();
    if tcount <= target {
        return part.clone();
    }

    // Lock vertices on real uv seams (same point, different uv). Hard-edge normal splits
    // are already welded and do not lock anything.
    let mut pos_ids: Vec<u32> = Vec::with_capacity(vcount);
    let mut pid_map = std::collections::HashMap::<[i64; 3], u32>::new();
    let mut pid_count: Vec<u32> = Vec::new();
    for p in &pos {
        let k = crate::model::qpos(*p, eps);
        let pid = match pid_map.get(&k) {
            Some(&id) => id,
            None => {
                let id = pid_count.len() as u32;
                pid_map.insert(k, id);
                pid_count.push(0);
                id
            }
        };
        pid_count[pid as usize] += 1;
        pos_ids.push(pid);
    }
    let mut locked_pid = vec![false; pid_count.len()];
    for (pid, &c) in pid_count.iter().enumerate() {
        if c > 1 {
            locked_pid[pid] = true;
        }
    }
    // Material borders: interior edges whose two triangles have different materials. They
    // are kept near their line with a constraint rather than locking every vertex.
    let mut first_mat: std::collections::HashMap<u64, (Option<u32>, u32)> = std::collections::HashMap::new();
    let mut border_edges: Vec<(u64, u32, u32)> = Vec::new();
    for (ti, t) in tris.iter().enumerate() {
        for k in 0..3 {
            let u = t[k];
            let v = t[(k + 1) % 3];
            if u == v {
                continue;
            }
            let key = key_of(u, v);
            match first_mat.get(&key) {
                Some(&(m, other_ti)) if m != mats[ti] => border_edges.push((key, other_ti, ti as u32)),
                Some(_) => {}
                None => {
                    first_mat.insert(key, (mats[ti], ti as u32));
                }
            }
        }
    }
    let mut locked = vec![false; vcount];
    for v in 0..vcount {
        locked[v] = locked_pid[pos_ids[v] as usize];
    }

    // Build adjacency and vertex->triangle lists.
    let mut adj: Vec<Vec<u32>> = vec![Vec::new(); vcount];
    let mut vtris: Vec<Vec<u32>> = vec![Vec::new(); vcount];
    for (ti, t) in tris.iter().enumerate() {
        let ti = ti as u32;
        for k in 0..3 {
            let a = t[k];
            let b = t[(k + 1) % 3];
            if a == b {
                continue;
            }
            adj[a as usize].push(b);
            adj[b as usize].push(a);
        }
        for &v in t {
            vtris[v as usize].push(ti);
        }
    }
    for list in &mut adj {
        list.sort_unstable();
        list.dedup();
    }

    // Quadrics: triangle planes weighted by area, plus boundary planes.
    let mut q: Vec<[f64; 10]> = vec![[0.0; 10]; vcount];
    let mut face_norm: Vec<[f64; 3]> = Vec::with_capacity(tcount);
    for t in &tris {
        let p0 = pos[t[0] as usize];
        let p1 = pos[t[1] as usize];
        let p2 = pos[t[2] as usize];
        let u = [p1[0] as f64 - p0[0] as f64, p1[1] as f64 - p0[1] as f64, p1[2] as f64 - p0[2] as f64];
        let v = [p2[0] as f64 - p0[0] as f64, p2[1] as f64 - p0[1] as f64, p2[2] as f64 - p0[2] as f64];
        let c = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]];
        let len = (c[0] * c[0] + c[1] * c[1] + c[2] * c[2]).sqrt();
        let (n, area) = if len > 1e-30 {
            ([c[0] / len, c[1] / len, c[2] / len], 0.5 * len)
        } else {
            ([0.0, 0.0, 1.0], 0.0)
        };
        face_norm.push(n);
        let d = -(n[0] * p0[0] as f64 + n[1] * p0[1] as f64 + n[2] * p0[2] as f64);
        if area > 0.0 {
            for &vi in t {
                plane_add(&mut q[vi as usize], n, d, area);
            }
        }
    }

    // Material borders: keep the border edge near its line without locking its vertices.
    const BORDER_WEIGHT: f64 = 100.0;
    for &(key, t1, t2) in &border_edges {
        let (a, b) = key_ends(key);
        let pa = pos[a as usize];
        let pb = pos[b as usize];
        let f1 = face_norm[t1 as usize];
        let f2 = face_norm[t2 as usize];
        let mut avg = [f1[0] + f2[0], f1[1] + f2[1], f1[2] + f2[2]];
        let al = (avg[0] * avg[0] + avg[1] * avg[1] + avg[2] * avg[2]).sqrt();
        if al <= 1e-30 {
            continue;
        }
        for x in &mut avg {
            *x /= al;
        }
        let e = [pb[0] as f64 - pa[0] as f64, pb[1] as f64 - pa[1] as f64, pb[2] as f64 - pa[2] as f64];
        let bn = [
            e[1] * avg[2] - e[2] * avg[1],
            e[2] * avg[0] - e[0] * avg[2],
            e[0] * avg[1] - e[1] * avg[0],
        ];
        let blen = (bn[0] * bn[0] + bn[1] * bn[1] + bn[2] * bn[2]).sqrt();
        if blen > 1e-30 {
            let n = [bn[0] / blen, bn[1] / blen, bn[2] / blen];
            let d = -(n[0] * pa[0] as f64 + n[1] * pa[1] as f64 + n[2] * pa[2] as f64);
            plane_add(&mut q[a as usize], n, d, BORDER_WEIGHT);
            plane_add(&mut q[b as usize], n, d, BORDER_WEIGHT);
        }
    }

    // Boundary edges and unique edge list.
    let mut edge_recs: Vec<(u64, u32)> = Vec::with_capacity(tcount * 3);
    for (ti, t) in tris.iter().enumerate() {
        for k in 0..3 {
            let a = t[k];
            let b = t[(k + 1) % 3];
            if a != b {
                edge_recs.push((key_of(a, b), ti as u32));
            }
        }
    }
    edge_recs.sort_unstable();
    let mut unique_edges: Vec<u64> = Vec::with_capacity(edge_recs.len());
    let mut i = 0usize;
    while i < edge_recs.len() {
        let key = edge_recs[i].0;
        let mut j = i + 1;
        while j < edge_recs.len() && edge_recs[j].0 == key {
            j += 1;
        }
        unique_edges.push(key);
        if j - i == 1 {
            let ti = edge_recs[i].1 as usize;
            let (a, b) = key_ends(key);
            let pa = pos[a as usize];
            let pb = pos[b as usize];
            // Plane through the boundary edge, perpendicular to its triangle.
            let e = [pb[0] as f64 - pa[0] as f64, pb[1] as f64 - pa[1] as f64, pb[2] as f64 - pa[2] as f64];
            let fnm = face_norm[ti];
            let bn = [e[1] * fnm[2] - e[2] * fnm[1], e[2] * fnm[0] - e[0] * fnm[2], e[0] * fnm[1] - e[1] * fnm[0]];
            let blen = (bn[0] * bn[0] + bn[1] * bn[1] + bn[2] * bn[2]).sqrt();
            if blen > 1e-30 {
                let n = [bn[0] / blen, bn[1] / blen, bn[2] / blen];
                let d = -(n[0] * pa[0] as f64 + n[1] * pa[1] as f64 + n[2] * pa[2] as f64);
                plane_add(&mut q[a as usize], n, d, BOUNDARY_WEIGHT);
                plane_add(&mut q[b as usize], n, d, BOUNDARY_WEIGHT);
            }
        }
        i = j;
    }

    let mut alive_v = vec![true; vcount];
    let mut alive_tri = vec![true; tcount];
    let mut stamp = vec![0u32; vcount];
    let mut active = tcount;

    let push_edge = |heap: &mut BinaryHeap<EdgeEntry>,
                     a: u32,
                     b: u32,
                     pos: &[[f32; 3]],
                     q: &[[f64; 10]],
                     alive_v: &[bool],
                     locked: &[bool],
                     stamp: &[u32]| {
        if a == b || !alive_v[a as usize] || !alive_v[b as usize] || locked[a as usize] || locked[b as usize] {
            return;
        }
        let (lo, hi) = if a < b { (a, b) } else { (b, a) };
        let (_, cost) = optimum(&q[lo as usize], &q[hi as usize], pos[lo as usize], pos[hi as usize]);
        heap.push(EdgeEntry { cost, key: key_of(lo, hi), sa: stamp[lo as usize], sb: stamp[hi as usize] });
    };

    let mut heap: BinaryHeap<EdgeEntry> = BinaryHeap::with_capacity(unique_edges.len());
    for key in unique_edges {
        let (a, b) = key_ends(key);
        push_edge(&mut heap, a, b, &pos, &q, &alive_v, &locked, &stamp);
    }

    let crease_tiny = 1e-18f64;
    while active > target {
        let Some(entry) = heap.pop() else { break };
        let (a, b) = key_ends(entry.key);
        let (ai, bi) = (a as usize, b as usize);
        if !alive_v[ai] || !alive_v[bi] {
            continue;
        }
        if stamp[ai] != entry.sa || stamp[bi] != entry.sb {
            continue;
        }
        if locked[ai] || locked[bi] {
            continue;
        }
        if !adj[ai].contains(&b) {
            continue;
        }

        // Triangles around the edge.
        let mut shared: Vec<u32> = Vec::new();
        for &ti in &vtris[ai] {
            let t = ti as usize;
            if alive_tri[t] {
                let tri = tris[t];
                if tri[0] == b || tri[1] == b || tri[2] == b {
                    shared.push(ti);
                }
            }
        }
        if shared.is_empty() || shared.len() > 2 {
            continue;
        }
        // Link condition: common neighbours must be exactly the opposite vertices.
        let mut common = 0usize;
        for &w in &adj[ai] {
            if w != b && adj[bi].contains(&w) {
                common += 1;
            }
        }
        if common != shared.len() {
            continue;
        }

        let (target_pos, _cost) =
            optimum(&q[ai], &q[bi], pos[ai], pos[bi]);
        if target_pos.iter().any(|c| !c.is_finite()) {
            continue;
        }

        // Reject collapses that flip or flatten any surviving triangle around a or b.
        let mut valid = true;
        for &vi in &[ai, bi] {
            for &ti in &vtris[vi] {
                let t = ti as usize;
                if !alive_tri[t] {
                    continue;
                }
                let tri = tris[t];
                let has_a = tri.contains(&a);
                let has_b = tri.contains(&b);
                if has_a && has_b {
                    continue;
                }
                let mut old_p = [[0.0f32; 3]; 3];
                let mut new_p = [[0.0f32; 3]; 3];
                for k in 0..3 {
                    old_p[k] = pos[tri[k] as usize];
                    new_p[k] = if tri[k] == a || tri[k] == b { target_pos } else { old_p[k] };
                }
                let old_n = cross3(old_p);
                let new_n = cross3(new_p);
                let old_l = norm3(old_n);
                let new_l = norm3(new_n);
                if old_l <= 1e-30 {
                    continue;
                }
                if new_l <= crease_tiny {
                    valid = false;
                    break;
                }
                // Do not let a small collapse stretch a triangle into a huge sheet/spike.
                if new_l > old_l * 4.0 + 1e-15 {
                    valid = false;
                    break;
                }
                let dot = old_n[0] * new_n[0] + old_n[1] * new_n[1] + old_n[2] * new_n[2];
                if dot <= 0.0 {
                    valid = false;
                    break;
                }
            }
            if !valid {
                break;
            }
        }
        if !valid {
            continue;
        }

        // Collapse b into a.
        let pa = pos[ai];
        let pb = pos[bi];
        let dx = pb[0] as f64 - pa[0] as f64;
        let dy = pb[1] as f64 - pa[1] as f64;
        let dz = pb[2] as f64 - pa[2] as f64;
        let len2 = dx * dx + dy * dy + dz * dz;
        let t = if len2 > 1e-30 {
            let dpx = target_pos[0] as f64 - pa[0] as f64;
            let dpy = target_pos[1] as f64 - pa[1] as f64;
            let dpz = target_pos[2] as f64 - pa[2] as f64;
            ((dpx * dx + dpy * dy + dpz * dz) / len2).clamp(0.0, 1.0) as f32
        } else {
            0.0
        };
        if has_uv {
            let (ua, ub) = (uv[ai], uv[bi]);
            uv[ai] = [ua[0] + (ub[0] - ua[0]) * t, ua[1] + (ub[1] - ua[1]) * t];
        }
        if has_uv1 {
            let (ua, ub) = (uv1[ai], uv1[bi]);
            uv1[ai] = [ua[0] + (ub[0] - ua[0]) * t, ua[1] + (ub[1] - ua[1]) * t];
        }
        if has_uv2 {
            let (ua, ub) = (uv2[ai], uv2[bi]);
            uv2[ai] = [ua[0] + (ub[0] - ua[0]) * t, ua[1] + (ub[1] - ua[1]) * t];
        }
        if has_nrm {
            let (na, nb) = (nrm[ai], nrm[bi]);
            let nv = [na[0] + (nb[0] - na[0]) * t, na[1] + (nb[1] - na[1]) * t, na[2] + (nb[2] - na[2]) * t];
            let l = norm3([nv[0] as f64, nv[1] as f64, nv[2] as f64]).sqrt();
            nrm[ai] = if l > 1e-8 { [nv[0] / l as f32, nv[1] / l as f32, nv[2] / l as f32] } else { na };
        }
        if has_tan {
            let (ta, tb) = (tan[ai], tan[bi]);
            let tv = [
                ta[0] + (tb[0] - ta[0]) * t,
                ta[1] + (tb[1] - ta[1]) * t,
                ta[2] + (tb[2] - ta[2]) * t,
            ];
            let l = norm3([tv[0] as f64, tv[1] as f64, tv[2] as f64]).sqrt();
            let xyz = if l > 1e-8 { [tv[0] / l as f32, tv[1] / l as f32, tv[2] / l as f32] } else { [ta[0], ta[1], ta[2]] };
            let w = if t < 0.5 { ta[3] } else { tb[3] };
            tan[ai] = [xyz[0], xyz[1], xyz[2], w];
        }
        pos[ai] = target_pos;
        for k in 0..10 {
            q[ai][k] += q[bi][k];
        }
        alive_v[bi] = false;
        stamp[bi] = stamp[bi].wrapping_add(1);

        let mut killed = 0usize;
        let b_tris = std::mem::take(&mut vtris[bi]);
        for ti in b_tris {
            let ti_usize = ti as usize;
            if !alive_tri[ti_usize] {
                continue;
            }
            let tri = &mut tris[ti_usize];
            if tri[0] == a || tri[1] == a || tri[2] == a {
                alive_tri[ti_usize] = false;
                killed += 1;
                continue;
            }
            for k in 0..3 {
                if tri[k] == b {
                    tri[k] = a;
                }
            }
            vtris[ai].push(ti);
        }
        let neighbors_b = std::mem::take(&mut adj[bi]);
        for w in neighbors_b {
            if w == a {
                continue;
            }
            let wi = w as usize;
            if let Some(p) = adj[wi].iter().position(|&x| x == b) {
                adj[wi].swap_remove(p);
            }
            if !adj[wi].contains(&a) {
                adj[wi].push(a);
            }
            if !adj[ai].contains(&w) {
                adj[ai].push(w);
            }
        }
        if let Some(p) = adj[ai].iter().position(|&x| x == b) {
            adj[ai].swap_remove(p);
        }
        stamp[ai] = stamp[ai].wrapping_add(1);

        let neighbors_a: Vec<u32> = adj[ai].clone();
        for w in neighbors_a {
            push_edge(&mut heap, a, w, &pos, &q, &alive_v, &locked, &stamp);
        }
        active = active.saturating_sub(killed);
        if killed == 0 {
            // Should not happen, but never spin forever.
            break;
        }
    }

    // Rebuild compact arrays from alive triangles.
    let mut out_remap = vec![u32::MAX; vcount];
    let mut out_pos: Vec<[f32; 3]> = Vec::new();
    let mut out_uv: Vec<[f32; 2]> = Vec::new();
    let mut out_uv1: Vec<[f32; 2]> = Vec::new();
    let mut out_uv2: Vec<[f32; 2]> = Vec::new();
    let mut out_nrm: Vec<[f32; 3]> = Vec::new();
    let mut out_tan: Vec<[f32; 4]> = Vec::new();
    let mut out_tris: Vec<Triangle> = Vec::with_capacity(active);
    for (ti, t) in tris.iter().enumerate() {
        if !alive_tri[ti] || !alive_v[t[0] as usize] || !alive_v[t[1] as usize] || !alive_v[t[2] as usize] {
            continue;
        }
        let mut nv = [0u32; 3];
        for k in 0..3 {
            let old = t[k] as usize;
            if out_remap[old] == u32::MAX {
                let ni = out_pos.len() as u32;
                out_remap[old] = ni;
                out_pos.push(pos[old]);
                if has_uv {
                    out_uv.push(uv[old]);
                }
                if has_uv1 {
                    out_uv1.push(uv1[old]);
                }
                if has_uv2 {
                    out_uv2.push(uv2[old]);
                }
                if has_nrm {
                    out_nrm.push(nrm[old]);
                }
                if has_tan {
                    out_tan.push(tan[old]);
                }
            }
            nv[k] = out_remap[old];
        }
        out_tris.push(Triangle { v: nv, material: mats[ti] });
    }
    Part {
        name: part.name.clone(),
        positions: out_pos,
        normals: out_nrm,
        uvs: out_uv,
        uvs1: out_uv1,
        uvs2: out_uv2,
        tangents: out_tan,
        triangles: out_tris,
        extra: part.extra.clone(),
    }
}

fn cross3(p: [[f32; 3]; 3]) -> [f64; 3] {
    let u = [
        p[1][0] as f64 - p[0][0] as f64,
        p[1][1] as f64 - p[0][1] as f64,
        p[1][2] as f64 - p[0][2] as f64,
    ];
    let v = [
        p[2][0] as f64 - p[0][0] as f64,
        p[2][1] as f64 - p[0][1] as f64,
        p[2][2] as f64 - p[0][2] as f64,
    ];
    [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
}

fn norm3(v: [f64; 3]) -> f64 {
    (v[0] * v[0] + v[1] * v[1] + v[2] * v[2]).sqrt()
}
