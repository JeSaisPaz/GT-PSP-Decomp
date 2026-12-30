//! The scene as binary glTF 2.0. The car's colours are its material variants (`KHR_materials_variants`).

use std::collections::{BTreeMap, BTreeSet};

use serde_json::{Value, json};

use crate::Error;
use crate::picture::Picture;
use crate::scene::{Alpha, Look, Material, Scene, light};

pub fn to_glb(scene: &Scene) -> Result<Vec<u8>, Error> {
    let nodes = &scene.nodes;
    let mut out = Writer::default();

    // Each look of a material that is in use becomes a material of the file.
    let used: BTreeSet<usize> = nodes.iter().flat_map(|n| &n.meshes).map(|m| m.material).collect();
    let mut first = BTreeMap::new();
    for index in used {
        let material = scene.materials.get(index).ok_or_else(|| Error::damaged("no such material"))?;
        first.insert(index, out.materials.len());
        for (colour, look) in material.looks.iter().enumerate() {
            out.material(scene, material, look, colour)?;
        }
    }

    let mut meshes = Vec::new();
    let mut placed = Vec::new();
    for node in nodes {
        let mut primitives = Vec::new();
        for mesh in &node.meshes {
            let looks = scene.materials[mesh.material].looks.len();
            let material = first[&mesh.material];
            let floats = |points: &[[f32; 3]]| points.iter().flatten().flat_map(|v| v.to_le_bytes()).collect::<Vec<_>>();
            let bounds = |pick: fn(f32, f32) -> f32| {
                mesh.positions.iter().copied().reduce(|a, b| [0, 1, 2].map(|i| pick(a[i], b[i]))).unwrap_or_default()
            };
            let count = mesh.positions.len();
            let mut attributes = json!({
                "POSITION": out.accessor(&floats(&mesh.positions), 34962, json!({
                    "componentType": 5126, "type": "VEC3", "count": count, "min": bounds(f32::min), "max": bounds(f32::max),
                })),
                "NORMAL": out.accessor(&floats(&mesh.normals), 34962, json!({ "componentType": 5126, "type": "VEC3", "count": count })),
            });
            if mesh.uvs.len() == count {
                let uvs: Vec<u8> = mesh.uvs.iter().flatten().flat_map(|v| v.to_le_bytes()).collect();
                attributes["TEXCOORD_0"] =
                    out.accessor(&uvs, 34962, json!({ "componentType": 5126, "type": "VEC2", "count": count }));
            }
            if mesh.colours.len() == count {
                let part = |v: u8, i: usize| {
                    let v = f32::from(v) / 255.0;
                    ((if i == 3 { v } else { light(v) }) * 65535.0).round() as u16
                };
                let colours: Vec<u8> =
                    mesh.colours.iter().flat_map(|c| [0, 1, 2, 3].map(|i| part(c[i], i))).flat_map(u16::to_le_bytes).collect();
                attributes["COLOR_0"] = out.accessor(
                    &colours,
                    34962,
                    json!({ "componentType": 5123, "normalized": true, "type": "VEC4", "count": count }),
                );
            }
            let indexes: Vec<u8> = mesh.triangles.iter().flatten().flat_map(|i| i.to_le_bytes()).collect();
            let indexes = out.accessor(
                &indexes,
                34963,
                json!({ "componentType": 5125, "type": "SCALAR", "count": mesh.triangles.len() * 3 }),
            );
            let mut primitive = json!({ "attributes": attributes, "indices": indexes, "material": material });
            if looks > 1 {
                let mappings: Vec<Value> =
                    (0..looks).map(|i| json!({ "material": material + i, "variants": [i] })).collect();
                primitive["extensions"] = json!({ "KHR_materials_variants": { "mappings": mappings } });
            }
            primitives.push(primitive);
        }
        // A node without triangles would need a mesh without primitives, which glTF forbids.
        if primitives.is_empty() {
            continue;
        }
        placed.push(json!({ "name": node.name, "mesh": meshes.len(), "translation": node.place, "extras": { "part": node.part } }));
        meshes.push(json!({ "name": node.name, "primitives": primitives }));
    }

    let mut root = json!({
        "asset": { "version": "2.0", "generator": "GT Beyond" },
        "scene": 0,
        "scenes": [{ "nodes": (0..placed.len()).collect::<Vec<_>>() }],
        "nodes": placed,
        "meshes": meshes,
        "materials": out.materials,
        "accessors": out.accessors,
    });
    if !out.images.is_empty() {
        root["images"] = json!(out.images);
        root["textures"] = json!(out.textures);
        root["samplers"] = json!(out.samplers);
    }
    if scene.colours.len() > 1 {
        root["extensionsUsed"] = json!(["KHR_materials_variants"]);
        let names: Vec<Value> = scene.colours.iter().map(|name| json!({ "name": name })).collect();
        root["extensions"] = json!({ "KHR_materials_variants": { "variants": names } });
    }
    root["bufferViews"] = json!(out.views);
    root["buffers"] = json!([{ "byteLength": out.data.len() }]);

    let mut text = root.to_string().into_bytes();
    text.resize(text.len().next_multiple_of(4), b' ');
    let size = 12 + 8 + text.len() + 8 + out.data.len();
    let mut file = Vec::with_capacity(size);
    let word = |v: usize| u32::try_from(v).map(u32::to_le_bytes).map_err(|_| Error::damaged("the model is too large"));
    file.extend(b"glTF");
    file.extend(2u32.to_le_bytes());
    file.extend(word(size)?);
    file.extend(word(text.len())?);
    file.extend(b"JSON");
    file.extend(text);
    file.extend(word(out.data.len())?);
    file.extend(b"BIN\0");
    file.extend(out.data);
    Ok(file)
}

#[derive(Default)]
struct Writer {
    /// Always a multiple of 4 long.
    data: Vec<u8>,
    views: Vec<Value>,
    accessors: Vec<Value>,
    images: Vec<Value>,
    textures: Vec<Value>,
    samplers: Vec<Value>,
    materials: Vec<Value>,
    known_images: BTreeMap<usize, usize>,
    known_textures: BTreeMap<(usize, [bool; 2]), usize>,
}

impl Writer {
    fn view(&mut self, bytes: &[u8]) -> Value {
        let view = json!({ "buffer": 0, "byteOffset": self.data.len(), "byteLength": bytes.len() });
        self.data.extend(bytes);
        self.data.resize(self.data.len().next_multiple_of(4), 0);
        view
    }

    fn accessor(&mut self, bytes: &[u8], target: u32, mut accessor: Value) -> Value {
        let mut view = self.view(bytes);
        view["target"] = json!(target);
        accessor["bufferView"] = json!(self.views.len());
        self.views.push(view);
        self.accessors.push(accessor);
        json!(self.accessors.len() - 1)
    }

    fn material(&mut self, scene: &Scene, material: &Material, look: &Look, colour: usize) -> Result<(), Error> {
        let [r, g, b] = look.colour;
        let mut surface = json!({ "baseColorFactor": [r, g, b, 1.0], "metallicFactor": material.reflects, "roughnessFactor": material.rough });
        if let Some(picture) = look.picture {
            surface["baseColorTexture"] = json!({ "index": self.texture(scene, picture, material.repeats)? });
        }
        let name = if material.looks.len() == 1 { material.name.clone() } else { format!("{} colour {}", material.name, colour + 1) };
        // Of the game's own light, which glTF has no words for. A lamp that is only there while it is on has all of it.
        let own = if material.glows { 1.0 } else { material.shine.glow.min(0.99) };
        let light = json!({ "own": own, "highlight": material.shine.highlight, "ambient": material.shine.ambient, "sharpness": material.shine.power });
        let mut out = json!({ "name": name, "pbrMetallicRoughness": surface, "extras": { "kind": material.kind, "light": light } });
        if material.glows {
            out["emissiveFactor"] = json!([1.0, 1.0, 1.0]);
        }
        match material.alpha {
            Alpha::Solid => {}
            Alpha::Cutout => out["alphaMode"] = json!("MASK"),
            Alpha::Blend => out["alphaMode"] = json!("BLEND"),
        }
        if material.double_sided {
            out["doubleSided"] = json!(true);
        }
        self.materials.push(out);
        Ok(())
    }

    fn texture(&mut self, scene: &Scene, picture: usize, repeats: [bool; 2]) -> Result<usize, Error> {
        if let Some(&known) = self.known_textures.get(&(picture, repeats)) {
            return Ok(known);
        }
        let image = match self.known_images.get(&picture) {
            Some(&known) => known,
            None => {
                let bytes = png(scene.pictures.get(picture).ok_or_else(|| Error::damaged("no such picture"))?)?;
                let view = self.view(&bytes);
                self.images.push(json!({ "name": format!("picture_{}", picture + 1), "mimeType": "image/png", "bufferView": self.views.len() }));
                self.views.push(view);
                self.known_images.insert(picture, self.images.len() - 1);
                self.images.len() - 1
            }
        };
        let wrap = repeats.map(|r| if r { 10497 } else { 33071 });
        let sampler = json!({ "magFilter": 9729, "minFilter": 9987, "wrapS": wrap[0], "wrapT": wrap[1] });
        let sampler = self.samplers.iter().position(|s| *s == sampler).unwrap_or_else(|| {
            self.samplers.push(sampler);
            self.samplers.len() - 1
        });
        self.textures.push(json!({ "source": image, "sampler": sampler }));
        self.known_textures.insert((picture, repeats), self.textures.len() - 1);
        Ok(self.textures.len() - 1)
    }
}

fn png(picture: &Picture) -> Result<Vec<u8>, Error> {
    let mut out = Vec::new();
    let mut encoder = png::Encoder::new(&mut out, picture.width, picture.height);
    encoder.set_color(png::ColorType::Rgba);
    encoder.set_depth(png::BitDepth::Eight);
    encoder
        .write_header()
        .and_then(|mut writer| writer.write_image_data(&picture.rgba))
        .map_err(|e| Error::damaged(format!("a picture cannot be written: {e}")))?;
    Ok(out)
}
