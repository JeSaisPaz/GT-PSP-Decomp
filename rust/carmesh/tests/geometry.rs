//! Geometry, GLB round trip, repair, simplify, fit, split and guessing tests on generated
//! shapes: a cube with a missing face, a sphere with turned faces, joined parts, and a
//! car-like body with four cylinders.

use std::collections::HashMap;

use serde_json::json;
use carmesh::*;

// ----------------------------- geometry helpers -----------------------------

fn cross(a: [f64; 3], b: [f64; 3]) -> [f64; 3] {
    [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
}

fn area_vec(p0: [f32; 3], p1: [f32; 3], p2: [f32; 3]) -> [f64; 3] {
    let u = [p1[0] as f64 - p0[0] as f64, p1[1] as f64 - p0[1] as f64, p1[2] as f64 - p0[2] as f64];
    let v = [p2[0] as f64 - p0[0] as f64, p2[1] as f64 - p0[1] as f64, p2[2] as f64 - p0[2] as f64];
    let c = cross(u, v);
    [c[0] * 0.5, c[1] * 0.5, c[2] * 0.5]
}

fn part_area(part: &Part) -> f64 {
    part.triangles
        .iter()
        .filter(|t| t.v.iter().all(|&i| (i as usize) < part.positions.len()))
        .map(|t| {
            let a = area_vec(part.positions[t.v[0] as usize], part.positions[t.v[1] as usize], part.positions[t.v[2] as usize]);
            (a[0] * a[0] + a[1] * a[1] + a[2] * a[2]).sqrt()
        })
        .sum()
}

fn part_volume(part: &Part) -> f64 {
    let mut v = 0.0;
    for t in &part.triangles {
        if t.v.iter().any(|&i| (i as usize) >= part.positions.len()) {
            continue;
        }
        let a = part.positions[t.v[0] as usize];
        let b = part.positions[t.v[1] as usize];
        let c = part.positions[t.v[2] as usize];
        let (ax, ay, az) = (a[0] as f64, a[1] as f64, a[2] as f64);
        let (bx, by, bz) = (b[0] as f64, b[1] as f64, b[2] as f64);
        let (cx, cy, cz) = (c[0] as f64, c[1] as f64, c[2] as f64);
        v += (ax * (by * cz - bz * cy) + ay * (bz * cx - bx * cz) + az * (bx * cy - by * cx)) / 6.0;
    }
    v
}

fn qkey(p: [f32; 3]) -> [i64; 3] {
    [(p[0] as f64 * 1e5).round() as i64, (p[1] as f64 * 1e5).round() as i64, (p[2] as f64 * 1e5).round() as i64]
}

/// (boundary edges, non-manifold edges) over shared points.
fn edge_stats(part: &Part) -> (usize, usize) {
    let mut counts: HashMap<([i64; 3], [i64; 3]), usize> = HashMap::new();
    for t in &part.triangles {
        let p = [t.v[0] as usize, t.v[1] as usize, t.v[2] as usize];
        if p.iter().any(|&i| i >= part.positions.len()) {
            continue;
        }
        for k in 0..3 {
            let a = qkey(part.positions[p[k]]);
            let b = qkey(part.positions[p[(k + 1) % 3]]);
            let key = if a <= b { (a, b) } else { (b, a) };
            *counts.entry(key).or_insert(0) += 1;
        }
    }
    let boundary = counts.values().filter(|&&c| c == 1).count();
    let nonmanifold = counts.values().filter(|&&c| c > 2).count();
    (boundary, nonmanifold)
}

fn orient_outward(positions: &[[f32; 3]], tris: &mut [[u32; 3]], center: [f32; 3]) {
    for t in tris.iter_mut() {
        let p0 = positions[t[0] as usize];
        let p1 = positions[t[1] as usize];
        let p2 = positions[t[2] as usize];
        let n = area_vec(p0, p1, p2);
        let cx = (p0[0] as f64 + p1[0] as f64 + p2[0] as f64) / 3.0 - center[0] as f64;
        let cy = (p0[1] as f64 + p1[1] as f64 + p2[1] as f64) / 3.0 - center[1] as f64;
        let cz = (p0[2] as f64 + p1[2] as f64 + p2[2] as f64) / 3.0 - center[2] as f64;
        if n[0] * cx + n[1] * cy + n[2] * cz < 0.0 {
            t.swap(1, 2);
        }
    }
}

fn box_geometry(center: [f32; 3], size: [f32; 3]) -> (Vec<[f32; 3]>, Vec<[u32; 3]>) {
    let mut positions = Vec::with_capacity(8);
    for i in 0..8 {
        positions.push([
            center[0] + if i & 1 == 0 { -0.5 } else { 0.5 } * size[0],
            center[1] + if i & 2 == 0 { -0.5 } else { 0.5 } * size[1],
            center[2] + if i & 4 == 0 { -0.5 } else { 0.5 } * size[2],
        ]);
    }
    let mut tris = vec![
        [0, 1, 5], [0, 5, 4], // y-
        [2, 3, 7], [2, 7, 6], // y+
        [0, 2, 3], [0, 3, 1], // z-
        [4, 6, 7], [4, 7, 5], // z+
        [0, 2, 6], [0, 6, 4], // x-
        [1, 3, 7], [1, 7, 5], // x+
    ];
    orient_outward(&positions, &mut tris, center);
    (positions, tris)
}

fn box_part(name: &str, center: [f32; 3], size: [f32; 3], material: Option<u32>) -> Part {
    let (positions, tris) = box_geometry(center, size);
    Part {
        name: name.to_string(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tris.into_iter().map(|v| Triangle { v, material }).collect(),
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    }
}

/// Closed cylinder with its axis along `axis`, radial in the other two axes.
fn cylinder_geometry(center: [f32; 3], axis: usize, radius: f32, width: f32, segments: usize) -> (Vec<[f32; 3]>, Vec<[u32; 3]>) {
    let ua = (axis + 1) % 3;
    let va = (axis + 2) % 3;
    let n = segments.max(3);
    let mut positions = Vec::with_capacity(2 * n + 2);
    for side in [-0.5f32, 0.5] {
        for j in 0..n {
            let a = std::f32::consts::TAU * j as f32 / n as f32;
            let mut p = center;
            p[axis] = center[axis] + side * width;
            p[ua] = center[ua] + radius * a.cos();
            p[va] = center[va] + radius * a.sin();
            positions.push(p);
        }
    }
    let c0 = positions.len() as u32;
    positions.push({
        let mut p = center;
        p[axis] = center[axis] - 0.5 * width;
        p
    });
    let c1 = positions.len() as u32;
    positions.push({
        let mut p = center;
        p[axis] = center[axis] + 0.5 * width;
        p
    });
    let mut tris = Vec::new();
    for j in 0..n {
        let jn = (j + 1) % n;
        let a = j as u32;
        let b = jn as u32;
        let c = (n + j) as u32;
        let d = (n + jn) as u32;
        tris.push([a, b, d]);
        tris.push([a, d, c]);
        tris.push([c0, b, a]);
        tris.push([c1, c, d]);
    }
    orient_outward(&positions, &mut tris, center);
    (positions, tris)
}

fn cylinder_part(name: &str, center: [f32; 3], axis: usize, radius: f32, width: f32, segments: usize, material: Option<u32>) -> Part {
    let (positions, tris) = cylinder_geometry(center, axis, radius, width, segments);
    Part {
        name: name.to_string(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tris.into_iter().map(|v| Triangle { v, material }).collect(),
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    }
}

fn sphere_part(name: &str, stacks: usize, slices: usize) -> Part {
    let mut positions = vec![[0.0, 1.0, 0.0]];
    for i in 1..stacks {
        let theta = std::f32::consts::PI * i as f32 / stacks as f32;
        for j in 0..slices {
            let phi = std::f32::consts::TAU * j as f32 / slices as f32;
            positions.push([theta.sin() * phi.cos(), theta.cos(), theta.sin() * phi.sin()]);
        }
    }
    let bottom = positions.len() as u32;
    positions.push([0.0, -1.0, 0.0]);
    let ring = |i: usize, j: usize| -> u32 { 1 + (i - 1) as u32 * slices as u32 + (j % slices) as u32 };
    let mut tris = Vec::new();
    for j in 0..slices {
        tris.push([0, ring(1, j), ring(1, j + 1)]);
    }
    for i in 1..stacks - 1 {
        for j in 0..slices {
            let a = ring(i, j);
            let b = ring(i, j + 1);
            let c = ring(i + 1, j);
            let d = ring(i + 1, j + 1);
            tris.push([a, b, d]);
            tris.push([a, d, c]);
        }
    }
    for j in 0..slices {
        tris.push([bottom, ring(stacks - 1, j + 1), ring(stacks - 1, j)]);
    }
    orient_outward(&positions, &mut tris, [0.0; 3]);
    Part {
        name: name.to_string(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tris.into_iter().map(|v| Triangle { v, material: Some(0) }).collect(),
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    }
}

fn model_with(parts: Vec<Part>, materials: Vec<Material>) -> Model {
    Model { parts, materials, glb: GlbKeep::default() }
}

// ----------------------------- repair -----------------------------

#[test]
fn cube_with_missing_face_is_closed_and_keeps_area() {
    let (positions, tris) = box_geometry([0.0; 3], [2.0, 2.0, 2.0]);
    // Drop the right face (the last-but-two pair by our table: indices 10, 11 are right? pick
    // faces by normal +X instead of relying on order).
    let mut kept = Vec::new();
    for t in tris {
        let p0 = positions[t[0] as usize];
        let p1 = positions[t[1] as usize];
        let p2 = positions[t[2] as usize];
        let n = area_vec(p0, p1, p2);
        if n[0] > 0.5 {
            continue; // +X face missing
        }
        kept.push(Triangle { v: t, material: Some(0) });
    }
    let part = Part {
        name: "cube".to_string(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: kept,
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    assert_eq!(part.triangles.len(), 10);
    let mut model = model_with(vec![part], vec![Material::default()]);
    let report = repair_model(&mut model);
    let p = &model.parts[0];
    assert_eq!(report.holes_closed, 1, "one 4-edge hole closed");
    assert_eq!(p.triangles.len(), 12);
    assert_eq!(edge_stats(p), (0, 0), "cube must be closed after repair");
    assert!((part_area(p) - 24.0).abs() < 1e-4, "area {}", part_area(p));
    assert!(part_volume(p) > 0.0, "outward orientation, volume {}", part_volume(p));
    assert_eq!(p.normals.len(), p.positions.len());
    assert!(p.normals.iter().all(|n| {
        let l = (n[0] * n[0] + n[1] * n[1] + n[2] * n[2]).sqrt();
        (l - 1.0).abs() < 1e-3
    }));
    // Flat cube faces: each rebuilt normal agrees with its face normal (> crease 60°).
    for t in &p.triangles {
        let a = p.positions[t.v[0] as usize];
        let b = p.positions[t.v[1] as usize];
        let c = p.positions[t.v[2] as usize];
        let n = area_vec(a, b, c);
        let l = (n[0] * n[0] + n[1] * n[1] + n[2] * n[2]).sqrt();
        assert!(l > 0.0);
        for &vi in &t.v {
            let vn = p.normals[vi as usize];
            let dot = (vn[0] as f64 * n[0] + vn[1] as f64 * n[1] + vn[2] as f64 * n[2]) / l;
            assert!(dot > 0.99, "flat face normal {dot}");
        }
    }
    assert!(report.normals_rebuilt >= 1);
    assert_eq!(report.non_finite_removed, 0);
}

#[test]
fn double_points_degenerate_and_double_triangles_are_cleaned() {
    // Cube with 24 separate vertices (4 per face), a duplicate triangle and a degenerate one.
    let (positions, tris) = box_geometry([0.0; 3], [2.0, 2.0, 2.0]);
    let mut pos = Vec::new();
    let mut tri = Vec::new();
    for t in &tris {
        let base = pos.len() as u32;
        for &vi in t {
            pos.push(positions[vi as usize]);
        }
        tri.push(Triangle { v: [base, base + 1, base + 2], material: None });
    }
    // Duplicate a triangle with fresh vertices at the same points, and add a degenerate one.
    let base = pos.len() as u32;
    for &vi in &tris[0] {
        pos.push(positions[vi as usize]);
    }
    tri.push(Triangle { v: [base, base + 1, base + 2], material: None });
    tri.push(Triangle { v: [base, base, base], material: None });
    let part = Part {
        name: "cube".to_string(),
        positions: pos,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tri,
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    let mut model = model_with(vec![part], vec![]);
    let report = repair_model(&mut model);
    let p = &model.parts[0];
    assert_eq!(report.degenerate_triangles_removed, 1);
    assert_eq!(report.double_triangles_removed, 1);
    assert!(report.double_points_joined >= 16, "joined {}", report.double_points_joined);
    assert_eq!(p.triangles.len(), 12);
    assert_eq!(edge_stats(p), (0, 0));
    assert!((part_area(p) - 24.0).abs() < 1e-4);
    assert!(part_volume(p) > 0.0);
}

#[test]
fn sphere_with_turned_faces_is_made_consistent_and_outward() {
    let mut part = sphere_part("sphere", 10, 16);
    // Turn every 7th triangle.
    for (i, t) in part.triangles.iter_mut().enumerate() {
        if i % 7 == 3 {
            t.v.swap(1, 2);
        }
    }
    // Broken normals: some NaN, some zero length.
    part.normals = vec![[f32::NAN, 0.0, 0.0]; part.positions.len()];
    let mut model = model_with(vec![part], vec![Material::default()]);
    let report = repair_model(&mut model);
    let p = &model.parts[0];
    assert!(report.faces_flipped > 0);
    assert!(report.normals_rebuilt >= 1);
    assert!(report.non_finite_removed > 0);
    assert_eq!(edge_stats(p), (0, 0));
    assert!(part_volume(p) > 3.5, "outward sphere volume {}", part_volume(p));
    // Every face points away from the centre.
    for t in &p.triangles {
        let a = p.positions[t.v[0] as usize];
        let b = p.positions[t.v[1] as usize];
        let c = p.positions[t.v[2] as usize];
        let n = area_vec(a, b, c);
        let cx = (a[0] as f64 + b[0] as f64 + c[0] as f64) / 3.0;
        let cy = (a[1] as f64 + b[1] as f64 + c[1] as f64) / 3.0;
        let cz = (a[2] as f64 + b[2] as f64 + c[2] as f64) / 3.0;
        assert!(n[0] * cx + n[1] * cy + n[2] * cz > 0.0);
    }
    assert_eq!(p.normals.len(), p.positions.len());
    for (i, n) in p.normals.iter().enumerate() {
        assert!(n.iter().all(|v| v.is_finite()));
        let l = (n[0] * n[0] + n[1] * n[1] + n[2] * n[2]).sqrt();
        assert!((l - 1.0).abs() < 1e-2, "normal length {l}");
        let pos = p.positions[i];
        let pl = (pos[0] * pos[0] + pos[1] * pos[1] + pos[2] * pos[2]).sqrt();
        let dot = (pos[0] * n[0] + pos[1] * n[1] + pos[2] * n[2]) / pl;
        assert!(dot > 0.7, "sphere normal points out: {dot}");
    }
}

#[test]
fn two_joined_parts_are_oriented_separately_and_open_sheets_not_fooled() {
    // One part with two disjoint cubes: the second has every face turned inward.
    let (p1, t1) = box_geometry([-2.0, 0.0, 0.0], [1.6, 1.6, 1.6]);
    let (p2, t2) = box_geometry([2.0, 0.0, 0.0], [1.6, 1.6, 1.6]);
    let mut pos = p1;
    let mut tris: Vec<Triangle> = t1.into_iter().map(|v| Triangle { v, material: Some(0) }).collect();
    let off = pos.len() as u32;
    pos.extend(p2);
    for t in t2 {
        // All faces of the second cube turned inward.
        tris.push(Triangle { v: [t[0] + off, t[2] + off, t[1] + off], material: Some(0) });
    }
    let part = Part {
        name: "joined".to_string(),
        positions: pos,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tris,
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    let mut model = model_with(vec![part], vec![]);
    let report = repair_model(&mut model);
    let p = &model.parts[0];
    assert_eq!(edge_stats(p), (0, 0));
    // Compute per-component signed volumes from triangle centroids x sign.
    let mut left_vol = 0.0;
    let mut right_vol = 0.0;
    for t in &p.triangles {
        let a = p.positions[t.v[0] as usize];
        let b = p.positions[t.v[1] as usize];
        let c = p.positions[t.v[2] as usize];
        let (ax, ay, az) = (a[0] as f64, a[1] as f64, a[2] as f64);
        let (bx, by, bz) = (b[0] as f64, b[1] as f64, b[2] as f64);
        let (cx, cy, cz) = (c[0] as f64, c[1] as f64, c[2] as f64);
        let v = (ax * (by * cz - bz * cy) + ay * (bz * cx - bx * cz) + az * (bx * cy - by * cx)) / 6.0;
        if (a[0] + b[0] + c[0]) < 0.0 {
            left_vol += v;
        } else {
            right_vol += v;
        }
    }
    assert!(left_vol > 0.0 && right_vol > 0.0, "left {left_vol} right {right_vol}");
    assert_eq!(report.faces_flipped, 12, "only the inward cube turned");

    // Open flat sheet with the first triangle facing down and the rest up: consistent
    // winding wants all facing the seed's side; it must not be blindly turned outward.
    let mut positions = Vec::new();
    let mut tris = Vec::new();
    for y in 0..2 {
        for x in 0..2 {
            let base = positions.len() as u32;
            positions.push([x as f32, 0.0, y as f32]);
            positions.push([x as f32 + 1.0, 0.0, y as f32]);
            positions.push([x as f32 + 1.0, 0.0, y as f32 + 1.0]);
            positions.push([x as f32, 0.0, y as f32 + 1.0]);
            // Up-facing (normal -Y? compute): (0,0,0),(1,0,0),(1,0,1): cross = (0,-1,0).
            tris.push(Triangle { v: [base, base + 1, base + 2], material: None });
            tris.push(Triangle { v: [base, base + 2, base + 3], material: None });
        }
    }
    // Turn only the first triangle over.
    tris[0].v.swap(1, 2);
    let sheet = Part {
        name: "sheet".to_string(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tris,
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    let mut model = model_with(vec![sheet], vec![]);
    let report = repair_model(&mut model);
    let p = &model.parts[0];
    assert_eq!(edge_stats(p), (8, 0), "open sheet keeps its boundary");
    let mut down = 0;
    let mut up = 0;
    for t in &p.triangles {
        let n = area_vec(p.positions[t.v[0] as usize], p.positions[t.v[1] as usize], p.positions[t.v[2] as usize]);
        if n[1] < 0.0 {
            down += 1;
        } else if n[1] > 0.0 {
            up += 1;
        }
    }
    assert!(down == p.triangles.len() || up == p.triangles.len(), "consistent winding");
    assert_eq!(up, p.triangles.len(), "seed (first triangle) faced up; do not turn blindly");
    assert_eq!(report.faces_flipped, 7);
}

#[test]
fn nan_and_infinite_values_are_removed() {
    let mut part = box_part("odd", [0.0; 3], [1.0, 1.0, 1.0], Some(0));
    part.positions[0] = [f32::NAN, 0.0, 0.0];
    part.positions.push([f32::INFINITY, 0.0, 0.0]);
    part.triangles.push(Triangle { v: [0, 8, 1], material: None });
    part.normals = vec![[f32::INFINITY, 1.0, 0.0]; part.positions.len()];
    part.uvs = vec![[f32::NAN, 0.5]; part.positions.len()];
    let mut model = model_with(vec![part], vec![]);
    let report = repair_model(&mut model);
    assert!(report.non_finite_removed >= 4);
    assert!(report.invalid_triangles_removed >= 1);
    let p = &model.parts[0];
    assert!(p.positions.iter().all(|v| v.iter().all(|c| c.is_finite())));
    assert!(p.normals.iter().all(|v| v.iter().all(|c| c.is_finite())));
    assert!(p.uvs.iter().all(|v| v.iter().all(|c| c.is_finite())));
    assert!(p.triangles.iter().all(|t| t.v.iter().all(|&i| (i as usize) < p.positions.len())));
}

// ----------------------------- simplify -----------------------------

#[test]
fn sphere_simplified_keeps_shape_area_and_closes() {
    let part = sphere_part("sphere", 32, 64);
    let original_tris = part.triangles.len();
    let original_area = part_area(&part);
    let model = model_with(vec![part], vec![Material::default()]);
    let target = original_tris / 10;
    let out = simplify_model(&model, target);
    let p = &out.parts[0];
    assert_eq!(p.name, "sphere");
    assert!(p.triangles.len() <= target, "triangles {} target {target}", p.triangles.len());
    assert!(p.triangles.len() > target / 3, "not collapsed to nothing: {}", p.triangles.len());
    assert_eq!(edge_stats(p), (0, 0), "closed after simplification");
    let area = part_area(p);
    let rel = (area - original_area).abs() / original_area;
    assert!(rel < 0.05, "area changed {rel}");
    for v in &p.positions {
        let r = (v[0] * v[0] + v[1] * v[1] + v[2] * v[2]).sqrt();
        assert!((r - 1.0).abs() < 0.06, "radial error at {v:?}: {r}");
    }
    // Deterministic.
    let out2 = simplify_model(&model, target);
    assert_eq!(out, out2);
}

#[test]
fn make_lods_gives_three_versions() {
    let part = sphere_part("sphere", 32, 64);
    let n = part.triangles.len();
    let model = model_with(vec![part], vec![Material::default()]);
    let lods = make_lods_model(&model);
    let counts: Vec<usize> = lods.iter().map(|m| m.triangle_count()).collect();
    assert!(counts[0] <= n / 2 && counts[1] <= n / 4 && counts[2] <= n / 8, "{counts:?}");
    assert!(counts[2] < counts[1] && counts[1] < counts[0], "{counts:?}");
    for lod in &lods {
        assert_eq!(lod.parts[0].name, "sphere");
        assert_eq!(edge_stats(&lod.parts[0]), (0, 0));
    }
}

#[test]
fn simplify_keeps_outline_uv_seam_and_material_border() {
    // Two half-grids meeting at x = 0 with duplicate vertices on the seam (different uv) and
    // different materials left/right. Open sheet (outline preserved by boundary quadrics).
    let nx = 12;
    let ny = 12;
    let mut positions = Vec::new();
    let mut uvs = Vec::new();
    let mut tris = Vec::new();
    let mut add_half = |x0: f32, x1: f32, u0: f32, u1: f32, material: u32| {
        let base = positions.len() as u32;
        let cols = nx / 2 + 1;
        for j in 0..=ny {
            for i in 0..cols {
                let tx = i as f32 / (cols - 1) as f32;
                let ty = j as f32 / ny as f32;
                positions.push([x0 + (x1 - x0) * tx, -1.0 + 2.0 * ty, 0.0]);
                uvs.push([u0 + (u1 - u0) * tx, ty]);
            }
        }
        for j in 0..ny {
            for i in 0..cols - 1 {
                let a = base + (j * cols + i) as u32;
                let b = a + 1;
                let c = a + cols as u32;
                let d = c + 1;
                tris.push(Triangle { v: [a, c, b], material: Some(material) });
                tris.push(Triangle { v: [b, c, d], material: Some(material) });
            }
        }
    };
    add_half(-1.0, 0.0, 0.0, 1.0, 0);
    add_half(0.0, 1.0, 0.0, 1.0, 1);
    let part = Part {
        name: "sheet".to_string(),
        positions,
        normals: Vec::new(),
        uvs,
        triangles: tris,
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    let n = part.triangles.len();
    let model = model_with(vec![part], vec![Material { name: "A".into(), ..Default::default() }, Material { name: "B".into(), ..Default::default() }]);
    let out = simplify_model(&model, n / 3);
    let p = &out.parts[0];
    assert!(p.triangles.len() <= n / 3, "tris {} target {}", p.triangles.len(), n / 3);
    assert!(p.triangles.iter().any(|t| t.material == Some(0)));
    assert!(p.triangles.iter().any(|t| t.material == Some(1)));
    // Outline kept: bounding box stays within 1e-2 of the square.
    let mut mn = [f32::INFINITY; 3];
    let mut mx = [f32::NEG_INFINITY; 3];
    for v in &p.positions {
        for a in 0..3 {
            mn[a] = mn[a].min(v[a]);
            mx[a] = mx[a].max(v[a]);
        }
    }
    assert!((mn[0] + 1.0).abs() < 1e-2 && (mx[0] - 1.0).abs() < 1e-2);
    assert!((mn[1] + 1.0).abs() < 1e-2 && (mx[1] - 1.0).abs() < 1e-2);
    assert!(mn[2].abs() < 1e-4 && mx[2].abs() < 1e-4);
    // Seam vertices (x = 0, both uv sides) are locked and still present.
    for j in 0..=ny {
        let y = -1.0 + 2.0 * j as f32 / ny as f32;
        for (u, _uv) in [(1.0f32, [1.0f32, j as f32 / ny as f32]), (0.0, [0.0, j as f32 / ny as f32])] {
            assert!(
                p.positions.iter().zip(p.uvs.iter()).any(|(pos, q)| {
                    (pos[0]).abs() < 1e-5 && (pos[1] - y).abs() < 1e-5 && (q[0] - u).abs() < 1e-5
                }),
                "seam point y={y} u={u} disappeared"
            );
        }
    }
    let area = part_area(p);
    assert!((area - 4.0).abs() < 0.05, "area {area}");
}

// ----------------------------- fit and wheels -----------------------------

fn raw_car_model() -> Model {
    let paint = Material {
        name: "Paint".to_string(),
        base_color: [0.8, 0.1, 0.1, 1.0],
        metallic: 0.3,
        roughness: 0.25,
        emissive: [0.0; 3],
        double_sided: false,
        extra: None,
    };
    let tyre = Material {
        name: "Tyre".to_string(),
        base_color: [0.05, 0.05, 0.05, 1.0],
        metallic: 0.0,
        roughness: 0.9,
        emissive: [0.0; 3],
        double_sided: false,
        extra: None,
    };
    // Raw space: millimetres, X lateral, Y forward, Z up. Left in finished space is +X, but
    // old -X maps to new +X, so the fl/rl wheels sit at old x = -700.
    let body = {
        let (mut positions, tris) = box_geometry([0.0, 0.0, 850.0], [1400.0, 3400.0, 800.0]);
        positions.shrink_to_fit();
        Part {
            name: "body".to_string(),
            positions,
            normals: Vec::new(),
            uvs: Vec::new(),
            triangles: tris.into_iter().map(|v| Triangle { v, material: Some(0) }).collect(),
            extra: None,
            uvs1: Vec::new(),
            uvs2: Vec::new(),
            tangents: Vec::new(),
        }
    };
    let mut parts = vec![body];
    let wheels = [
        ("wheel_fl", [-700.0, 1200.0, 300.0]),
        ("wheel_fr", [700.0, 1200.0, 300.0]),
        ("wheel_rl", [-700.0, -1200.0, 300.0]),
        ("wheel_rr", [700.0, -1200.0, 300.0]),
    ];
    for (name, c) in wheels {
        parts.push(cylinder_part(name, c, 0, 300.0, 220.0, 16, Some(1)));
    }
    model_with(parts, vec![paint, tyre])
}

#[test]
fn fit_turns_scales_grounds_and_centres_a_millimetre_car() {
    let model = raw_car_model();
    let glb = write_glb(&model);
    let fit = fit(&glb, &FitWish { length: 4.4 }).unwrap();
    let expected_scale = 4.4 / 3400.0;
    assert!((fit.scale - expected_scale).abs() < 1e-5, "scale {}", fit.scale);

    // Apply the transform to the model and inspect the finished space.
    let mut mn = [f32::INFINITY; 3];
    let mut mx = [f32::NEG_INFINITY; 3];
    for part in &model.parts {
        for &p in &part.positions {
            let q = fit.apply_point(p);
            for a in 0..3 {
                mn[a] = mn[a].min(q[a]);
                mx[a] = mx[a].max(q[a]);
            }
        }
    }
    assert!((mx[2] - mn[2] - 4.4).abs() < 1e-3, "length {}", mx[2] - mn[2]);
    assert!(mn[1].abs() < 1e-4, "ground at y=0, min y {}", mn[1]);
    // The fit transform matches fit_model too.
    assert_eq!(fit, fit_model(&model, &FitWish { length: 4.4 }));

    // Serialized form uses `move`.
    let v = serde_json::to_value(&fit).unwrap();
    assert!(v.get("scale").is_some() && v.get("turn").is_some() && v.get("move").is_some());

    let wheels = guess_wheels(&glb, &fit).unwrap();
    assert!(wheels.confidence > 0.7, "confidence {}", wheels.confidence);
    let s = expected_scale;
    let close = |a: [f32; 3], b: [f32; 3]| (0..3).all(|i| (a[i] - b[i]).abs() < 2e-3);
    assert!(close(wheels.fl.centre, [700.0 * s, 300.0 * s, 1200.0 * s]), "{:?}", wheels.fl);
    assert!(close(wheels.fr.centre, [-700.0 * s, 300.0 * s, 1200.0 * s]), "{:?}", wheels.fr);
    assert!(close(wheels.rl.centre, [700.0 * s, 300.0 * s, -1200.0 * s]), "{:?}", wheels.rl);
    assert!(close(wheels.rr.centre, [-700.0 * s, 300.0 * s, -1200.0 * s]), "{:?}", wheels.rr);
    assert!((wheels.fl.radius - 300.0 * s).abs() < 0.01, "radius {}", wheels.fl.radius);
    assert!((wheels.fl.width - 220.0 * s).abs() < 0.01, "width {}", wheels.fl.width);
    assert!(wheels.fl.parts.contains(&"wheel_fl".to_string()));
    assert!(wheels.fl.centre[0] > 0.0 && wheels.rl.centre[0] > 0.0, "+X is the car's left");
    assert!(wheels.fl.centre[2] > 0.0 && wheels.rl.centre[2] < 0.0, "+Z is forward");
    // Wheel bottoms on the ground and centre between wheels.
    for w in [&wheels.fl, &wheels.fr, &wheels.rl, &wheels.rr] {
        assert!((w.centre[1] - w.radius).abs() < 2e-3, "wheel bottom {}", w.centre[1] - w.radius);
    }
    let mx = (wheels.fl.centre[0] + wheels.fr.centre[0] + wheels.rl.centre[0] + wheels.rr.centre[0]) / 4.0;
    let mz = (wheels.fl.centre[2] + wheels.fr.centre[2] + wheels.rl.centre[2] + wheels.rr.centre[2]) / 4.0;
    assert!(mx.abs() < 2e-3 && mz.abs() < 2e-3, "centre {mx} {mz}");
}

#[test]
fn car_body_with_four_cylinders_in_one_part_guesses_wheels_and_splits() {
    let (mut positions, tris) = box_geometry([0.0, 0.75, 0.0], [1.5, 1.0, 4.0]);
    let mut triangles: Vec<Triangle> = tris.into_iter().map(|v| Triangle { v, material: Some(0) }).collect();
    for (cx, cz) in [(0.8f32, 1.3f32), (-0.8, 1.3), (0.8, -1.3), (-0.8, -1.3)] {
        let (wp, wt) = cylinder_geometry([cx, 0.3, cz], 0, 0.3, 0.2, 16);
        let base = positions.len() as u32;
        positions.extend(wp);
        for t in wt {
            triangles.push(Triangle { v: [t[0] + base, t[1] + base, t[2] + base], material: Some(1) });
        }
    }
    let car = Part {
        name: "car".to_string(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles,
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    let model = model_with(vec![car], vec![Material::default(), Material::default()]);

    let identity = Fit::default();
    let wheels = guess_wheels_model(&model, &identity).expect("four cylinders found");
    assert!(wheels.confidence > 0.5, "confidence {}", wheels.confidence);
    let close = |a: [f32; 3], b: [f32; 3]| (0..3).all(|i| (a[i] - b[i]).abs() < 2e-2);
    assert!(close(wheels.fl.centre, [0.8, 0.3, 1.3]), "fl {:?}", wheels.fl);
    assert!(close(wheels.fr.centre, [-0.8, 0.3, 1.3]), "fr {:?}", wheels.fr);
    assert!(close(wheels.rl.centre, [0.8, 0.3, -1.3]), "rl {:?}", wheels.rl);
    assert!(close(wheels.rr.centre, [-0.8, 0.3, -1.3]), "rr {:?}", wheels.rr);
    assert!((wheels.fl.radius - 0.3).abs() < 2e-2, "radius {}", wheels.fl.radius);
    assert!((wheels.fl.width - 0.2).abs() < 2e-2, "width {}", wheels.fl.width);
    assert_eq!(wheels.fl.parts, vec!["car".to_string()]);

    // Already in finished space at 4.0 m: identity fit.
    let fit = fit_model(&model, &FitWish { length: 4.0 });
    assert!((fit.scale - 1.0).abs() < 1e-4, "scale {}", fit.scale);
    assert!(fit.turn.iter().all(|a| a.abs() < 1e-3), "turn {:?}", fit.turn);
    assert!(fit.r#move.iter().all(|m| m.abs() < 1e-3), "move {:?}", fit.r#move);

    // Split the single part into body + four wheels.
    let mut split_model_inst = model.clone();
    split_model(&mut split_model_inst, "car", SplitHow::Pieces).unwrap();
    assert_eq!(split_model_inst.parts.len(), 5);
    let total_area: f64 = split_model_inst.parts.iter().map(part_area).sum();
    assert!((total_area - part_area(&model.parts[0])).abs() < 1e-3, "split keeps area");
    let kinds = guess_parts_model(&split_model_inst);
    let wheels_found = kinds.values().filter(|k| k.as_str() == "wheel").count();
    assert_eq!(wheels_found, 4, "four split wheel parts guessed as wheel: {kinds:?}");
    // Names survive.
    assert!(split_model_inst.parts[0].name.starts_with("car"));
    assert!(split_model_inst.parts.iter().any(|p| p.name == "car#1"));

    // GLB bytes path: split by pieces and read it back.
    let glb = write_glb(&model);
    let out_glb = split(&glb, "car", SplitHow::Pieces).unwrap();
    let back = read_glb(&out_glb).unwrap();
    assert_eq!(back.parts.len(), 5);
    assert!(split(&glb, "nope", SplitHow::Pieces).is_err());
}

#[test]
fn material_split_and_kind_guesses() {
    let paint = Material { name: "Paint".into(), base_color: [0.8, 0.1, 0.1, 1.0], metallic: 0.2, roughness: 0.3, ..Default::default() };
    let glass = Material { name: "Glass".into(), base_color: [0.7, 0.8, 0.9, 0.4], metallic: 0.0, roughness: 0.05, ..Default::default() };
    let chrome = Material { name: "Chrome".into(), base_color: [0.9, 0.9, 0.9, 1.0], metallic: 1.0, roughness: 0.05, ..Default::default() };
    let steel = Material { name: "Steel".into(), base_color: [0.6, 0.6, 0.6, 1.0], metallic: 0.9, roughness: 0.5, ..Default::default() };
    let rubber = Material { name: "Tyre".into(), base_color: [0.03, 0.03, 0.03, 1.0], metallic: 0.0, roughness: 0.9, ..Default::default() };
    let plastic = Material { name: "InteriorPlastic".into(), base_color: [0.1, 0.1, 0.1, 1.0], metallic: 0.0, roughness: 0.6, ..Default::default() };
    let lamp = Material { name: "HeadLamp".into(), base_color: [1.0, 1.0, 1.0, 1.0], metallic: 0.0, roughness: 0.2, emissive: [1.0, 0.8, 0.5], ..Default::default() };
    let materials = vec![paint, glass, chrome, steel, rubber, plastic, lamp];

    let mut parts = vec![
        box_part("body", [0.0, 0.5, 0.0], [1.5, 1.0, 4.0], Some(0)),
        box_part("windscreen", [0.0, 0.9, 0.8], [1.2, 0.5, 0.6], Some(1)),
        box_part("lamp_left", [0.5, 0.6, 1.95], [0.3, 0.2, 0.1], Some(6)),
        box_part("lamp_right", [0.5, 0.6, -1.95], [0.3, 0.2, 0.1], Some(6)),
        box_part("brake_light", [0.0, 0.7, -1.9], [0.8, 0.1, 0.05], Some(6)),
        box_part("reverse_lamp", [-0.4, 0.5, -1.9], [0.2, 0.1, 0.05], Some(6)),
        box_part("indicator", [-0.5, 0.6, 1.95], [0.1, 0.1, 0.05], Some(6)),
        box_part("interior", [0.0, 0.8, 0.0], [1.0, 0.4, 1.5], Some(5)),
        box_part("steering_wheel", [0.35, 0.85, 0.4], [0.3, 0.3, 0.05], Some(5)),
        box_part("speed_needle", [0.0, 0.95, 0.2], [0.02, 0.1, 0.02], Some(5)),
        box_part("rpm_needle", [0.1, 0.95, 0.2], [0.02, 0.1, 0.02], Some(5)),
        box_part("license_plate", [0.0, 0.4, -2.01], [0.5, 0.12, 0.02], Some(0)),
        box_part("wheel_fl", [0.8, 0.3, 1.3], [0.2, 0.6, 0.6], Some(4)),
    ];
    // A part with two materials to split.
    let (p1, t1) = box_geometry([0.2, 0.5, 0.0], [0.3, 0.3, 0.3]);
    let (p2, t2) = box_geometry([0.2, 0.9, 0.0], [0.2, 0.2, 0.2]);
    let mut pos = p1;
    let off = pos.len() as u32;
    pos.extend(p2);
    let mut t2 = t2;
    for t in &mut t2 {
        for v in t.iter_mut() {
            *v += off;
        }
    }
    let mixed = Part {
        name: "mixed".into(),
        positions: pos,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: t1.into_iter().map(|v| Triangle { v, material: Some(0) }).chain(t2.into_iter().map(|v| Triangle { v, material: Some(1) })).collect(),
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    parts.push(mixed);
    let mut model = model_with(parts, materials);

    let kinds = guess_parts_model(&model);
    let expect = [
        ("windscreen", "glass"),
        ("lamp_left", "head_light"),
        ("lamp_right", "tail_light"),
        ("brake_light", "brake_light"),
        ("reverse_lamp", "reverse_light"),
        ("indicator", "indicator"),
        ("interior", "interior"),
        ("steering_wheel", "steering_wheel"),
        ("speed_needle", "needle_speed"),
        ("rpm_needle", "needle_rpm"),
        ("license_plate", "plate"),
        ("wheel_fl", "wheel"),
    ];
    for (name, kind) in expect {
        assert_eq!(kinds.get(name).map(String::as_str), Some(kind), "{name} in {kinds:?}");
    }
    assert!(kinds.get("body").map(|k| k == "body").unwrap_or(true));

    let mats = guess_materials_model(&model);
    assert_eq!(mats.get("Paint").map(String::as_str), Some("paint"));
    assert_eq!(mats.get("Glass").map(String::as_str), Some("glass"));
    assert_eq!(mats.get("Chrome").map(String::as_str), Some("chrome"));
    assert_eq!(mats.get("Steel").map(String::as_str), Some("metal"));
    assert_eq!(mats.get("Tyre").map(String::as_str), Some("rubber"));
    assert_eq!(mats.get("InteriorPlastic").map(String::as_str), Some("plastic"));
    assert_eq!(mats.get("HeadLamp").map(String::as_str), Some("light"));

    // Split mixed by material.
    let glb = write_glb(&model);
    let out = split(&glb, "mixed", SplitHow::Material).unwrap();
    let back = read_glb(&out).unwrap();
    let mixed_parts: Vec<&Part> = back.parts.iter().filter(|p| p.name.starts_with("mixed")).collect();
    assert_eq!(mixed_parts.len(), 2);
    assert!(mixed_parts.iter().all(|p| p.triangles.iter().all(|t| t.material == p.triangles[0].material)));
    assert!(mixed_parts.iter().map(|p| p.triangles.len()).sum::<usize>() == 24);
    assert!(mixed_parts.iter().any(|p| p.name.contains("Glass")));
    let _ = &mut model;
}

// ----------------------------- GLB -----------------------------

#[test]
fn glb_roundtrip_keeps_pictures_names_and_unknown_data() {
    let mut mat = Material {
        name: "Paint".into(),
        base_color: [0.9, 0.1, 0.2, 1.0],
        metallic: 0.4,
        roughness: 0.3,
        emissive: [0.0; 3],
        double_sided: true,
        extra: Some(json!({
            "normalTexture": {"index": 0, "scale": 0.8},
            "alphaMode": "BLEND",
            "extras": {"author": "test"}
        })),
    };
    mat.double_sided = true;
    let mut part = box_part("body", [0.0; 3], [1.0, 2.0, 3.0], Some(0));
    part.positions[0][0] = 0.5;
    // UVs parallel to positions; normals absent.
    part.uvs = vec![[0.0, 0.0]; part.positions.len()];
    part.extra = Some(json!({"extras": {"node_note": 1}, "extensions": {"TEST_extra": {"x": 2}}}));
    let glb_keep = GlbKeep {
        root: serde_json::from_value(json!({
            "images": [{"mimeType": "image/png", "name": "paint.png"}],
            "textures": [{"source": 0, "sampler": 0}],
            "samplers": [{"magFilter": 9729}],
            "extensionsUsed": ["KHR_materials_unlit"],
            "extras": {"author": "me"}
        }))
        .unwrap(),
        image_bytes: vec![Some(vec![137, 80, 78, 71, 13, 10, 26, 10, 1, 2, 3, 4])],
        ..GlbKeep::default()
    };
    let model = Model { parts: vec![part], materials: vec![mat], glb: glb_keep };
    let bytes = write_glb(&model);
    assert_eq!(&bytes[0..4], b"glTF");
    let back = read_glb(&bytes).unwrap();
    assert_eq!(back.parts.len(), 1);
    let p = &back.parts[0];
    assert_eq!(p.name, "body");
    assert_eq!(p.positions.len(), 8);
    assert_eq!(p.triangles.len(), 12);
    assert_eq!(p.uvs.len(), 8);
    assert!(p.normals.is_empty());
    assert_eq!(back.materials.len(), 1);
    let m = &back.materials[0];
    assert_eq!(m.name, "Paint");
    assert!((m.metallic - 0.4).abs() < 1e-6);
    assert_eq!(m.extra.as_ref().and_then(|e| e.get("alphaMode")).and_then(|v| v.as_str()), Some("BLEND"));
    assert_eq!(m.extra.as_ref().and_then(|e| e.get("normalTexture")).and_then(|v| v.get("index")).and_then(|v| v.as_u64()), Some(0));
    assert_eq!(m.extra.as_ref().and_then(|e| e.get("extras")).and_then(|v| v.get("author")).and_then(|v| v.as_str()), Some("test"));
    // Pictures and unknown root data survive.
    assert_eq!(back.glb.image_bytes.len(), 1);
    assert_eq!(back.glb.image_bytes[0].as_deref(), Some(&[137u8, 80, 78, 71, 13, 10, 26, 10, 1, 2, 3, 4][..]));
    let root: &serde_json::Map<String, serde_json::Value> = &back.glb.root;
    assert_eq!(root.get("textures").and_then(|v| v.get(0)).and_then(|v| v.get("source")).and_then(|v| v.as_u64()), Some(0));
    assert_eq!(root.get("samplers").and_then(|v| v.get(0)).is_some(), true);
    assert_eq!(root.get("extras").and_then(|v| v.get("author")).and_then(|v| v.as_str()), Some("me"));
    assert_eq!(root.get("extensionsUsed").and_then(|v| v.get(0)).and_then(|v| v.as_str()), Some("KHR_materials_unlit"));
    assert_eq!(p.extra.as_ref().and_then(|e| e.get("extras")).and_then(|v| v.get("node_note")).and_then(|v| v.as_u64()), Some(1));
    // Deterministic round trip.
    let bytes2 = write_glb(&back);
    assert_eq!(bytes, bytes2);
}

#[test]
fn glb_rejects_garbage_without_panicking() {
    assert!(read_glb(b"").is_err());
    assert!(read_glb(b"glTF\x02\x00\x00\x00").is_err());
    assert!(read_glb(b"notglTF_and_more").is_err());
    let part = box_part("cube", [0.0; 3], [1.0, 1.0, 1.0], Some(0));
    let glb = write_glb(&model_with(vec![part], vec![Material::default()]));
    for cut in [0usize, 4, 11, 12, 16, 24, glb.len() / 2, glb.len() - 1] {
        assert!(read_glb(&glb[..cut]).is_err(), "prefix {cut} accepted");
    }
    // A hostile accessor count must not allocate or panic: the primitive is dropped.
    let json = json!({
        "asset": {"version": "2.0"},
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0}}]}],
        "nodes": [{"name": "n", "mesh": 0}],
        "scenes": [{"nodes": [0]}],
        "accessors": [{"bufferView": 0, "componentType": 5126, "count": 4294967295u64, "type": "VEC3"}],
        "bufferViews": [{"buffer": 0, "byteOffset": 0, "byteLength": 36}],
        "buffers": [{"byteLength": 36}]
    });
    let bin = vec![0u8; 36];
    let bytes = make_glb(json.to_string().as_bytes(), &bin);
    let model = read_glb(&bytes).unwrap();
    assert_eq!(model.parts.len(), 0);
    // Repair on garbage returns an error, not a panic.
    assert!(repair(b"junk").is_err());
    assert!(simplify(b"junk", 100).is_err());
    assert!(fit(b"junk", &FitWish::default()).is_err());
    assert!(guess_wheels(b"junk", &Fit::default()).is_err());
    assert!(guess_parts(b"junk").is_err());
    assert!(guess_materials(b"junk").is_err());
}

fn make_glb(json: &[u8], bin: &[u8]) -> Vec<u8> {
    let mut json = json.to_vec();
    while json.len() % 4 != 0 {
        json.push(b' ');
    }
    let bin_len = bin.len() as u32;
    let total = 12 + 8 + json.len() + 8 + bin.len();
    let mut out = Vec::new();
    out.extend_from_slice(b"glTF");
    out.extend_from_slice(&2u32.to_le_bytes());
    out.extend_from_slice(&(total as u32).to_le_bytes());
    out.extend_from_slice(&(json.len() as u32).to_le_bytes());
    out.extend_from_slice(&0x4E4F534Au32.to_le_bytes());
    out.extend_from_slice(&json);
    out.extend_from_slice(&bin_len.to_le_bytes());
    out.extend_from_slice(&0x004E4942u32.to_le_bytes());
    out.extend_from_slice(bin);
    out
}

#[test]
fn repair_and_simplify_on_glb_bytes_are_deterministic() {
    let part = sphere_part("sphere", 10, 16);
    let model = model_with(vec![part], vec![Material::default()]);
    let glb = write_glb(&model);
    let (r1, report) = repair(&glb).unwrap();
    let (r2, report2) = repair(&glb).unwrap();
    assert_eq!(r1, r2);
    assert_eq!(report, report2);
    let v = serde_json::to_value(&report).unwrap();
    for key in [
        "double_points_joined",
        "degenerate_triangles_removed",
        "double_triangles_removed",
        "holes_closed",
        "faces_flipped",
        "normals_rebuilt",
        "non_finite_removed",
    ] {
        assert!(v.get(key).is_some(), "report has {key}");
    }
    let s1 = simplify(&r1, 100).unwrap();
    let s2 = simplify(&r1, 100).unwrap();
    assert_eq!(s1, s2);
    let s = read_glb(&s1).unwrap();
    assert!(s.triangle_count() <= 100);
    assert_eq!(s.parts[0].name, "sphere");
    let lods = make_lods(&r1).unwrap();
    assert_eq!(lods.len(), 3);
    let counts: Vec<usize> = lods.iter().map(|b| read_glb(b).unwrap().triangle_count()).collect();
    assert!(counts[2] < counts[1] && counts[1] < counts[0], "{counts:?}");
}
