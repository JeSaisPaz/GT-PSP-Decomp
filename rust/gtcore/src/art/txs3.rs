//! `3SXT` images (little-endian TXS3): PSP GE commands that describe a 32-bit, palette or DXT5 texture,
//! and its data. `runtime/ge/texture.cpp` decodes the same formats in guest memory.

use super::{bad, le16, le32};
use crate::Result;

/// Straight RGBA, `w * h * 4` bytes.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Image {
    pub w: u32,
    pub h: u32,
    pub rgba: Vec<u8>,
}

/// The first image of a `3SXT` block, cut to its visible area.
pub fn txs3_to_rgba(bytes: &[u8]) -> Result<Image> {
    if !bytes.starts_with(b"3SXT") {
        return Err(bad("not a TXS3 image"));
    }
    let word = |at: usize| le32(bytes, at).map(|v| v as usize);
    let mut at = word(0x40)?;
    let mut ge = [0u32; 256];
    loop {
        let command = le32(bytes, at)?;
        at += 4;
        if command >> 24 == 0x0B {
            break; // RET
        }
        ge[(command >> 24) as usize] = command & 0x00FF_FFFF;
    }

    // The texture is a power of two; the U/V scale (a float without its low byte) is the part shown.
    let visible = |log2: u32, scale: u32| {
        let scale = if scale == 0 { 1.0 } else { f32::from_bits(scale << 8) };
        (f32::from(1u16 << (log2 & 0xF)) * scale).round() as usize
    };
    let (w, h) = (visible(ge[0xB8], ge[0x48]), visible(ge[0xB8] >> 8, ge[0x49]));
    let buffer_width = (ge[0xA8] & 0xFFFF) as usize;
    if w == 0 || h == 0 || w > buffer_width || buffer_width > 1024 || h > 1024 {
        return Err(bad("bad texture size"));
    }
    // TEXADDR is patched in at load time, so the file's own image block says where the data is.
    let data = bytes.get(word(word(0x1C)?)?..).ok_or_else(|| bad("texture data out of bounds"))?;

    let format = ge[0xC3] & 0xF;
    let swizzled = ge[0xC2] & 1 != 0;
    let rgba = match format {
        3 => rgba8888(data, (w, h), buffer_width * 4, swizzled)?,
        4 | 5 => {
            if ge[0xC5] & 3 != 3 {
                return Err(bad("unsupported palette format"));
            }
            let palette = bytes.get(word(word(0x2C)? + 4)?..).ok_or_else(|| bad("palette out of bounds"))?;
            let bits = if format == 4 { 4 } else { 8 };
            clut(data, palette, (w, h), buffer_width * bits / 8, bits, swizzled)?
        }
        10 => dxt5(data, (w, h), buffer_width / 4)?,
        _ => return Err(bad(format!("unsupported texture format {format}"))),
    };
    Ok(Image { w: w as u32, h: h as u32, rgba })
}

/// Where byte `column` of row `y` is. Swizzled textures are stored as blocks of 16 bytes by 8 rows.
fn offset(column: usize, y: usize, stride: usize, swizzled: bool) -> usize {
    if swizzled {
        (y / 8) * stride * 8 + (column / 16) * 128 + (y % 8) * 16 + column % 16
    } else {
        y * stride + column
    }
}

fn rgba8888(data: &[u8], (w, h): (usize, usize), stride: usize, swizzled: bool) -> Result<Vec<u8>> {
    if swizzled && stride % 16 != 0 {
        return Err(bad("bad texture size"));
    }
    let mut rgba = Vec::with_capacity(w * h * 4);
    for y in 0..h {
        for x in 0..w {
            let at = offset(x * 4, y, stride, swizzled);
            rgba.extend_from_slice(data.get(at..at + 4).ok_or_else(|| bad("texture data truncated"))?);
        }
    }
    Ok(rgba)
}

fn clut(data: &[u8], palette: &[u8], (w, h): (usize, usize), stride: usize, bits: usize, swizzled: bool) -> Result<Vec<u8>> {
    if swizzled && stride % 16 != 0 {
        return Err(bad("bad texture size"));
    }
    let mut rgba = Vec::with_capacity(w * h * 4);
    for y in 0..h {
        for x in 0..w {
            let at = offset(x * bits / 8, y, stride, swizzled);
            let packed = *data.get(at).ok_or_else(|| bad("texture data truncated"))?;
            let index = if bits == 4 { (packed >> (4 * (x & 1))) & 0xF } else { packed };
            let color = usize::from(index) * 4;
            rgba.extend_from_slice(palette.get(color..color + 4).ok_or_else(|| bad("palette truncated"))?);
        }
    }
    Ok(rgba)
}

/// DXT5 in the PSP's order: 4 index bytes, the two colours, 48 alpha index bits, the two alphas.
fn dxt5(data: &[u8], (w, h): (usize, usize), blocks_per_row: usize) -> Result<Vec<u8>> {
    if w > blocks_per_row * 4 {
        return Err(bad("bad texture size"));
    }
    let mut rgba = vec![0u8; w * h * 4];
    for by in 0..h.div_ceil(4) {
        for bx in 0..w.div_ceil(4) {
            let at = (by * blocks_per_row + bx) * 16;
            let block = data.get(at..at + 16).ok_or_else(|| bad("texture data truncated"))?;
            // 565 with red in the high bits, not bit-replicated.
            let [c0, c1] = [le16(block, 4)?, le16(block, 6)?]
                .map(|c| [(c >> 8) & 0xF8, (c >> 3) & 0xFC, (c << 3) & 0xF8].map(u32::from));
            let mix = |a: u32, b: u32| [0, 1, 2].map(|i| ((c0[i] * a + c1[i] * b) / (a + b)) as u8);
            let colors = if le16(block, 4)? > le16(block, 6)? {
                [mix(1, 0), mix(0, 1), mix(2, 1), mix(1, 2)]
            } else {
                [mix(1, 0), mix(0, 1), mix(1, 1), [0; 3]]
            };
            let (a0, a1) = (u32::from(block[14]), u32::from(block[15]));
            let steps = if a0 > a1 { 7 } else { 5 };
            let mut alphas = [a0, a1, 0, 0, 0, 0, 0, 255];
            for n in 1..steps {
                alphas[n as usize + 1] = (a0 * (steps - n) * 256 / steps + a1 * n * 256 / steps + 31) >> 8;
            }
            let bits = u64::from(le16(block, 12)?) << 32 | u64::from(le32(block, 8)?);
            for y in 0..4.min(h - by * 4) {
                for x in 0..4.min(w - bx * 4) {
                    let color = colors[usize::from((block[y] >> (2 * x)) & 3)];
                    let alpha = alphas[((bits >> (3 * (y * 4 + x))) & 7) as usize] as u8;
                    let pixel = ((by * 4 + y) * w + bx * 4 + x) * 4;
                    rgba[pixel..pixel + 4].copy_from_slice(&[color[0], color[1], color[2], alpha]);
                }
            }
        }
    }
    Ok(rgba)
}
