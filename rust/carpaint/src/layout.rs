//! The paint of a car's model laid out flat, so that every spot of it has a place of its own in one picture.

use std::collections::BTreeMap;
use std::path::Path;

use serde_json::{Value, json};

use crate::car::{CarFile, Colour, Finish};
use crate::decal;
use crate::problem::Result as One;
use crate::{Layer, PaintDesign, Problem};

/// Of the `extras` of a marked model: which layout is that of its paint.
pub(crate) const LAID_OUT: &str = "paint_layout";

/// A model with its paint laid out.
pub struct Flat {
    /// For [`crate::bake_image`]: in the car's space, its paint marked; with the layout of its own pictures too if they are
    /// needed.
    pub marked: Marked,
    /// For [`crate::build_car`]: the paint has the new layout alone, and no pictures.
    pub model: Vec<u8>,
}

/// A model as [`crate::bake_image`] and [`crate::pick`] want it.
pub struct Marked(pub Vec<u8>);

/// The GLB in the car's space, with what the author calls paint marked as paint.
pub fn marked(glb: &[u8], car: &CarFile) -> Result<Marked, Vec<Problem>> {
    Ok(Marked(Glb::read(glb)?.marked(car)?.write()?))
}

/// Lays out the paint. With `over_original`, or with holes in the paint, also where it is laid out already: its own
/// pictures are needed then, or its primers or what lies over the paint, and they have the old layout.
pub fn flat(glb: &[u8], car: &CarFile, over_original: bool) -> Result<Flat, Vec<Problem>> {
    let mut source = Glb::read(glb)?;
    if !over_original && !source.has_holes(car) && !source.has_primers() && !source.has_decals() {
        let model = lay_out(glb, car)?.unwrap_or_else(|| glb.to_vec());
        let marked = Glb::read(&model)?.marked(car)?.laid_out_in(0)?;
        return Ok(Flat { marked, model });
    }
    let laid = crate::unwrap(&source.marked(car)?.write()?)?;
    let mut model = Glb::read(&laid.model)?;
    model.unmark(&source.json, car, laid.uv_set);
    model.drop_decals();
    Ok(Flat { marked: Glb::read(&laid.model)?.laid_out_in(laid.uv_set)?, model: model.write()? })
}

/// The model with its paint laid out, for an author to keep. `None` when it is laid out already, and when its paint has
/// pictures: they, and the holes in them, fit the layout it has. [`flat`] makes the other one each time then.
pub fn laid_out(glb: &[u8], car: &CarFile) -> Result<Option<Vec<u8>>, Vec<Problem>> {
    if has_pictures(glb, car)? { Ok(None) } else { lay_out(glb, car) }
}

/// Whether the paint has pictures that belong to the model's own layout: in the model, or named by the car's file.
pub fn has_pictures(glb: &[u8], car: &CarFile) -> Result<bool, Vec<Problem>> {
    let named = car.colours.iter().any(|colour| !colour.design.is_empty());
    Ok(named || Glb::read(glb)?.paints(car).any(|(name, material)| own_picture(material) || car.materials[&name].picture.is_some()))
}

/// Whether the pictures of `colour` show it. `None` where they are for every colour, as those of an author's own model are.
/// In a copy of a game's car they show the game's colours, not another one its author chose since.
pub fn shows_colour(glb: &[u8], car: &CarFile, colour: &Colour) -> Result<Option<bool>, Vec<Problem>> {
    let source = Glb::read(glb)?;
    let shown = source.paints(car).filter_map(|(name, material)| {
        let file = colour.design.get(&name).map_or("", String::as_str);
        Some(material["extras"]["shows"].get(file)? == colour.colour.as_str())
    });
    Ok(shown.reduce(|all, one| all && one))
}

/// Where the paint of a model is from.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Paint {
    /// A copy of a game's car that knows which colour its pictures show.
    Game,
    /// One made by a Studio up to 0.2, which knows it not. [`crate::mark_copy`] can tell it if the model still has its `pictures`:
    /// they went when Paint was opened.
    OldCopy { pictures: bool },
    /// The author's own, with a picture that covers the colours; not when he chose to see them (`cover`).
    Picture { covers: bool },
    /// The author's own, where the colour shows.
    Plain,
}

pub fn paint_of(glb: &[u8], car: &CarFile) -> Result<Paint, Vec<Problem>> {
    let source = Glb::read(glb)?;
    let (mut game, mut known, mut named, mut pictures, mut covered, mut covers) = (false, false, false, false, false, true);
    for (name, material) in source.paints(car) {
        let shows = &material["extras"]["shows"];
        if from_game(material) {
            game = true;
            known |= shows.is_object();
            pictures |= own_picture(material);
            named |= car.colours.iter().any(|colour| colour.design.contains_key(&name));
        } else if own_picture(material) && material["alphaMode"] != "BLEND" {
            covered = true;
            covers &= !shows.is_object();
        }
    }
    Ok(match (game, covered) {
        (true, _) if (pictures || named) && !known => Paint::OldCopy { pictures },
        (true, _) => Paint::Game,
        (false, true) => Paint::Picture { covers },
        (false, false) => Paint::Plain,
    })
}

/// An author's own model whose pictures cover the colours of the paint, or do not. The pictures stay in it.
pub fn cover(glb: &[u8], car: &CarFile, covers: bool) -> Result<Vec<u8>, Vec<Problem>> {
    let mut model = Glb::read(glb)?;
    for n in 0..list(&mut model.json, "materials").len() {
        if !is_paint(car, &model.name(n)) || !own_picture(&model.json["materials"][n]) {
            continue;
        }
        let material = &mut model.json["materials"][n];
        if !covers {
            // The one of the model shows none of the colours.
            material["extras"]["shows"] = json!({ "": null });
        } else if let Some(extras) = material["extras"].as_object_mut() {
            extras.remove("shows");
        }
    }
    Ok(model.write()?)
}

/// Whether the paint of a copied car is told from what else is in its pictures (`primer.rs`): only then does that stay under
/// one colour.
pub fn has_primers(glb: &[u8]) -> Result<bool, Vec<Problem>> {
    Ok(Glb::read(glb)?.has_primers())
}

/// Whether windows and lamps of the car are closed with paint for good: the paint is cut out by a picture that is not in
/// the model any more. Studios up to 0.2 took it out when Paint was opened.
pub fn lost_holes(glb: &[u8], car: &CarFile) -> Result<bool, Vec<Problem>> {
    let lost = |(name, material): (String, &Value)| from_game(material) && material["alphaMode"] == "MASK" && !own_picture(material) && car.materials[&name].picture.is_none();
    Ok(Glb::read(glb)?.paints(car).any(lost))
}

/// The paint of `flat` with the pictures the car's file names for a colour in place of those in the model; `read` gives a
/// file beside it. Painted over its own pictures, it is the colour on the new layout.
pub fn dressed(flat: &Flat, car: &CarFile, colour: usize, read: &dyn Fn(&str) -> Option<Vec<u8>>) -> Result<Marked, Vec<Problem>> {
    let model = Glb::read(&flat.model)?;
    let mut dressed = Glb::read(&flat.marked.0)?;
    let mut worn: BTreeMap<&str, usize> = BTreeMap::new();
    for n in 0..model.json["materials"].as_array().map_or(0, Vec::len) {
        let name = model.name(n);
        let own = car.materials.get(&name).filter(|wish| wish.kind == Some(Finish::Paint)).and_then(|wish| wish.picture.as_ref());
        let Some(file) = car.colours.get(colour).and_then(|colour| colour.design.get(&name)).or(own) else { continue };
        let texture = match worn.get(file.as_str()) {
            Some(texture) => *texture,
            None => {
                let missing = || Problem::new("E_CAR_PICTURE", format!("The picture file '{file}' is missing.")).at("car.toml").key(format!("materials.{name}"));
                let texture = dressed.add_picture(&read(file).ok_or_else(missing)?);
                worn.insert(file, texture);
                texture
            }
        };
        dressed.json["materials"][n]["pbrMetallicRoughness"]["baseColorTexture"] = json!({ "index": texture });
    }
    Ok(Marked(dressed.write()?))
}

fn lay_out(glb: &[u8], car: &CarFile) -> Result<Option<Vec<u8>>, Vec<Problem>> {
    let source = Glb::read(glb)?;
    let marked = source.marked(car)?.write()?;
    // A small picture of nothing but the colour: the baker looks at the layout first and makes one if it has to.
    let plain = PaintDesign { layers: vec![Layer::base("#ffffff")], ..Default::default() };
    let done = crate::bake_preview(&marked, &plain, Path::new("."))?;
    if !done.unwrapped && done.uv_set == 0 {
        return Ok(None);
    }
    let mut flat = if done.unwrapped { Glb::read(&done.model)? } else { source.marked(car)? };
    flat.unmark(&source.json, car, done.uv_set);
    Ok(Some(flat.write()?))
}

/// [`Glb::laid_out_in`] for a model that is marked already.
pub(crate) fn laid_out_in(glb: &[u8], set: usize) -> One<Marked> {
    Glb::read(glb)?.laid_out_in(set)
}

/// A GLB as its JSON and its bytes. Whoever gives a file of somebody else has looked at it before.
struct Glb {
    json: Value,
    bin: Vec<u8>,
}

fn list<'a>(json: &'a mut Value, name: &str) -> &'a mut Vec<Value> {
    if !json[name].is_array() {
        json[name] = json!([]);
    }
    json[name].as_array_mut().expect("just made")
}

impl Glb {
    fn read(glb: &[u8]) -> One<Glb> {
        let wrong = || Problem::new("E_MODEL", "The model is not a GLB file.");
        let word = |at: usize| glb.get(at..at + 4).map(|b| u32::from_le_bytes([b[0], b[1], b[2], b[3]]) as usize).ok_or_else(wrong);
        let end = 20 + word(12)?;
        let json = serde_json::from_slice(glb.get(20..end).ok_or_else(wrong)?).map_err(|_| wrong())?;
        let bin = match word(end) {
            Ok(length) => glb.get(end + 8..end + 8 + length).ok_or_else(wrong)?.to_vec(),
            Err(_) => Vec::new(),
        };
        Ok(Glb { json, bin })
    }

    fn write(&self) -> One<Vec<u8>> {
        let mut json = serde_json::to_vec(&self.json).map_err(|e| Problem::io("model.glb", e))?;
        json.resize(json.len().next_multiple_of(4), b' ');
        let bin = self.bin.len().next_multiple_of(4);
        let word = |n: usize| u32::try_from(n).map(u32::to_le_bytes).map_err(|e| Problem::io("model.glb", e));
        let mut out = Vec::with_capacity(28 + json.len() + bin);
        out.extend(b"glTF\x02\0\0\0");
        out.extend(word(28 + json.len() + bin)?);
        out.extend(word(json.len())?);
        out.extend(b"JSON");
        out.extend(&json);
        out.extend(word(bin)?);
        out.extend(b"BIN\0");
        out.extend(&self.bin);
        out.resize(28 + json.len() + bin, 0);
        Ok(out)
    }

    fn name(&self, material: usize) -> String {
        self.json["materials"][material]["name"].as_str().map_or_else(|| format!("material_{material}"), str::to_string)
    }

    /// The materials an author calls paint.
    fn paints<'a>(&'a self, car: &'a CarFile) -> impl Iterator<Item = (String, &'a Value)> {
        let all = self.json["materials"].as_array().into_iter().flatten().enumerate();
        all.map(|(n, material)| (self.name(n), material)).filter(|(name, _)| is_paint(car, name))
    }

    /// The place of a new texture.
    fn add_picture(&mut self, bytes: &[u8]) -> usize {
        self.bin.resize(self.bin.len().next_multiple_of(4), 0);
        let view = json!({ "buffer": 0, "byteOffset": self.bin.len(), "byteLength": bytes.len() });
        self.bin.extend(bytes);
        self.json["buffers"][0]["byteLength"] = json!(self.bin.len());
        let mut add = |to: &str, value| {
            let all = list(&mut self.json, to);
            all.push(value);
            all.len() - 1
        };
        let view = add("bufferViews", view);
        let image = add("images", json!({ "bufferView": view }));
        add("textures", json!({ "source": image }))
    }

    fn has_holes(&mut self, car: &CarFile) -> bool {
        (0..list(&mut self.json, "materials").len()).any(|n| self.json["materials"][n]["alphaMode"] == "MASK" && is_paint(car, &self.name(n)))
    }

    fn has_primers(&self) -> bool {
        (0..self.json["materials"].as_array().map_or(0, Vec::len)).any(|n| crate::glb::primer_of(&self.json, n).is_some())
    }

    fn is_decal(&self, material: &Value) -> bool {
        material.as_u64().is_some_and(|n| self.json["materials"][n as usize]["extras"][decal::KEY].is_string())
    }

    fn has_decals(&self) -> bool {
        self.json["materials"].as_array().into_iter().flatten().any(|material| material["extras"][decal::KEY].is_string())
    }

    /// They are in the picture of the paint.
    fn drop_decals(&mut self) {
        let meshes = self.json["meshes"].take();
        let mut meshes = meshes.as_array().cloned().unwrap_or_default();
        for primitives in meshes.iter_mut().filter_map(|mesh| mesh["primitives"].as_array_mut()) {
            primitives.retain(|primitive| !self.is_decal(&primitive["material"]));
        }
        self.json["meshes"] = meshes.into();
    }

    /// In the car's space, and with what the author calls paint marked as paint.
    fn marked(&self, car: &CarFile) -> One<Glb> {
        let mut json = self.json.clone();
        json.as_object_mut().map(|json| json.remove("extras"));
        for n in 0..list(&mut json, "materials").len() {
            let kind = if is_paint(car, &self.name(n)) { "paint" } else { "other" };
            json["materials"][n]["name"] = json!(format!("{n}"));
            let was = json["materials"][n]["extras"].take();
            json["materials"][n]["extras"] = json!({ "kind": kind });
            for key in ["primer", decal::KEY] {
                if let Some(value) = was.get(key) {
                    json["materials"][n]["extras"][key] = value.clone();
                }
            }
        }
        let fit = carmesh::Fit { scale: car.fit.scale, turn: car.fit.turn, r#move: car.fit.shift };
        let origin = fit.apply_point([0.0; 3]);
        let mut matrix = Vec::with_capacity(16);
        for axis in [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]] {
            let to = fit.apply_point(axis);
            matrix.extend([to[0] - origin[0], to[1] - origin[1], to[2] - origin[2], 0.0]);
        }
        matrix.extend([origin[0], origin[1], origin[2], 1.0]);
        let scene = json["scene"].as_u64().unwrap_or(0) as usize;
        let roots = json["scenes"][scene]["nodes"].take();
        if !roots.is_array() {
            return Err(Problem::new("E_MODEL", "The model has no scene."));
        }
        let nodes = list(&mut json, "nodes");
        nodes.push(json!({ "matrix": matrix, "children": roots }));
        let last = nodes.len() - 1;
        json["scenes"][scene]["nodes"] = json!([last]);
        Ok(Glb { json, bin: self.bin.clone() })
    }

    /// Its paint has the layout `set`, whatever [`crate::bake_image`] thinks of it: one it makes itself would be another than
    /// that of the model.
    fn laid_out_in(mut self, set: usize) -> One<Marked> {
        self.json["extras"] = json!({ LAID_OUT: set });
        Ok(Marked(self.write()?))
    }

    /// Takes the marks out again and makes `set` the one layout of the paint.
    fn unmark(&mut self, source: &Value, car: &CarFile, set: usize) {
        let names = Glb { json: source.clone(), bin: Vec::new() };
        let paint: Vec<bool> = (0..source["materials"].as_array().map_or(0, Vec::len)).map(|n| is_paint(car, &names.name(n))).collect();
        self.json["materials"] = source["materials"].clone();
        for (material, _) in list(&mut self.json, "materials").iter_mut().zip(&paint).filter(|(_, paint)| **paint) {
            for picture in ["normalTexture", "occlusionTexture", "emissiveTexture"] {
                material.as_object_mut().map(|fields| fields.remove(picture));
            }
            if let Some(surface) = material["pbrMetallicRoughness"].as_object_mut() {
                surface.remove("baseColorTexture");
                surface.remove("metallicRoughnessTexture");
            }
        }
        for key in ["images", "textures", "nodes", "scenes", "scene"] {
            match source.get(key) {
                Some(value) => self.json[key] = value.clone(),
                None => drop(self.json.as_object_mut().map(|json| json.remove(key))),
            }
        }
        for mesh in list(&mut self.json, "meshes") {
            for primitive in list(mesh, "primitives") {
                let painted = primitive["material"].as_u64().is_some_and(|n| paint.get(n as usize) == Some(&true));
                let Some(held) = primitive["attributes"].as_object_mut().filter(|_| painted) else { continue };
                let layout = held.get(&format!("TEXCOORD_{set}")).cloned();
                held.retain(|name, _| !name.starts_with("TEXCOORD_") && name != "TANGENT");
                if let Some(layout) = layout {
                    held.insert("TEXCOORD_0".into(), layout);
                }
            }
        }
    }
}

fn own_picture(material: &Value) -> bool {
    material["pbrMetallicRoughness"]["baseColorTexture"].is_object()
}

/// The importer says what the game made it of.
fn from_game(material: &Value) -> bool {
    material["extras"]["kind"].is_string()
}

fn is_paint(car: &CarFile, name: &str) -> bool {
    car.materials.get(name).is_some_and(|wish| wish.kind == Some(Finish::Paint))
}
