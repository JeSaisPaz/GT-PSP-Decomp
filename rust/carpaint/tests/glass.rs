//! No paint on the windows of any car of the game.

use std::path::{Path, PathBuf};
use std::sync::Mutex;
use std::sync::atomic::{AtomicUsize, Ordering};

use carpaint::{Layer, PaintDesign, Shape, bake_image, copied, flat};
use carread::{ImportedCar, ImportedModel, Part};

type V3 = [f32; 3];

const PAINT: &str = "#ff00ff";
/// The game draws panes and what is around them in one place, to a tenth of a millimetre. Paint in front of a pane is a
/// seal or a pillar, and paint a little behind one is seen through it in the game too.
const NEAR: f32 = 0.0005;

fn sub(a: V3, b: V3) -> V3 {
    [0, 1, 2].map(|i| a[i] - b[i])
}
fn dot(a: V3, b: V3) -> f32 {
    a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
}
fn cross(a: V3, b: V3) -> V3 {
    [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
}

struct Face {
    points: [V3; 3],
    uvs: [[f32; 2]; 3],
    normal: V3,
    /// Twice the area.
    size: f32,
    picture: usize,
}

impl Face {
    fn new(points: [V3; 3], uvs: [[f32; 2]; 3], picture: usize) -> Option<Face> {
        let normal = cross(sub(points[1], points[0]), sub(points[2], points[0]));
        let size = dot(normal, normal).sqrt();
        (size > 1e-9).then(|| Face { points, uvs, normal: normal.map(|v| v / size), size, picture })
    }

    fn uv(&self, shares: V3) -> [f32; 2] {
        [0, 1].map(|i| (0..3).map(|n| self.uvs[n][i] * shares[n]).sum())
    }

    /// The shares of the corners where `point` is on it.
    fn at(&self, point: V3) -> Option<V3> {
        let [a, b, c] = self.points;
        let away = dot(sub(point, a), self.normal);
        if away.abs() > NEAR {
            return None;
        }
        let share = |from: V3, to: V3| dot(cross(sub(to, from), sub(point, from)), self.normal) / self.size;
        let shares = [share(b, c), share(c, a), share(a, b)];
        shares.iter().all(|share| *share > -1e-3).then_some(shares)
    }
}

fn dot_of(picture: &image::RgbaImage, uv: [f32; 2]) -> [u8; 4] {
    let at = |v: f32, side: u32| ((v.rem_euclid(1.0) * side as f32) as u32).min(side - 1);
    picture.get_pixel(at(uv[0], picture.width()), at(uv[1], picture.height())).0
}

/// What the picture of a pane leaves out is the frame around it, which reaches one dot under the pane.
fn is_pane(picture: &image::RgbaImage, pane: &Face, uv: [f32; 2]) -> bool {
    let beside = |axis: usize, side: u32| {
        let ends = pane.uvs.map(|uv| uv[axis]);
        let (low, high) = ends.into_iter().fold((f32::MAX, f32::MIN), |(low, high), v| (low.min(v), high.max(v)));
        [-2.0, -1.0, 0.0, 1.0, 2.0].map(|by| (uv[axis] + by / side as f32).clamp(low, high))
    };
    beside(0, picture.width()).iter().all(|u| beside(1, picture.height()).iter().all(|v| dot_of(picture, [*u, *v])[3] >= 8))
}

/// How much of the glass has `design` on it, 0 to 1 by area; none for a car without glass.
fn painted_glass(car: &ImportedCar, model: &ImportedModel, design: &PaintDesign) -> Option<f32> {
    const SPOTS: usize = 6;
    let copy = copied(car, model, 1).unwrap();
    let laid = flat(&copy.glb, &copy.car, design.over_original).unwrap();
    let baked = bake_image(&laid.marked.0, design, Path::new("."), 1024).unwrap();
    let paint_picture = image::load_from_memory(&baked.png).unwrap().to_rgba8();

    let mesh = carmesh::read_glb(&copy.glb).unwrap();
    let pictures: Vec<Option<image::RgbaImage>> = mesh
        .materials
        .iter()
        .map(|material| {
            let texture = material.extra.as_ref()?["pbrMetallicRoughness"]["baseColorTexture"]["index"].as_u64()?;
            let image = mesh.glb.root["textures"][texture as usize]["source"].as_u64()?;
            Some(image::load_from_memory(mesh.glb.image_bytes[image as usize].as_ref()?).ok()?.to_rgba8())
        })
        .collect();
    let mut glass = Vec::new();
    for part in mesh.parts.iter().filter(|part| model.parts.get(&part.name) == Some(&Part::Glass)) {
        for triangle in &part.triangles {
            let Some(material) = triangle.material.map(|n| n as usize).filter(|n| pictures[*n].is_some() && !mesh.materials[*n].name.ends_with("decal")) else { continue };
            glass.extend(Face::new(triangle.v.map(|v| part.positions[v as usize]), triangle.v.map(|v| part.uvs[v as usize]), material));
        }
    }
    let marked = carmesh::read_glb(&laid.marked.0).unwrap();
    let mut paint = Vec::new();
    for part in &marked.parts {
        let uvs = [&part.uvs, &part.uvs1, &part.uvs2][baked.uv_set];
        for triangle in &part.triangles {
            let is_paint = triangle.material.is_some_and(|n| marked.materials[n as usize].extra.as_ref().is_some_and(|extra| extra["extras"]["kind"] == "paint"));
            if is_paint {
                paint.extend(Face::new(triangle.v.map(|v| part.positions[v as usize]), triangle.v.map(|v| uvs[v as usize]), 0));
            }
        }
    }

    let (mut all, mut painted) = (0.0, 0.0);
    for pane in &glass {
        let near: Vec<&Face> = paint.iter().filter(|face| dot(face.normal, pane.normal) > 0.9 && face.points.iter().any(|p| dot(sub(*p, pane.points[0]), pane.normal).abs() < 0.05)).collect();
        for a in 0..SPOTS {
            for b in 0..SPOTS - a {
                let shares = [(a as f32 + 0.33) / SPOTS as f32, (b as f32 + 0.33) / SPOTS as f32];
                let shares = [shares[0], shares[1], 1.0 - shares[0] - shares[1]];
                if !is_pane(pictures[pane.picture].as_ref().unwrap(), pane, pane.uv(shares)) {
                    continue;
                }
                all += pane.size;
                let spot = [0, 1, 2].map(|i| (0..3).map(|n| pane.points[n][i] * shares[n]).sum());
                let on = |face: &&Face| face.at(spot).is_some_and(|at| matches!(dot_of(&paint_picture, face.uv(at)), [r, g, b, a] if a > 127 && r > 200 && g < 60 && b > 200));
                if near.iter().any(on) {
                    painted += pane.size;
                }
            }
        }
    }
    (all > 0.0).then_some(painted / all)
}

/// A square that covers all of the car, from every side.
fn all_over() -> Vec<Layer> {
    let square = |position, direction| Layer::shape(PAINT, Shape::Square, position, direction, [9.0, 9.0]);
    let mut side = square([0.8, 0.8, 0.0], [1.0, 0.0, 0.0]);
    side.mirror = true;
    vec![
        Layer::base("#ffffff"),
        square([0.0, 1.3, 0.0], [0.0, 1.0, 0.0]),
        square([0.0, 0.7, 0.0], [0.0, 1.0, 0.0]),
        side,
        square([0.0, 0.8, 1.0], [0.0, 0.3, 1.0]),
        square([0.0, 0.8, -1.2], [0.0, 0.3, -1.0]),
    ]
}

/// The most that seals and pillars cut into the glass itself take of it, on the Trueno of 1983.
const SEALS: f32 = 0.08;

/// They have no windows at all.
const OPEN: [&str; 6] = ["formula_gran_turismo_04", "pescarolo_c60_03", "pescarolo_c60_05", "r8_oreca_05", "r8_race_01", "v12_lmr_99"];

/// Over one colour, and with a layer over the whole car.
#[test]
#[ignore = "needs the player's own game: GT_PSP_GAME; five minutes with --release, hours without"]
fn no_car_of_the_game_has_paint_on_its_windows() {
    let game = PathBuf::from(std::env::var_os("GT_PSP_GAME").expect("GT_PSP_GAME"));
    let only = std::env::var("GT_CARS").ok();
    let mut cars: Vec<String> = carread::list_cars(&game).unwrap().into_iter().map(|car| car.id).collect();
    assert_eq!(cars.len(), 837);
    if let Some(only) = &only {
        let only: Vec<&str> = only.split_whitespace().collect();
        let unknown: Vec<_> = only.iter().filter(|id| !cars.iter().any(|car| car == **id)).collect();
        assert!(!only.is_empty() && unknown.is_empty(), "GT_CARS: the game has no {unknown:?}");
        cars.retain(|id| only.contains(&&**id));
    }
    let one = PaintDesign { layers: vec![Layer::base(PAINT)], ..Default::default() };
    let layer = PaintDesign { layers: all_over(), over_original: true, ..Default::default() };
    let game = Mutex::new(carread::Game::open(&game).unwrap());
    let (next, found) = (AtomicUsize::new(0), Mutex::new(Vec::new()));
    std::thread::scope(|scope| {
        for _ in 0..4 {
            scope.spawn(|| {
                while let Some(id) = cars.get(next.fetch_add(1, Ordering::Relaxed)) {
                    let files = game.lock().unwrap().car_files(id).unwrap();
                    let car = carread::convert(files).unwrap();
                    for (name, model) in [("menu", &car.menu), ("race", &car.race)] {
                        match [&one, &layer].map(|design| painted_glass(&car, model, design)) {
                            [Some(one), Some(layer)] if one.max(layer) <= SEALS => {}
                            [None, None] if OPEN.contains(&&**id) => {}
                            shares => found.lock().unwrap().push(format!("{id} {name} {shares:.3?}")),
                        }
                    }
                }
            });
        }
    });
    let mut found = found.into_inner().unwrap();
    found.sort();
    assert!(found.is_empty(), "{} models with paint on their glass, or without any glass:\n{}", found.len(), found.join("\n"));
}
