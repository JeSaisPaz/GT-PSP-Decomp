//! The pictures of a car: a `3SXT` block inside the body's or the wheel's file. Each picture is drawn with a
//! palette, and each colour of the car names a palette for each picture.

use crate::Error;
use crate::bytes::Bytes;
use crate::model::Model;

/// The game's largest is 512 x 256.
const MAX_SIDE: usize = 1024;

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Picture {
    pub width: u32,
    pub height: u32,
    /// Red, green, blue, alpha; as stored, where the game's own alpha of 0x80 is solid for most surfaces.
    pub rgba: Vec<u8>,
}

/// What a picture is made of: the same source gives the same picture.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)]
pub struct Source {
    image: usize,
    palette: Option<usize>,
    pub(crate) texture: usize,
}

struct Set<'a> {
    b: Bytes<'a>,
    textures: (usize, usize),
    images: (usize, usize),
    palettes: (usize, usize),
    colours: usize,
}

impl<'a> Model<'a> {
    fn set(&self) -> Result<Set<'a>, Error> {
        let b = self.bytes;
        let at = self.pictures.ok_or_else(|| Error::damaged("pictures are missing"))?;
        if b.slice(at, 0x3C)?.starts_with(b"3SXT") {
            Ok(Set {
                b,
                textures: (b.at(at + 0x18)?, usize::from(b.u16(at + 0x14)?)),
                images: (b.at(at + 0x1C)?, usize::from(b.u16(at + 0x16)?)),
                palettes: (b.at(at + 0x2C)?, usize::from(b.u16(at + 0x26)?)),
                colours: b.at(at + 0x30)?,
            })
        } else {
            Err(Error::damaged("no pictures where the header says"))
        }
    }

    /// Scale and offset that take a point's coordinates onto picture `index`.
    pub fn placement(&self, index: usize) -> Result<[f32; 4], Error> {
        self.bytes.floats(self.set()?.texture(index)? + 8)
    }

    /// Whether picture `index` goes on beyond its edges, across and down; else its border is drawn out.
    pub fn repeats(&self, index: usize) -> Result<[bool; 2], Error> {
        let wrap = self.bytes.u32(self.set()?.texture(index)? + 0x34)?;
        Ok([wrap & 1 == 0, wrap >> 8 & 1 == 0])
    }

    /// What picture `index` is made of in one of the car's colours.
    pub fn source(&self, index: u16, colour: usize) -> Result<Source, Error> {
        let set = self.set()?;
        let texture = set.texture(usize::from(index))?;
        let image = usize::from(set.b.u16(texture + 0x8E)?);
        // The table of palettes: the number of colours, then one 16-bit index for each picture and colour.
        let palette = if set.colours == 0 {
            set.b.i16(texture + 0x8A)?
        } else {
            let colours = usize::from(set.b.u16(set.colours)?);
            if colours == 0 {
                return Err(Error::damaged("a table of no colours"));
            }
            set.b.i16(set.colours + 2 + 2 * (colour.min(colours - 1) * set.textures.1 + usize::from(index)))?
        };
        Ok(Source { image, palette: usize::try_from(palette).ok(), texture: usize::from(index) })
    }

    pub fn picture(&self, source: Source) -> Result<Picture, Error> {
        let set = self.set()?;
        let b = set.b;
        let texture = set.texture(source.texture)?;
        // The chip's own words, kept in the entry: how the bytes lie, their format, how palettes are read.
        let (mode, format, clut) = (b.u32(texture + 0x20)?, b.u32(texture + 0x24)? & 0xF, b.u32(texture + 0x2C)?);
        let pitch = usize::from(b.u16(texture + 0x4C)? & 0x7FF);
        let side = |at: usize| -> Result<usize, Error> { Ok(1 << b.u8(at)?.min(15)) };
        let (width, height) = (side(texture + 0x4E)?, side(texture + 0x4F)?);
        if width > MAX_SIDE || height > MAX_SIDE || pitch > MAX_SIDE || pitch < width.min(4) {
            return Err(Error::damaged("a picture of an unusual size"));
        }
        if source.image >= set.images.1 {
            return Err(Error::damaged("no such image"));
        }
        let from = b.at(set.images.0 + source.image * 0x20)?;

        let mut rgba = Vec::with_capacity(width * height * 4);
        if let 8..=10 = format {
            let block = if format == 8 { 8 } else { 16 };
            let (across, down) = (pitch.div_ceil(4), height.div_ceil(4));
            let blocks = b.slice(from, across * down * block)?;
            for y in 0..height {
                for x in 0..width.min(across * 4) {
                    rgba.extend(dxt(&blocks[(y / 4 * across + x / 4) * block..][..block], x % 4, y % 4, format));
                }
                rgba.resize((y + 1) * width * 4, 0);
            }
            return Ok(Picture { width: width as u32, height: height as u32, rgba });
        }

        let bits = match format {
            0..=2 => 16,
            3 => 32,
            4 => 4,
            5 => 8,
            _ => return Err(Error::damaged(format!("pictures of an unknown format {format}"))),
        };
        let palette = match (format, source.palette) {
            (4 | 5, None) => return Err(Error::damaged("a picture without its palette")),
            (4 | 5, Some(palette)) => set.palette(palette)?,
            _ => Vec::new(),
        };
        let row = (pitch * bits / 8).max(1);
        // Bytes may lie in blocks of 16 x 8, as the chip likes them.
        let (blocked, wide) = (mode & 1 != 0, row.next_multiple_of(16));
        let used = if blocked { wide * height.next_multiple_of(8) } else { row * height };
        // The last picture of a file may stop with its last line.
        let data = b.slice(from, used.min(b.0.len().saturating_sub(from)))?;
        let byte = |x: usize, y: usize| -> u8 {
            let at = if blocked { y / 8 * 8 * wide + x / 16 * 128 + y % 8 * 16 + x % 16 } else { y * row + x };
            data.get(at).copied().unwrap_or(0)
        };
        let (shift, mask, start) = (clut >> 2 & 31, (clut >> 8 & 0xFF) as usize, (clut >> 16 & 31) as usize * 16);
        for y in 0..height {
            for x in 0..width {
                if (x + 1) * bits > row * 8 {
                    rgba.extend([0; 4]);
                    continue;
                }
                let index = match format {
                    3 => {
                        rgba.extend([0, 1, 2, 3].map(|i| byte(x * 4 + i, y)));
                        continue;
                    }
                    0..=2 => {
                        rgba.extend(expand(u16::from_le_bytes([byte(x * 2, y), byte(x * 2 + 1, y)]), format));
                        continue;
                    }
                    4 => usize::from(byte(x / 2, y) >> (x % 2 * 4) & 15),
                    _ => usize::from(byte(x, y)),
                };
                rgba.extend(palette.get((index >> shift & mask) | start).copied().unwrap_or([0; 4]));
            }
        }
        Ok(Picture { width: width as u32, height: height as u32, rgba })
    }
}

/// A palette of a car's pictures.
pub struct Palettes {
    /// A picture with it is on something shiny of the body: its paint, but chrome too.
    pub shiny: bool,
    /// Red, green, blue and alpha, in each of the car's colours.
    pub colours: Vec<Vec<[u8; 4]>>,
}

/// `file`, one of the game's cars, with other colours in the palettes of its first colour. `new` gets all its
/// palettes, and gives one for each in place of that of the first colour; none leaves the car as it is.
pub fn recoloured(file: &[u8], new: impl FnOnce(&[Palettes]) -> Option<Vec<Vec<[u8; 3]>>>) -> Result<Option<Vec<u8>>, Error> {
    let model = Model::new(file)?;
    let set = model.set()?;
    let colours = if set.colours == 0 { 1 } else { usize::from(set.b.u16(set.colours)?) };
    let shiny: Vec<u16> = model.draw(0, false)?.iter().filter(|strip| strip.surface.reflects).filter_map(|strip| strip.surface.picture).collect();
    let mut places: Vec<usize> = Vec::new();
    let mut palettes: Vec<Palettes> = Vec::new();
    for picture in 0..set.textures.1 as u16 {
        let of = |colour| Ok::<_, Error>(model.source(picture, colour)?.palette);
        let Some(first) = of(0)? else { continue };
        let all = (0..colours).map(|colour| set.palette(of(colour)?.unwrap_or(first))).collect::<Result<Vec<_>, _>>()?;
        if !all.iter().all(|palette| palette.len() == all[0].len()) {
            continue;
        }
        let is = Palettes { shiny: shiny.contains(&picture), colours: all };
        // Pictures share palettes; the one that shows the paint says what becomes of it.
        let says = |is: &Palettes| (is.shiny, is.colours.iter().any(|palette| *palette != is.colours[0]));
        match places.iter().position(|place| *place == first) {
            Some(known) if says(&is) > says(&palettes[known]) => palettes[known] = is,
            Some(_) => {}
            None => {
                places.push(first);
                palettes.push(is);
            }
        }
    }
    let Some(new) = new(&palettes) else { return Ok(None) };
    let mut out = file.to_vec();
    for ((place, new), old) in places.into_iter().zip(new).zip(&palettes) {
        let entry = set.palettes.0 + place * 12;
        let (format, from) = (u32::from(set.b.u8(entry + 1)?), set.b.at(entry + 4)?);
        for (n, ([r, g, b], old)) in new.into_iter().zip(&old.colours[0]).enumerate() {
            let colour = [r, g, b, old[3]];
            if format == 3 {
                out[from + n * 4..][..4].copy_from_slice(&colour);
            } else {
                out[from + n * 2..][..2].copy_from_slice(&narrowed(colour, format).to_le_bytes());
            }
        }
    }
    Ok(Some(out))
}

impl Set<'_> {
    fn texture(&self, index: usize) -> Result<usize, Error> {
        if index >= self.textures.1 {
            return Err(Error::damaged(format!("no picture {index}")));
        }
        Ok(self.textures.0 + index * 0x98)
    }

    fn palette(&self, index: usize) -> Result<Vec<[u8; 4]>, Error> {
        if index >= self.palettes.1 {
            return Err(Error::damaged(format!("no palette {index}")));
        }
        let entry = self.palettes.0 + index * 12;
        let (format, count) = (self.b.u8(entry + 1)?, usize::from(self.b.u16(entry + 2)?));
        let from = self.b.at(entry + 4)?;
        if format == 3 {
            let bytes = self.b.slice(from, count * 4)?;
            Ok(bytes.chunks_exact(4).map(|c| [c[0], c[1], c[2], c[3]]).collect())
        } else {
            let bytes = self.b.slice(from, count * 2)?;
            Ok(bytes.chunks_exact(2).map(|c| expand(u16::from_le_bytes([c[0], c[1]]), u32::from(format))).collect())
        }
    }
}

/// The GE's 16-bit colours: 5-6-5, 5-5-5-1, 4-4-4-4, red in the low bits.
pub fn expand(c: u16, format: u32) -> [u8; 4] {
    let part = |shift: u32, bits: u32| {
        let top = (1u32 << bits) - 1;
        ((u32::from(c) >> shift & top) * 255 / top) as u8
    };
    match format {
        0 => [part(0, 5), part(5, 6), part(11, 5), 255],
        1 => [part(0, 5), part(5, 5), part(10, 5), part(15, 1)],
        _ => [part(0, 4), part(4, 4), part(8, 4), part(12, 4)],
    }
}

/// The other way round, to the nearest.
fn narrowed(c: [u8; 4], format: u32) -> u16 {
    let part = |i: usize, shift: u32, bits: u32| {
        let top = (1u32 << bits) - 1;
        (((u32::from(c[i]) * top + 127) / 255) << shift) as u16
    };
    match format {
        0 => part(0, 0, 5) | part(1, 5, 6) | part(2, 11, 5),
        1 => part(0, 0, 5) | part(1, 5, 5) | part(2, 10, 5) | part(3, 15, 1),
        _ => part(0, 0, 4) | part(1, 4, 4) | part(2, 8, 4) | part(3, 12, 4),
    }
}

/// One dot of a block of 4 x 4: 4 bytes of indexes, two colours with red on top, then the alpha.
fn dxt(block: &[u8], x: usize, y: usize, format: u32) -> [u8; 4] {
    let pair = |at: usize| u16::from_le_bytes([block[at], block[at + 1]]);
    let (first, second) = (pair(4), pair(6));
    let rgb = |c: u16| [c >> 8 & 0xF8, c >> 3 & 0xFC, c << 3 & 0xF8];
    let (a, b) = (rgb(first), rgb(second));
    let mix = |p: u16, q: u16| [0, 1, 2].map(|i| ((a[i] * p + b[i] * q) / (p + q)) as u8);
    let mut alpha = 255;
    let [red, green, blue] = match (block[y] >> (2 * x) & 3, first > second) {
        (0, _) => mix(1, 0),
        (1, _) => mix(0, 1),
        (2, true) => mix(2, 1),
        (_, true) => mix(1, 2),
        (2, false) => mix(1, 1),
        _ => {
            alpha = 0;
            [0; 3]
        }
    };
    if format == 9 {
        alpha = (pair(8 + 2 * y) >> (4 * x) & 15) as u8 * 17;
    } else if format == 10 {
        let bits = u64::from(pair(12)) << 32 | u64::from(pair(10)) << 16 | u64::from(pair(8));
        let (p, q, step) = (u32::from(block[14]), u32::from(block[15]), (bits >> (3 * (4 * y + x)) & 7) as u32);
        alpha = match (step, p > q) {
            (0, _) => p,
            (1, _) => q,
            (n, true) => (p * (8 - n) + q * (n - 1)) / 7,
            (6, _) => 0,
            (7, _) => 255,
            (n, _) => (p * (6 - n) + q * (n - 1)) / 5,
        } as u8;
    }
    [red, green, blue, alpha]
}
