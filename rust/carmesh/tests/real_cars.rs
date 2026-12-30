//! Checks on the real free car GLBs when they are present on this machine
//! (`work/lanes/v040/freecars`, or `FREE_CARS=dir`). Skipped when the folder is absent.

use std::collections::{HashMap, HashSet};
use std::path::PathBuf;

use carmesh::*;

fn freecars() -> Option<PathBuf> {
    if let Some(dir) = std::env::var_os("FREE_CARS") {
        let p = PathBuf::from(dir);
        if p.is_dir() {
            return Some(p);
        }
    }
    None
}

fn cross(a: [f64; 3], b: [f64; 3]) -> [f64; 3] {
    [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
}

/// (area, min, max, open edges, non-manifold edges) over shared quantised points.
fn metrics(model: &Model) -> (f64, [f32; 3], [f32; 3], usize, usize) {
    let mut mn = [f32::INFINITY; 3];
    let mut mx = [f32::NEG_INFINITY; 3];
    for p in model.parts.iter().flat_map(|p| p.positions.iter()) {
        if p.iter().all(|c| c.is_finite()) {
            for a in 0..3 {
                mn[a] = mn[a].min(p[a]);
                mx[a] = mx[a].max(p[a]);
            }
        }
    }
    let diag = (0..3)
        .map(|a| ((mx[a] - mn[a]) as f64).powi(2))
        .sum::<f64>()
        .sqrt()
        .max(1e-9);
    let eps = (diag / 1e6).max(1e-7);
    let q = |p: [f32; 3]| -> [i64; 3] {
        [
            (p[0] as f64 / eps).round() as i64,
            (p[1] as f64 / eps).round() as i64,
            (p[2] as f64 / eps).round() as i64,
        ]
    };
    let mut area = 0.0f64;
    let mut edges: HashMap<([i64; 3], [i64; 3]), usize> = HashMap::new();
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
            let c = cross(u, v);
            area += 0.5 * (c[0] * c[0] + c[1] * c[1] + c[2] * c[2]).sqrt();
            let qp = [q(*p0), q(*p1), q(*p2)];
            for k in 0..3 {
                let a = qp[k];
                let b = qp[(k + 1) % 3];
                if a == b {
                    continue;
                }
                let key = if a < b { (a, b) } else { (b, a) };
                *edges.entry(key).or_insert(0) += 1;
            }
        }
    }
    let open = edges.values().filter(|&&c| c == 1).count();
    let nonmanifold = edges.values().filter(|&&c| c > 2).count();
    (area, mn, mx, open, nonmanifold)
}

#[test]
fn free_cars_repair_keeps_geometry_and_does_not_open_edges() {
    let Some(dir) = freecars() else { return };
    for name in ["classic-car", "limousine", "rally-car", "sports-car", "car-concept"] {
        let path = dir.join(format!("{name}.glb"));
        let Ok(glb) = std::fs::read(&path) else { continue };
        let mut model = read_glb(&glb).unwrap_or_else(|e| panic!("{name}: {e}"));
        let (a0, mn0, mx0, open0, nonman0) = metrics(&model);
        let report = repair_model(&mut model);
        let (a1, mn1, mx1, open1, nonman1) = metrics(&model);
        assert!(
            (a1 - a0).abs() <= a0 * 0.002,
            "{name}: area changed {a0:.6} -> {a1:.6} ({report:?})"
        );
        for a in 0..3 {
            assert!((mn1[a] - mn0[a]).abs() < 1e-4 && (mx1[a] - mx0[a]).abs() < 1e-4, "{name}: bounds changed");
        }
        assert!(open1 <= open0, "{name}: open edges {open0} -> {open1}");
        assert!(nonman1 <= nonman0, "{name}: non-manifold edges {nonman0} -> {nonman1}");
        assert_eq!(report.faces_flipped, 0, "{name}: sound winding must not be flipped ({report:?})");
        assert_eq!(report.normals_rebuilt, 0, "{name}: sound normals must stay ({report:?})");
        assert_eq!(report.non_finite_removed, 0, "{name}: {report:?}");
        // A second repair has nothing left to fix or worsen.
        let report2 = repair_model(&mut model);
        let (a2, mn2, mx2, open2, nonman2) = metrics(&model);
        assert!((a2 - a1).abs() <= a1 * 1e-4, "{name}: second repair changed area ({report2:?})");
        for a in 0..3 {
            assert!((mn2[a] - mn1[a]).abs() < 1e-4 && (mx2[a] - mx1[a]).abs() < 1e-4);
        }
        assert!(open2 <= open1, "{name}: second repair open edges {open1} -> {open2}");
        assert!(nonman2 <= nonman1);
        assert_eq!(report2.faces_flipped, 0);
        assert_eq!(report2.normals_rebuilt, 0);
    }
}

#[test]
fn car_concept_guesses_match_the_file() {
    let Some(dir) = freecars() else { return };
    let path = dir.join("car-concept.glb");
    let Ok(glb) = std::fs::read(&path) else { return };
    let model = read_glb(&glb).unwrap();

    // Repair first (as the Studio does in Set up).
    let (repaired_glb, report) = repair(&glb).unwrap();
    assert_eq!(report.faces_flipped, 0, "{report:?}");
    assert_eq!(report.normals_rebuilt, 0, "{report:?}");

    let parts = guess_parts(&repaired_glb).unwrap();
    for name in [
        "InteriorFloor",
        "InteriorSeatsFrame1",
        "InteriorPedalBrakeArm",
        "InteriorSteeringBase",
        "InteriorDoorL06",
        "InteriorSteeringWheel01",
        "InteriorDashMid",
    ] {
        assert_eq!(parts.get(name).map(String::as_str), Some("interior"), "{name} in {parts:?}");
    }
    assert_eq!(parts.get("BodyHeadlights").map(String::as_str), Some("head_light"));
    assert_eq!(parts.get("BodyTaillights").map(String::as_str), Some("tail_light"));
    assert_eq!(parts.get("BodyTurnsignalsRear").map(String::as_str), Some("indicator"));
    assert_eq!(parts.get("License Plate").map(String::as_str), Some("plate"));
    assert_eq!(parts.get("BodyWindshield").map(String::as_str), Some("glass"));
    assert_eq!(parts.get("BodyDoorRWindow").map(String::as_str), Some("glass"));
    let lamps: HashSet<&str> = parts
        .iter()
        .filter(|(_, k)| matches!(k.as_str(), "head_light" | "tail_light" | "brake_light" | "reverse_light" | "indicator"))
        .map(|(n, _)| n.as_str())
        .collect();
    let expected: HashSet<&str> = ["BodyHeadlights", "BodyTaillights", "BodyTurnsignalsRear"].into_iter().collect();
    assert_eq!(lamps, expected, "only real lamps are lamps");

    let mats = guess_materials(&repaired_glb).unwrap();
    let expect_mats = [
        ("Paint 1 Carmine", "paint"),
        ("Paint 2 Carmine", "paint"),
        ("Paint 1 Pearl", "paint"),
        ("Paint 2 Pearl", "paint"),
        ("Paint 1 Graphite", "paint"),
        ("Paint 2 Graphite", "paint"),
        ("Rim1", "metal"),
        ("Rim2", "metal"),
        ("Tireside", "rubber"),
        ("Tiretread", "rubber"),
        ("Interior 1", "plastic"),
        ("Interior 2", "plastic"),
        ("Interior 3 Carmine", "plastic"),
        ("Interior 3 Pearl", "plastic"),
        ("Interior 3 Graphite", "plastic"),
        ("Dashboard", "plastic"),
        ("Brake", "metal"),
        ("Disc", "metal"),
        ("Hardware", "metal"),
        ("Mechanical", "metal"),
        ("Mirror", "chrome"),
        ("License", "plastic"),
        ("Glass", "glass"),
        ("Headlight", "light"),
        ("Brakelight", "light"),
        ("Signallight", "light"),
    ];
    for (name, kind) in expect_mats {
        assert_eq!(mats.get(name).map(String::as_str), Some(kind), "{name} in {mats:?}");
    }

    let fit = fit(&repaired_glb, &FitWish { length: 4.5 }).unwrap();
    assert!((fit.scale - 1.0).abs() < 0.2, "scale {}", fit.scale);
    assert!(fit.turn.iter().all(|a| a.abs() < 0.1), "turn {:?}", fit.turn);
    let wheels = guess_wheels(&repaired_glb, &fit).unwrap();
    assert!(wheels.confidence > 0.6, "confidence {}", wheels.confidence);
    let ws = [&wheels.fl, &wheels.fr, &wheels.rl, &wheels.rr];
    for w in ws {
        assert!(w.radius > 0.2 && w.radius < 0.5, "radius {}", w.radius);
        assert!(w.width > 0.15 && w.width < 0.4, "width {} (steered box?)", w.width);
        assert!(
            w.parts.iter().all(|p| !p.to_lowercase().contains("pad") && !p.to_lowercase().contains("caliper")),
            "caliper must not spin: {:?}",
            w.parts
        );
        assert!((w.centre[1] - w.radius).abs() < 0.02, "wheel on the ground: {} vs {}", w.centre[1], w.radius);
    }
    assert!(ws[0].centre[0] > 0.0 && ws[2].centre[0] > 0.0, "+X is left: {:?}", ws[0].centre);
    assert!(ws[0].centre[2] > 0.0 && ws[2].centre[2] < 0.0, "+Z is forward");
    let wmin = ws.iter().map(|w| w.width).fold(f32::INFINITY, f32::min);
    let wmax = ws.iter().map(|w| w.width).fold(0.0f32, f32::max);
    assert!(wmax - wmin < 0.05, "wheel widths agree: {wmin} .. {wmax}");
    for p in &ws[0].parts {
        assert!(
            p.contains("Rim") || p.contains("BrakeDisc") || p == "WheelFrontL" || p.contains("Tire"),
            "unexpected wheel part {p}"
        );
    }
    assert!(ws[0].parts.iter().any(|p| p.contains("Rim")));
    assert!(ws[0].parts.iter().any(|p| p.contains("BrakeDisc")));
    assert!(ws[0].parts.iter().any(|p| p == "WheelFrontL" || p.to_lowercase().contains("tire")));

    // Three simpler versions shrink in triangles and file size, keep names.
    let base_tris = model.triangle_count();
    let lods = make_lods(&glb).unwrap();
    let mut prev_tris = base_tris;
    let mut prev_len = glb.len();
    let base_parts: HashSet<String> = model.parts.iter().map(|p| p.name.clone()).collect();
    let base_mats: HashSet<String> = model.materials.iter().map(|m| m.name.clone()).collect();
    for (i, lod) in lods.iter().enumerate() {
        let m = read_glb(lod).unwrap();
        let tris = m.triangle_count();
        assert!(tris < prev_tris, "lod {} did not shrink: {tris} vs {prev_tris}", i + 1);
        assert!(lod.len() < prev_len, "lod {} file not smaller: {} vs {prev_len}", i + 1, lod.len());
        prev_tris = tris;
        prev_len = lod.len();
        assert!(lod.len() < glb.len(), "lod {} not smaller than the main file", i + 1);
        assert_eq!(m.parts.iter().map(|p| p.name.clone()).collect::<HashSet<_>>(), base_parts);
        assert_eq!(m.materials.iter().map(|x| x.name.clone()).collect::<HashSet<_>>(), base_mats);
        assert!(m.glb.image_bytes.is_empty(), "lod {} repeats the pictures", i + 1);
    }
    assert!(read_glb(&lods[0]).unwrap().triangle_count() <= base_tris / 2 + 200);
    assert!(read_glb(&lods[1]).unwrap().triangle_count() <= base_tris / 4 + 800);
    assert!(read_glb(&lods[2]).unwrap().triangle_count() <= base_tris / 8 + 1500);
}
