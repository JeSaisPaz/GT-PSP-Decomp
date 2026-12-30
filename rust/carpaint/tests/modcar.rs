//! A livery on a car that another mod brought, with the car of boxes that the tests of `gtcar` have.

#[path = "../../gtcar/tests/common/mod.rs"]
mod boxes;

use std::fs;
use std::path::{Path, PathBuf};

use carpaint::made::{E_LIVERY_CAR, E_LIVERY_OTHER_CAR, LiveryProblem, prepare};
use carpaint::{Built, Layouts, bake_image, PaintedCar, Shown, Source, find, paint_livery};
use carrender::{Camera, RenderOptions};
use gtcar::{Car, MaterialKind, PaintDesign, Picture};
use gtcore::job::Job;
use gtcore::livery::{Layer, Livery};
use gtcore::{CoreError, Manifest, resolve};
use serde_json::json;

fn root(name: &str) -> PathBuf {
    let dir = Path::new(env!("CARGO_TARGET_TMPDIR")).join("modcar").join(name);
    let _ = fs::remove_dir_all(&dir);
    dir
}

fn put(path: &Path, bytes: impl AsRef<[u8]>) {
    fs::create_dir_all(path.parent().unwrap()).unwrap();
    fs::write(path, bytes).unwrap();
}

/// The mod `fox-pack`: `fox` with the model `car` and `design` in its first colour, and cars like it.
fn pack(root: &Path, car: &Car, design: Option<&PaintDesign>) {
    let dir = root.join("mods/fox-pack");
    let _ = fs::remove_dir_all(&dir);
    put(&dir.join("mod.toml"), "id = \"fox-pack\"\nname = \"Foxes\"\nversion = \"1.2.0\"\nauthor = \"t\"\ngame = \"UCES01245@2.00\"\napi = \"^1.7\"\n");
    put(&dir.join("patches/cars.json"), r#"{"format":"gt.content.v1","table":"car","ops":[
        {"op":"upsert","row":"fox","fields":{"like":"s2000_99","name":"Fox","model":"cars/fox.gtcar"}},
        {"op":"upsert","row":"kit","fields":{"like":"fox-pack:fox","name":"Kit"}},
        {"op":"upsert","row":"plain","fields":{"like":"s2000_99","name":"Plain"}},
        {"op":"upsert","row":"l_night","fields":{"like":"fox-pack:fox","name":"Night","model":"made:night"}}]}"#);
    put(&dir.join("cars/fox.gtcar"), gtcar::write(car).unwrap());
    put(&dir.join("cars/fox.1.gtpaint"), gtcar::write_design(&boxes::box_design()).unwrap());
    if let Some(design) = design {
        put(&dir.join("cars/fox.0.gtpaint"), gtcar::write_design(design).unwrap());
    }
}

fn source(root: &Path, car: &str) -> gtcore::Result<Source> {
    let folder = |id: &str| Some(root.join("mods").join(id)).filter(|dir| dir.is_dir());
    find(car, &folder, &mut |id| Err(CoreError::new("GAME", id)))
}

fn livery(car: &str, more: &str) -> Livery {
    Livery::parse("liveries/night.toml", text(car, more).as_bytes()).unwrap()
}

fn text(car: &str, more: &str) -> String {
    format!("schema = \"gt.livery.v1\"\nname = \"Night\"\ncar = \"{car}\"\nbase = \"#1c4fa0\"\ncar_sha256 = \"{}\"\n{more}", "0".repeat(64))
}

/// Orange, on the car's left side alone.
const FIELD: &str = "[[layer]]\nkind = \"shape\"\nshape = \"square\"\ncolour = \"#ff6000\"\nposition = [0.85, 0.55, 0]\ndirection = [1, 0, 0]\nsize = [1.5, 0.3]\n";

fn paint(root: &Path, livery: &Livery) -> PaintedCar {
    paint_livery(source(root, &livery.car).unwrap(), livery, root, &Layouts::here(), &Job::default()).unwrap()
}

fn seen(model: &[u8], paint: Option<&[u8]>, camera: Camera) -> Vec<[u8; 4]> {
    let mut files = vec![("car.gtcar".to_string(), model.to_vec())];
    files.extend(paint.map(|paint| ("car.0.gtpaint".to_string(), paint.to_vec())));
    let glb = Shown::read(&Built { files, warnings: Vec::new() }).unwrap().glb(0).unwrap();
    let options = RenderOptions { width: 480, height: 300, camera, ..RenderOptions::default() };
    carrender::render_bytes(&glb, &options).unwrap().rgba.chunks_exact(4).map(|dot| [dot[0], dot[1], dot[2], dot[3]]).collect()
}

/// The mean difference of a dot of the car, 0 to 255.
fn apart(one: &[[u8; 4]], other: &[[u8; 4]]) -> f64 {
    let dots: Vec<f64> = one.iter().zip(other).filter(|(a, b)| a[3] > 0 || b[3] > 0).map(|(a, b)| (0..4).map(|i| f64::from(a[i].abs_diff(b[i]))).sum::<f64>() / 4.0).collect();
    dots.iter().sum::<f64>() / dots.len() as f64
}

/// Boxes whose paint has every picture there is, with holes in it or not. All sides of a box show the same dots.
fn with_pictures(cut_out: bool) -> (Car, PaintDesign) {
    let mut car = boxes::box_car();
    // A picture no two corners of which are alike, so that a turned or mirrored one is seen.
    let dots: Vec<u8> = (0..64 * 64u32).flat_map(|i| {
        let (x, y) = (i % 64, i / 64);
        [(x * 4) as u8, (y * 4) as u8, if x > 40 && y < 20 { 250 } else { 20 }, if cut_out && x > 20 && x < 30 { 0 } else if cut_out { 255 } else { (y * 4) as u8 }]
    }).collect();
    let slopes: Vec<u8> = (0..32 * 32u32).flat_map(|i| if i % 32 < 16 { [200, 90, 220, 255] } else { [110, 190, 220, 255] }).collect();
    car.pictures.push(Picture::normals(32, 32, &slopes).unwrap());
    let paint = &mut car.materials[0];
    (paint.cut_out, paint.normal_picture, paint.surface_picture) = (cut_out, Some(3), Some(2));
    car.colours[0].design = true;
    (car, PaintDesign { pictures: vec![(0, Picture::colour(64, 64, &dots).unwrap().into())] })
}

/// A `.gtcar` read and written again shows the same picture.
#[test]
fn a_car_shows_the_same_picture_with_its_paint_laid_out_anew() {
    // The picture lies over the paint of every colour, or is that of this one.
    let (mut every, mut of_all) = with_pictures(false);
    every.pictures[0] = (*of_all.pictures.remove(0).1).clone();
    every.colours[0].design = false;
    let of_one = |cut_out| {
        let (car, design) = with_pictures(cut_out);
        (car, Some(design))
    };
    for (name, (car, design)) in [("every", (every, None)), ("over", of_one(false)), ("holes", of_one(true))] {
        let root = root(name);
        pack(&root, &car, design.as_ref());
        let painted = paint(&root, &livery("fox-pack:fox", "over_original = true\n"));
        let old = fs::read(root.join("mods/fox-pack/cars/fox.gtcar")).unwrap();
        let old_design = fs::read(root.join("mods/fox-pack/cars/fox.0.gtpaint")).ok();
        for camera in [Camera::Left, Camera::Right, Camera::Top, Camera::ThreeQuarterFront, Camera::ThreeQuarterRear] {
            let before = seen(&old, old_design.as_deref(), camera);
            let after = seen(&painted.model, None, camera);
            let apart = apart(&before, &after);
            assert!(apart < 1.5, "{name} {camera:?}: {apart}");
        }
    }
}

#[test]
fn a_layer_lies_on_one_place_and_the_rest_of_the_car_stays() {
    let root = root("layer");
    let (car, design) = with_pictures(false);
    pack(&root, &car, Some(&design));
    let livery = livery("fox-pack:kit", &format!("over_original = false\n{FIELD}"));
    let painted = paint(&root, &livery);
    let orange = |camera| {
        let dots = seen(&painted.model, None, camera);
        dots.iter().filter(|dot| dot[3] > 200 && dot[0] > 100 && dot[2] < 60).count()
    };
    // Every side of the box had the same place in the author's picture.
    assert!(orange(Camera::Left) > 1000 && orange(Camera::Right) == 0 && orange(Camera::Top) == 0, "{} {}", orange(Camera::Left), orange(Camera::Right));

    let old = gtcar::read(&fs::read(root.join("mods/fox-pack/cars/fox.gtcar")).unwrap()).unwrap();
    let new = gtcar::read(&painted.model).unwrap();
    assert_eq!((new.parts.len(), &new.eye, new.colours.len()), (old.parts.len(), &old.eye, 1));
    assert_eq!((new.colours[0].metallic, new.colours[0].pearl_strength, new.colours[0].design), (old.colours[0].metallic, 0.0, false));
    for (was, is) in old.parts.iter().zip(&new.parts) {
        assert_eq!((was.kind, was.pivot, &was.turn, was.levels.len()), (is.kind, is.pivot, &is.turn, is.levels.len()));
        for (was, is) in was.levels.iter().flatten().zip(is.levels.iter().flatten()) {
            let kind = old.materials[was.material as usize].kind;
            assert_eq!(kind, new.materials[is.material as usize].kind);
            if kind != MaterialKind::Paint {
                assert_eq!((&was.vertices, &was.indices), (&is.vertices, &is.indices));
            }
        }
    }
    // The simpler model is painted too.
    let level = |n: usize| new.parts[0].levels[n].iter().map(|mesh| mesh.material).find(|is| new.materials[*is as usize].kind == MaterialKind::Paint).unwrap();
    let side = |material: u32| new.materials[material as usize].colour_picture.map(|place| new.pictures[place as usize].width);
    assert_eq!((side(level(0)), side(level(1))), (Some(2048), Some(1024)));
    assert!(painted.paints.is_empty() && painted.race_model.is_none() && painted.race_game.is_none());
    // The same on every system.
    let sum = gtcore::sha256_hex(&[&painted.model[..], &painted.picture].concat());
    assert_eq!((carpaint::PAINTER, sum.as_str()), (5, "e400d41ef99839806bc59c8831dd83501010d121ada1a786d959edd054c7b25e"), "other files than before: raise PAINTER with the sum, or players keep the old ones");
}

#[test]
fn one_colour_keeps_the_shine_of_the_paint_and_needs_no_picture() {
    let root = root("colour");
    let mut car = boxes::box_car();
    car.colours[0].metallic = 0.7;
    pack(&root, &car, None);
    let painted = paint(&root, &livery("fox-pack:fox", "over_original = false\n"));
    let new = gtcar::read(&painted.model).unwrap();
    assert_eq!(new.colours[0].metallic, 0.7);
    assert!((new.colours[0].paint[2] - 0.352).abs() < 0.01, "{:?}", new.colours[0].paint);
    // The author's stripes went, and their picture with them.
    assert_eq!((new.materials[0].colour_picture, new.pictures.len()), (None, 2));
}

/// What an editor paints over the car is what the launcher paints.
#[test]
fn an_editor_sees_the_car_as_it_will_be() {
    let root = root("view");
    let (car, design) = with_pictures(false);
    pack(&root, &car, Some(&design));
    let livery = livery("fox-pack:fox", FIELD);
    let Source::Mod(fox) = source(&root, "fox-pack:fox").unwrap() else { panic!() };
    let view = fox.view(&Layouts::here(), &Job::default()).unwrap();
    assert_eq!((view.colour.as_str(), fox.colour().unwrap(), view.pictures), ("#cb1919", view.colour.clone(), true));
    let paint: Vec<&String> = view.car.materials.iter().filter(|(_, is)| is.kind == Some(carpaint::car::Finish::Paint)).map(|(name, _)| name).collect();
    assert_eq!(paint.len(), 1);
    // The picture for this layout, laid on the model as the view does it.
    let layers = std::iter::once(Layer::base(&*view.colour)).chain(livery.layers.iter().cloned()).collect();
    let png = bake_image(&view.marked.0, &carpaint::PaintDesign { layers, over_original: true, ..Default::default() }, &root, 1024).unwrap().png;
    let mut model = carmesh::read_glb(&view.model).unwrap();
    let texture = model.glb.image_bytes.len();
    model.glb.image_bytes.push(Some(png));
    model.glb.root.entry("images").or_insert_with(|| json!([])).as_array_mut().unwrap().push(json!({ "mimeType": "image/png" }));
    model.glb.root.entry("textures").or_insert_with(|| json!([])).as_array_mut().unwrap().push(json!({ "source": texture }));
    let is = model.materials.iter_mut().find(|is| is.name == *paint[0]).unwrap();
    is.base_color = [1.0; 4];
    is.extra = Some(json!({ "pbrMetallicRoughness": { "baseColorTexture": { "index": texture } } }));
    let options = RenderOptions { width: 480, height: 300, camera: Camera::Left, ..RenderOptions::default() };
    let shown = carrender::render_bytes(&carmesh::write_glb(&model), &options).unwrap();
    let orange = shown.rgba.chunks_exact(4).filter(|dot| dot[3] > 200 && dot[0] > 100 && dot[2] < 60 && dot[1] < 120).count();
    assert!(orange > 1000, "{orange}");
}

#[test]
fn a_car_that_cannot_be_painted_says_why() {
    let root = root("why");
    pack(&root, &boxes::box_car(), None);
    let why = |car: &str| source(&root, car).unwrap_err();
    assert_eq!(why("fox-pack:plain").message, "s2000_99", "it has the model of a car of the game");
    for (car, word) in [("wolf-pack:wolf", "wolf-pack"), ("fox-pack:wolf", "1.2.0 has no car wolf"), ("fox-pack:l_night", "painted itself")] {
        let e = why(car);
        assert!(e.code == E_LIVERY_OTHER_CAR && e.message.contains(word), "{e}");
    }
    let mut metal = boxes::box_car();
    metal.materials[0].kind = MaterialKind::Metal;
    pack(&root, &metal, None);
    let e = paint_livery(source(&root, "fox-pack:fox").unwrap(), &livery("fox-pack:fox", FIELD), &root, &Layouts::here(), &Job::default()).unwrap_err();
    assert!(e[0].code == "E_LIVERY_NO_PAINT" && e[0].message.starts_with("Fox has no paint"), "{e:?}");
}

/// A mod that was installed from a folder may name any path.
#[test]
fn a_model_outside_of_its_mod_is_not_read() {
    let root = root("outside");
    pack(&root, &boxes::box_car(), None);
    let dir = root.join("mods/fox-pack");
    let named = |model: &str| {
        let patch = json!({ "format": "gt.content.v1", "table": "car", "ops": [{ "op": "upsert", "row": "fox", "fields": { "like": "s2000_99", "name": "Fox", "model": model } }] });
        put(&dir.join("patches/cars.json"), patch.to_string());
        source(&root, "fox-pack:fox")
    };
    assert!(named("cars/fox.gtcar").is_ok());
    for file in ["fox.gtcar", "fox.1.gtpaint"] {
        put(&root.join("other").join(file), fs::read(dir.join("cars").join(file)).unwrap());
    }
    let mut outside = vec![root.join("other/fox.gtcar").to_string_lossy().into_owned(), "../../other/fox.gtcar".into(), "cars".into()];
    #[cfg(unix)]
    {
        std::os::unix::fs::symlink(root.join("other"), dir.join("cars/link")).unwrap();
        std::os::unix::fs::symlink("/dev/zero", dir.join("cars/zero.gtcar")).unwrap();
        outside.extend(["cars/link/fox.gtcar", "cars/zero.gtcar", "/dev/zero"].map(String::from));
    }
    for file in outside {
        let e = named(&file).expect_err(&file);
        assert!(e.code == E_LIVERY_OTHER_CAR && e.message.ends_with("the mod has no such file"), "{e}");
    }
    // Nor is what belongs to a model inside.
    #[cfg(unix)]
    {
        fs::remove_file(dir.join("cars/fox.1.gtpaint")).unwrap();
        std::os::unix::fs::symlink(root.join("other/fox.1.gtpaint"), dir.join("cars/fox.1.gtpaint")).unwrap();
        assert!(named("cars/fox.gtcar").unwrap_err().message.contains("no file cars/fox.1.gtpaint"));
    }
}

#[test]
fn an_updated_model_is_painted_anew_or_refused_with_a_reason() {
    let root = root("updated");
    let mine = root.join("mods/mine");
    put(&mine.join("mod.toml"), "id = \"mine\"\nname = \"Mine\"\nversion = \"1.0.0\"\nauthor = \"t\"\ngame = \"UCES01245@2.00\"\napi = \"^1.7\"\ndepends = [\"fox-pack\"]\n");
    put(&mine.join("liveries/night.toml"), text("fox-pack:fox", FIELD));
    let start = || -> (Vec<LiveryProblem>, Option<String>) {
        let mods: Vec<Manifest> = ["fox-pack", "mine"].map(|id| Manifest::load(root.join("mods").join(id)).unwrap()).into();
        let plan = resolve(&mods, &[], "data").unwrap();
        let problems = prepare(&plan, Path::new("no game"), &root.join("cache"), &Layouts::here(), &Job::default());
        (problems, fs::read_to_string(root.join("cache/mine.night.txt")).ok())
    };
    let mut car = boxes::box_car();
    pack(&root, &car, None);
    let (problems, first) = start();
    assert!(problems.is_empty() && first.is_some(), "{problems:?}");
    let folder = root.join("cache").join(first.as_ref().unwrap());
    assert!(folder.join("car.gtcar").is_file() && !folder.join("car.race.gtcar").exists());
    assert_eq!(start(), (vec![], first.clone()));

    // A wider body: the field still lies on it.
    let body = |car: &mut Car, by: f32| car.parts[0].levels.iter_mut().flatten().flat_map(|mesh| &mut mesh.vertices).for_each(|vertex| vertex.position[1] += by);
    body(&mut car, 0.05);
    pack(&root, &car, None);
    let (problems, second) = start();
    assert!(problems.is_empty() && second.is_some() && second != first, "{problems:?}");

    // Nothing is where the field was.
    body(&mut car, 5.0);
    pack(&root, &car, None);
    let (problems, third) = start();
    assert_eq!((problems.len(), third), (1, None));
    let problem = &problems[0];
    assert_eq!((problem.mod_id.as_str(), problem.livery.as_deref(), problem.code.as_str()), ("mine", Some("Night"), E_LIVERY_OTHER_CAR));
    assert!(problem.message.contains("Fox has another model"), "{}", problem.message);

    // The author took the paint out, or his file is no good.
    car.materials[0].kind = MaterialKind::Chrome;
    pack(&root, &car, None);
    assert!(matches!(&start().0[..], [one] if one.code == E_LIVERY_CAR && one.message.contains("no paint")));
    put(&root.join("mods/fox-pack/cars/fox.gtcar"), b"no car");
    assert!(matches!(&start().0[..], [one] if one.code == E_LIVERY_OTHER_CAR && one.message.contains("cars/fox.gtcar of the mod fox-pack")));
}
