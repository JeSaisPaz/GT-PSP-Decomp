//! Pictures from pixels: every smaller size, then BC7 or BC5 blocks.
use texture_compressor::{Effort, Format, ImageView, Settings, encode_into};

use crate::format::{block_count, sizes};
use crate::{Error, MAX_PICTURE_SIDE, Picture, PictureFormat};

fn light(srgb: u8) -> f32 {
    let x = f32::from(srgb) / 255.0;
    if x <= 0.04045 { x / 12.92 } else { libm::powf((x + 0.055) / 1.055, 2.4) }
}

fn srgb(light: f32) -> u8 {
    let x = if light <= 0.003_130_8 { light * 12.92 } else { 1.055 * libm::powf(light, 1.0 / 2.4) - 0.055 };
    (x * 255.0).round() as u8
}

/// What the pixels of a picture are, for [`Picture::unless`].
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Source {
    /// As [`Picture::colour`].
    Colour,
    /// As [`Picture::normals`].
    Normals,
    /// As [`Picture::surface`].
    Surface,
}

/// What the mean of some pixels means.
#[derive(Clone, Copy, PartialEq)]
enum Use {
    Colour,
    Normal,
    Plain,
}

impl Picture {
    /// A colour picture from sRGB pixels with alpha, 4 bytes each.
    pub fn colour(width: u32, height: u32, rgba: &[u8]) -> Result<Picture, Error> {
        Picture::unless(Source::Colour, width, height, rgba, &|| false).map(|made| made.expect("nothing stops it"))
    }

    /// [`colour`](Self::colour), [`normals`](Self::normals) or [`surface`](Self::surface), given up (`None`) soon after
    /// `stop` says so: a large picture takes seconds. `stop` is asked from the threads that work on it.
    pub fn unless(
        source: Source,
        width: u32,
        height: u32,
        rgba: &[u8],
        stop: &(dyn Fn() -> bool + Sync),
    ) -> Result<Option<Picture>, Error> {
        check_size(width, height, rgba)?;
        match source {
            Source::Colour => make(width, height, rgba, Use::Colour, stop),
            Source::Normals => make(width, height, rgba, Use::Normal, stop),
            Source::Surface => {
                let pairs: Vec<u8> = rgba.chunks_exact(4).flat_map(|p| [p[1], p[2], 0, 255]).collect();
                make(width, height, &pairs, Use::Plain, stop)
            }
        }
    }

    /// A normal picture as glTF has it: x in red, y in green, pointing up in the picture; the rest is not used.
    pub fn normals(width: u32, height: u32, rgba: &[u8]) -> Result<Picture, Error> {
        Picture::unless(Source::Normals, width, height, rgba, &|| false).map(|made| made.expect("nothing stops it"))
    }

    /// A surface picture from glTF's "metallicRoughness": roughness in green, metal in blue; the rest is not used.
    pub fn surface(width: u32, height: u32, rgba: &[u8]) -> Result<Picture, Error> {
        Picture::unless(Source::Surface, width, height, rgba, &|| false).map(|made| made.expect("nothing stops it"))
    }
}

fn check_size(width: u32, height: u32, rgba: &[u8]) -> Result<(), Error> {
    let sides = 1..=MAX_PICTURE_SIDE;
    if !sides.contains(&width) || !sides.contains(&height) {
        return Err(Error(format!(
            "the picture is {width} x {height}; at most {MAX_PICTURE_SIDE} pixels are allowed for each side"
        )));
    }
    if rgba.len() != width as usize * height as usize * 4 {
        return Err(Error(format!(
            "a picture of {width} x {height} needs 4 bytes for each pixel, not {} bytes",
            rgba.len()
        )));
    }
    Ok(())
}

fn make(
    width: u32,
    height: u32,
    rgba: &[u8],
    kind: Use,
    stop: &(dyn Fn() -> bool + Sync),
) -> Result<Option<Picture>, Error> {
    let (format, bc) = match kind {
        Use::Colour => (PictureFormat::Colour, Format::Bc7),
        _ => (PictureFormat::Pair, Format::Bc5),
    };
    let mut blocks = vec![0; 16 * block_count(width, height)];
    let mut rest = &mut blocks[..];
    let mut smaller = Vec::new();
    let mut last = (width, height);
    for (n, (w, h)) in sizes(width, height).enumerate() {
        if n > 0 {
            smaller = shrunk(if n == 1 { rgba } else { &smaller }, last, (w, h), kind, stop);
            last = (w, h);
        }
        let (now, after) = rest.split_at_mut(16 * w.div_ceil(4) as usize * h.div_ceil(4) as usize);
        rest = after;
        encode(if n == 0 { rgba } else { &smaller }, w, bc, now, stop)?;
        if stop() {
            return Ok(None);
        }
    }
    Ok(Some(Picture { format, width, height, blocks }))
}

/// Rows of blocks shared among the processor's threads. The result does not depend on their number.
fn encode(
    rgba: &[u8],
    width: u32,
    format: Format,
    blocks: &mut [u8],
    stop: &(dyn Fn() -> bool + Sync),
) -> Result<(), Error> {
    let settings = Settings::new(format, Effort::Balanced);
    let (row, block_row) = (width as usize * 4, width.div_ceil(4) as usize * 16);
    let threads = std::thread::available_parallelism().map_or(1, usize::from);
    let rows = (blocks.len() / block_row).div_ceil(threads).max(16);
    // 16 rows of blocks at a time: a stop is heard within a fraction of a second.
    let one = |pixels: &[u8], out: &mut [u8]| -> Result<(), texture_compressor::Error> {
        for (pixels, out) in pixels.chunks(16 * 4 * row).zip(out.chunks_mut(16 * block_row)) {
            if stop() {
                break;
            }
            let image = ImageView::rgba8(pixels, width, (pixels.len() / row) as u32, row)?;
            encode_into(image, &settings, out)?;
        }
        Ok(())
    };
    std::thread::scope(|scope| {
        let work: Vec<_> = rgba
            .chunks(rows * 4 * row)
            .zip(blocks.chunks_mut(rows * block_row))
            .map(|(pixels, out)| scope.spawn(move || one(pixels, out)))
            .collect();
        work.into_iter().try_for_each(|w| w.join().expect("the encoder does not panic"))
    })
    .map_err(|e| Error(format!("the picture cannot be used: {e}")))
}

/// The picture at the next smaller size: each pixel the mean of those it covers, colours in linear light and by their
/// alpha, normals with their length made 1 again.
fn shrunk(
    from: &[u8],
    (sw, sh): (u32, u32),
    (dw, dh): (u32, u32),
    kind: Use,
    stop: &(dyn Fn() -> bool + Sync),
) -> Vec<u8> {
    let table: [f32; 256] = std::array::from_fn(|i| light(i as u8));
    let value = |p: &[u8]| match kind {
        Use::Colour => [0, 1, 2].map(|i| table[p[i] as usize]),
        Use::Plain => [0, 1, 2].map(|i| f32::from(p[i])),
        Use::Normal => {
            let [x, y] = [0, 1].map(|i| f32::from(p[i]) / 127.5 - 1.0);
            [x, y, (1.0 - x * x - y * y).max(0.0).sqrt()]
        }
    };
    let bytes = |mean: [f32; 3]| match kind {
        Use::Colour => mean.map(srgb),
        Use::Plain => mean.map(|m| m.round() as u8),
        Use::Normal => {
            let length = mean.iter().map(|x| x * x).sum::<f32>().sqrt().max(1e-6);
            mean.map(|x| ((x / length + 1.0) * 127.5).round() as u8)
        }
    };
    let covered = |x: u32, small: u32, large: u32| x * large / small..((x + 1) * large).div_ceil(small);
    let mut to = Vec::with_capacity(dw as usize * dh as usize * 4);
    for y in 0..dh {
        // What is left out is never looked at: the caller gives the picture up.
        if stop() {
            to.resize(dw as usize * dh as usize * 4, 0);
            break;
        }
        for x in 0..dw {
            let (mut seen, mut all, mut alpha, mut count) = ([0.0; 3], [0.0; 3], 0.0, 0.0);
            for v in covered(y, dh, sh) {
                for u in covered(x, dw, sw) {
                    let p = &from[(v as usize * sw as usize + u as usize) * 4..][..4];
                    let (value, a) = (value(p), f32::from(p[3]));
                    for i in 0..3 {
                        seen[i] += value[i] * a;
                        all[i] += value[i];
                    }
                    alpha += a;
                    count += 1.0;
                }
            }
            // Where nothing is seen the colour still matters: pixels beside it blend with it.
            let by_alpha = kind == Use::Colour && alpha > 0.0;
            to.extend(bytes(if by_alpha { seen.map(|s| s / alpha) } else { all.map(|s| s / count) }));
            to.push((alpha / count).round() as u8);
        }
    }
    to
}
