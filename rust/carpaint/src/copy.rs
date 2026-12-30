//! One of the game's own cars, as `carread` reads it, in the form an author's car has.

use std::collections::{BTreeMap, BTreeSet};

use carmesh::Model;
use carread::{GameCar, ImportedCar, ImportedModel, Part};
use image::RgbaImage;
use serde_json::{Value, json};

use crate::bake::sample_repeating;
use crate::car::{About, CarFile, Colour, FORMAT, Finish, Fit, Kind, Material};
use crate::math::{cross, length, sub};
use crate::{Problem, decal, primer};

pub struct Copied {
    pub car: CarFile,
    pub glb: Vec<u8>,
    /// What looks different in other colours than the first: pictures `car` names.
    pub looks: Vec<Look>,
}

/// What a material of a game's car looks like in one of its colours.
pub struct Look {
    pub material: String,
    /// Counted from 0.
    pub colour: usize,
    pub file: String,
    pub png: Vec<u8>,
}

/// Of the paint's area. The colours of some race cars differ in a few places only and do not say what else is paint; the
/// least of any other car is 0.19.
const LEAST_PAINT: f32 = 0.17;

/// `model` of `car` in its first `colours` colours. Its paint knows what stays under another colour (`primer.rs`), and which
/// colour each of its pictures shows (`shows_colour`). What the game lays over it is marked (`decal.rs`).
pub fn copied(car: &ImportedCar, model: &ImportedModel, colours: usize) -> Result<Copied, Problem> {
    let mut mesh = carmesh::read_glb(&model.glb).map_err(|e| Problem::new(&e.code, e.message))?;
    // Some cars have a surface of nothing but lines, which has no place in a picture.
    for carmesh::Part { positions, triangles, .. } in &mut mesh.parts {
        triangles.retain(|triangle| {
            let [a, b, c] = triangle.v.map(|v| positions[v as usize]);
            length(cross(sub(b, a), sub(c, a))) > 1e-10
        });
    }
    let colours = &car.car.colours[..colours.min(car.car.colours.len())];
    let painted = painted(&mesh, model);
    let looks_of_body: BTreeSet<String> = painted.keys().cloned().collect();
    let changing = changing(&mesh);
    let looks = take_looks(&mut mesh, colours.len());
    let wrong = |e: serde_json::Error| Problem::new("E_CAR_BUILD", format!("The game's car has something unknown: {e}"));
    let wheels = model.wheels.iter().map(|w| (w.name.clone(), json!({ "centre": w.centre, "radius": w.radius, "width": w.width, "parts": w.parts })));
    let mut parts = serde_json::to_value(&model.parts).map_err(wrong)?;
    if let Some(parts) = parts.as_object_mut() {
        parts.retain(|_, kind| kind != "body");
    }
    let materials = mesh.materials.iter().filter_map(|material| {
        // The importer knows them from the game's own files; what looks different in each colour can only be paint.
        let different = painted.get(&material.name).is_some_and(|look| look.len() > 1) || looks.iter().any(|look| look.material == material.name);
        let kind = if different { Finish::Paint } else { serde_json::from_value(material.extra.as_ref()?["extras"]["kind"].clone()).ok()? };
        Some((material.name.clone(), Material { kind: Some(kind), ..Material::default() }))
    });
    let mut copy = CarFile {
        format: FORMAT,
        car: About { name: car.car.name.clone(), like: car.car.id.clone(), replaces: false, maker: None, price: None, year: None },
        data: None,
        fit: Fit::default(),
        wheels: serde_json::from_value(wheels.collect::<serde_json::Map<_, _>>().into()).map_err(wrong)?,
        eye: car.eye,
        parts: serde_json::from_value(parts).map_err(wrong)?,
        turns: BTreeMap::new(),
        materials: materials.collect(),
        colours: colours
            .iter()
            .enumerate()
            .map(|(n, colour)| Colour {
                name: colour.name.clone(),
                colour: colour.colour.clone(),
                metallic: 0.3,
                pearl_colour: None,
                pearl: 0.0,
                design: looks.iter().filter(|look| look.colour == n).map(|look| (look.material.clone(), look.file.clone())).collect(),
                layers: Vec::new(),
            })
            .collect(),
        engine: None,
    };
    let is_paint = |name: &String| copy.materials.get(name).is_some_and(|is| is.kind == Some(Finish::Paint));
    for material in mesh.materials.iter_mut().filter(|material| is_paint(&material.name)) {
        let mut shows: serde_json::Map<String, Value> = looks.iter().filter(|look| look.material == material.name).map(|look| (look.file.clone(), json!(colours[look.colour].colour))).collect();
        // The one colour of a car sold in no other is in all of its paint; else what no colour changes shows none.
        if !shows.is_empty() || car.car.colours.len() == 1 {
            shows.insert(String::new(), json!(colours[0].colour));
        }
        if let Some(extra) = &mut material.extra {
            extra["extras"]["shows"] = shows.into();
        }
    }
    let (names, looks_of): (Vec<String>, Vec<_>) = painted.into_iter().filter(|(name, _)| is_paint(name)).unzip();
    let mut primers: Vec<(String, RgbaImage)> = primer::primers(&looks_of).map(|primers| names.into_iter().zip(primers).collect()).unwrap_or_default();
    if share_of_paint(&mesh, &|part| model.parts.get(part) == Some(&Part::Body), &|name| is_paint(&name.to_string()), &primers) < LEAST_PAINT {
        primers.clear();
    }
    // Rims that go with the car's colour take none of another one.
    for look in &looks {
        if !looks_of_body.contains(&look.material) && !primers.iter().any(|(name, _)| *name == look.material) {
            let own = mesh.materials.iter().find(|material| material.name == look.material).and_then(|material| picture(&mesh, material));
            primers.extend(own.map(|own| (look.material.clone(), untouched(own))));
        }
    }
    let tells = primers.iter().any(|(name, _)| looks_of_body.contains(name));
    primer::keep(&mut mesh, &primers);
    let body = model.parts.iter().filter(|(_, part)| **part == Part::Body).map(|(name, _)| name.as_str()).collect();
    let is_paint = |name: &str| copy.materials.get(name).is_some_and(|is| is.kind == Some(Finish::Paint));
    for (name, was) in decal::mark(&mut mesh, &body, &is_paint, &changing, tells) {
        let same = copy.materials.get(&was).cloned();
        copy.materials.extend(same.map(|material| (name, material)));
    }
    Ok(Copied { car: copy, glb: carmesh::write_glb(&mesh), looks })
}

/// An older copy that knows its colours now.
pub struct MarkedCopy {
    pub glb: Vec<u8>,
    /// Pictures that the older Studio missed, for the `design` of the colours of `car.toml` at [`Look::colour`].
    pub missed: Vec<Look>,
}

/// The place of the game's colour that a picture of a copy is for.
fn colour_of(file: &str) -> Option<usize> {
    file.strip_prefix("colours/")?.split('-').next()?.parse::<usize>().ok()?.checked_sub(1).filter(|n| *n > 0)
}

/// Tells a copy that a Studio up to 0.2 made which colour each of its pictures shows, and what of its paint stays under
/// another one. `fresh` is a copy of the same `game` car made now, to know the pictures by. `None` when they are others by
/// now. `read` gives a file beside `car.toml`.
pub fn mark_copy(glb: &[u8], car: &CarFile, game: &GameCar, fresh: &Copied, read: &dyn Fn(&str) -> Option<Vec<u8>>) -> Result<Option<MarkedCopy>, Problem> {
    let open = |glb| carmesh::read_glb(glb).map_err(|e| Problem::new(&e.code, e.message));
    let (mut mesh, new) = (open(glb)?, open(&fresh.glb)?);
    let firsts: Vec<(&String, RgbaImage)> = new.materials.iter().filter_map(|material| Some((&material.name, picture(&new, material)?))).collect();
    // That Studio took some of the body for the interior.
    let is_body = |part: &str| car.parts.get(part) != Some(&Kind::Wheel) && !car.wheels.each().iter().filter_map(|(_, wheel)| *wheel).any(|wheel| wheel.parts.iter().any(|name| name == part));
    let on_body = on_body(&mesh, is_body);

    let (mut marked, mut missed) = (Vec::new(), Vec::new());
    let (mut change, mut found) = (0, 0);
    for (n, material) in mesh.materials.iter().enumerate() {
        if car.materials.get(&material.name).is_none_or(|is| is.kind != Some(Finish::Paint)) {
            continue;
        }
        let Some(own) = picture(&mesh, material) else { continue };
        let same = || firsts.iter().filter(|(name, _)| **name == material.name).chain(firsts.iter().filter(|(name, _)| **name != material.name));
        let place = same().find_map(|(name, all)| Some((*name, place(all, &own)?)));
        // In every colour of the game's, cut out of what this reader makes; or as the copy has them.
        let mut looks = vec![Some(own)];
        for n in 1..game.colours.len() {
            looks.push(place.and_then(|(name, (x, y))| {
                let look = fresh.looks.iter().find(|look| look.colour == n && look.material == *name)?;
                let (width, height) = looks[0].as_ref()?.dimensions();
                Some(image::imageops::crop_imm(&decoded(&look.png)?, x, y, width, height).to_image())
            }));
        }
        let mut shows = serde_json::Map::new();
        for (at, colour) in car.colours.iter().enumerate() {
            let Some(file) = colour.design.get(&material.name) else {
                let Some(n) = colour.design.values().find_map(|file| colour_of(file)) else { continue };
                if let Some(look) = looks.get(n).and_then(Option::as_ref) {
                    let look = Look { material: material.name.clone(), colour: at, file: format!("colours/{}-{}-missed.png", n + 1, marked.len()), png: encoded(look)? };
                    shows.insert(look.file.clone(), json!(game.colours[n].colour));
                    missed.push(look);
                }
                continue;
            };
            let Some(n) = colour_of(file) else { continue };
            let (Some(slot), Some(look)) = (looks.get_mut(n), read(file).and_then(|png| decoded(&png))) else { continue };
            // One its author painted himself is for whatever colour he gives it.
            if slot.as_ref().is_none_or(|slot| self::place(slot, &look).is_some()) {
                shows.insert(file.clone(), json!(game.colours[n].colour));
                slot.get_or_insert(look);
            }
        }
        let changes = looks[1..].iter().any(Option::is_some);
        if changes || game.colours.len() == 1 {
            shows.insert(String::new(), json!(game.colours[0].colour));
            change += 1;
            found += usize::from(place.is_some());
        }
        marked.push((n, material.name.clone(), looks, shows));
    }
    if change == 0 || found * 2 < change {
        return Ok(None);
    }

    let whole = |looks: &[Option<RgbaImage>]| looks[1..].iter().all(Option::is_none) || looks.iter().all(|look| look.as_ref().is_some_and(|look| Some(look.dimensions()) == looks[0].as_ref().map(RgbaImage::dimensions)));
    let mut primers = Vec::new();
    let (mut names, mut looks_of) = (Vec::new(), Vec::new());
    for (n, name, looks, shows) in marked {
        if let Some(extra) = &mut mesh.materials[n].extra {
            extra["extras"]["shows"] = shows.into();
        }
        if on_body.contains(&(n as u32)) && whole(&looks) {
            names.push(name);
            looks_of.push(looks.into_iter().flatten().collect());
        } else if let Some(own) = looks.into_iter().next().flatten() {
            primers.push((name, untouched(own)));
        }
    }
    let of_body: Vec<(String, RgbaImage)> = names.into_iter().zip(primer::primers(&looks_of).unwrap_or_default()).collect();
    let is_paint = |name: &str| car.materials.get(name).is_some_and(|is| is.kind == Some(Finish::Paint));
    if share_of_paint(&mesh, &is_body, &is_paint, &of_body) >= LEAST_PAINT {
        primers.extend(of_body);
    }
    primer::keep(&mut mesh, &primers);
    Ok(Some(MarkedCopy { glb: carmesh::write_glb(&mesh), missed }))
}

fn encoded(picture: &RgbaImage) -> Result<Vec<u8>, Problem> {
    let mut png = std::io::Cursor::new(Vec::new());
    picture.write_to(&mut png, image::ImageFormat::Png).map_err(|e| Problem::io("colours", std::io::Error::other(e)))?;
    Ok(png.into_inner())
}

/// Where `one` lies in `all`: the reader leaves more room around a surface than it did. Under holes it has other colours.
fn place(all: &RgbaImage, one: &RgbaImage) -> Option<(u32, u32)> {
    let ((width, height), (w, h)) = (all.dimensions(), one.dimensions());
    let seen: Vec<(u32, u32, &image::Rgba<u8>)> = one.enumerate_pixels().filter(|(_, _, dot)| dot[3] == 255).collect();
    // Edges are often of one colour: the middle tells soonest.
    let middle = seen.get(seen.len() / 2)?;
    let same = |at: (u32, u32), (x, y, dot): &(u32, u32, &image::Rgba<u8>)| all.get_pixel(at.0 + x, at.1 + y).0[..3] == dot.0[..3];
    let places = (0..=height.checked_sub(h)?).flat_map(|y| (0..=width.saturating_sub(w)).map(move |x| (x, y)));
    places.filter(|_| w <= width).find(|at| same(*at, middle) && seen.iter().all(|dot| same(*at, dot)))
}

/// The primer of what takes nothing of the paint's colour.
fn untouched(mut own: RgbaImage) -> RgbaImage {
    own.pixels_mut().for_each(|dot| dot[3] = 0);
    own
}

fn decoded(png: &[u8]) -> Option<RgbaImage> {
    Some(image::load_from_memory_with_format(png, image::ImageFormat::Png).ok()?.to_rgba8())
}

/// The materials of the parts that `is_body`.
fn on_body(mesh: &Model, is_body: impl Fn(&str) -> bool) -> BTreeSet<u32> {
    mesh.parts.iter().filter(|part| is_body(&part.name)).flat_map(|part| part.triangles.iter().filter_map(|triangle| triangle.material)).collect()
}

/// The solid materials of the body with their pictures in every colour the car is sold in; one picture where they are the same.
fn painted(mesh: &Model, model: &ImportedModel) -> BTreeMap<String, Vec<RgbaImage>> {
    let on_body = on_body(mesh, |part| model.parts.get(part) == Some(&Part::Body));
    let mut painted: BTreeMap<String, Vec<RgbaImage>> = BTreeMap::new();
    for first in on_body {
        let Some(material) = mesh.materials.get(first as usize).filter(|material| material.extra.as_ref().is_none_or(|extra| extra["alphaMode"] != "BLEND")) else { continue };
        // The triangles name the one of the first colour; the others come behind it.
        let name = material.name.rsplit_once(" colour ").map_or(material.name.as_str(), |(name, _)| name);
        let same = |material: &&carmesh::Material| material.name == name || material.name.rsplit_once(" colour ").is_some_and(|(is, _)| is == name);
        let look: Vec<_> = mesh.materials[first as usize..].iter().take_while(same).filter_map(|material| picture(mesh, material)).collect();
        let size = look.first().map(RgbaImage::dimensions);
        if size.is_some() && look.iter().all(|picture| Some(picture.dimensions()) == size) {
            painted.insert(name.to_string(), look);
        }
    }
    painted
}

/// How much of the body's paint takes the car's colour by `primers`, by area.
fn share_of_paint(mesh: &Model, is_body: &dyn Fn(&str) -> bool, is_paint: &dyn Fn(&str) -> bool, primers: &[(String, RgbaImage)]) -> f32 {
    let takes: Vec<Option<Option<&RgbaImage>>> = mesh
        .materials
        .iter()
        .map(|material| is_paint(&material.name).then(|| primers.iter().find(|(name, _)| *name == material.name).map(|(_, primer)| primer)))
        .collect();
    let (mut all, mut taking) = (0.0, 0.0);
    for part in mesh.parts.iter().filter(|part| is_body(&part.name) && !part.uvs.is_empty()) {
        for triangle in &part.triangles {
            let Some(primer) = triangle.material.and_then(|n| takes[n as usize]) else { continue };
            let [a, b, c] = triangle.v.map(|v| part.positions[v as usize]);
            let area = length(cross(sub(b, a), sub(c, a)));
            all += area;
            let Some(primer) = primer else { continue };
            let uvs = triangle.v.map(|v| part.uvs[v as usize]);
            for shares in decal::SPOTS {
                let uv = [0, 1].map(|i| (0..3).map(|n| uvs[n][i] * shares[n]).sum());
                if f32::from(sample_repeating(primer, uv)[3]) > 0.2 * primer::WHOLE {
                    taking += area / decal::SPOTS.len() as f32;
                }
            }
        }
    }
    if all > 0.0 { taking / all } else { 0.0 }
}

/// The see-through materials that are paint: whole areas, such as a stripe, with another picture in another colour of the car.
/// Letters and numbers may change with it as well, to be read on it, but are full of gaps.
fn changing(mesh: &Model) -> BTreeSet<String> {
    let mut first: BTreeMap<&str, Option<&Vec<u8>>> = BTreeMap::new();
    let mut changing = BTreeSet::new();
    for material in mesh.materials.iter().filter(|material| material.extra.as_ref().is_some_and(|extra| extra["alphaMode"] == "BLEND")) {
        let Some((name, _)) = material.name.rsplit_once(" colour ") else { continue };
        let png = image_of(mesh, material).and_then(|image| mesh.glb.image_bytes.get(image)?.as_ref());
        if *first.entry(name).or_insert(png) != png && !changing.contains(name) {
            let gaps = picture(mesh, material).is_none_or(|picture| picture.pixels().filter(|dot| dot[3] < 128).count() * 4 > (picture.width() * picture.height()) as usize);
            if !gaps {
                changing.insert(name.to_string());
            }
        }
    }
    changing
}

fn picture(model: &Model, material: &carmesh::Material) -> Option<RgbaImage> {
    decoded(model.glb.image_bytes.get(image_of(model, material)?)?.as_ref()?)
}

fn image_of(model: &Model, material: &carmesh::Material) -> Option<usize> {
    let texture = material.extra.as_ref()?["pbrMetallicRoughness"]["baseColorTexture"]["index"].as_u64()?;
    Some(model.glb.root.get("textures")?[texture as usize]["source"].as_u64()? as usize)
}

/// The importer gives a material of its own to each colour: `Paint 4 colour 1`, `Paint 4 colour 2` ... The first stays in
/// the model as `Paint 4`, the pictures of the others come out.
fn take_looks(model: &mut Model, colours: usize) -> Vec<Look> {
    let mode = |material: &carmesh::Material, is: &str| material.extra.as_ref().is_some_and(|extra| extra["alphaMode"] == is);
    let picture = |material: &carmesh::Material| {
        let png = model.glb.image_bytes.get(image_of(model, material)?)?.as_ref()?;
        if mode(material, "MASK") {
            return Some(png.clone()); // its alpha is the holes
        }
        // Its alpha is not meant to be seen, but a paint design lies over the paint by it.
        let mut solid = std::io::Cursor::new(Vec::new());
        let opaque = image::load_from_memory_with_format(png, image::ImageFormat::Png).ok()?.to_rgb8();
        opaque.write_to(&mut solid, image::ImageFormat::Png).ok()?;
        Some(solid.into_inner())
    };
    // shortcut: something half through (the edge of a lamp's cover) keeps the look of the first colour, because paint in
    // a .gtcar is whole or cut out; worth more only when the format can.
    let see_through = |material: &carmesh::Material| mode(material, "BLEND");
    let mut looks = Vec::new();
    let mut kept = Vec::new();
    let mut places = vec![None; model.materials.len()];
    for (n, material) in model.materials.iter().enumerate() {
        let look = material.name.rsplit_once(" colour ").and_then(|(name, n)| Some((name, n.parse::<usize>().ok()?.checked_sub(1)?)));
        match look {
            Some((name, colour)) if colour > 0 && colour < colours && !see_through(material) => looks.extend(picture(material).map(|png| Look {
                material: name.to_string(),
                colour,
                file: format!("colours/{}-{n}.png", colour + 1),
                png,
            })),
            Some((_, colour)) if colour > 0 => {}
            other => {
                places[n] = Some(kept.len() as u32);
                let name = other.map_or(material.name.as_str(), |(name, _)| name).to_string();
                kept.push(carmesh::Material { name, ..material.clone() });
            }
        }
    }
    model.materials = kept;
    for triangle in model.parts.iter_mut().flat_map(|part| &mut part.triangles) {
        triangle.material = triangle.material.and_then(|n| places.get(n as usize).copied().flatten());
    }
    model.glb.root.remove("extensions");
    if let Some(used) = model.glb.root.get_mut("extensionsUsed").and_then(Value::as_array_mut) {
        used.retain(|name| name != "KHR_materials_variants");
    }
    looks
}
