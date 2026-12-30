use std::io::Cursor;
use std::sync::Arc;

use crate::Problem;

const MAX_SOURCE_BYTES: usize = 64 << 20;
const MAX_DECODE_BYTES: u64 = 128 << 20;

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)]
pub(crate) enum PictureKind {
    Colour,
    /// A colour picture of a material that is not see-through: glTF says to pass over its alpha.
    Solid,
    /// With its strength in thousandths, which the file has no place for.
    Normal(u32),
    Surface,
}

pub(crate) fn decode(source: &[u8], kind: PictureKind, name: &str) -> Result<gtcar::Picture, Problem> {
    if source.len() > MAX_SOURCE_BYTES {
        return Err(size_problem(name));
    }
    let mut limits = image::Limits::default();
    limits.max_image_width = Some(gtcar::MAX_PICTURE_SIDE);
    limits.max_image_height = Some(gtcar::MAX_PICTURE_SIDE);
    limits.max_alloc = Some(MAX_DECODE_BYTES);
    let mut reader = image::ImageReader::new(Cursor::new(source))
        .with_guessed_format()
        .map_err(|e| decode_problem(name, e))?;
    reader.limits(limits);
    let image = reader.decode().map_err(|e| match e {
        image::ImageError::Limits(_) => size_problem(name),
        other => decode_problem(name, other),
    })?;
    if image.width() > gtcar::MAX_PICTURE_SIDE || image.height() > gtcar::MAX_PICTURE_SIDE {
        return Err(size_problem(name));
    }
    let rgba = image.to_rgba8();
    let (width, height) = rgba.dimensions();
    let mut pixels = rgba.into_raw();
    if kind == PictureKind::Solid {
        pixels.chunks_exact_mut(4).for_each(|pixel| pixel[3] = 255);
    }
    if let PictureKind::Normal(strength) = kind {
        weaken(&mut pixels, strength as f32 / 1000.0);
    }
    let encoded = match kind {
        PictureKind::Colour | PictureKind::Solid => gtcar::Picture::colour(width, height, &pixels),
        PictureKind::Normal(_) => gtcar::Picture::normals(width, height, &pixels),
        PictureKind::Surface => gtcar::Picture::surface(width, height, &pixels),
    };
    encoded.map_err(|e| decode_problem(name, e))
}

/// glTF multiplies the slope of a normal by the strength and makes it as long as before.
fn weaken(pixels: &mut [u8], strength: f32) {
    if strength == 1.0 {
        return;
    }
    for pixel in pixels.chunks_exact_mut(4) {
        let [x, y, z] = [0, 1, 2].map(|n| f32::from(pixel[n]) / 127.5 - 1.0);
        let (x, y) = (x * strength, y * strength);
        let length = (x * x + y * y + z * z).sqrt().max(1e-6);
        pixel.iter_mut().zip([x, y, z]).for_each(|(to, v)| *to = ((v / length + 1.0) * 127.5).round() as u8);
    }
}

fn size_problem(name: &str) -> Problem {
    Problem::new(
        "E_CAR_PICTURE_SIZE",
        format!("{name} is too large; use at most 4096 by 4096 pixels and 64 MiB of PNG or JPEG data"),
    )
    .at(name)
}

fn decode_problem(name: &str, error: impl std::fmt::Display) -> Problem {
    Problem::new("E_CAR_PICTURE", format!("{name} cannot be read as a PNG or JPEG picture: {error}")).at(name)
}

#[derive(Debug, Clone, PartialEq, Eq, PartialOrd, Ord, Hash)]
pub(crate) enum PictureSource {
    Embedded(usize),
    External(String),
}

pub(crate) struct Pictures<'a> {
    model: &'a carmesh::Model,
    callback: &'a dyn Fn(&str) -> Option<Vec<u8>>,
    pub pictures: Vec<gtcar::Picture>,
    indices: std::collections::BTreeMap<(PictureSource, PictureKind), u32>,
    design_cache: std::collections::BTreeMap<(PictureSource, PictureKind), Arc<gtcar::Picture>>,
    blocks: usize,
}

impl<'a> Pictures<'a> {
    pub fn new(model: &'a carmesh::Model, callback: &'a dyn Fn(&str) -> Option<Vec<u8>>) -> Self {
        Self {
            model,
            callback,
            pictures: Vec::new(),
            indices: std::collections::BTreeMap::new(),
            design_cache: std::collections::BTreeMap::new(),
            blocks: 0,
        }
    }

    pub fn base(&mut self, source: PictureSource, kind: PictureKind, key: &str) -> Result<u32, Problem> {
        let cache_key = (source.clone(), kind);
        if let Some(index) = self.indices.get(&cache_key) {
            return Ok(*index);
        }
        if self.pictures.len() >= gtcar::MAX_PICTURES {
            return Err(Problem::new("E_CAR_PICTURE_SIZE", "The car has too many pictures.").at("car.toml").key(key));
        }
        let picture = self.make(&source, kind, key)?;
        let index = self.pictures.len() as u32;
        self.pictures.push(picture);
        self.indices.insert(cache_key, index);
        Ok(index)
    }

    pub fn design(&mut self, source: PictureSource, kind: PictureKind, key: &str) -> Result<Arc<gtcar::Picture>, Problem> {
        let cache_key = (source.clone(), kind);
        if let Some(picture) = self.design_cache.get(&cache_key) {
            return Ok(picture.clone());
        }
        let picture = Arc::new(match self.indices.get(&cache_key) {
            Some(index) => self.pictures[*index as usize].clone(),
            None => self.make(&source, kind, key)?,
        });
        self.design_cache.insert(cache_key, picture.clone());
        Ok(picture)
    }

    fn make(&mut self, source: &PictureSource, kind: PictureKind, key: &str) -> Result<gtcar::Picture, Problem> {
        let bytes: std::borrow::Cow<'_, [u8]> = match source {
            PictureSource::Embedded(index) => {
                let bytes = self.model.glb.image_bytes.get(*index).and_then(|image| image.as_deref()).ok_or_else(|| {
                    Problem::new("E_CAR_PICTURE", "The GLB points at a picture that is not embedded.").at("model.glb").key(key)
                })?;
                std::borrow::Cow::Borrowed(bytes)
            }
            PictureSource::External(name) => {
                check_external_name(name, key)?;
                let bytes = (self.callback)(name).ok_or_else(|| {
                    Problem::new("E_CAR_PICTURE", format!("The picture file '{name}' is missing.")).at("car.toml").key(key)
                })?;
                std::borrow::Cow::Owned(bytes)
            }
        };
        let name = match source {
            PictureSource::Embedded(index) => format!("embedded picture {index}"),
            PictureSource::External(name) => name.clone(),
        };
        let picture = decode(&bytes, kind, &name).map_err(|mut problem| {
            problem.key = Some(key.into());
            problem
        })?;
        self.blocks = self.blocks.checked_add(picture.blocks.len() / 16).ok_or_else(|| {
            Problem::new("E_CAR_PICTURE_SIZE", "The car's pictures are too large.").at("car.toml").key(key)
        })?;
        if self.blocks > 4_000_000 {
            return Err(Problem::new("E_CAR_PICTURE_SIZE", "The car's pictures are too large together.").at("car.toml").key(key));
        }
        Ok(picture)
    }
}

pub(crate) fn embedded_texture(
    model: &carmesh::Model,
    material: usize,
    kind: PictureKind,
    key: &str,
) -> Result<Option<PictureSource>, Problem> {
    let Some(object) = model.materials.get(material).and_then(|material| texture_object(material, kind)) else {
        return Ok(None);
    };
    let invalid = || Problem::new("E_CAR_PICTURE", "The GLB has a texture that points nowhere.").at("model.glb").key(key);
    let texture = object.get("index").and_then(serde_json::Value::as_u64).ok_or_else(|| invalid())? as usize;
    let source = model
        .glb
        .root
        .get("textures")
        .and_then(serde_json::Value::as_array)
        .and_then(|textures| textures.get(texture))
        .and_then(|texture| texture.get("source"))
        .and_then(serde_json::Value::as_u64)
        .ok_or_else(|| invalid())? as usize;
    Ok(Some(PictureSource::Embedded(source)))
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub(crate) struct UvTransform {
    pub offset: [f32; 2],
    pub rotation: f32,
    pub scale: [f32; 2],
    pub tex_coord: u32,
}

impl Default for UvTransform {
    fn default() -> Self {
        Self { offset: [0.0, 0.0], rotation: 0.0, scale: [1.0, 1.0], tex_coord: 0 }
    }
}

impl UvTransform {
    pub fn is_identity(&self) -> bool {
        self.tex_coord == 0 && self.rotation == 0.0 && self.offset == [0.0, 0.0] && self.scale == [1.0, 1.0]
    }

    /// glTF's `KHR_texture_transform`: offset + rotation(scale * uv), rotation counter-clockwise in uv space.
    pub fn apply(&self, uv: [f32; 2]) -> [f32; 2] {
        let x = uv[0] * self.scale[0];
        let y = uv[1] * self.scale[1];
        let (sin, cos) = libm::sincosf(self.rotation);
        [x * cos - y * sin + self.offset[0], x * sin + y * cos + self.offset[1]]
    }
}

/// The transform and texture-coordinate set of one material texture, when not already identity.
pub(crate) fn texture_transform(
    model: &carmesh::Model,
    material: usize,
    kind: PictureKind,
) -> Result<Option<UvTransform>, Problem> {
    let Some(source) = model.materials.get(material) else {
        return Ok(None);
    };
    let Some(object) = texture_object(source, kind) else {
        return Ok(None);
    };
    let key = format!("materials.{}", source.name);
    let bad = || Problem::new("E_CAR_GLB", "The GLB has a texture transform that is not a finite number.").at("model.glb").key(key.clone());
    let mut transform = UvTransform::default();
    if let Some(tex_coord) = object.get("texCoord") {
        transform.tex_coord = tex_coord.as_u64().and_then(|value| u32::try_from(value).ok()).ok_or_else(bad)?;
    }
    if let Some(extension) = object.get("extensions").and_then(|extensions| extensions.get("KHR_texture_transform")) {
        if !extension.is_object() {
            return Err(bad());
        }
        if let Some(tex_coord) = extension.get("texCoord") {
            transform.tex_coord = tex_coord.as_u64().and_then(|value| u32::try_from(value).ok()).ok_or_else(bad)?;
        }
        if let Some(offset) = extension.get("offset") {
            transform.offset = pair(offset).ok_or_else(bad)?;
        }
        if let Some(scale) = extension.get("scale") {
            transform.scale = pair(scale).ok_or_else(bad)?;
        }
        if let Some(rotation) = extension.get("rotation") {
            transform.rotation = finite(rotation).ok_or_else(bad)?;
        }
        return Ok((!transform.is_identity()).then_some(transform));
    }
    Ok((transform.tex_coord != 0).then_some(transform))
}

pub(crate) fn texture_scale(model: &carmesh::Model, material: usize, kind: PictureKind) -> Option<f32> {
    let object = model.materials.get(material).and_then(|source| texture_object(source, kind))?;
    object.get("scale").and_then(finite)
}

fn finite(value: &serde_json::Value) -> Option<f32> {
    value.as_f64().filter(|number| number.is_finite()).and_then(|number| {
        let number = number as f32;
        number.is_finite().then_some(number)
    })
}

fn pair(value: &serde_json::Value) -> Option<[f32; 2]> {
    let values = value.as_array()?;
    if values.len() != 2 {
        return None;
    }
    Some([finite(&values[0])?, finite(&values[1])?])
}

fn texture_object<'a>(material: &'a carmesh::Material, kind: PictureKind) -> Option<&'a serde_json::Value> {
    let extra = material.extra.as_ref()?;
    match kind {
        PictureKind::Colour | PictureKind::Solid => extra.get("pbrMetallicRoughness")?.get("baseColorTexture"),
        PictureKind::Normal(_) => extra.get("normalTexture"),
        PictureKind::Surface => extra.get("pbrMetallicRoughness")?.get("metallicRoughnessTexture"),
    }
}

fn check_external_name(name: &str, key: &str) -> Result<(), Problem> {
    if name.is_empty()
        || name.contains('\\')
        || name.starts_with('/')
        || name.split('/').any(|part| part.is_empty() || part == "." || part == "..")
    {
        return Err(Problem::new("E_CAR_PATH", format!("'{name}' is not a picture beside car.toml.")).at("car.toml").key(key));
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    fn png(width: u32, height: u32) -> Vec<u8> {
        let pixels = vec![128; width as usize * height as usize * 4];
        let image = image::RgbaImage::from_raw(width, height, pixels).unwrap();
        let mut bytes = Cursor::new(Vec::new());
        image::DynamicImage::ImageRgba8(image)
            .write_to(&mut bytes, image::ImageFormat::Png)
            .unwrap();
        bytes.into_inner()
    }

    #[test]
    fn decodes_colour_and_pair_pictures() {
        let source = png(4, 4);
        let colour = decode(&source, PictureKind::Colour, "paint.png").expect("colour picture");
        assert_eq!((colour.width, colour.height), (4, 4));
        assert_eq!(colour.format, gtcar::PictureFormat::Colour);
        let normal = decode(&source, PictureKind::Normal(1000), "normal.png").expect("normal picture");
        assert_eq!(normal.format, gtcar::PictureFormat::Pair);
        let surface = decode(&source, PictureKind::Surface, "surface.png").expect("surface picture");
        assert_eq!(surface.format, gtcar::PictureFormat::Pair);
    }

    #[test]
    fn a_weaker_normal_is_less_steep_and_still_as_long() {
        let mut pixel = [217, 128, 217, 255]; // half to the side, half up
        weaken(&mut pixel, 0.5);
        let [x, z] = [pixel[0], pixel[2]].map(|v| f32::from(v) / 127.5 - 1.0);
        assert!((x / z - 0.5).abs() < 0.02 && (x.hypot(z) - 1.0).abs() < 0.02, "{pixel:?}");
    }

    #[test]
    fn refuses_a_picture_over_the_format_limit() {
        let error = decode(&png(4097, 1), PictureKind::Colour, "huge.png").expect_err("huge picture");
        assert_eq!(error.code, "E_CAR_PICTURE_SIZE");
        assert!(error.message.contains("4096"));
    }

    #[test]
    fn refuses_unknown_or_excessively_large_source_files() {
        let error = decode(b"not a picture", PictureKind::Colour, "bad.png").expect_err("bad picture");
        assert_eq!(error.code, "E_CAR_PICTURE");
        let error = decode(&vec![0; 64 * 1024 * 1024 + 1], PictureKind::Colour, "large.png")
            .expect_err("large source");
        assert_eq!(error.code, "E_CAR_PICTURE_SIZE");
    }
}
