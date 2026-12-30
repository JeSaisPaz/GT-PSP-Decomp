//! One of the game's cars with a livery, on a car made here: nothing of the game is in a test.

mod cars;

use std::path::Path;

use carmesh::{Model, Part, Triangle};
use carpaint::{
    Layer, PAINTER, Paint, PaintDesign, PaintedCar, Shape, bake_image, copied, cover, dressed, flat, has_pictures, has_primers, laid_out, lost_holes, mark_copy, paint_of, painted_car, shows_colour,
};
use carread::{Colour, GameCar, ImportedCar, ImportedModel, Wheel};
use serde_json::json;
use sha2::{Digest, Sha256};

/// A dome over the wheels, round so that it has to be flattened, in two kinds of paint, one with holes.
fn dome(height: f32) -> Part {
    // Points of a half circle without the system's sine.
    let round = |n: u32, of: u32| {
        let t = 2.0 * n as f32 / of as f32 - 1.0;
        [2.0 * t / (1.0 + t * t), (1.0 - t * t) / (1.0 + t * t)]
    };
    let mut part = Part { name: "body".into(), ..Part::default() };
    for along in 0..=12 {
        for across in 0..=8 {
            let ([z, wide], [x, y]) = (round(along, 12), round(across, 8));
            part.positions.push([0.9 * x * (0.3 + 0.7 * wide), 0.3 + height * y * (0.2 + 0.8 * wide), 2.1 * z]);
            part.uvs.push([across as f32 / 8.0, along as f32 / 12.0]);
        }
    }
    for along in 0..12 {
        for across in 0..8 {
            let at = along * 9 + across;
            for v in [[at, at + 9, at + 10], [at, at + 10, at + 1]] {
                part.triangles.push(Triangle { v, material: Some(u32::from(along > 5)) });
            }
        }
    }
    part
}

/// Half red and half green, and a hole in the middle of each half.
fn paint_png() -> Vec<u8> {
    let picture = image::RgbaImage::from_fn(64, 64, |x, y| {
        let hole = (28..36).contains(&x) && (y % 32) > 12 && (y % 32) < 20;
        image::Rgba([if y < 32 { 200 } else { 20 }, if y < 32 { 20 } else { 200 }, 30, if hole { 0 } else { 255 }])
    });
    let mut png = std::io::Cursor::new(Vec::new());
    picture.write_to(&mut png, image::ImageFormat::Png).unwrap();
    png.into_inner()
}

fn model(height: f32) -> ImportedModel {
    let mut model = Model { materials: vec![Default::default(); 4], ..cars::model() };
    model.parts.retain(|part| part.name.starts_with("wheel_"));
    for wheel in &mut model.parts {
        wheel.triangles.iter_mut().for_each(|triangle| triangle.material = Some(2));
    }
    model.parts.push(dome(height));
    for (n, (name, kind)) in [("Paint 1", "paint"), ("Paint 2", "paint"), ("Rubber 3", "rubber"), ("Glass 4", "glass")].into_iter().enumerate() {
        let is = &mut model.materials[n];
        is.name = name.into();
        let light = json!({ "own": 0.0, "highlight": 0.5, "ambient": 1.0, "sharpness": 4.0 + n as f32 });
        let mut extra = json!({ "extras": { "kind": kind, "light": light } });
        if kind == "paint" {
            extra["pbrMetallicRoughness"] = json!({ "baseColorTexture": { "index": 0 } });
            extra["alphaMode"] = json!("MASK");
        }
        is.extra = Some(extra);
    }
    model.glb.root.insert("images".into(), json!([{ "mimeType": "image/png" }]));
    model.glb.root.insert("textures".into(), json!([{ "source": 0 }]));
    model.glb.image_bytes = vec![Some(paint_png())];
    let wheel = |name: &str, x: f32, z: f32| Wheel { name: name.into(), centre: [x, 0.32, z], radius: 0.32, width: 0.2, parts: vec![format!("wheel_{name}")] };
    ImportedModel {
        glb: carmesh::write_glb(&model),
        wheels: vec![wheel("fl", 0.8, 1.3), wheel("fr", -0.8, 1.3), wheel("rl", 0.8, -1.3), wheel("rr", -0.8, -1.3)],
        parts: model.parts.iter().map(|part| (part.name.clone(), if part.name == "body" { carread::Part::Body } else { carread::Part::Wheel })).collect(),
    }
}

fn car() -> ImportedCar {
    let colours = vec![Colour { name: "Red".into(), colour: "#c01020".into() }];
    let car = GameCar { id: "dome".into(), name: "Dome".into(), maker: "gt".into(), colours };
    ImportedCar { car, menu: model(0.9), race: model(1.1), eye: Some([0.35, 1.0, 0.1]) }
}

fn livery() -> PaintDesign {
    let mut text = Layer::text("GT 77", [0.8, 0.8, 0.0], [1.0, 0.3, 0.0], [1.2, 0.4]);
    text.mirror = true;
    text.turn = 10.0;
    let stripes = Layer::stripes("#f0e010", [0.0, 1.2, 0.0], [0.0, 1.0, 0.0], [0.5, 5.0], 2);
    PaintDesign { layers: vec![Layer::base("#2040c0"), stripes, text], metallic: 0.3, ..Default::default() }
}

fn painted(over_original: bool) -> PaintedCar {
    painted_car(&car(), &livery(), Path::new("."), over_original).unwrap()
}

/// The largest size of a paint's picture as pixels.
fn pixels(paint: &[u8]) -> Vec<[u8; 4]> {
    let design = gtcar::read_design(paint).unwrap();
    let picture = &design.pictures[0].1;
    let blocks = (picture.width / 4 * (picture.height / 4)) as usize;
    let mut out = Vec::with_capacity(blocks * 16);
    for block in picture.blocks.chunks_exact(16).take(blocks) {
        let mut pixels = [0u8; 64];
        bcdec_rs::bc7(block, &mut pixels, 16);
        out.extend(pixels.chunks_exact(4).map(|p| [p[0], p[1], p[2], p[3]]));
    }
    out
}

/// The game has one: `Toyota SPRINTER TRUENO GT-APEX ("Initial D" ...)`.
#[test]
fn a_car_with_a_very_long_name_is_painted() {
    let mut car = car();
    car.car.name = "é".repeat(40);
    painted_car(&car, &livery(), Path::new("."), false).unwrap();
}

/// A player's launcher paints the car itself: what it makes has to be what everybody else's makes.
#[test]
fn the_same_livery_gives_the_same_bytes() {
    let one = painted(true);
    assert_eq!(one, painted(true));
    let mut sum = Sha256::new();
    for file in [&one.model, &one.paints[0].1, one.race_model.as_ref().unwrap(), &one.race_paints[0].1, &one.picture] {
        sum.update(file);
    }
    let sum: String = sum.finalize().iter().map(|byte| format!("{byte:02x}")).collect();
    let known = (5, "5937e7786737ad2f6c5c9b561193d99d2788d4a6ff33352199029496d2ef681f");
    assert_eq!((PAINTER, &*sum), known, "other files than before: raise PAINTER with the sum, or players keep the old ones");
}

#[test]
fn menus_and_races_get_a_whole_car_each() {
    let made = painted(true);
    let top = |file: &[u8]| {
        let car = gtcar::read(file).unwrap();
        assert!(car.colours.len() == 1 && car.colours[0].design && car.materials.iter().all(|m| m.game_light || m.colour_picture.is_none()));
        car.parts.iter().filter(|p| p.kind == gtcar::PartKind::Body).flat_map(|p| &p.levels[0]).flat_map(|m| &m.vertices).map(|v| v.position[1]).fold(0.0, f32::max)
    };
    assert!((top(&made.model) - 1.2).abs() < 1e-3 && (top(made.race_model.as_ref().unwrap()) - 1.4).abs() < 1e-3);
    assert_eq!((made.paints.len(), made.race_paints.len()), (1, 1));
    assert_eq!(made.paints[0].0, ".0.gtpaint");
    assert!(made.picture.starts_with(b"\x89PNG"));
    // Two materials show the picture, and it is in the file once: 2048 by 2048, with its smaller sizes.
    assert_eq!(gtcar::read_design(&made.paints[0].1).unwrap().pictures.len(), 2);
    assert!((5_500_000..5_700_000).contains(&made.paints[0].1.len()), "{}", made.paints[0].1.len());
}

/// Over the game's own paint its colours stay between the layers, over one colour they do not. Holes stay either way.
#[test]
fn what_lies_under_the_layers_is_a_choice_and_holes_stay_holes() {
    let near = |a: &[u8; 4], b: [u8; 3]| (0..3).all(|i| a[i].abs_diff(b[i]) < 12);
    for over_original in [true, false] {
        let shown = pixels(&painted(over_original).paints[0].1);
        let share = |colour: [u8; 3]| shown.iter().filter(|p| p[3] == 255 && near(p, colour)).count();
        assert!(share([240, 224, 16]) > 10_000, "stripes");
        for own in [[200, 20, 30], [20, 200, 30]] {
            assert_eq!(share(own) > 10_000, over_original, "{own:?} over_original {over_original}: {}", share(own));
        }
        let holes = shown.iter().filter(|p| p[3] < 40).count();
        assert!((1_000..shown.len() / 10).contains(&holes), "{holes} holes");
    }
}

/// `Paint 1` in two colours, red and blue, with chrome that both have, and not shiny; `Paint 2` is a lamp in both.
fn car_in_two_colours() -> ImportedCar {
    let two = |model: &ImportedModel| {
        let mut mesh = carmesh::read_glb(&model.glb).unwrap();
        mesh.materials[0].name = "Paint 1 colour 1".into();
        mesh.materials[0].extra.as_mut().unwrap()["extras"]["kind"] = json!("plastic");
        let mut second = mesh.materials[0].clone();
        second.name = "Paint 1 colour 2".into();
        second.extra.as_mut().unwrap()["pbrMetallicRoughness"]["baseColorTexture"]["index"] = json!(1);
        mesh.materials.insert(1, second);
        mesh.materials[2].extra.as_mut().unwrap()["pbrMetallicRoughness"]["baseColorTexture"]["index"] = json!(2);
        for triangle in mesh.parts.iter_mut().flat_map(|part| &mut part.triangles) {
            triangle.material = triangle.material.map(|n| if n > 0 { n + 1 } else { n });
        }
        let picture = |body: [u8; 3], rest: [u8; 3]| {
            let picture = image::RgbImage::from_fn(64, 64, |x, _| image::Rgb(if x < 40 { body } else { rest }));
            let mut png = std::io::Cursor::new(Vec::new());
            picture.write_to(&mut png, image::ImageFormat::Png).unwrap();
            Some(png.into_inner())
        };
        const CHROME: [u8; 3] = [130, 130, 130];
        mesh.glb.image_bytes = vec![picture([200, 20, 30], CHROME), picture([20, 30, 200], CHROME), picture([230, 120, 20], [230, 120, 20])];
        mesh.glb.root.insert("images".into(), json!(vec![json!({ "mimeType": "image/png" }); 3]));
        mesh.glb.root.insert("textures".into(), json!([{ "source": 0 }, { "source": 1 }, { "source": 2 }]));
        ImportedModel { glb: carmesh::write_glb(&mesh), ..model.clone() }
    };
    let mut car = car();
    car.car.colours.push(Colour { name: "Blue".into(), colour: "#101ec0".into() });
    (car.menu, car.race) = (two(&car.menu), two(&car.race));
    car
}

/// What the colours of the game's car do not change is no paint, whether it shines or not; what they change is.
#[test]
fn one_colour_leaves_chrome_and_lamps_as_they_are() {
    let design = PaintDesign { layers: vec![Layer::base("#20a040")], ..Default::default() };
    let mut green = Vec::new();
    for over_original in [false, true] {
        let shown = pixels(&painted_car(&car_in_two_colours(), &design, Path::new("."), over_original).unwrap().paints[0].1);
        let share = |colour: [u8; 3]| shown.iter().filter(|p| (0..3).all(|i| p[i].abs_diff(colour[i]) < 12)).count();
        assert!(share([130, 130, 130]) > 10_000 && share([230, 120, 20]) > 10_000, "chrome and lamp");
        assert_eq!(share([200, 20, 30]) > 10_000, over_original);
        assert!(share([20, 30, 200]) < 100);
        green.push(share([32, 160, 64]));
    }
    assert!(green[0] > green[1] + 10_000, "{green:?}");
}

/// A copy with all of the car's colours: a colour keeps the look the game has for it until its author chooses another one.
#[test]
fn a_copy_knows_which_colours_are_as_in_the_game() {
    let made = car_in_two_colours();
    let mut copy = copied(&made, &made.menu, 2).unwrap();
    assert!(has_primers(&copy.glb).unwrap() && !has_primers(&copied(&car(), &car().menu, 1).unwrap().glb).unwrap());
    let shows_colour = |copy: &carpaint::Copied| [0, 1].map(|n| shows_colour(&copy.glb, &copy.car, &copy.car.colours[n]).unwrap());
    assert_eq!(shows_colour(&copy), [Some(true), Some(true)]);
    copy.car.colours[1].colour = "#20a040".into();
    assert_eq!(shows_colour(&copy), [Some(true), Some(false)]);
    // A new one, with no picture of its own.
    copy.car.colours[1].design.clear();
    assert_eq!(shows_colour(&copy), [Some(true), Some(false)]);
    // The new one is painted as a livery is: chrome and lamps stay.
    let flat = flat(&copy.glb, &copy.car, true).unwrap();
    let design = PaintDesign { layers: vec![Layer::base("#20a040")], ..Default::default() };
    let png = bake_image(&flat.marked.0, &design, Path::new("."), 512).unwrap().png;
    let shown = image::load_from_memory(&png).unwrap().to_rgba8();
    let share = |colour: [u8; 3]| shown.pixels().filter(|p| (0..3).all(|i| p[i].abs_diff(colour[i]) < 12)).count();
    assert!([[130, 130, 130], [230, 120, 20], [32, 160, 64]].into_iter().all(|colour| share(colour) > 1_000));

    // A car the game sells in one colour is in another one too when its author says so.
    let mut one = copied(&car(), &car().menu, 1).unwrap();
    one.car.colours.push(carpaint::car::Colour { colour: "#20a040".into(), ..one.car.colours[0].clone() });
    assert_eq!([0, 1].map(|n| carpaint::shows_colour(&one.glb, &one.car, &one.car.colours[n]).unwrap()), [Some(true), Some(false)]);
    // Other programs put other pictures in the place of the ones only this one knows.
    let mut other = carmesh::read_glb(&copy.glb).unwrap();
    for image in other.glb.root["images"].as_array_mut().unwrap() {
        image.as_object_mut().unwrap().remove("name");
    }
    let flat = carpaint::flat(&carmesh::write_glb(&other), &copy.car, true).unwrap();
    let png = bake_image(&flat.marked.0, &design, Path::new("."), 512).unwrap().png;
    assert!(image::load_from_memory(&png).unwrap().to_rgba8().pixels().all(|p| p[3] < 255 || p.0[..3] == [32, 160, 64]));
}

/// `car` with a silver stripe over the roof, 1 cm above its paint, which every colour of the car has, as the game lays them.
fn with_stripe(car: ImportedCar) -> ImportedCar {
    let over = |model: &ImportedModel| {
        let mut mesh = carmesh::read_glb(&model.glb).unwrap();
        let picture = image::RgbaImage::from_pixel(8, 8, image::Rgba([150, 150, 170, 255]));
        let mut png = std::io::Cursor::new(Vec::new());
        picture.write_to(&mut png, image::ImageFormat::Png).unwrap();
        mesh.glb.image_bytes.push(Some(png.into_inner()));
        let mut add = |list: &str, value| {
            let all = mesh.glb.root.get_mut(list).unwrap().as_array_mut().unwrap();
            all.push(value);
            all.len() - 1
        };
        let image = add("images", json!({ "mimeType": "image/png" }));
        let texture = add("textures", json!({ "source": image }));
        let mut stripe = mesh.materials.last().unwrap().clone();
        stripe.name = "Glass 5".into();
        stripe.extra = Some(json!({ "extras": { "kind": "glass" }, "alphaMode": "BLEND", "pbrMetallicRoughness": { "baseColorTexture": { "index": texture } } }));
        mesh.materials.push(stripe);
        let material = Some(mesh.materials.len() as u32 - 1);
        let body = mesh.parts.iter_mut().find(|part| part.name == "body").unwrap();
        // The rows on either side of the middle, lifted.
        let of_roof: Vec<Triangle> = body.triangles.iter().filter(|t| t.v.iter().all(|v| (3..=5).contains(&(v % 9)))).copied().collect();
        let first = body.positions.len() as u32;
        for at in 0..first as usize {
            let [x, y, z] = body.positions[at];
            body.positions.push([x, y + 0.01, z]);
            body.uvs.push(body.uvs[at]);
        }
        body.triangles.extend(of_roof.iter().map(|t| Triangle { v: t.v.map(|v| v + first), material }));
        ImportedModel { glb: carmesh::write_glb(&mesh), ..model.clone() }
    };
    ImportedCar { menu: over(&car.menu), race: over(&car.race), ..car }
}

/// What the game lays over the paint is under every layer of the author, and goes where one colour paints it over.
#[test]
fn a_layer_lies_over_what_the_game_laid_on_the_paint() {
    const SILVER: [u8; 3] = [150, 150, 170];
    let dot = Layer::shape("#ff00ff", Shape::Circle, [0.0, 1.2, 0.0], [0.0, 1.0, 0.0], [0.3, 0.3]);
    let design = PaintDesign { layers: vec![Layer::base("#20a040"), dot], ..Default::default() };
    let share = |shown: &[[u8; 4]], colour: [u8; 3]| shown.iter().filter(|p| (0..3).all(|i| p[i].abs_diff(colour[i]) < 12)).count();
    let of = |car: ImportedCar, over_original| {
        let made = painted_car(&car, &design, Path::new("."), over_original).unwrap();
        let shown = pixels(&made.paints[0].1);
        // No surface is left above the paint: the layer would lie under it.
        let (with, without) = (made.model.len(), painted_car(&with_stripe_gone(&car), &design, Path::new("."), over_original).unwrap().model.len());
        assert!(with.abs_diff(without) < 200, "{with} {without}");
        (share(&shown, SILVER), share(&shown, [255, 0, 255]))
    };
    let (silver, layer) = of(with_stripe(car()), true);
    assert!(silver > 10_000 && layer > 1_000, "{silver} {layer}");
    assert!(of(with_stripe(car()), false).0 < 100, "one colour, and no other colour of the car to say what is no paint");
    assert!(of(with_stripe(car_in_two_colours()), false).0 > 10_000, "each colour has it");
}

/// The same car as if the game had laid nothing over it.
fn with_stripe_gone(car: &ImportedCar) -> ImportedCar {
    let bare = |model: &ImportedModel| {
        let mut mesh = carmesh::read_glb(&model.glb).unwrap();
        let stripe = mesh.materials.iter().position(|material| material.name == "Glass 5").map(|n| n as u32);
        mesh.parts.iter_mut().for_each(|part| part.triangles.retain(|triangle| triangle.material != stripe));
        ImportedModel { glb: carmesh::write_glb(&mesh), ..model.clone() }
    };
    ImportedCar { menu: bare(&car.menu), race: bare(&car.race), ..car.clone() }
}

/// `glb` with the `extras` of its materials changed.
fn with_extras(glb: &[u8], change: impl Fn(&mut serde_json::Value)) -> Vec<u8> {
    let mut mesh = carmesh::read_glb(glb).unwrap();
    mesh.materials.iter_mut().for_each(|material| change(&mut material.extra.as_mut().unwrap()["extras"]));
    carmesh::write_glb(&mesh)
}

/// Studios up to 0.2 wrote no marks: they come from a new copy of the same car.
#[test]
fn an_older_copy_learns_which_colours_its_pictures_show() {
    let made = car_in_two_colours();
    let fresh = copied(&made, &made.menu, 2).unwrap();
    let old = with_extras(&fresh.glb, |extras| *extras = json!({ "kind": extras["kind"] }));
    assert_eq!(paint_of(&old, &fresh.car).unwrap(), Paint::OldCopy { pictures: true });
    assert_eq!(shows_colour(&old, &fresh.car, &fresh.car.colours[1]).unwrap(), None);

    let read = |file: &str| fresh.looks.iter().find(|look| look.file == file).map(|look| look.png.clone());
    let marked = mark_copy(&old, &fresh.car, &made.car, &fresh, &read).unwrap().unwrap().glb;
    assert_eq!(paint_of(&marked, &fresh.car).unwrap(), Paint::Game);
    let mut blue = fresh.car.colours[1].clone();
    assert_eq!(shows_colour(&marked, &fresh.car, &blue).unwrap(), Some(true));
    blue.colour = "#20a040".into();
    assert_eq!(shows_colour(&marked, &fresh.car, &blue).unwrap(), Some(false));
    let design = PaintDesign { layers: vec![Layer::base("#20a040")], ..Default::default() };
    let png = |glb: &[u8]| bake_image(&flat(glb, &fresh.car, true).unwrap().marked.0, &design, Path::new("."), 256).unwrap().png;
    assert_eq!(png(&marked), png(&fresh.glb));

    // One that the older Studio missed is there as well.
    let mut wish = fresh.car.clone();
    let looks = |car: &carpaint::car::CarFile| car.colours[1].design.keys().cloned().collect::<Vec<_>>();
    wish.colours[1].design = [("Other".to_string(), "colours/2-9.png".to_string())].into();
    let made_again = mark_copy(&old, &wish, &made.car, &fresh, &read).unwrap().unwrap();
    assert_eq!(made_again.missed.iter().map(|look| look.material.clone()).collect::<Vec<_>>(), looks(&fresh.car));
    assert!(made_again.missed.iter().all(|look| look.colour == 1));
    for look in made_again.missed {
        wish.colours[1].design.insert(look.material, look.file);
    }
    assert_eq!(shows_colour(&made_again.glb, &wish, &wish.colours[1]).unwrap(), Some(true));

    // A picture its author painted himself is for the colour he gives it.
    let own = |_: &str| {
        let mut png = std::io::Cursor::new(Vec::new());
        image::RgbImage::from_pixel(64, 64, image::Rgb([9, 99, 9])).write_to(&mut png, image::ImageFormat::Png).unwrap();
        Some(png.into_inner())
    };
    let marked = mark_copy(&old, &fresh.car, &made.car, &fresh, &own).unwrap();
    assert_ne!(marked.map(|marked| shows_colour(&marked.glb, &fresh.car, &blue).unwrap()), Some(Some(false)));

    // Another car, or one whose pictures its author painted over.
    let other = copied(&car(), &car().menu, 1).unwrap();
    assert!(mark_copy(&old, &fresh.car, &made.car, &other, &read).unwrap().is_none());
}

/// An author's own model with a picture on its paint: it covers the colours, as in the game, until he says otherwise.
#[test]
fn an_own_picture_covers_the_colour_or_not() {
    let copy = copied(&car(), &car().menu, 1).unwrap();
    let own = with_extras(&copy.glb, |extras| *extras = json!({}));
    let is = |glb: &[u8]| (paint_of(glb, &copy.car).unwrap(), shows_colour(glb, &copy.car, &copy.car.colours[0]).unwrap());
    assert_eq!(is(&own), (Paint::Picture { covers: true }, None));
    let seen = cover(&own, &copy.car, false).unwrap();
    assert_eq!(is(&seen), (Paint::Picture { covers: false }, Some(false)));
    assert_eq!(is(&cover(&seen, &copy.car, true).unwrap()), (Paint::Picture { covers: true }, None));
    // The advice to copy the car again is not for him.
    let mut bare = carmesh::read_glb(&own).unwrap();
    bare.materials.iter_mut().for_each(|material| drop(material.extra.as_mut().unwrap().as_object_mut().unwrap().remove("pbrMetallicRoughness")));
    assert!(!lost_holes(&carmesh::write_glb(&bare), &copy.car).unwrap());
    assert_eq!(is(&carmesh::write_glb(&bare)), (Paint::Plain, None));
}

/// A copy of a game's car in an author's mod: a new layout in its file would leave the pictures of its paint behind.
#[test]
fn a_paint_with_pictures_keeps_its_layout() {
    let copy = copied(&car(), &car().menu, 1).unwrap();
    assert!(has_pictures(&copy.glb, &copy.car).unwrap());
    assert_eq!(laid_out(&copy.glb, &copy.car).unwrap(), None);
    assert!(!lost_holes(&copy.glb, &copy.car).unwrap());

    // As Studios before did it.
    let mut bare = carmesh::read_glb(&copy.glb).unwrap();
    for material in &mut bare.materials {
        material.extra.as_mut().unwrap().as_object_mut().unwrap().remove("pbrMetallicRoughness");
    }
    let bare = carmesh::write_glb(&bare);
    assert!(!has_pictures(&bare, &copy.car).unwrap() && laid_out(&bare, &copy.car).unwrap().is_some());
    assert!(lost_holes(&bare, &copy.car).unwrap());
}

/// The colour of an author's car that has a picture of its own shows it on the new layout too, with the holes.
#[test]
fn a_colour_wears_its_pictures_on_the_new_layout() {
    let mut copy = copied(&car(), &car().menu, 1).unwrap().car;
    copy.colours[0].design = [("Paint 1".to_string(), "blue.png".to_string())].into();
    let glb = copied(&car(), &car().menu, 1).unwrap().glb;
    let flat = flat(&glb, &copy, true).unwrap();
    let blue = |name: &str| {
        assert_eq!(name, "blue.png");
        let mut png = std::io::Cursor::new(Vec::new());
        image::RgbaImage::from_fn(32, 32, |x, _| image::Rgba([10, 20, 250, if x < 8 { 0 } else { 255 }])).write_to(&mut png, image::ImageFormat::Png).unwrap();
        Some(png.into_inner())
    };
    let design = PaintDesign { layers: vec![Layer::base("#2040c0")], over_original: true, ..Default::default() };
    let shown = |marked: &carpaint::Marked| {
        let png = bake_image(&marked.0, &design, Path::new("."), 512).unwrap().png;
        image::load_from_memory(&png).unwrap().to_rgba8()
    };
    let near = |p: &image::Rgba<u8>, b: [u8; 3]| p[3] > 200 && (0..3).all(|i| p[i].abs_diff(b[i]) < 12);
    let count = |picture: &image::RgbaImage, colour: [u8; 3]| picture.pixels().filter(|p| near(p, colour)).count();
    let own = shown(&flat.marked);
    let worn = shown(&dressed(&flat, &copy, 0, &blue).unwrap());
    // One of the two paints wears it, the other what the model has.
    assert!(count(&own, [10, 20, 250]) == 0 && count(&worn, [10, 20, 250]) > 5_000, "{}", count(&worn, [10, 20, 250]));
    let left = count(&worn, [200, 20, 30]) + count(&worn, [20, 200, 30]);
    assert!(left > 5_000 && left < count(&own, [200, 20, 30]) + count(&own, [20, 200, 30]));
    assert!(worn.pixels().filter(|p| p[3] == 0).count() > 2 * own.pixels().filter(|p| p[3] == 0).count(), "its own holes");
    // A file that is not there is named.
    assert_eq!(dressed(&flat, &copy, 0, &|_| None).err().unwrap()[0].code, "E_CAR_PICTURE");
}

/// A layer on a window shows nowhere.
#[test]
fn a_layer_in_a_hole_is_not_seen() {
    let copy = copied(&car(), &car().menu, 1).unwrap();
    let flat = flat(&copy.glb, &copy.car, true).unwrap();
    // The hole of the dome's front half lies in the middle of its top.
    let hole = [-1.0, -0.8, -0.6, -0.4, -0.2, 0.0, 0.2, 0.4, 0.6, 0.8, 1.0].map(|z| Layer::stripes("#ffffff", [0.0, 1.2, z], [0.0, 1.0, 0.0], [0.03, 0.03], 1));
    let design = PaintDesign { layers: std::iter::once(Layer::base("#2040c0")).chain(hole).collect(), ..Default::default() };
    let unseen = bake_image(&flat.marked.0, &design, Path::new("."), 2048).unwrap().unseen;
    assert!(!unseen.is_empty() && unseen.len() < 11, "{unseen:?}");
}

#[test]
fn a_car_without_paint_says_so() {
    let mut car = car();
    let mut bare = carmesh::read_glb(&car.menu.glb).unwrap();
    for material in &mut bare.materials {
        material.extra.as_mut().unwrap()["extras"]["kind"] = json!("plastic");
    }
    car.menu.glb = carmesh::write_glb(&bare);
    assert_eq!(painted_car(&car, &livery(), Path::new("."), true).unwrap_err()[0].code, "E_LIVERY_NO_PAINT");
}
