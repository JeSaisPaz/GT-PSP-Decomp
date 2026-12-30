use std::borrow::Cow;
use std::fs::File;
use std::io::{Cursor, Read};
use std::path::{Path, PathBuf};
use std::sync::LazyLock;

use fontdue::{Font, FontSettings, Metrics};
use image::{DynamicImage, ImageFormat, Rgba, RgbaImage};

use gtcore::livery::colour as parse_colour;

use crate::file::check_design;
use crate::glb::{unwrap_model, with_paint_texture, Geometry, Model, PrimitiveRef};
use crate::decal::{Decal, Triangle};
use crate::layout::LAID_OUT;
use crate::primer::coloured;
use crate::math::{add, cross, dot, normalize, scale, sub, V2, V3};
use crate::show::{linear, mixed};
use crate::{at, BakeResult, Layer, LayerKind, PaintDesign, Problem, Shape};

pub const FULL_TEXTURE_SIZE: u32 = 4096;
pub const PREVIEW_TEXTURE_SIZE: u32 = 256;
const MAX_ASSET_BYTES: u64 = 16 * 1024 * 1024;
const MAX_ASSET_PIXELS: u64 = 16 * 1024 * 1024;

pub fn bake(glb: &[u8], design: &PaintDesign, project: &Path) -> Result<BakeResult, Vec<Problem>> {
    bake_sized(glb, design, project, FULL_TEXTURE_SIZE)
}

pub fn bake_preview(glb: &[u8], design: &PaintDesign, project: &Path) -> Result<BakeResult, Vec<Problem>> {
    checked_bake(glb, design, project, PREVIEW_TEXTURE_SIZE, false)
}

pub fn bake_sized(glb: &[u8], design: &PaintDesign, project: &Path, size: u32) -> Result<BakeResult, Vec<Problem>> {
    checked_bake(glb, design, project, size, true)
}

/// A painted picture at `size` without copying the model into the answer (unless a clean UV layout had to be made).
pub fn bake_image(glb: &[u8], design: &PaintDesign, project: &Path, size: u32) -> Result<BakeResult, Vec<Problem>> {
    checked_bake(glb, design, project, size, false)
}

fn checked_bake(glb: &[u8], design: &PaintDesign, project: &Path, size: u32, include_model: bool) -> Result<BakeResult, Vec<Problem>> {
    let errors = check_design(design);
    if !errors.is_empty() {
        return Err(errors);
    }
    bake_model(glb, design, project, size, include_model).map_err(|problem| vec![problem])
}

fn bake_model(glb: &[u8], design: &PaintDesign, project: &Path, size: u32, include_model: bool) -> Result<BakeResult, Problem> {
    if !(16..=FULL_TEXTURE_SIZE).contains(&size) {
        return Err(Problem::new("E_PAINT_TEXTURE_SIZE", "The paint texture size must be between 16 and 4096 pixels."));
    }
    let mut storage = Cow::Borrowed(glb);
    let (mut uv_set, mut unwrapped, mut note) = {
        let model = Model::parse(glb)?;
        let paint = model.paint_primitives()?;
        let mut selected = model.json["extras"][LAID_OUT].as_u64().map(|set| set as usize);
        if selected.is_none() {
            for set in model.bake_uv_sets(&paint)? {
                if model.clean_uv_set(&paint, set)? {
                    selected = Some(set);
                    break;
                }
            }
        }
        (selected.unwrap_or(0), selected.is_none(), None)
    };
    if unwrapped {
        let result = unwrap_model(glb)?;
        uv_set = result.uv_set;
        note = Some(format!("Added clean paint UV set TEXCOORD_{uv_set} to the model; save the returned model to keep it.{}", if result.ignored_triangles > 0 { format!(" The UV unwrapper could not place {} paint triangles, so they were left out of the returned model.", result.ignored_triangles) } else { String::new() }));
        storage = Cow::Owned(result.model);
    } else {
        unwrapped = false;
    }
    let model = Model::parse(storage.as_ref())?;
    let paint = model.paint_primitives()?;
    let mut geometries = Vec::with_capacity(paint.len());
    for reference in paint {
        let geometry = model.geometry(&reference, Some(uv_set))?;
        geometries.push((reference, geometry));
    }
    let texels = size as usize * size as usize;
    // Which texels belong to a paint triangle: dilation may pad outside them, never over another chart.
    let atlas_mask = atlas_cover(geometries.iter().map(|(_, geometry)| geometry), size);
    let base = match design.layers.first().map(|layer| layer.colour.as_deref()) {
        Some(Some(colour)) => parse_colour(colour).unwrap_or([255, 255, 255, 255]),
        _ => [255, 255, 255, 255],
    };
    let mut pixels = vec![0u8; texels * 4];
    for pixel in pixels.chunks_exact_mut(4) {
        pixel.copy_from_slice(&base);
    }
    let mut holes = Vec::new();
    for (reference, geometry) in &geometries {
        let own = || Ok::<_, Problem>(model.geometry(reference, Some(0))?.uvs);
        if let Some(primer) = if design.over_original { None } else { model.primer(reference)? } {
            let base = [base[0], base[1], base[2]];
            own_paint(size, geometry, &own()?, &primer, &atlas_mask, |texel, dot| pixels[texel * 4..texel * 4 + 3].copy_from_slice(&coloured(dot, base)));
        }
        let Some((picture, cut, over)) = model.own_picture(reference)? else { continue };
        if !cut && !design.over_original {
            continue;
        }
        let light = model.mixes_light(reference);
        own_paint(size, geometry, &own()?, &picture, &atlas_mask, |texel, dot| {
            let pixel = &mut pixels[texel * 4..texel * 4 + 4];
            if design.over_original && over && light {
                (0..3).for_each(|i| pixel[i] = mixed(linear(pixel[i]), dot[i], f32::from(dot[3]) / 255.0));
            } else if design.over_original && over {
                blend(pixel, dot);
            } else if design.over_original {
                pixel[..3].copy_from_slice(&dot[..3]);
            }
            if cut {
                holes.push((texel, dot[3]));
            }
        });
    }
    for decal in model.decals()?.iter().filter(|decal| design.over_original || decal.stays) {
        for (_, geometry) in &geometries {
            lay_over(&mut pixels, size, geometry, decal, &atlas_mask);
        }
    }
    let mut closed = vec![false; if holes.is_empty() { 0 } else { texels }];
    for &(texel, alpha) in &holes {
        closed[texel] = alpha < 128; // where the game cuts
    }
    let (mut unseen, mut seen) = (Vec::new(), vec![0]);
    for (index, layer) in design.layers.iter().enumerate().skip(1) {
        let sampler = sampler(layer, project, index)?;
        let placement = Placement::new(layer)?;
        let mut placements = vec![placement.clone()];
        if layer.mirror {
            placements.push(placement.mirrored());
        }
        let dots = raster_layer(&mut pixels, size, &geometries, &placements, &sampler, &atlas_mask, &closed);
        seen.push(dots);
        // One that is see-through all over is meant to be.
        if dots == 0 && layer.opacity > 0.0 {
            unseen.push(index);
        }
    }
    // No layer closes a hole.
    for (texel, alpha) in holes {
        pixels[texel * 4 + 3] = alpha;
    }
    let image = RgbaImage::from_raw(size, size, pixels).ok_or_else(|| Problem::new("E_PAINT_TEXTURE", "The paint texture could not be created."))?;
    let mut png = Cursor::new(Vec::new());
    DynamicImage::ImageRgba8(image).write_to(&mut png, ImageFormat::Png).map_err(|_| Problem::new("E_PAINT_PNG", "The paint texture could not be encoded as PNG."))?;
    let png = png.into_inner();
    let model = if include_model || unwrapped {
        with_paint_texture(&model, &png, uv_set, design.metallic as f32, design.pearl as f32)?
    } else {
        Vec::new()
    };
    Ok(BakeResult { png, model, uv_set, unwrapped, note, unseen, seen })
}

#[derive(Clone)]
struct Placement {
    centre: V3,
    normal: V3,
    right: V3,
    up: V3,
    size: V2,
    opacity: f32,
    turn: f32,
    /// How far around the hit the projection box reaches along the normal: about the sticker's own size, at most 0.4 m.
    depth: f32,
}

impl Placement {
    fn new(layer: &Layer) -> Result<Self, Problem> {
        let centre = layer.position.ok_or_else(|| Problem::new("E_PAINT_POSITION", "The sticker has no position."))?.map(|v| v as f32);
        let direction = layer.direction.ok_or_else(|| Problem::new("E_PAINT_DIRECTION", "The sticker has no direction."))?.map(|v| v as f32);
        let size = layer.size.ok_or_else(|| Problem::new("E_PAINT_SIZE", "The sticker has no size."))?.map(|v| v as f32);
        let normal = normalize(direction).ok_or_else(|| Problem::new("E_PAINT_DIRECTION", "The sticker direction is too short."))?;
        Self::with_basis(centre, normal, size, layer.opacity as f32, (layer.turn as f32).to_radians())
    }

    fn with_basis(centre: V3, normal: V3, size: V2, opacity: f32, turn: f32) -> Result<Self, Problem> {
        let reference = if normal[1].abs() < 0.95 { [0., 1., 0.] } else { [0., 0., -1.] };
        let right = normalize(cross(reference, normal)).ok_or_else(|| Problem::new("E_PAINT_DIRECTION", "The sticker direction is not usable."))?;
        let up = normalize(cross(normal, right)).unwrap_or(reference);
        let (sin, cos) = libm::sincosf(turn);
        let turned_right = normalize(add(scale(right, cos), scale(up, sin))).unwrap_or(right);
        let turned_up = normalize(sub(scale(up, cos), scale(right, sin))).unwrap_or(up);
        let depth = size[0].max(size[1]).clamp(0.05, 0.4);
        Ok(Self { centre, normal, right: turned_right, up: turned_up, size, opacity, turn, depth })
    }

    /// The same sticker on the other side, turned to face outward there so its text is not mirrored.
    fn mirrored(&self) -> Self {
        let reflect = |v: V3| [-v[0], v[1], v[2]];
        Self::with_basis(reflect(self.centre), reflect(self.normal), self.size, self.opacity, self.turn).unwrap_or_else(|_| self.clone())
    }

    fn project(&self, point: V3) -> (f32, f32, f32) {
        let relative = sub(point, self.centre);
        (dot(relative, self.right), dot(relative, self.up), dot(relative, self.normal))
    }
}

enum Sampler {
    Picture(RgbaImage),
    Text(RgbaImage),
    Stripes { colour: [u8; 4], count: usize },
}

impl Sampler {
    fn sample(&self, u: f32, v: f32) -> [u8; 4] {
        match self {
            Self::Picture(image) | Self::Text(image) => sample_bilinear(image, u, v),
            Self::Stripes { colour, count } => {
                let cells = count * 2 - 1;
                let cell = (u.clamp(0.0, 0.999999) * cells as f32) as usize;
                if cell % 2 == 0 { *colour } else { [0, 0, 0, 0] }
            }
        }
    }
}

fn sampler(layer: &Layer, project: &Path, index: usize) -> Result<Sampler, Problem> {
    match layer.kind {
        LayerKind::Picture => {
            let file = layer.file.as_deref().unwrap_or_default();
            load_picture(project, file, index).map(Sampler::Picture)
        }
        LayerKind::Text => {
            let colour = parse_colour(layer.colour.as_deref().unwrap_or("#000000")).unwrap_or([0, 0, 0, 255]);
            render_text(layer.text.as_deref().unwrap_or_default(), colour).map(Sampler::Text)
        }
        LayerKind::Shape => {
            let shape = layer.shape.ok_or_else(|| at("E_PAINT_SHAPE", "The shape is missing.", format!("layers.{index}.shape")))?;
            let colour = parse_colour(layer.colour.as_deref().unwrap_or("#ffffff")).unwrap_or([255, 255, 255, 255]);
            Ok(Sampler::Picture(render_shape(shape, colour)))
        }
        LayerKind::Stripes => Ok(Sampler::Stripes {
            colour: parse_colour(layer.colour.as_deref().unwrap_or("#ffffff")).unwrap_or([255, 255, 255, 255]),
            count: layer.count,
        }),
        LayerKind::Base => Err(at("E_PAINT_BASE", "A base colour cannot be projected as a sticker.", format!("layers.{index}"))),
    }
}

fn asset_problem(code: &str, message: impl Into<String>, index: usize) -> Problem {
    at(code, message, format!("layers.{index}.file"))
}

fn load_picture(project: &Path, file: &str, index: usize) -> Result<RgbaImage, Problem> {
    let root = std::fs::canonicalize(project).map_err(|error| asset_problem("E_PAINT_ASSET", format!("Cannot open the project folder: {error}"), index))?;
    let path: PathBuf = root.join(file);
    let path = std::fs::canonicalize(&path).map_err(|_| asset_problem("E_PAINT_ASSET", format!("Cannot find the sticker PNG '{file}'."), index))?;
    if !path.starts_with(&root) {
        return Err(asset_problem("E_PAINT_PATH", "The sticker PNG must stay inside the project.", index));
    }
    let input = File::open(&path).map_err(|error| asset_problem("E_PAINT_ASSET", format!("Cannot read the sticker PNG '{file}': {error}"), index))?;
    let mut bytes = Vec::new();
    input.take(MAX_ASSET_BYTES + 1).read_to_end(&mut bytes).map_err(|error| asset_problem("E_PAINT_ASSET", format!("Cannot read the sticker PNG '{file}': {error}"), index))?;
    if bytes.len() as u64 > MAX_ASSET_BYTES {
        return Err(asset_problem("E_PAINT_ASSET", "The sticker PNG is larger than 16 MiB.", index));
    }
    let reader = image::ImageReader::new(Cursor::new(&bytes)).with_guessed_format().map_err(|_| asset_problem("E_PAINT_ASSET", "The sticker is not a readable PNG.", index))?;
    if reader.format() != Some(ImageFormat::Png) {
        return Err(asset_problem("E_PAINT_ASSET", "The sticker picture must be a PNG.", index));
    }
    let (width, height) = reader.into_dimensions().map_err(|_| asset_problem("E_PAINT_ASSET", "The sticker PNG header is damaged.", index))?;
    if width == 0 || height == 0 || width > 4096 || height > 4096 || width as u64 * height as u64 > MAX_ASSET_PIXELS {
        return Err(asset_problem("E_PAINT_ASSET", "The sticker PNG is too large; use at most 4096 by 4096 pixels.", index));
    }
    image::ImageReader::with_format(Cursor::new(&bytes), ImageFormat::Png)
        .decode()
        .map(|image| image.to_rgba8())
        .map_err(|_| asset_problem("E_PAINT_ASSET", "The sticker PNG is damaged.", index))
}

fn sample_bilinear(image: &RgbaImage, u: f32, v: f32) -> [u8; 4] {
    if image.width() == 0 || image.height() == 0 {
        return [0, 0, 0, 0];
    }
    let x = u.clamp(0.0, 1.0) * (image.width() - 1) as f32;
    let y = v.clamp(0.0, 1.0) * (image.height() - 1) as f32;
    let x0 = x.floor() as u32;
    let y0 = y.floor() as u32;
    let x1 = (x0 + 1).min(image.width() - 1);
    let y1 = (y0 + 1).min(image.height() - 1);
    let fx = x - x0 as f32;
    let fy = y - y0 as f32;
    let mut out = [0f32; 4];
    for (px, py, weight) in [(x0, y0, (1. - fx) * (1. - fy)), (x1, y0, fx * (1. - fy)), (x0, y1, (1. - fx) * fy), (x1, y1, fx * fy)] {
        let pixel = image.get_pixel(px, py).0;
        for channel in 0..4 {
            out[channel] += pixel[channel] as f32 * weight;
        }
    }
    out.map(|value| value.round().clamp(0.0, 255.0) as u8)
}

/// The shape as a picture, which its layer's size stretches; it touches all four sides.
fn render_shape(shape: Shape, [r, g, b, a]: [u8; 4]) -> RgbaImage {
    const SIZE: u32 = 512;
    const SAMPLES: u32 = 4; // each way in a pixel
    /// Half the side, in samples. Whole numbers all through: every system draws the same.
    const HALF: i64 = (SIZE * SAMPLES / 2) as i64;
    let middle = |pixel: u32, sample: u32| (2 * (pixel * SAMPLES + sample) + 1) as i64 - 2 * HALF;
    RgbaImage::from_fn(SIZE, SIZE, |x, y| {
        let inside = (0..SAMPLES * SAMPLES).filter(|n| in_shape(shape, middle(x, n % SAMPLES), -middle(y, n / SAMPLES), 2 * HALF)).count() as u32;
        let all = SAMPLES * SAMPLES;
        // Transparent pixels have the colour too, or the edge would be dark.
        Rgba([r, g, b, ((a as u32 * inside + all / 2) / all) as u8])
    })
}

/// Whether the point `x`, `y` (up) is in the shape between `-half` and `half`.
fn in_shape(shape: Shape, x: i64, y: i64, half: i64) -> bool {
    let x = x.abs();
    let distance = x * x + y * y;
    match shape {
        Shape::Square => true,
        Shape::Circle => distance <= half * half,
        Shape::Ring => distance <= half * half && 16 * distance >= 9 * half * half,
        Shape::Triangle => 2 * x <= half - y,
        Shape::Star => {
            // The right half of a regular star, stretched to the square, in millionths.
            const CORNERS: [(i64, i64); 6] = [(0, 1_000_000), (236_068, 236_068), (1_000_000, 236_068), (381_966, -236_068), (618_034, -1_000_000), (0, -527_864)];
            let (x, y) = (x * 1_000_000, y * 1_000_000);
            CORNERS.iter().zip(CORNERS.iter().cycle().skip(1)).fold(false, |inside, (&(ax, ay), &(bx, by))| {
                let (ax, ay, bx, by) = (ax * half, ay * half, bx * half, by * half);
                if (ay > y) == (by > y) {
                    return inside;
                }
                // Whether the side is to the right of the point.
                let turn = (bx - ax) as i128 * (y - ay) as i128 - (x - ax) as i128 * (by - ay) as i128;
                inside ^ ((turn > 0) == (by > ay))
            })
        }
    }
}

/// The first letter of `text` that texts on cars have no picture for.
pub fn cannot_draw(text: &str) -> Option<char> {
    let font = font().ok()?;
    text.chars().find(|&letter| letter != '\n' && font.lookup_glyph_index(letter) == 0)
}

struct Glyph {
    metrics: Metrics,
    bitmap: Vec<u8>,
    x: f32,
    y: f32,
}

fn font() -> Result<&'static Font, Problem> {
    static FONT: LazyLock<Result<Font, String>> = LazyLock::new(|| {
        Font::from_bytes(include_bytes!("../assets/DejaVuSans.ttf").as_slice(), FontSettings::default()).map_err(|error| error.to_string())
    });
    match &*FONT {
        Ok(font) => Ok(font),
        Err(error) => Err(Problem::new("E_PAINT_FONT", format!("The shipped text font cannot be read: {error}"))),
    }
}

/// Around the letters of a text's picture.
const MARGIN: f32 = 16.0;

/// The size of the letters of `text`, and the width and height of its picture. A long one has smaller letters.
fn text_picture(font: &Font, text: &str) -> (f32, f32, f32) {
    const LARGEST: f32 = 4096.0;
    // Rasterized above the largest paint texture's texel size on a door: 128 px keeps edges smooth.
    let mut size = 128.0f32;
    let (mut width, mut height) = text_size(font, text, size);
    while width.max(height) + 2.0 * MARGIN > LARGEST && size > 1.0 {
        // Kerning and widths are rounded, so the first try can be a little too large.
        size = (size * (LARGEST - 2.0 * MARGIN) / width.max(height)).min(size * 0.98).max(1.0);
        (width, height) = text_size(font, text, size);
    }
    (size, (width + MARGIN * 2.0).min(LARGEST).ceil(), (height + MARGIN * 2.0).min(LARGEST).ceil())
}

/// Width by height of the picture of `text`: a sticker of that shape does not squeeze its letters.
pub fn text_shape(text: &str) -> f64 {
    font().map_or(1.0, |font| {
        let (_, width, height) = text_picture(font, text);
        width as f64 / height as f64
    })
}

/// The text as a picture, which its sticker's size stretches.
fn render_text(text: &str, colour: [u8; 4]) -> Result<RgbaImage, Problem> {
    let font = font()?;
    let (size, width, height) = text_picture(font, text);
    let (line_height, baseline) = (size * 1.125, size * 0.875);
    let mut glyphs = Vec::new();
    for (line_index, line) in text.split('\n').enumerate() {
        for (character, pen) in pens(font, line, size) {
            let (metrics, bitmap) = font.rasterize(character, size);
            glyphs.push(Glyph {
                x: MARGIN + pen + metrics.xmin as f32,
                y: MARGIN + line_index as f32 * line_height + baseline - metrics.ymin as f32 - metrics.height as f32,
                metrics,
                bitmap,
            });
        }
    }
    let mut image = RgbaImage::new(width as u32, height as u32);
    for glyph in glyphs {
        for y in 0..glyph.metrics.height {
            for x in 0..glyph.metrics.width {
                let coverage = glyph.bitmap[y * glyph.metrics.width + x];
                if coverage == 0 {
                    continue;
                }
                let px = glyph.x as i32 + x as i32;
                let py = glyph.y as i32 + y as i32;
                if px < 0 || py < 0 || px >= image.width() as i32 || py >= image.height() as i32 {
                    continue;
                }
                let alpha = (coverage as u16 * colour[3] as u16 / 255) as u8;
                image.put_pixel(px as u32, py as u32, Rgba([colour[0], colour[1], colour[2], alpha]));
            }
        }
    }
    Ok(image)
}

/// Each character of a line and where it begins.
fn pens<'a>(font: &'a Font, line: &'a str, size: f32) -> impl Iterator<Item = (char, f32)> + 'a {
    line.chars().scan((0f32, None), move |(pen, previous), character| {
        *pen += previous.and_then(|previous| font.horizontal_kern(previous, character, size)).unwrap_or(0.0);
        let at = *pen;
        *pen += font.metrics(character, size).advance_width;
        *previous = Some(character);
        Some((character, at))
    })
}

fn text_size(font: &Font, text: &str, size: f32) -> (f32, f32) {
    let end = |line| pens(font, line, size).last().map_or(0.0, |(last, at)| at + font.metrics(last, size).advance_width);
    (text.split('\n').map(end).fold(1.0, f32::max), text.split('\n').count() as f32 * size * 1.125)
}

fn denominator(points: &[V2; 3]) -> f32 {
    (points[1][1] - points[2][1]) * (points[0][0] - points[2][0])
        + (points[2][0] - points[1][0]) * (points[0][1] - points[2][1])
}

fn barycentric(points: &[V2; 3], point: V2, denominator: f32) -> Option<(f32, f32, f32)> {
    if denominator.abs() < 1e-10 {
        return None;
    }
    let a = ((points[1][1] - points[2][1]) * (point[0] - points[2][0])
        + (points[2][0] - points[1][0]) * (point[1] - points[2][1]))
        / denominator;
    let b = ((points[2][1] - points[0][1]) * (point[0] - points[2][0])
        + (points[0][0] - points[2][0]) * (point[1] - points[2][1]))
        / denominator;
    let c = 1.0 - a - b;
    (a >= -1e-5 && b >= -1e-5 && c >= -1e-5).then_some((a, b, c))
}

fn pixel_bounds(points: &[V2; 3], width: usize, height: usize) -> Option<(usize, usize, usize, usize)> {
    let min_x = points.iter().map(|p| p[0]).fold(f32::INFINITY, f32::min);
    let max_x = points.iter().map(|p| p[0]).fold(f32::NEG_INFINITY, f32::max);
    let min_y = points.iter().map(|p| p[1]).fold(f32::INFINITY, f32::min);
    let max_y = points.iter().map(|p| p[1]).fold(f32::NEG_INFINITY, f32::max);
    if ! [min_x, max_x, min_y, max_y].iter().all(|v| v.is_finite())
        || max_x < 0.0 || max_y < 0.0 || min_x > width as f32 - 1.0 || min_y > height as f32 - 1.0
    {
        return None;
    }
    Some((
        min_x.floor().max(0.0) as usize,
        max_x.ceil().min(width as f32 - 1.0) as usize,
        min_y.floor().max(0.0) as usize,
        max_y.ceil().min(height as f32 - 1.0) as usize,
    ))
}

/// Marks the texels whose centres lie inside any paint triangle, so padding never crosses to another chart.
fn atlas_cover<'a>(geometries: impl Iterator<Item = &'a Geometry>, size: u32) -> Vec<bool> {
    let n = size as usize;
    let mut cover = vec![false; n * n];
    for geometry in geometries {
        for triangle in geometry.indices.chunks_exact(3) {
            let ids = [triangle[0] as usize, triangle[1] as usize, triangle[2] as usize];
            let uv = [geometry.uvs[ids[0]], geometry.uvs[ids[1]], geometry.uvs[ids[2]]];
            let screen = uv.map(|uv| [uv[0] * size as f32 - 0.5, uv[1] * size as f32 - 0.5]);
            let Some((min_x, max_x, min_y, max_y)) = pixel_bounds(&screen, n, n) else { continue };
            let denom = denominator(&screen);
            for y in min_y..=max_y {
                for x in min_x..=max_x {
                    if barycentric(&screen, [x as f32, y as f32], denom).is_some() {
                        cover[y * n + x] = true;
                    }
                }
            }
        }
    }
    cover
}

fn barycentric_any(points: &[V2; 3], point: V2, denominator: f32) -> Option<(f32, f32, f32)> {
    if denominator.abs() < 1e-12 {
        return None;
    }
    let a = ((points[1][1] - points[2][1]) * (point[0] - points[2][0])
        + (points[2][0] - points[1][0]) * (point[1] - points[2][1]))
        / denominator;
    let b = ((points[2][1] - points[0][1]) * (point[0] - points[2][0])
        + (points[0][0] - points[2][0]) * (point[1] - points[2][1]))
        / denominator;
    Some((a, b, 1.0 - a - b))
}

fn expanded_bounds(points: &[V2; 3], width: usize, height: usize, margin: f32) -> Option<(usize, usize, usize, usize)> {
    let min_x = points.iter().map(|p| p[0]).fold(f32::INFINITY, f32::min) - margin;
    let max_x = points.iter().map(|p| p[0]).fold(f32::NEG_INFINITY, f32::max) + margin;
    let min_y = points.iter().map(|p| p[1]).fold(f32::INFINITY, f32::min) - margin;
    let max_y = points.iter().map(|p| p[1]).fold(f32::NEG_INFINITY, f32::max) + margin;
    if ! [min_x, max_x, min_y, max_y].iter().all(|v| v.is_finite())
        || max_x < 0.0 || max_y < 0.0 || min_x > width as f32 - 1.0 || min_y > height as f32 - 1.0
    {
        return None;
    }
    Some((
        min_x.floor().max(0.0) as usize,
        max_x.ceil().min(width as f32 - 1.0) as usize,
        min_y.floor().max(0.0) as usize,
        max_y.ceil().min(height as f32 - 1.0) as usize,
    ))
}

/// Gives `put` the picture a paint surface has in the model, texel by texel at the surface's place in the texture.
// shortcut: a picture that is moved or scaled by KHR_texture_transform lies as if it were not; worth more once a model has it.
fn own_paint(texture_size: u32, geometry: &Geometry, own: &[V2], picture: &RgbaImage, atlas_mask: &[bool], mut put: impl FnMut(usize, [u8; 4])) {
    each_texel(texture_size, geometry, atlas_mask, |_| Some(()), |(), texel, ids, shares| {
        let uv = [0, 1].map(|i| (0..3).map(|n| own[ids[n]][i] * shares[n]).sum());
        put(texel, sample_repeating(picture, uv));
    });
}

/// A surface with a layout of its own and the author's pictures for another one.
pub(crate) struct Carry<'a> {
    pub geometry: &'a Geometry,
    /// The author's layout.
    pub theirs: &'a [V2],
    /// The picture in each of its sizes; none if this surface has no such picture.
    pub sizes: &'a [RgbaImage],
}

/// The pictures of `surfaces` on their new layout, in one picture of `size` pixels a side. `normals`: they say where a
/// surface looks, along the picture's sides, which lie another way now.
pub(crate) fn carried(surfaces: &[Carry], size: u32, normals: bool) -> RgbaImage {
    let atlas_mask = atlas_cover(surfaces.iter().map(|surface| surface.geometry), size);
    let mut out = RgbaImage::from_pixel(size, size, if normals { Rgba([128, 128, 255, 255]) } else { Rgba([0, 255, 0, 255]) });
    for Carry { geometry, theirs, sizes } in surfaces {
        let Some(largest) = sizes.first() else { continue };
        let area = |uv: [V2; 3], width: u32, height: u32| denominator(&uv.map(|uv| [uv[0] * width as f32, uv[1] * height as f32])).abs();
        each_texel(size, geometry, &atlas_mask, |ids| {
            let (old, new) = (ids.map(|i| theirs[i]), ids.map(|i| geometry.uvs[i]));
            // The size of the picture that has about a dot for each new one.
            let dots = area(old, largest.width(), largest.height()) / area(new, size, size).max(1e-12);
            let step = (0.5 * libm::log2f(dots.max(1.0))).round() as usize;
            let turn = if normals { turned(ids.map(|i| geometry.positions[i]), old, new) } else { None };
            Some((&sizes[step.min(sizes.len() - 1)], turn))
        }, |(picture, turn), texel, ids, shares| {
            let uv = [0, 1].map(|i| (0..3).map(|n| theirs[ids[n]][i] * shares[n]).sum());
            let mut dot = sample_repeating(picture, uv);
            if let Some([along, up]) = turn {
                let [x, y] = [0, 1].map(|i| f32::from(dot[i]) - 127.5);
                (dot[0], dot[1]) = ((x * along[0] + y * along[1] + 127.5).round() as u8, (x * up[0] + y * up[1] + 127.5).round() as u8);
            }
            out.put_pixel((texel % size as usize) as u32, (texel / size as usize) as u32, Rgba(dot));
        });
    }
    out
}

/// How the directions right and up in the picture of a triangle change from one layout to another.
fn turned(points: [V3; 3], old: [V2; 3], new: [V2; 3]) -> Option<[V2; 2]> {
    let (a, b) = (sub(points[1], points[0]), sub(points[2], points[0]));
    let normal = normalize(cross(a, b))?;
    let sides = |uv: [V2; 3]| {
        let (du, dv) = ([uv[1][0] - uv[0][0], uv[2][0] - uv[0][0]], [uv[1][1] - uv[0][1], uv[2][1] - uv[0][1]]);
        let turns = (du[0] * dv[1] - du[1] * dv[0]).signum();
        let right = normalize(scale(sub(scale(a, dv[1]), scale(b, dv[0])), turns))?;
        let down = scale(sub(scale(b, du[0]), scale(a, du[1])), turns);
        let up = cross(normal, right);
        Some((right, if dot(up, down) > 0.0 { scale(up, -1.0) } else { up }))
    };
    let ((right, up), (new_right, new_up)) = (sides(old)?, sides(new)?);
    Some([[dot(right, new_right), dot(up, new_right)], [dot(right, new_up), dot(up, new_up)]])
}

/// Goes through the texels of the paint, each with the corners of its triangle and its place between them, and a few
/// around each chart. `of`: what the texels of a triangle need, none to leave it out.
fn each_texel<T>(texture_size: u32, geometry: &Geometry, atlas_mask: &[bool], of: impl Fn([usize; 3]) -> Option<T>, mut at: impl FnMut(&T, usize, [usize; 3], V3)) {
    const MARGIN: f32 = 4.0;
    let n = texture_size as usize;
    for triangle in geometry.indices.chunks_exact(3) {
        let ids = [triangle[0] as usize, triangle[1] as usize, triangle[2] as usize];
        let screen = ids.map(|i| geometry.uvs[i].map(|v| v * texture_size as f32 - 0.5));
        let denom = denominator(&screen);
        let Some((min_x, max_x, min_y, max_y)) = expanded_bounds(&screen, n, n, MARGIN) else { continue };
        let Some(of) = of(ids) else { continue };
        let edge = |a: V2, b: V2| libm::hypotf(b[0] - a[0], b[1] - a[1]) * MARGIN / denom.abs();
        let tolerance = [edge(screen[1], screen[2]), edge(screen[2], screen[0]), edge(screen[0], screen[1])];
        for y in min_y..=max_y {
            for x in min_x..=max_x {
                let Some((a, b, c)) = barycentric_any(&screen, [x as f32, y as f32], denom) else { continue };
                let inside = a >= -1e-5 && b >= -1e-5 && c >= -1e-5;
                let texel = y * n + x;
                if !inside && (atlas_mask[texel] || a < -tolerance[0] || b < -tolerance[1] || c < -tolerance[2]) {
                    continue;
                }
                at(&of, texel, ids, [a, b, c]);
            }
        }
    }
}

/// Blends `decal` over the paint under it.
fn lay_over(pixels: &mut [u8], size: u32, geometry: &Geometry, decal: &Decal, atlas_mask: &[bool]) {
    each_texel(size, geometry, atlas_mask, |ids| {
        let paint = Triangle::new(ids.map(|i| geometry.positions[i]))?;
        let near = decal.near(&paint);
        (!near.is_empty()).then_some(near)
    }, |near, texel, ids, shares| {
        let place = [0, 1, 2].map(|i| (0..3).map(|n| geometry.positions[ids[n]][i] * shares[n]).sum());
        let Some((shares, uvs)) = near.iter().find_map(|(triangle, uvs)| Some((triangle.meets(place)?.0, uvs))) else { return };
        let uv = [0, 1].map(|i| (0..3).map(|n| uvs[n][i] * shares[n]).sum());
        blend(&mut pixels[texel * 4..texel * 4 + 4], sample_repeating(&decal.picture, uv));
    });
}

pub(crate) fn sample_repeating(image: &RgbaImage, uv: V2) -> [u8; 4] {
    let (w, h) = (image.width() as i64, image.height() as i64);
    let (x, y) = (uv[0] * w as f32 - 0.5, uv[1] * h as f32 - 0.5);
    let (left, top) = (x.floor(), y.floor());
    let (fx, fy) = (x - left, y - top);
    let mut out = [0f32; 4];
    for (dx, dy, weight) in [(0, 0, (1. - fx) * (1. - fy)), (1, 0, fx * (1. - fy)), (0, 1, (1. - fx) * fy), (1, 1, fx * fy)] {
        let dot = image.get_pixel((left as i64 + dx).rem_euclid(w) as u32, (top as i64 + dy).rem_euclid(h) as u32).0;
        (0..4).for_each(|i| out[i] += f32::from(dot[i]) * weight);
    }
    out.map(|v| v.round() as u8)
}

/// A layer picture at the texture, with conservative coverage and 4-texel padding outside charts.
/// It only reaches the paint surface around its hit: front-facing faces within the depth box, and not those
/// hidden behind another paint surface as seen from the projector. How many of its dots lie outside of `closed`.
fn raster_layer(
    pixels: &mut [u8],
    texture_size: u32,
    geometries: &[(PrimitiveRef, Geometry)],
    placements: &[Placement],
    sampler: &Sampler,
    atlas_mask: &[bool],
    closed: &[bool],
) -> usize {
    let n = texture_size as usize;
    let mut overlay = vec![0u8; n * n * 4];
    const OCCLUSION_BIAS: f32 = 0.015;
    for placement in placements {
        let margin = 1.0f32;
        let grid = texture_size.clamp(64, 512) as usize;
        let (gw, gh) = if placement.size[0] >= placement.size[1] {
            (grid, ((grid as f32 * placement.size[1] / placement.size[0]).round() as usize).clamp(8, grid))
        } else {
            (((grid as f32 * placement.size[0] / placement.size[1]).round() as usize).clamp(8, grid), grid)
        };
        let mut depth_grid = vec![f32::NEG_INFINITY; gw * gh];
        let mut visible = Vec::new();
        for (_, geometry) in geometries {
            for triangle in geometry.indices.chunks_exact(3) {
                let ids = [triangle[0] as usize, triangle[1] as usize, triangle[2] as usize];
                let points = [geometry.positions[ids[0]], geometry.positions[ids[1]], geometry.positions[ids[2]]];
                // Face winding is steadier than noisy vertex normals; only faces looking to the projector take paint.
                let face = cross(sub(points[1], points[0]), sub(points[2], points[0]));
                if dot(face, placement.normal) <= 0.0 {
                    continue;
                }
                let local = points.map(|point| placement.project(point));
                let (min_x, max_x) = local.iter().fold((f32::INFINITY, f32::NEG_INFINITY), |(lo, hi), (x, _, _)| (lo.min(*x), hi.max(*x)));
                let (min_y, max_y) = local.iter().fold((f32::INFINITY, f32::NEG_INFINITY), |(lo, hi), (_, y, _)| (lo.min(*y), hi.max(*y)));
                if max_x < -placement.size[0] * 0.5 || min_x > placement.size[0] * 0.5
                    || max_y < -placement.size[1] * 0.5 || min_y > placement.size[1] * 0.5
                {
                    continue;
                }
                let uv = [geometry.uvs[ids[0]], geometry.uvs[ids[1]], geometry.uvs[ids[2]]];
                let uv_screen = uv.map(|uv| [uv[0] * texture_size as f32 - 0.5, uv[1] * texture_size as f32 - 0.5]);
                let uv_denominator = denominator(&uv_screen);
                if uv_denominator.abs() < 1e-12 {
                    continue;
                }
                // The nearest paint surface at each point of the projection box; nothing behind it takes the layer.
                let gpts = local.map(|(x, y, _)| [
                    (x / placement.size[0] + 0.5) * gw as f32 - 0.5,
                    (0.5 - y / placement.size[1]) * gh as f32 - 0.5,
                ]);
                if let Some((min_x, max_x, min_y, max_y)) = expanded_bounds(&gpts, gw, gh, 0.0) {
                    let gden = denominator(&gpts);
                    if gden.abs() >= 1e-12 {
                        for y in min_y..=max_y {
                            for x in min_x..=max_x {
                                let Some((a, b, c)) = barycentric_any(&gpts, [x as f32, y as f32], gden) else { continue };
                                if a < -1e-5 || b < -1e-5 || c < -1e-5 {
                                    continue;
                                }
                                let z = local[0].2 * a + local[1].2 * b + local[2].2 * c;
                                if z < -placement.depth || z > placement.depth {
                                    continue;
                                }
                                let cell = y * gw + x;
                                if z > depth_grid[cell] {
                                    depth_grid[cell] = z;
                                }
                            }
                        }
                    }
                }
                let edge = |a: V2, b: V2| ((b[0] - a[0]).powi(2) + (b[1] - a[1]).powi(2)).sqrt();
                let tolerance = [
                    margin * edge(uv_screen[1], uv_screen[2]) / uv_denominator.abs(),
                    margin * edge(uv_screen[2], uv_screen[0]) / uv_denominator.abs(),
                    margin * edge(uv_screen[0], uv_screen[1]) / uv_denominator.abs(),
                ];
                visible.push((local, uv_screen, uv_denominator, tolerance));
            }
        }

        let mut texture_depth = vec![f32::NEG_INFINITY; n * n];
        for (local, uv_screen, uv_denominator, tolerance) in &visible {
            let Some((min_x, max_x, min_y, max_y)) = expanded_bounds(uv_screen, n, n, margin) else { continue };
            for y in min_y..=max_y {
                for x in min_x..=max_x {
                    let Some((a, b, c)) = barycentric_any(uv_screen, [x as f32, y as f32], *uv_denominator) else { continue };
                    if a < -tolerance[0] || b < -tolerance[1] || c < -tolerance[2] {
                        continue;
                    }
                    let strict = a >= -1e-5 && b >= -1e-5 && c >= -1e-5;
                    let texel = y * n + x;
                    // Halo texels may only fill the gutter outside every chart; never another surface's texels.
                    if !strict && atlas_mask[texel] {
                        continue;
                    }
                    let local_x = local[0].0 * a + local[1].0 * b + local[2].0 * c;
                    let local_y = local[0].1 * a + local[1].1 * b + local[2].1 * c;
                    if local_x < -placement.size[0] * 0.5 || local_x > placement.size[0] * 0.5
                        || local_y < -placement.size[1] * 0.5 || local_y > placement.size[1] * 0.5
                    {
                        continue;
                    }
                    let z = local[0].2 * a + local[1].2 * b + local[2].2 * c;
                    if z < -placement.depth || z > placement.depth {
                        continue;
                    }
                    let gx = ((local_x / placement.size[0] + 0.5) * gw as f32).floor().clamp(0.0, gw as f32 - 1.0) as usize;
                    let gy = ((0.5 - local_y / placement.size[1]) * gh as f32).floor().clamp(0.0, gh as f32 - 1.0) as usize;
                    let front = depth_grid[gy * gw + gx];
                    if front.is_finite() && z < front - OCCLUSION_BIAS {
                        continue;
                    }
                    let mut source = sampler.sample(local_x / placement.size[0] + 0.5, 0.5 - local_y / placement.size[1]);
                    source[3] = (source[3] as f32 * placement.opacity).round().clamp(0.0, 255.0) as u8;
                    if source[3] == 0 {
                        continue;
                    }
                    if z < texture_depth[texel] {
                        continue;
                    }
                    texture_depth[texel] = z;
                    blend(&mut overlay[texel * 4..texel * 4 + 4], source);
                }
            }
        }
    }
    let painted: Vec<u32> = (0..n * n).filter(|&i| overlay[i * 4 + 3] != 0).map(|i| i as u32).collect();
    let seen = painted.iter().filter(|&&texel| closed.get(texel as usize) != Some(&true)).count();
    let all = dilate(&mut overlay, atlas_mask, n, painted, if texture_size >= 512 { 4 } else { 2 });
    for texel in all {
        let at = texel as usize * 4;
        let source: [u8; 4] = overlay[at..at + 4].try_into().unwrap_or([0, 0, 0, 0]);
        if source[3] > 0 {
            blend(&mut pixels[at..at + 4], source);
        }
    }
    seen
}

/// Grows painted texels outward into empty gutter, never into texel space owned by a paint triangle.
fn dilate(overlay: &mut [u8], atlas_mask: &[bool], n: usize, mut painted: Vec<u32>, steps: usize) -> Vec<u32> {
    let mut all = painted.clone();
    for _ in 0..steps {
        let mut frontier = Vec::new();
        let snapshot = painted;
        for &texel in &snapshot {
            let x = (texel as usize) % n;
            let y = (texel as usize) / n;
            for dy in -1..=1 {
                for dx in -1..=1 {
                    if dx == 0 && dy == 0 {
                        continue;
                    }
                    let nx = x as isize + dx;
                    let ny = y as isize + dy;
                    if nx < 0 || ny < 0 || nx >= n as isize || ny >= n as isize {
                        continue;
                    }
                    let at = ny as usize * n + nx as usize;
                    if atlas_mask[at] || overlay[at * 4 + 3] != 0 {
                        continue;
                    }
                    let (mut red, mut green, mut blue, mut alpha, mut count) = (0.0f32, 0.0f32, 0.0f32, 0.0f32, 0.0f32);
                    for oy in -1..=1 {
                        for ox in -1..=1 {
                            let ox = nx + ox;
                            let oy = ny + oy;
                            if ox < 0 || oy < 0 || ox >= n as isize || oy >= n as isize {
                                continue;
                            }
                            let near = (oy as usize * n + ox as usize) * 4;
                            let a = overlay[near + 3] as f32;
                            if a > 0.0 {
                                red += overlay[near] as f32 * a;
                                green += overlay[near + 1] as f32 * a;
                                blue += overlay[near + 2] as f32 * a;
                                alpha += a;
                                count += 1.0;
                            }
                        }
                    }
                    if count > 0.0 {
                        let target = at * 4;
                        overlay[target] = (red / alpha).round().clamp(0.0, 255.0) as u8;
                        overlay[target + 1] = (green / alpha).round().clamp(0.0, 255.0) as u8;
                        overlay[target + 2] = (blue / alpha).round().clamp(0.0, 255.0) as u8;
                        overlay[target + 3] = (alpha / count).round().clamp(0.0, 255.0) as u8;
                        frontier.push(at as u32);
                        all.push(at as u32);
                    }
                }
            }
        }
        painted = frontier;
        if painted.is_empty() {
            break;
        }
    }
    all
}

fn blend(destination: &mut [u8], source: [u8; 4]) {
    let alpha = source[3] as f32 / 255.0;
    let old_alpha = destination[3] as f32 / 255.0;
    let out_alpha = alpha + old_alpha * (1.0 - alpha);
    for channel in 0..3 {
        let value = if out_alpha > 0.0 {
            (source[channel] as f32 * alpha + destination[channel] as f32 * old_alpha * (1.0 - alpha)) / out_alpha
        } else {
            0.0
        };
        destination[channel] = value.round().clamp(0.0, 255.0) as u8;
    }
    destination[3] = (out_alpha * 255.0).round().clamp(0.0, 255.0) as u8;
}
