//! The game's model file `3LDM` (version 2): what one node of it draws.
//!
//! Layout and evidence: `docs/obsidian/20 - Format Proofs.md`. In short: a node is a small program that
//! sets matrices and picks shapes; a shape is a list of commands of the PSP's graphics chip (GE) with
//! places where the loader puts addresses. Both are run here as the game runs them, except that
//! triangles are collected instead of drawn.

use std::collections::{BTreeMap, HashSet};

use crate::Error;
use crate::bytes::Bytes;

/// No car of the game comes near these; past them a file is damaged or hostile.
const MAX_STEPS: usize = 4096;
/// Metres.
const MAX_SIZE: f32 = 100.0;
const MAX_VERTICES: usize = 400_000;
const MAX_COMMANDS: usize = 4_000_000;

#[derive(Clone, Copy)]
pub struct Model<'a> {
    pub bytes: Bytes<'a>,
    nodes: (usize, usize),
    shapes: (usize, usize),
    /// Offset of the pictures (`3SXT`); an interior has none and uses the body's.
    pub pictures: Option<usize>,
    /// Offset, materials for each colour, colours.
    materials: (usize, usize, usize),
}

/// What the light does on a surface, straight from the GE's material commands.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Shine {
    /// Colour in the light, 0 to 1 as stored (sRGB).
    pub diffuse: [f32; 3],
    /// Light of its own, light from everywhere and the highlight: grey on the game's cars, but for a few in a thousand.
    pub glow: f32,
    pub ambient: f32,
    pub highlight: f32,
    /// The exponent of the highlight.
    pub power: f32,
}

/// How a surface covers what is behind it.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)]
pub enum Cover {
    Solid,
    /// Holes where the picture's alpha is 0.
    Cutout,
    Blend,
    /// Blended, and the chip takes the alpha twice (0x80 is solid).
    Blend2,
    /// Adds light, does not hide.
    Add,
    /// Of glass whose picture also has the paint around it: only that paint, and only the glass.
    Frame,
    Pane,
    /// Black, of no picture.
    Dark,
    /// Of a lamp that is on.
    Glow,
}

/// Triangles that look alike are drawn together.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)]
pub struct Surface {
    pub picture: Option<u16>,
    pub material: Option<u16>,
    pub cover: Cover,
    pub double_sided: bool,
    /// The game draws the reflections of the surroundings over it.
    pub reflects: bool,
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Vertex {
    pub position: [f32; 3],
    pub normal: Option<[f32; 3]>,
    pub uv: Option<[f32; 2]>,
    pub colour: Option<[u8; 4]>,
}

pub struct Strip {
    pub surface: Surface,
    pub vertices: Vec<Vertex>,
}

/// Rows of a 3x4 matrix.
type Matrix = [[f32; 4]; 3];
const IDENTITY: Matrix = [[1.0, 0.0, 0.0, 0.0], [0.0, 1.0, 0.0, 0.0], [0.0, 0.0, 1.0, 0.0]];

fn multiply(a: &Matrix, b: &Matrix) -> Matrix {
    std::array::from_fn(|r| {
        std::array::from_fn(|c| (0..3).map(|k| a[r][k] * b[k][c]).sum::<f32>() + if c == 3 { a[r][3] } else { 0.0 })
    })
}

fn moved(t: [f32; 3], s: [f32; 3]) -> Matrix {
    [[s[0], 0.0, 0.0, t[0]], [0.0, s[1], 0.0, t[1]], [0.0, 0.0, s[2], t[2]]]
}

/// What the node's program and the shapes leave behind for the next shape.
#[derive(Clone, Copy)]
struct State {
    blend_mode: u32,
    cull: bool,
    alpha_test: bool,
}

struct Drawing<'a> {
    model: &'a Model<'a>,
    strips: Vec<Strip>,
    /// Where the reflection pass draws, as bits of the finished positions.
    mirrored: HashSet<[u32; 3]>,
    vertices: usize,
    commands: usize,
}

impl<'a> Model<'a> {
    pub fn new(file: &'a [u8]) -> Result<Self, Error> {
        let b = Bytes(file);
        if !file.starts_with(b"3LDM") || b.u32(12)? != 2 {
            return Err(Error::new("E_PSP_NOT_A_MODEL", "This is not a car of Gran Turismo PSP."));
        }
        if b.at(4)? != file.len() || b.u32(8)? != 0 {
            return Err(Error::damaged("the size in the header is not the file's"));
        }
        let nodes = (b.at(0x30)?, usize::from(b.u16(0x10)?));
        let shapes = (b.at(0xA8)?, usize::from(b.u16(0x14)?));
        b.slice(nodes.0, nodes.1 * 0x30)?;
        b.slice(shapes.0, shapes.1 * 0x20)?;
        let pictures = Some(b.at(0x48)?).filter(|&at| at != 0);
        let table = b.at(0x84)?;
        let materials = (b.at(table)?, usize::from(b.u16(table + 4)?), usize::from(b.u16(table + 6)?));
        b.slice(materials.0, materials.1 * materials.2 * 0x1C)?;
        Ok(Self { bytes: b, nodes, shapes, pictures, materials })
    }

    /// Colours the materials come in.
    pub fn colours(&self) -> usize {
        self.materials.2
    }

    pub fn shine(&self, material: u16, colour: usize) -> Result<Shine, Error> {
        let (at, each, colours) = self.materials;
        if usize::from(material) >= each || colours == 0 {
            return Err(Error::damaged(format!("no material {material}")));
        }
        // The game takes the last colour when there are fewer than the car has.
        let row = at + (colour.min(colours - 1) * each + usize::from(material)) * 0x1C;
        let rgb = |at: usize| -> Result<[f32; 3], Error> {
            let c = self.bytes.slice(at, 3)?;
            Ok([c[0], c[1], c[2]].map(|v| f32::from(v) / 255.0))
        };
        let power = f32::from_bits((self.bytes.u32(row + 20)? & 0x00FF_FFFF) << 8);
        let grey = |at| Ok(rgb(at)?.iter().sum::<f32>() / 3.0);
        Ok(Shine { glow: grey(row)?, ambient: grey(row + 4)?, diffuse: rgb(row + 12)?, highlight: grey(row + 16)?, power: if power.is_finite() { power.clamp(1.0, 128.0) } else { 1.0 } })
    }

    /// The triangles node `index` draws. `braking`: with the brake lights on.
    pub fn draw(&self, index: usize, braking: bool) -> Result<Vec<Strip>, Error> {
        let mut out = Drawing { model: self, strips: Vec::new(), mirrored: HashSet::new(), vertices: 0, commands: 0 };
        self.run(index, usize::from(braking), &mut out)?;
        for strip in &mut out.strips {
            strip.surface.reflects = strip.vertices.iter().all(|v| out.mirrored.contains(&v.position.map(f32::to_bits)));
        }
        Ok(out.strips)
    }

    /// The node's program (the game's interpreter is `0x0043e6a0`).
    fn run(&self, index: usize, braking: usize, out: &mut Drawing<'_>) -> Result<(), Error> {
        let b = self.bytes;
        if index >= self.nodes.1 {
            return Err(Error::damaged(format!("no node {index}")));
        }
        let mut pc = b.at(self.nodes.0 + index * 0x30 + 0x18)?;
        if pc == 0 {
            return Ok(());
        }
        let mut matrix = IDENTITY;
        let mut stack = Vec::new();
        let mut state = State { blend_mode: 0x76, cull: true, alpha_test: true };
        for _ in 0..MAX_STEPS {
            let op = b.u8(pc)?;
            let arg = pc + 1;
            let next = |size: usize| pc + 1 + size;
            // A table of 16-bit jumps, each counted from its own end.
            let jump = |table: usize| -> Result<usize, Error> {
                (table + 2)
                    .checked_add_signed(isize::from(b.i16(table)?))
                    .ok_or_else(|| Error::damaged("a jump leaves the file"))
            };
            pc = match op {
                0x00 => return Ok(()),
                0x03 => {
                    self.shape(usize::from(b.u8(arg)?), &matrix, &mut state, out)?;
                    next(1)
                }
                0x04 | 0x3C => {
                    self.shape(usize::from(b.u16(arg)?), &matrix, &mut state, out)?;
                    next(if op == 0x04 { 2 } else { 4 })
                }
                // Choose by a state of the car: 0 is braking, every other one is at rest.
                0x05 | 0x36 => {
                    let (id, count) = (b.u16(arg)?, usize::from(b.u8(arg + 2)?));
                    let choice = if op == 0x05 && id == 0 { braking } else { 0 };
                    if choice < count { jump(arg + 3 + 2 * choice)? } else { arg + 3 + 2 * count }
                }
                // Skip the part when its box is out of sight: it never is here.
                0x0B => next(1) + usize::from(b.u8(arg)?) * 12 + 2,
                // Choose by distance: the first is the nearest.
                0x08 => jump(arg + 17)?,
                0x09 => next(1) + usize::from(b.u8(arg)?),
                0x0A => next(2)
                    .checked_add_signed(isize::from(b.i16(arg)?))
                    .ok_or_else(|| Error::damaged("a jump leaves the file"))?,
                0x0E | 0x3E => {
                    if stack.len() >= 64 {
                        return Err(Error::damaged("too many matrices"));
                    }
                    stack.push(matrix);
                    next(if op == 0x0E { 0 } else { 2 })
                }
                0x0F => {
                    matrix = stack.pop().ok_or_else(|| Error::damaged("a matrix too few"))?;
                    next(0)
                }
                0x10 | 0x11 => {
                    // Columns of a 4x4 matrix.
                    let m: [f32; 16] = b.floats(arg)?;
                    let own = std::array::from_fn(|r| std::array::from_fn(|c| m[c * 4 + r]));
                    matrix = if op == 0x10 { own } else { multiply(&matrix, &own) };
                    next(64)
                }
                0x12 => {
                    matrix = multiply(&matrix, &moved(b.floats(arg)?, [1.0; 3]));
                    next(12)
                }
                0x13 => {
                    matrix = multiply(&matrix, &moved([0.0; 3], b.floats(arg)?));
                    next(12)
                }
                0x44 => {
                    matrix = multiply(&matrix, &moved(b.floats(arg)?, b.floats(arg + 12)?));
                    next(24)
                }
                0x26 => {
                    state.cull = true;
                    next(0)
                }
                0x27 => {
                    state.cull = false;
                    next(0)
                }
                0x41 => {
                    state.blend_mode = u32::from(b.u8(arg)?);
                    next(2)
                }
                // Colours, moving parts and settings of the chip that a plain model has no use for.
                0x18 | 0x19 | 0x1B | 0x1C | 0x23 | 0x24 | 0x28..=0x2A | 0x2C | 0x3D => next(0),
                0x06 | 0x0D | 0x1A | 0x22 | 0x45 => next(1),
                0x02 | 0x07 | 0x1D | 0x2D..=0x2F | 0x31..=0x35 | 0x3B => next(2),
                0x48 => next(3),
                0x15..=0x17 | 0x2B | 0x42 | 0x43 => next(4),
                0x25 | 0x39 | 0x3A => next(8),
                0x14 | 0x37 | 0x38 => next(16),
                _ => return Err(Error::damaged(format!("unknown step {op:#04x} at {pc:#x}"))),
            };
        }
        Err(Error::damaged("a node's program does not end"))
    }

    /// Runs one list of the graphics chip.
    fn shape(&self, index: usize, matrix: &Matrix, state: &mut State, out: &mut Drawing<'_>) -> Result<(), Error> {
        let b = self.bytes;
        if index >= self.shapes.1 {
            return Err(Error::damaged(format!("no shape {index}")));
        }
        let shape = self.shapes.0 + index * 0x20;
        let (list, fixes, size) = (b.at(shape)?, b.at(shape + 4)?, b.at(shape + 8)?);
        let count = usize::from(b.u16(shape + 12)?);
        b.slice(list, size)?;
        b.slice(fixes, count * 8)?;
        out.commands += size / 4 + count;
        if out.commands > MAX_COMMANDS {
            return Err(Error::damaged("too much to draw"));
        }
        // Where the loader writes addresses: {offset in the list << 8 | kind, value}.
        let mut fixed = BTreeMap::new();
        for i in 0..count {
            let what = b.u32(fixes + 8 * i)?;
            fixed.insert((what >> 8) as usize, (what & 0xFF, b.at(fixes + 8 * i + 4)?));
        }

        let mut layout = Layout::default();
        let mut vertices = None;
        let (mut material, mut picture) = (None, None);
        let (mut lit, mut textured, mut blend) = (false, false, false);
        let (mut mirror, mut own_colour) = (false, false);
        let mut at = 0;
        while at + 4 <= size {
            if let Some(&(kind, value)) = fixed.get(&at) {
                match kind {
                    0 => vertices = Some(list + value),
                    1 => material = Some(value),
                    2 => picture = Some(value),
                    _ => {} // Lights on or off.
                }
                at += 8;
                continue;
            }
            let word = b.u32(list + at)?;
            at += 4;
            let (command, data) = (word >> 24, word & 0x00FF_FFFF);
            match command {
                0x04 => {
                    let (primitive, count) = (data >> 16 & 7, (data & 0xFFFF) as usize);
                    let from = vertices.ok_or_else(|| Error::damaged("triangles without points"))?;
                    out.vertices += count;
                    if out.vertices > MAX_VERTICES {
                        return Err(Error::damaged("too many triangles"));
                    }
                    let bytes = b.slice(from, count * layout.stride)?;
                    vertices = Some(from + bytes.len());
                    if primitive != 4 || layout.stride == 0 {
                        return Err(Error::damaged("triangles of an unknown kind"));
                    }
                    let read = bytes.chunks_exact(layout.stride).map(|point| layout.vertex(point, matrix));
                    if mirror {
                        for vertex in read {
                            out.mirrored.insert(vertex?.position.map(f32::to_bits));
                        }
                        continue;
                    }
                    let uv = picture.filter(|_| textured && layout.uv != 0).map(|i| out.model.placement(i)).transpose()?;
                    let cover = match (blend, state.blend_mode & 0xFF) {
                        (false, _) if state.alpha_test => Cover::Cutout,
                        (false, _) => Cover::Solid,
                        // The second factor: 1 - alpha hides what is behind, a constant adds to it.
                        (true, 0x76) => Cover::Blend2,
                        (true, 0x32) => Cover::Blend,
                        (true, _) => Cover::Add,
                    };
                    let surface = Surface {
                        picture: uv.map(|_| narrow(picture)).transpose()?.flatten(),
                        material: if lit && !own_colour { narrow(material)? } else { None },
                        cover,
                        double_sided: !state.cull,
                        reflects: false,
                    };
                    let vertices = read
                        .map(|vertex| {
                            let mut vertex = vertex?;
                            vertex.uv = match (vertex.uv, uv) {
                                (Some([u, v]), Some([su, sv, ou, ov])) => {
                                    Some([u * su + ou, v * sv + ov]).filter(|uv| uv.iter().all(|v| v.is_finite()))
                                }
                                _ => None,
                            };
                            Ok(vertex)
                        })
                        .collect::<Result<Vec<_>, Error>>()?;
                    out.strips.push(Strip { surface, vertices });
                }
                0x0B => break,
                0x12 => layout = Layout::new(data)?,
                0x17 => lit = data & 1 != 0,
                0x1D => state.cull = data & 1 != 0,
                0x1E => textured = data & 1 != 0,
                0x21 => blend = data & 1 != 0,
                0x22 => state.alpha_test = data & 1 != 0,
                0x53 => own_colour = data & 7 != 0,
                0xC0 => mirror = data & 3 == 2,
                0xDF => state.blend_mode = data,
                _ => {}
            }
        }
        Ok(())
    }
}

fn narrow(index: Option<usize>) -> Result<Option<u16>, Error> {
    index.map(|i| u16::try_from(i).map_err(|_| Error::damaged("an index too large"))).transpose()
}

/// How the points of a list are stored, from the GE's vertex type.
#[derive(Default)]
struct Layout {
    uv: u32,
    colour: u32,
    normal: u32,
    position: u32,
    uv_at: usize,
    colour_at: usize,
    normal_at: usize,
    position_at: usize,
    stride: usize,
}

impl Layout {
    fn new(kind: u32) -> Result<Self, Error> {
        let field = |shift: u32, mask: u32| kind >> shift & mask;
        // Weights, an index and flat screen points do not occur in cars.
        if field(9, 3) != 0 || field(11, 3) != 0 || field(23, 1) != 0 || field(7, 3) == 0 || matches!(field(2, 7), 1..=3) {
            return Err(Error::damaged(format!("points of an unknown kind {kind:#x}")));
        }
        let mut layout = Self { uv: field(0, 3), colour: field(2, 7), normal: field(5, 3), position: field(7, 3), ..Self::default() };
        let (mut end, mut widest) = (0usize, 1usize);
        let mut place = |unit: usize, count: usize| {
            widest = widest.max(unit);
            let at = end.next_multiple_of(unit);
            end = at + unit * count;
            at
        };
        let unit = |kind: u32| [1, 1, 2, 4][kind as usize];
        layout.uv_at = place(unit(layout.uv), if layout.uv == 0 { 0 } else { 2 });
        let colour = [1, 1, 1, 1, 2, 2, 2, 4][layout.colour as usize];
        layout.colour_at = place(colour, usize::from(layout.colour != 0));
        layout.normal_at = place(unit(layout.normal), if layout.normal == 0 { 0 } else { 3 });
        layout.position_at = place(unit(layout.position), 3);
        let one = end.next_multiple_of(widest);
        // Shapes that move hold each point several times; the first is the one at rest.
        layout.stride = one * (field(18, 7) as usize + 1);
        Ok(layout)
    }

    fn vertex(&self, point: &[u8], matrix: &Matrix) -> Result<Vertex, Error> {
        let b = Bytes(point);
        let three = |kind: u32, at: usize| -> Result<[f32; 3], Error> {
            match kind {
                1 => Ok(std::array::from_fn(|i| f32::from(point[at + i] as i8) / 128.0)),
                2 => Ok([b.i16(at)?, b.i16(at + 2)?, b.i16(at + 4)?].map(|v| f32::from(v) / 32768.0)),
                _ => b.floats(at),
            }
        };
        let p = three(self.position, self.position_at)?;
        let position = std::array::from_fn(|r| matrix[r][0] * p[0] + matrix[r][1] * p[1] + matrix[r][2] * p[2] + matrix[r][3]);
        if !position.iter().all(|v: &f32| v.abs() < MAX_SIZE) {
            return Err(Error::damaged("a point far outside the car"));
        }
        let normal = if self.normal == 0 {
            None
        } else {
            // The chip turns a normal by the same matrix as a point, though that stretches the car along its axes. What
            // the light does on the game's cars comes from there.
            let n = three(self.normal, self.normal_at)?;
            Some(unit(std::array::from_fn(|r| (0..3).map(|c| matrix[r][c] * n[c]).sum())))
        };
        let uv = match self.uv {
            0 => None,
            1 => Some([point[self.uv_at], point[self.uv_at + 1]].map(|v| f32::from(v) / 128.0)),
            2 => Some([b.u16(self.uv_at)?, b.u16(self.uv_at + 2)?].map(|v| f32::from(v) / 32768.0)),
            _ => Some(b.floats(self.uv_at)?),
        };
        let colour = match self.colour {
            0 => None,
            7 => Some(b.u32(self.colour_at)?.to_le_bytes()),
            kind => Some(crate::picture::expand(b.u16(self.colour_at)?, kind - 4)),
        };
        Ok(Vertex { position, normal, uv, colour })
    }
}

pub fn unit(v: [f32; 3]) -> [f32; 3] {
    let length = v.iter().map(|x| x * x).sum::<f32>().sqrt();
    if length > 1e-12 && length.is_finite() { v.map(|x| x / length) } else { [0.0, 1.0, 0.0] }
}
