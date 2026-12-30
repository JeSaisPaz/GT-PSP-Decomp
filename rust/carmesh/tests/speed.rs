//! Release speed check: one million triangles repaired and simplified in under 20 s.
//! Run with: cargo test -p carmesh --release --test speed -- --ignored --nocapture

use std::time::Instant;

use carmesh::*;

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
    let mut tris = Vec::with_capacity(2 * slices * (stacks - 1));
    for j in 0..slices {
        let t = [0u32, ring(1, j), ring(1, j + 1)];
        // Outward for a sphere centred on the origin.
        let a = positions[t[0] as usize];
        let b = positions[t[1] as usize];
        let c = positions[t[2] as usize];
        let n = [
            (b[1] - a[1]) * (c[2] - a[2]) - (b[2] - a[2]) * (c[1] - a[1]),
            (b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2]),
            (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]),
        ];
        if n[0] * a[0] + n[1] * a[1] + n[2] * a[2] >= 0.0 {
            tris.push(t);
        } else {
            tris.push([t[0], t[2], t[1]]);
        }
    }
    for i in 1..stacks - 1 {
        for j in 0..slices {
            let a = ring(i, j);
            let b = ring(i, j + 1);
            let c = ring(i + 1, j);
            let d = ring(i + 1, j + 1);
            for t in [[a, b, d], [a, d, c]] {
                let p0 = positions[t[0] as usize];
                let p1 = positions[t[1] as usize];
                let p2 = positions[t[2] as usize];
                let n = [
                    (p1[1] - p0[1]) * (p2[2] - p0[2]) - (p1[2] - p0[2]) * (p2[1] - p0[1]),
                    (p1[2] - p0[2]) * (p2[0] - p0[0]) - (p1[0] - p0[0]) * (p2[2] - p0[2]),
                    (p1[0] - p0[0]) * (p2[1] - p0[1]) - (p1[1] - p0[1]) * (p2[0] - p0[0]),
                ];
                let cx = (p0[0] + p1[0] + p2[0]) / 3.0;
                let cy = (p0[1] + p1[1] + p2[1]) / 3.0;
                let cz = (p0[2] + p1[2] + p2[2]) / 3.0;
                if n[0] * cx + n[1] * cy + n[2] * cz >= 0.0 {
                    tris.push(t);
                } else {
                    tris.push([t[0], t[2], t[1]]);
                }
            }
        }
    }
    for j in 0..slices {
        let t = [bottom, ring(stacks - 1, j + 1), ring(stacks - 1, j)];
        let a = positions[t[0] as usize];
        let b = positions[t[1] as usize];
        let c = positions[t[2] as usize];
        let n = [
            (b[1] - a[1]) * (c[2] - a[2]) - (b[2] - a[2]) * (c[1] - a[1]),
            (b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2]),
            (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]),
        ];
        if n[0] * a[0] + n[1] * a[1] + n[2] * a[2] >= 0.0 {
            tris.push(t);
        } else {
            tris.push([t[0], t[2], t[1]]);
        }
    }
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

#[test]
#[ignore = "release speed check; run with --release --ignored"]
fn million_triangles_repaired_and_simplified_under_20s() {
    let stacks = 501;
    let slices = 1000;
    let part = sphere_part("sphere", stacks, slices);
    let n = part.triangles.len();
    assert_eq!(n, 1_000_000, "one million triangles");
    let mut model = Model { parts: vec![part], materials: vec![Material::default()], glb: GlbKeep::default() };

    let start = Instant::now();
    let report = repair_model(&mut model);
    let t_repair = start.elapsed();
    let repaired = &model.parts[0];
    assert_eq!(repaired.triangles.len(), n, "clean sphere loses no triangle ({report:?})");
    assert_eq!(repaired.normals.len(), repaired.positions.len());
    assert!(report.normals_rebuilt >= 1);

    let t1 = Instant::now();
    let out = simplify_model(&model, 100_000);
    let t_simplify = t1.elapsed();
    let total = start.elapsed();
    let tris = out.parts[0].triangles.len();
    eprintln!(
        "1M triangles: repair {:.3} s, simplify to {} tris {:.3} s, total {:.3} s",
        t_repair.as_secs_f64(),
        tris,
        t_simplify.as_secs_f64(),
        total.as_secs_f64()
    );
    assert!(tris <= 100_000 && tris > 50_000, "simplified to {tris}");
    assert!(total.as_secs_f64() < 20.0, "took {:.3} s", total.as_secs_f64());
}
