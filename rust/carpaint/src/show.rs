//! A built car as a GLB again: pictures of it show what the game got, not what the author's file once was.

use std::collections::BTreeMap;
use std::io::Cursor;

use image::codecs::png::{CompressionType, FilterType, PngEncoder};
use image::{ExtendedColorType, RgbaImage};
use serde_json::{json, Map, Value};
use carmesh::{Model, Part, Triangle};

use crate::{Built, Problem};

/// Larger pictures are read at a smaller size: a picture of the car is not larger either.
const MOST_PIXELS: u32 = 1024;

pub struct Shown<'a> {
    car: gtcar::Car,
    built: &'a Built,
}

impl<'a> Shown<'a> {
    pub fn read(built: &'a Built) -> Result<Self, Problem> {
        let file = built.files.iter().find(|(name, _)| name.ends_with(".gtcar"));
        let (_, bytes) = file.ok_or_else(|| Problem::new("E_CAR_BUILD", "The car was not built."))?;
        Ok(Shown { car: gtcar::read(bytes).map_err(unreadable)?, built })
    }

    /// The car in the colour at place `colour`, with that colour's paint design if it has one.
    pub fn glb(&self, colour: usize) -> Result<Vec<u8>, Problem> {
        let end = gtcar::design_file("", colour);
        let design = self.built.files.iter().find(|(name, _)| name.ends_with(&end));
        let design = design.map(|(_, bytes)| gtcar::read_design(bytes)).transpose().map_err(unreadable)?;
        show(&self.car, colour, design.as_ref())
    }
}

fn unreadable(e: gtcar::Error) -> Problem {
    Problem::new("E_CAR_BUILD", format!("The built car cannot be read: {}", e.0))
}

/// Of the material at place `n` in the GLB.
pub(crate) fn material_name(n: usize) -> String {
    format!("material {n}")
}

pub(crate) fn show(car: &gtcar::Car, colour: usize, design: Option<&gtcar::PaintDesign>) -> Result<Vec<u8>, Problem> {
    let paint = car.colours.get(colour).ok_or_else(|| Problem::new("E_CAR_COLOURS", "The car has no such colour."))?;
    let mut model = Model::default();
    for part in &car.parts {
        let mut shown = Part { name: format!("{:?}", part.kind), ..Part::default() };
        for mesh in part.levels.first().into_iter().flatten() {
            let first = shown.positions.len() as u32;
            for vertex in &mesh.vertices {
                shown.positions.push(std::array::from_fn(|axis| vertex.position[axis] + part.pivot[axis]));
                shown.normals.push(vertex.normal);
                shown.uvs.push(vertex.uv);
                shown.tangents.push(vertex.tangent);
            }
            shown.triangles.extend(mesh.indices.chunks_exact(3).map(|corners| Triangle {
                v: [corners[0] + first, corners[1] + first, corners[2] + first],
                material: Some(mesh.material),
            }));
        }
        model.parts.push(shown);
    }

    let mut pictures = Pictures::default();
    let mut painted: Vec<(&gtcar::Picture, bool, Value)> = Vec::new();
    for (n, source) in car.materials.iter().enumerate() {
        let mut pbr = Map::new();
        let mut extra = Map::new();
        let held = |place: Option<u32>| place.and_then(|place| car.pictures.get(place as usize));
        let (mut base, mut metal) = (source.colour, if source.game_light { 0.0 } else { source.metal });
        if source.kind == gtcar::MaterialKind::Paint {
            base = [paint.paint[0], paint.paint[1], paint.paint[2], 1.0];
            metal = paint.metallic;
            let own = design.and_then(|design| design.pictures.iter().find(|(material, _)| *material as usize == n)).map(|(_, picture)| picture);
            if let Some(picture) = own.map(|picture| &**picture).or_else(|| held(source.colour_picture)) {
                // All of the paint may have the same picture.
                let known = painted.iter().find(|(is, holes, _)| std::ptr::eq(*is, picture) && *holes == source.cut_out);
                let texture = match known {
                    Some((.., texture)) => texture.clone(),
                    None => {
                        let texture = pictures.add(None, || over(paint.paint, decode(picture, false, MOST_PIXELS), source.cut_out))?;
                        painted.push((picture, source.cut_out, texture.clone()));
                        texture
                    }
                };
                pbr.insert("baseColorTexture".into(), texture);
                base = [1.0; 4];
                // Only what a picture leaves free shines as the paint does.
                if source.cut_out {
                    metal = 0.0;
                } else if metal > 0.0 && source.surface_picture.is_none() {
                    pbr.insert("metallicRoughnessTexture".into(), pictures.add(None, || free(decode(picture, false, MOST_PIXELS)))?);
                }
            }
        } else if let (Some(place), Some(picture)) = (source.colour_picture, held(source.colour_picture)) {
            pbr.insert("baseColorTexture".into(), pictures.add(Some(place), || decode(picture, false, MOST_PIXELS))?);
        }
        if let (Some(place), Some(picture)) = (source.surface_picture, held(source.surface_picture)) {
            pbr.insert("metallicRoughnessTexture".into(), pictures.add(Some(place), || decode(picture, false, MOST_PIXELS))?);
        }
        if let (Some(place), Some(picture)) = (source.normal_picture, held(source.normal_picture)) {
            extra.insert("normalTexture".into(), pictures.add(Some(place), || decode(picture, true, MOST_PIXELS))?);
        }
        if source.cut_out {
            extra.insert("alphaMode".into(), json!("MASK"));
        } else if source.kind == gtcar::MaterialKind::Glass {
            extra.insert("alphaMode".into(), json!("BLEND"));
        }
        extra.insert("pbrMetallicRoughness".into(), Value::Object(pbr));
        model.materials.push(carmesh::Material {
            name: material_name(n),
            base_color: base,
            metallic: metal,
            roughness: source.roughness,
            // Lamps are off in a picture of a list.
            emissive: if source.game_light || source.kind == gtcar::MaterialKind::Light { [0.0; 3] } else { source.glow },
            double_sided: source.two_sided,
            extra: Some(Value::Object(extra)),
        });
    }
    pictures.put_into(&mut model);
    Ok(carmesh::write_glb(&model))
}

struct Pixels {
    width: u32,
    height: u32,
    rgba: Vec<u8>,
}

#[derive(Default)]
pub(crate) struct Pictures<'a> {
    png: Vec<Vec<u8>>,
    places: BTreeMap<u32, usize>,
    whole: Vec<(&'a gtcar::Picture, Value)>,
}

impl<'a> Pictures<'a> {
    /// The texture of `picture` as it is, at most `most` pixels a side.
    pub(crate) fn add_once(&mut self, picture: &'a gtcar::Picture, most: u32) -> Result<Value, Problem> {
        if let Some((_, texture)) = self.whole.iter().find(|(is, _)| std::ptr::eq(*is, picture)) {
            return Ok(texture.clone());
        }
        let texture = self.add(None, || decode(picture, false, most))?;
        self.whole.push((picture, texture.clone()));
        Ok(texture)
    }

    pub(crate) fn put_into(self, model: &mut Model) {
        let count = self.png.len();
        model.glb.root.insert("images".into(), vec![json!({ "mimeType": "image/png" }); count].into());
        model.glb.root.insert("textures".into(), (0..count).map(|n| json!({ "source": n })).collect());
        model.glb.image_bytes = self.png.into_iter().map(Some).collect();
    }

    /// The texture of a picture; one with a `place` in the car is made once for all materials.
    fn add(&mut self, place: Option<u32>, make: impl FnOnce() -> Pixels) -> Result<Value, Problem> {
        if let Some(texture) = place.and_then(|place| self.places.get(&place)) {
            return Ok(json!({ "index": texture }));
        }
        let Pixels { width, height, rgba } = make();
        let mut png = Cursor::new(Vec::new());
        let encoder = PngEncoder::new_with_quality(&mut png, CompressionType::Fast, FilterType::NoFilter);
        image::ImageEncoder::write_image(encoder, &rgba, width, height, ExtendedColorType::Rgba8)
            .map_err(|e| Problem::new("E_CAR_PICTURE", format!("A picture could not be made: {e}")))?;
        let texture = self.png.len();
        self.png.push(png.into_inner());
        if let Some(place) = place {
            self.places.insert(place, texture);
        }
        Ok(json!({ "index": texture }))
    }
}

/// The game lays a picture over the paint by its alpha.
fn over(paint: [f32; 3], mut picture: Pixels, holes: bool) -> Pixels {
    if holes {
        return picture;
    }
    for pixel in picture.rgba.chunks_exact_mut(4) {
        let covers = f32::from(pixel[3]) / 255.0;
        if pixel[3] < 255 {
            for (channel, paint) in pixel.iter_mut().zip(paint) {
                *channel = mixed(paint, *channel, covers);
            }
        }
        pixel[3] = 255;
    }
    picture
}

/// How much of the paint a picture leaves free, as glTF keeps the metal of a surface.
fn free(mut picture: Pixels) -> Pixels {
    picture.rgba.chunks_exact_mut(4).for_each(|dot| dot.copy_from_slice(&[0, 255, 255 - dot[3], 255]));
    picture
}

pub(crate) fn linear(byte: u8) -> f32 {
    libm::powf(f32::from(byte) / 255.0, 2.2)
}

/// The paint's light where `over` covers so much of it.
pub(crate) fn mixed(paint: f32, over: u8, covers: f32) -> u8 {
    let light = paint + (linear(over) - paint) * covers;
    (libm::powf(light.clamp(0.0, 1.0), 1.0 / 2.2) * 255.0).round() as u8
}

/// `picture` in each of its sizes, from `most` pixels a side down.
pub(crate) fn sizes_of(picture: &gtcar::Picture, normal: bool, most: u32) -> Vec<RgbaImage> {
    let mut sizes: Vec<RgbaImage> = Vec::new();
    let mut most = most;
    while most > 0 {
        let Pixels { width, height, rgba } = decode(picture, normal, most);
        if sizes.last().is_none_or(|last| last.dimensions() != (width, height)) {
            sizes.extend(RgbaImage::from_raw(width, height, rgba));
        }
        most /= 2;
    }
    sizes
}

fn decode(picture: &gtcar::Picture, normal: bool, most: u32) -> Pixels {
    let (mut width, mut height) = (picture.width.max(1), picture.height.max(1));
    let mut blocks = &picture.blocks[..];
    let size = |width: u32, height: u32| (width.div_ceil(4) * height.div_ceil(4)) as usize * 16;
    while width.max(height) > most && blocks.len() > size(width, height) {
        blocks = &blocks[size(width, height)..];
        (width, height) = ((width / 2).max(1), (height / 2).max(1));
    }
    let across = width.div_ceil(4) as usize;
    let mut rgba = vec![0u8; (width * height) as usize * 4];
    for (n, block) in blocks.chunks_exact(16).take(size(width, height) / 16).enumerate() {
        let mut pixels = [0u8; 64];
        if picture.format == gtcar::PictureFormat::Colour {
            bcdec_rs::bc7(block, &mut pixels, 16);
        } else {
            let mut pairs = [0u8; 32];
            bcdec_rs::bc5(block, &mut pairs, 8, false);
            for (pixel, pair) in pixels.chunks_exact_mut(4).zip(pairs.chunks_exact(2)) {
                // glTF keeps roughness in green and metal in blue.
                pixel.copy_from_slice(&if normal { [pair[0], pair[1], blue(pair), 255] } else { [0, pair[0], pair[1], 255] });
            }
        }
        let (left, top) = (n % across * 4, n / across * 4);
        for (at, pixel) in pixels.chunks_exact(4).enumerate() {
            let (x, y) = (left + at % 4, top + at / 4);
            if x < width as usize && y < height as usize {
                let at = (y * width as usize + x) * 4;
                rgba[at..at + 4].copy_from_slice(pixel);
            }
        }
    }
    Pixels { width, height, rgba }
}

/// What a normal's third number was; the file keeps two.
fn blue(pair: &[u8]) -> u8 {
    let [x, y] = [0, 1].map(|n| f32::from(pair[n]) / 127.5 - 1.0);
    (((1.0 - x * x - y * y).max(0.0).sqrt() + 1.0) * 127.5) as u8
}
