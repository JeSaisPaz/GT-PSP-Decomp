//! One-call repair of a model: weld double points, drop degenerate and double triangles,
//! close small holes, make faces consistent and outward per closed connected part (open
//! sheets keep their side), rebuild broken or missing normals with a crease angle, remove
//! NaN and infinite values.

use std::collections::{HashMap, HashSet};

use serde::{Deserialize, Serialize};

use crate::model::{Model, Part, Triangle, weld_eps};

/// Normals smoother than this angle are averaged when rebuilt.
pub const CREASE_ANGLE_DEG: f32 = 60.0;

/// Holes whose boundary has at most this many edges are closed.
pub const MAX_HOLE_EDGES: usize = 8;

/// What the last repair changed. Serialized snake_case for the Studio.
#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq, Eq)]
#[serde(default)]
pub struct RepairReport {
    /// Vertices merged into an existing point.
    pub double_points_joined: usize,
    /// Triangles with a repeated point or no area.
    pub degenerate_triangles_removed: usize,
    /// Triangles over the same three points (any winding) beyond the first.
    pub double_triangles_removed: usize,
    /// Holes closed (boundary loops with at most [`MAX_HOLE_EDGES`] edges).
    pub holes_closed: usize,
    /// Triangles whose winding was turned.
    pub faces_flipped: usize,
    /// Parts whose normals were made anew.
    pub normals_rebuilt: usize,
    /// NaN or infinite numbers dropped from positions, normals and uvs.
    pub non_finite_removed: usize,
    /// Triangles thrown out for an out-of-range index or a non-finite position.
    pub invalid_triangles_removed: usize,
}

impl RepairReport {
    pub fn is_empty(&self) -> bool {
        *self == Self::default()
    }
}

#[derive(Clone, Copy, Default)]
struct EdgeInfo {
    tris: [u32; 2],
    dirs: [i8; 2],
    /// Number of incidences, capped at 3 (meaning three or more).
    n: u8,
}

fn add_edge(map: &mut HashMap<u64, EdgeInfo>, key: u64, tri: u32, dir: i8) {
    let info = map.entry(key).or_default();
    if info.n < 2 {
        info.tris[info.n as usize] = tri;
        info.dirs[info.n as usize] = dir;
    }
    if info.n < 3 {
        info.n += 1;
    }
}

fn edge_key(a: u32, b: u32) -> (u64, i8) {
    if a < b {
        ((a as u64) << 32 | b as u64, 1)
    } else {
        ((b as u64) << 32 | a as u64, -1)
    }
}

fn build_edges(tris: &[Triangle], pos_ids: &[u32]) -> HashMap<u64, EdgeInfo> {
    let mut map = HashMap::with_capacity(tris.len() * 3 / 2 + 16);
    for (ti, t) in tris.iter().enumerate() {
        let p = [
            pos_ids[t.v[0] as usize],
            pos_ids[t.v[1] as usize],
            pos_ids[t.v[2] as usize],
        ];
        for k in 0..3 {
            let u = p[k];
            let v = p[(k + 1) % 3];
            if u == v {
                continue;
            }
            let (key, dir) = edge_key(u, v);
            add_edge(&mut map, key, ti as u32, dir);
        }
    }
    map
}

/// Edges between actual (welded render) vertices: separate uv/normal islands are not
/// coupled, which keeps winding repair from flipping unrelated shells that merely touch.
fn build_edges_render(tris: &[Triangle]) -> HashMap<u64, EdgeInfo> {
    let mut map = HashMap::with_capacity(tris.len() * 3 / 2 + 16);
    for (ti, t) in tris.iter().enumerate() {
        let p = [t.v[0], t.v[1], t.v[2]];
        for k in 0..3 {
            let u = p[k];
            let v = p[(k + 1) % 3];
            if u == v {
                continue;
            }
            let (key, dir) = edge_key(u, v);
            add_edge(&mut map, key, ti as u32, dir);
        }
    }
    map
}

#[derive(Clone, Copy, Hash, PartialEq, Eq)]
struct VKey {
    pos: [i64; 3],
    uv: [i64; 2],
    nrm: [i64; 3],
    uv1: [i64; 2],
    uv2: [i64; 2],
    tan: [i64; 4],
}

/// Repair the whole model in place.
pub fn repair_model(model: &mut Model) -> RepairReport {
    let eps = weld_eps(model);
    let scale = crate::model::model_scale(model);
    let mut report = RepairReport::default();
    for part in &mut model.parts {
        repair_part(part, eps, scale, &mut report);
    }
    report
}

fn tri_pos(t: &Triangle, pos_ids: &[u32]) -> [u32; 3] {
    [
        pos_ids[t.v[0] as usize],
        pos_ids[t.v[1] as usize],
        pos_ids[t.v[2] as usize],
    ]
}

fn repair_part(part: &mut Part, eps: f32, scale: f32, report: &mut RepairReport) {
    let npos = part.positions.len();
    if npos == 0 || part.triangles.is_empty() {
        // Nothing to build geometry from; still strip odd non-finite data.
        let mut nonfinite = 0usize;
        for p in &mut part.positions {
            for c in p.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    nonfinite += 1;
                }
            }
        }
        for n in &mut part.normals {
            for c in n.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    nonfinite += 1;
                }
            }
        }
        for u in &mut part.uvs {
            for c in u.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    nonfinite += 1;
                }
            }
        }
        for set in [&mut part.uvs1, &mut part.uvs2] {
            for u in set.iter_mut() {
                for c in u.iter_mut() {
                    if !c.is_finite() {
                        *c = 0.0;
                        nonfinite += 1;
                    }
                }
            }
        }
        for t in &mut part.tangents {
            for c in t.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    nonfinite += 1;
                }
            }
        }
        report.non_finite_removed += nonfinite;
        part.triangles.clear();
        part.positions.clear();
        part.normals.clear();
        part.uvs.clear();
        part.uvs1.clear();
        part.uvs2.clear();
        part.tangents.clear();
        return;
    }

    let uv_eps = 1e-5f32;
    let has_uv = part.uvs.len() == npos;
    if !part.uvs.is_empty() && !has_uv {
        part.uvs.clear();
    }
    let mut has_normals = part.normals.len() == npos;
    let mut need_normals = false;
    if !part.normals.is_empty() && !has_normals {
        has_normals = false;
        need_normals = true;
    }
    let has_uv1 = part.uvs1.len() == npos;
    if !part.uvs1.is_empty() && !has_uv1 {
        part.uvs1.clear();
    }
    let has_uv2 = part.uvs2.len() == npos;
    if !part.uvs2.is_empty() && !has_uv2 {
        part.uvs2.clear();
    }
    let mut has_tan = part.tangents.len() == npos;
    if !part.tangents.is_empty() && !has_tan {
        part.tangents.clear();
    }
    let mut drop_tangents = false;

    // Sanitize positions, normals and uvs.
    let mut bad_vertex = vec![false; npos];
    for (i, p) in part.positions.iter().enumerate() {
        let mut bad = false;
        for c in p {
            if !c.is_finite() {
                report.non_finite_removed += 1;
                bad = true;
            }
        }
        bad_vertex[i] = bad;
    }
    if has_normals {
        for n in &mut part.normals {
            let mut bad = false;
            for c in n.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    bad = true;
                    report.non_finite_removed += 1;
                }
            }
            let len2 = (n[0] as f64).powi(2) + (n[1] as f64).powi(2) + (n[2] as f64).powi(2);
            if bad || !(0.25..=4.0).contains(&len2) {
                need_normals = true;
            }
        }
    }
    if has_uv {
        for u in &mut part.uvs {
            for c in u.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    report.non_finite_removed += 1;
                }
            }
        }
    }
    if has_uv1 {
        for u in &mut part.uvs1 {
            for c in u.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    report.non_finite_removed += 1;
                }
            }
        }
    }
    if has_uv2 {
        for u in &mut part.uvs2 {
            for c in u.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    report.non_finite_removed += 1;
                }
            }
        }
    }
    if has_tan {
        for t in &mut part.tangents {
            for c in t.iter_mut() {
                if !c.is_finite() {
                    *c = 0.0;
                    drop_tangents = true;
                    report.non_finite_removed += 1;
                }
            }
            let len2 = (t[0] as f64).powi(2) + (t[1] as f64).powi(2) + (t[2] as f64).powi(2);
            if !(0.25..=4.0).contains(&len2) {
                drop_tangents = true;
            }
        }
    }
    if drop_tangents {
        has_tan = false;
    }

    // Keep triangles with valid indices and finite positions.
    let mut kept: Vec<Triangle> = Vec::with_capacity(part.triangles.len());
    for t in &part.triangles {
        let ok = t
            .v
            .iter()
            .all(|&i| (i as usize) < npos && !bad_vertex[i as usize]);
        if ok {
            kept.push(*t);
        } else {
            report.invalid_triangles_removed += 1;
        }
    }

    // Weld vertices by quantised position and uv.
    let mut map: HashMap<VKey, u32> = HashMap::with_capacity(npos.min(1 << 20));
    let mut pos_map: HashMap<[i64; 3], u32> = HashMap::with_capacity(npos.min(1 << 20));
    let mut old_to_new = vec![u32::MAX; npos];
    let mut new_pos: Vec<[f32; 3]> = Vec::with_capacity(npos);
    let mut new_uv: Vec<[f32; 2]> = Vec::new();
    let mut new_norm: Vec<[f32; 3]> = Vec::new();
    let mut new_uv1: Vec<[f32; 2]> = Vec::new();
    let mut new_uv2: Vec<[f32; 2]> = Vec::new();
    let mut new_tan: Vec<[f32; 4]> = Vec::new();
    let mut pos_ids: Vec<u32> = Vec::with_capacity(npos);
    if has_uv {
        new_uv.reserve(npos);
    }
    if has_normals {
        new_norm.reserve(npos);
    }
    if has_uv1 {
        new_uv1.reserve(npos);
    }
    if has_uv2 {
        new_uv2.reserve(npos);
    }
    if has_tan {
        new_tan.reserve(npos);
    }
    for i in 0..npos {
        if bad_vertex[i] {
            continue;
        }
        let p = part.positions[i];
        let pq = crate::model::qpos(p, eps);
        let uq = if has_uv {
            [
                crate::model::quantize(part.uvs[i][0], uv_eps),
                crate::model::quantize(part.uvs[i][1], uv_eps),
            ]
        } else {
            [0, 0]
        };
        let nq = if has_normals {
            let n = part.normals[i];
            [
                crate::model::quantize(n[0], 1e-3),
                crate::model::quantize(n[1], 1e-3),
                crate::model::quantize(n[2], 1e-3),
            ]
        } else {
            [0, 0, 0]
        };
        let uq1 = if has_uv1 {
            [
                crate::model::quantize(part.uvs1[i][0], uv_eps),
                crate::model::quantize(part.uvs1[i][1], uv_eps),
            ]
        } else {
            [0, 0]
        };
        let uq2 = if has_uv2 {
            [
                crate::model::quantize(part.uvs2[i][0], uv_eps),
                crate::model::quantize(part.uvs2[i][1], uv_eps),
            ]
        } else {
            [0, 0]
        };
        let tq = if has_tan {
            let t = part.tangents[i];
            [
                crate::model::quantize(t[0], 1e-3),
                crate::model::quantize(t[1], 1e-3),
                crate::model::quantize(t[2], 1e-3),
                crate::model::quantize(t[3], 1e-3),
            ]
        } else {
            [0, 0, 0, 0]
        };
        let key = VKey { pos: pq, uv: uq, nrm: nq, uv1: uq1, uv2: uq2, tan: tq };
        if let Some(&existing) = map.get(&key) {
            old_to_new[i] = existing;
            report.double_points_joined += 1;
        } else {
            let ni = new_pos.len() as u32;
            map.insert(key, ni);
            old_to_new[i] = ni;
            new_pos.push(p);
            if has_uv {
                new_uv.push(part.uvs[i]);
            }
            if has_normals {
                new_norm.push(part.normals[i]);
            }
            if has_uv1 {
                new_uv1.push(part.uvs1[i]);
            }
            if has_uv2 {
                new_uv2.push(part.uvs2[i]);
            }
            if has_tan {
                new_tan.push(part.tangents[i]);
            }
            let pid = match pos_map.get(&pq) {
                Some(&id) => id,
                None => {
                    let id = pos_map.len() as u32;
                    pos_map.insert(pq, id);
                    id
                }
            };
            pos_ids.push(pid);
        }
    }

    if pos_ids.is_empty() {
        part.positions.clear();
        part.normals.clear();
        part.uvs.clear();
        part.uvs1.clear();
        part.uvs2.clear();
        part.tangents.clear();
        part.triangles.clear();
        return;
    }

    // Remap triangles to welded vertices.
    let mut tris: Vec<Triangle> = Vec::with_capacity(kept.len());
    for t in kept {
        let a = old_to_new[t.v[0] as usize];
        let b = old_to_new[t.v[1] as usize];
        let c = old_to_new[t.v[2] as usize];
        if a != u32::MAX && b != u32::MAX && c != u32::MAX {
            tris.push(Triangle { v: [a, b, c], material: t.material });
        } else {
            report.invalid_triangles_removed += 1;
        }
    }

    // Edge counts by point id, used to keep a removal from opening a boundary that was closed.
    let mut edge_counts: HashMap<u64, usize> = HashMap::with_capacity(tris.len() * 3 / 2 + 16);
    let count_tri = |t: &Triangle, add: bool, counts: &mut HashMap<u64, usize>| {
        let p = tri_pos(t, &pos_ids);
        for k in 0..3 {
            let u = p[k];
            let v = p[(k + 1) % 3];
            if u == v {
                continue;
            }
            let (key, _) = edge_key(u, v);
            if add {
                *counts.entry(key).or_insert(0) += 1;
            } else if let Some(c) = counts.get_mut(&key) {
                *c = c.saturating_sub(1);
            }
        }
    };
    for t in &tris {
        count_tri(t, true, &mut edge_counts);
    }
    let removable = |t: &Triangle, counts: &HashMap<u64, usize>| -> bool {
        let p = tri_pos(t, &pos_ids);
        let mut dec: [Option<(u64, usize)>; 3] = [None; 3];
        for k in 0..3 {
            let u = p[k];
            let v = p[(k + 1) % 3];
            if u == v {
                continue;
            }
            let (key, _) = edge_key(u, v);
            let slot = match dec.iter_mut().find(|d| matches!(d, Some((kk, _)) if *kk == key)) {
                Some(d) => d,
                None => {
                    let empty = dec.iter_mut().find(|d| d.is_none()).unwrap();
                    *empty = Some((key, 0));
                    dec.iter_mut().find(|d| matches!(d, Some((kk, _)) if *kk == key)).unwrap()
                }
            };
            if let Some((_, n)) = slot {
                *n += 1;
            }
        }
        for d in dec.into_iter().flatten() {
            let (key, n) = d;
            let old = counts.get(&key).copied().unwrap_or(0);
            let new = old.saturating_sub(n);
            // A closed edge (2 triangles) becoming an open edge is worse; leave that triangle.
            if old != 1 && new == 1 {
                return false;
            }
        }
        true
    };

    // Drop degenerate triangles (repeated point or exact zero area), unless that would open
    // an edge that was closed.
    let mut clean: Vec<Triangle> = Vec::with_capacity(tris.len());
    for t in tris {
        let p = tri_pos(&t, &pos_ids);
        let repeated = p[0] == p[1] || p[1] == p[2] || p[0] == p[2];
        let zero = if repeated {
            true
        } else {
            let a = new_pos[t.v[0] as usize];
            let b = new_pos[t.v[1] as usize];
            let c = new_pos[t.v[2] as usize];
            let u = [b[0] as f64 - a[0] as f64, b[1] as f64 - a[1] as f64, b[2] as f64 - a[2] as f64];
            let v = [c[0] as f64 - a[0] as f64, c[1] as f64 - a[1] as f64, c[2] as f64 - a[2] as f64];
            let cx = u[1] * v[2] - u[2] * v[1];
            let cy = u[2] * v[0] - u[0] * v[2];
            let cz = u[0] * v[1] - u[1] * v[0];
            !(cx * cx + cy * cy + cz * cz).is_finite() || (cx == 0.0 && cy == 0.0 && cz == 0.0)
        };
        if zero && removable(&t, &edge_counts) {
            report.degenerate_triangles_removed += 1;
            count_tri(&t, false, &mut edge_counts);
            continue;
        }
        clean.push(t);
    }

    // Drop double triangles (same three points, any winding), with the same guard.
    let mut seen: HashSet<[u32; 3]> = HashSet::with_capacity(clean.len());
    let mut deduped: Vec<Triangle> = Vec::with_capacity(clean.len());
    for t in clean {
        let mut key = tri_pos(&t, &pos_ids);
        key.sort_unstable();
        if seen.insert(key) {
            deduped.push(t);
        } else if removable(&t, &edge_counts) {
            report.double_triangles_removed += 1;
            count_tri(&t, false, &mut edge_counts);
        } else {
            deduped.push(t);
        }
    }
    let mut clean = deduped;
    if clean.is_empty() {
        part.positions.clear();
        part.normals.clear();
        part.uvs.clear();
        part.uvs1.clear();
        part.uvs2.clear();
        part.tangents.clear();
        part.triangles.clear();
        return;
    }

    // Make winding consistent per connected part (propagation over shared render edges).
    let edges = build_edges_render(&clean);
    let mut flip = vec![false; clean.len()];
    let mut visited = vec![false; clean.len()];
    let mut stack: Vec<u32> = Vec::new();
    let mut part_flips = 0usize;
    for start in 0..clean.len() {
        if visited[start] {
            continue;
        }
        visited[start] = true;
        stack.push(start as u32);
        while let Some(ti) = stack.pop() {
            let t = ti as usize;
            let p = clean[t].v;
            for k in 0..3 {
                let u = p[k];
                let v = p[(k + 1) % 3];
                if u == v {
                    continue;
                }
                let (key, _) = edge_key(u, v);
                let Some(info) = edges.get(&key) else { continue };
                if info.n != 2 {
                    continue;
                }
                let other = if info.tris[0] as usize == t {
                    info.tris[1]
                } else if info.tris[1] as usize == t {
                    info.tris[0]
                } else {
                    continue;
                };
                let d_self = if info.tris[0] as usize == t { info.dirs[0] } else { info.dirs[1] };
                let d_other = if info.tris[0] as usize == t { info.dirs[1] } else { info.dirs[0] };
                let want = flip[t] ^ (d_self == d_other);
                let oti = other as usize;
                if !visited[oti] {
                    visited[oti] = true;
                    flip[oti] = want;
                    stack.push(other);
                }
            }
        }
    }
    for (i, t) in clean.iter_mut().enumerate() {
        if flip[i] {
            t.v.swap(1, 2);
            part_flips += 1;
        }
    }
    report.faces_flipped += part_flips;

    // Close small holes.
    let edges = build_edges(&clean, &pos_ids);
    let _closed = close_holes(&mut clean, &new_pos, &pos_ids, &edges, report);

    // Turn closed connected parts so their volume is positive (outward). Open sheets keep
    // the side they had: their volume means nothing.
    let edges = build_edges_render(&clean);
    let mut comp = vec![u32::MAX; clean.len()];
    let mut components: Vec<Vec<u32>> = Vec::new();
    for start in 0..clean.len() {
        if comp[start] != u32::MAX {
            continue;
        }
        let cid = components.len() as u32;
        let mut list = Vec::new();
        let mut st = vec![start as u32];
        comp[start] = cid;
        while let Some(ti) = st.pop() {
            let t = ti as usize;
            list.push(ti);
            let p = clean[t].v;
            for k in 0..3 {
                let u = p[k];
                let v = p[(k + 1) % 3];
                if u == v {
                    continue;
                }
                let (key, _) = edge_key(u, v);
                let Some(info) = edges.get(&key) else { continue };
                if info.n != 2 {
                    continue;
                }
                let oti = if info.tris[0] as usize == t { info.tris[1] as usize } else { info.tris[0] as usize };
                if comp[oti] == u32::MAX {
                    comp[oti] = cid;
                    st.push(oti as u32);
                }
            }
        }
        components.push(list);
    }
    let vol_tol = (scale as f64).powi(3) * 1e-12;
    for list in &components {
        let mut is_closed = true;
        let mut volume = 0.0f64;
        for &ti in list {
            let t = &clean[ti as usize];
            let p = t.v;
            for k in 0..3 {
                let u = p[k];
                let v = p[(k + 1) % 3];
                let (key, _) = edge_key(u, v);
                if edges.get(&key).map(|e| e.n) != Some(2) {
                    is_closed = false;
                }
            }
            let a = new_pos[t.v[0] as usize];
            let b = new_pos[t.v[1] as usize];
            let c = new_pos[t.v[2] as usize];
            let (ax, ay, az) = (a[0] as f64, a[1] as f64, a[2] as f64);
            let (bx, by, bz) = (b[0] as f64, b[1] as f64, b[2] as f64);
            let (cx, cy, cz) = (c[0] as f64, c[1] as f64, c[2] as f64);
            let crx = by * cz - bz * cy;
            let cry = bz * cx - bx * cz;
            let crz = bx * cy - by * cx;
            volume += (ax * crx + ay * cry + az * crz) / 6.0;
        }
        if is_closed && volume.is_finite() && volume < -vol_tol {
            for &ti in list {
                clean[ti as usize].v.swap(1, 2);
                report.faces_flipped += 1;
                part_flips += 1;
            }
        }
    }

    let rebuild = !has_normals || need_normals || part_flips > 0;
    if rebuild {
        rebuild_normals(
            part,
            &clean,
            &new_pos,
            &new_uv,
            &new_norm,
            &new_uv1,
            &new_uv2,
            &pos_ids,
            has_uv,
            has_uv1,
            has_uv2,
        );
        report.normals_rebuilt += 1;
    } else {
        // Compact to referenced vertices only.
        let mut remap = vec![u32::MAX; new_pos.len()];
        let mut out_pos = Vec::with_capacity(new_pos.len());
        let mut out_norm = if has_normals { Vec::with_capacity(new_norm.len()) } else { Vec::new() };
        let mut out_uv = if has_uv { Vec::with_capacity(new_uv.len()) } else { Vec::new() };
        let mut out_uv1 = if has_uv1 { Vec::with_capacity(new_uv1.len()) } else { Vec::new() };
        let mut out_uv2 = if has_uv2 { Vec::with_capacity(new_uv2.len()) } else { Vec::new() };
        let mut out_tan = if has_tan { Vec::with_capacity(new_tan.len()) } else { Vec::new() };
        let mut out_tris = Vec::with_capacity(clean.len());
        for t in &clean {
            let mut nv = [0u32; 3];
            for k in 0..3 {
                let old = t.v[k] as usize;
                if remap[old] == u32::MAX {
                    let ni = out_pos.len() as u32;
                    remap[old] = ni;
                    out_pos.push(new_pos[old]);
                    if has_normals {
                        out_norm.push(new_norm[old]);
                    }
                    if has_uv {
                        out_uv.push(new_uv[old]);
                    }
                    if has_uv1 {
                        out_uv1.push(new_uv1[old]);
                    }
                    if has_uv2 {
                        out_uv2.push(new_uv2[old]);
                    }
                    if has_tan {
                        out_tan.push(new_tan[old]);
                    }
                }
                nv[k] = remap[old];
            }
            out_tris.push(Triangle { v: nv, material: t.material });
        }
        part.positions = out_pos;
        part.normals = out_norm;
        part.uvs = out_uv;
        part.uvs1 = out_uv1;
        part.uvs2 = out_uv2;
        part.tangents = out_tan;
        part.triangles = out_tris;
    }
}

#[derive(Clone, Copy)]
struct BoundaryEdge {
    start_pos: u32,
    end_pos: u32,
    start_v: u32,
    tri: u32,
}

fn close_holes(
    clean: &mut Vec<Triangle>,
    new_pos: &[[f32; 3]],
    pos_ids: &[u32],
    edges: &HashMap<u64, EdgeInfo>,
    report: &mut RepairReport,
) -> usize {
    let mut total_area = 0.0f64;
    for t in clean.iter() {
        let a = new_pos[t.v[0] as usize];
        let b = new_pos[t.v[1] as usize];
        let c = new_pos[t.v[2] as usize];
        let u = [b[0] as f64 - a[0] as f64, b[1] as f64 - a[1] as f64, b[2] as f64 - a[2] as f64];
        let v = [c[0] as f64 - a[0] as f64, c[1] as f64 - a[1] as f64, c[2] as f64 - a[2] as f64];
        let cx = u[1] * v[2] - u[2] * v[1];
        let cy = u[2] * v[0] - u[0] * v[2];
        let cz = u[0] * v[1] - u[1] * v[0];
        total_area += 0.5 * (cx * cx + cy * cy + cz * cz).sqrt();
    }
    let mut bedges: Vec<BoundaryEdge> = Vec::new();
    for (ti, t) in clean.iter().enumerate() {
        let p = tri_pos(t, pos_ids);
        for k in 0..3 {
            let u = p[k];
            let v = p[(k + 1) % 3];
            if u == v {
                continue;
            }
            let (key, _) = edge_key(u, v);
            if edges.get(&key).map(|e| e.n) == Some(1) {
                bedges.push(BoundaryEdge { start_pos: u, end_pos: v, start_v: t.v[k], tri: ti as u32 });
            }
        }
    }
    if bedges.is_empty() {
        return 0;
    }
    let mut out: HashMap<u32, Vec<usize>> = HashMap::new();
    for (i, e) in bedges.iter().enumerate() {
        out.entry(e.start_pos).or_default().push(i);
    }
    let mut used = vec![false; bedges.len()];
    let mut closed = 0usize;
    for start in 0..bedges.len() {
        if used[start] {
            continue;
        }
        let start_pos = bedges[start].start_pos;
        let mut cur = start;
        let mut chain: Vec<usize> = Vec::new();
        let mut ok = true;
        let mut is_closed = false;
        loop {
            if chain.len() > MAX_HOLE_EDGES {
                ok = false;
                break;
            }
            if used[cur] {
                ok = false;
                break;
            }
            used[cur] = true;
            chain.push(cur);
            let next_pos = bedges[cur].end_pos;
            if next_pos == start_pos {
                is_closed = true;
                break;
            }
            let mut next = None;
            let mut count = 0usize;
            if let Some(list) = out.get(&next_pos) {
                for &j in list {
                    if !used[j] {
                        count += 1;
                        next = Some(j);
                    }
                }
            }
            if count != 1 {
                ok = false;
                break;
            }
            cur = next.unwrap();
        }
        if !ok || !is_closed || chain.len() < 3 {
            continue;
        }
        let k = chain.len();
        let loop_v: Vec<u32> = chain.iter().map(|&e| bedges[e].start_v).collect();
        // Distinct positions only.
        let mut seen_pos = HashSet::new();
        if !chain.iter().all(|&e| seen_pos.insert(bedges[e].start_pos)) {
            continue;
        }
        // Do not mistake the outer rim of an open sheet for a small hole: when the loop
        // encloses a large part of the surface it is the sheet's own outline, not a hole.
        let mut area_vec = [0.0f64; 3];
        for i in 0..k {
            let a = new_pos[loop_v[i] as usize];
            let b = new_pos[loop_v[(i + 1) % k] as usize];
            let (ax, ay, az) = (a[0] as f64, a[1] as f64, a[2] as f64);
            let (bx, by, bz) = (b[0] as f64, b[1] as f64, b[2] as f64);
            area_vec[0] += ay * bz - az * by;
            area_vec[1] += az * bx - ax * bz;
            area_vec[2] += ax * by - ay * bx;
        }
        let loop_area = 0.5 * (area_vec[0] * area_vec[0] + area_vec[1] * area_vec[1] + area_vec[2] * area_vec[2]).sqrt();
        // The outer rim of an open sheet encloses a large part of the surface; the open end
        // of a thin tube encloses almost none. Only a real missing face sits in between.
        if total_area > 0.0 && (loop_area > 0.4 * total_area || loop_area < 0.02 * total_area) {
            continue;
        }
        // New patch runs opposite to the boundary loop: [0, k-1, k-2, ..., 1].
        let ord: Vec<usize> = (0..k).map(|i| if i == 0 { 0 } else { k - i }).collect();
        let verts: Vec<u32> = ord.iter().map(|&i| loop_v[i]).collect();
        let pts: Vec<[f32; 3]> = verts.iter().map(|&v| new_pos[v as usize]).collect();
        let tri_idx = triangulate_polygon(&pts);
        if tri_idx.is_empty() {
            continue;
        }
        let material = clean[bedges[chain[0]].tri as usize].material;
        for [a, b, c] in tri_idx {
            clean.push(Triangle { v: [verts[a], verts[b], verts[c]], material });
        }
        report.holes_closed += 1;
        closed += 1;
    }
    closed
}

/// Ear clipping in the plane best aligned with the polygon; falls back to a fan for odd
/// polygons. Returns triangles as indices into `pts` in the polygon's winding.
fn triangulate_polygon(pts: &[[f32; 3]]) -> Vec<[usize; 3]> {
    let k = pts.len();
    if k < 3 {
        return Vec::new();
    }
    if k == 3 {
        return vec![[0, 1, 2]];
    }
    let mut n = [0.0f64; 3];
    for i in 0..k {
        let a = pts[i];
        let b = pts[(i + 1) % k];
        let (ax, ay, az) = (a[0] as f64, a[1] as f64, a[2] as f64);
        let (bx, by, bz) = (b[0] as f64, b[1] as f64, b[2] as f64);
        n[0] += (ay - by) * (az + bz);
        n[1] += (az - bz) * (ax + bx);
        n[2] += (ax - bx) * (ay + by);
    }
    let mut drop = 0;
    if n[1].abs() > n[drop].abs() {
        drop = 1;
    }
    if n[2].abs() > n[drop].abs() {
        drop = 2;
    }
    let p2: Vec<[f64; 2]> = pts
        .iter()
        .map(|p| match drop {
            0 => [p[1] as f64, p[2] as f64],
            1 => [p[2] as f64, p[0] as f64],
            _ => [p[0] as f64, p[1] as f64],
        })
        .collect();
    if !p2.iter().all(|p| p[0].is_finite() && p[1].is_finite()) {
        return fan(k);
    }
    let mut area2 = 0.0f64;
    for i in 0..k {
        let a = p2[i];
        let b = p2[(i + 1) % k];
        area2 += a[0] * b[1] - b[0] * a[1];
    }
    if area2.abs() <= 1e-18 {
        return fan(k);
    }
    let sign = if area2 >= 0.0 { 1.0 } else { -1.0 };
    let mut idx: Vec<usize> = (0..k).collect();
    let mut out: Vec<[usize; 3]> = Vec::with_capacity(k - 2);
    let mut guard = 0usize;
    let max_guard = k * k + 8;
    while idx.len() > 3 && guard < max_guard {
        guard += 1;
        let m = idx.len();
        let mut clipped = false;
        for i in 0..m {
            let ip = idx[(i + m - 1) % m];
            let ic = idx[i];
            let inx = idx[(i + 1) % m];
            let a = p2[ip];
            let b = p2[ic];
            let c = p2[inx];
            let cross = (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
            if cross * sign <= 1e-14 {
                continue;
            }
            let mut inside = false;
            for &j in &idx {
                if j == ip || j == ic || j == inx {
                    continue;
                }
                let p = p2[j];
                let c1 = ((b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0])) * sign;
                let c2 = ((c[0] - b[0]) * (p[1] - b[1]) - (c[1] - b[1]) * (p[0] - b[0])) * sign;
                let c3 = ((a[0] - c[0]) * (p[1] - c[1]) - (a[1] - c[1]) * (p[0] - c[0])) * sign;
                if c1 >= -1e-14 && c2 >= -1e-14 && c3 >= -1e-14 {
                    inside = true;
                    break;
                }
            }
            if inside {
                continue;
            }
            out.push([ip, ic, inx]);
            idx.remove(i);
            clipped = true;
            break;
        }
        if !clipped {
            break;
        }
    }
    if idx.len() == 3 {
        out.push([idx[0], idx[1], idx[2]]);
    } else if idx.len() > 3 {
        for i in 1..idx.len() - 1 {
            out.push([idx[0], idx[i], idx[i + 1]]);
        }
    }
    out
}

fn fan(k: usize) -> Vec<[usize; 3]> {
    (1..k.saturating_sub(1)).map(|i| [0, i, i + 1]).collect()
}

#[allow(clippy::too_many_arguments)]
fn rebuild_normals(
    part: &mut Part,
    clean: &[Triangle],
    new_pos: &[[f32; 3]],
    new_uv: &[[f32; 2]],
    _new_norm: &[[f32; 3]],
    new_uv1: &[[f32; 2]],
    new_uv2: &[[f32; 2]],
    pos_ids: &[u32],
    has_uv: bool,
    has_uv1: bool,
    has_uv2: bool,
) {
    let pcount = pos_ids.iter().copied().max().unwrap_or(0) as usize + 1;
    let mut incident: Vec<Vec<u32>> = vec![Vec::new(); pcount];
    let mut fnorm: Vec<[f64; 3]> = Vec::with_capacity(clean.len());
    let mut fvec: Vec<[f64; 3]> = Vec::with_capacity(clean.len());
    for (ti, t) in clean.iter().enumerate() {
        let a = new_pos[t.v[0] as usize];
        let b = new_pos[t.v[1] as usize];
        let c = new_pos[t.v[2] as usize];
        let u = [b[0] as f64 - a[0] as f64, b[1] as f64 - a[1] as f64, b[2] as f64 - a[2] as f64];
        let v = [c[0] as f64 - a[0] as f64, c[1] as f64 - a[1] as f64, c[2] as f64 - a[2] as f64];
        let cross = [
            (u[1] * v[2] - u[2] * v[1]) * 0.5,
            (u[2] * v[0] - u[0] * v[2]) * 0.5,
            (u[0] * v[1] - u[1] * v[0]) * 0.5,
        ];
        let len = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]).sqrt();
        let unit = if len.is_finite() && len > 0.0 {
            [cross[0] / len, cross[1] / len, cross[2] / len]
        } else {
            [0.0, 0.0, 1.0]
        };
        fnorm.push(unit);
        fvec.push(cross);
        for k in 0..3 {
            incident[pos_ids[t.v[k] as usize] as usize].push(ti as u32);
        }
    }
    let crease_cos = (CREASE_ANGLE_DEG as f64).to_radians().cos();

    let mut out_pos: Vec<[f32; 3]> = Vec::with_capacity(clean.len());
    let mut out_norm: Vec<[f32; 3]> = Vec::with_capacity(clean.len());
    let mut out_uv: Vec<[f32; 2]> = Vec::new();
    if has_uv {
        out_uv.reserve(clean.len());
    }
    let mut out_uv1: Vec<[f32; 2]> = Vec::new();
    if has_uv1 {
        out_uv1.reserve(clean.len());
    }
    let mut out_uv2: Vec<[f32; 2]> = Vec::new();
    if has_uv2 {
        out_uv2.reserve(clean.len());
    }
    let mut keymap: HashMap<(u32, i32, i32, i32), u32> = HashMap::with_capacity(clean.len());
    let mut out_tris: Vec<Triangle> = Vec::with_capacity(clean.len());

    for (ti, t) in clean.iter().enumerate() {
        let mut nv = [0u32; 3];
        for k in 0..3 {
            let old_v = t.v[k];
            let pid = pos_ids[old_v as usize] as usize;
            let inc = &incident[pid];
            let this_n = fnorm[ti];
            let mut s = [0.0f64; 3];
            if inc.len() > 64 {
                for &t2 in inc {
                    let f = fvec[t2 as usize];
                    s[0] += f[0];
                    s[1] += f[1];
                    s[2] += f[2];
                }
            } else {
                for &t2 in inc {
                    let other = fnorm[t2 as usize];
                    let dot = this_n[0] * other[0] + this_n[1] * other[1] + this_n[2] * other[2];
                    if dot >= crease_cos {
                        let f = fvec[t2 as usize];
                        s[0] += f[0];
                        s[1] += f[1];
                        s[2] += f[2];
                    }
                }
            }
            let len = (s[0] * s[0] + s[1] * s[1] + s[2] * s[2]).sqrt();
            let n = if len.is_finite() && len > 1e-12 {
                [(s[0] / len) as f32, (s[1] / len) as f32, (s[2] / len) as f32]
            } else {
                [this_n[0] as f32, this_n[1] as f32, this_n[2] as f32]
            };
            let n = if n.iter().all(|c| c.is_finite()) { n } else { [0.0, 1.0, 0.0] };
            let key = (
                old_v,
                (n[0] as f64 * 10000.0).round() as i32,
                (n[1] as f64 * 10000.0).round() as i32,
                (n[2] as f64 * 10000.0).round() as i32,
            );
            let idx = match keymap.get(&key) {
                Some(&i) => i,
                None => {
                    let i = out_pos.len() as u32;
                    out_pos.push(new_pos[old_v as usize]);
                    out_norm.push(n);
                    if has_uv {
                        out_uv.push(new_uv[old_v as usize]);
                    }
                    if has_uv1 {
                        out_uv1.push(new_uv1[old_v as usize]);
                    }
                    if has_uv2 {
                        out_uv2.push(new_uv2[old_v as usize]);
                    }
                    keymap.insert(key, i);
                    i
                }
            };
            nv[k] = idx;
        }
        out_tris.push(Triangle { v: nv, material: t.material });
    }
    part.positions = out_pos;
    part.normals = out_norm;
    part.uvs = if has_uv { out_uv } else { Vec::new() };
    part.uvs1 = if has_uv1 { out_uv1 } else { Vec::new() };
    part.uvs2 = if has_uv2 { out_uv2 } else { Vec::new() };
    // Tangents depend on the normals they were made for; leave them out when normals are new.
    part.tangents = Vec::new();
    part.triangles = out_tris;
}
