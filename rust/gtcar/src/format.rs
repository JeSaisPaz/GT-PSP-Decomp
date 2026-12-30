//! The bytes of docs/gtcar-v1.md. `runtime/mod/gtcar.cpp` checks the same, in the same order.
use std::borrow::Cow;
use std::sync::Arc;

use crate::mesh::completed;
use crate::*;

const CAR: &[u8; 8] = b"gtcar\0\0\0";
const DESIGN: &[u8; 8] = b"gtpaint\0";
const VERSION: u32 = 1;
const HEADER: usize = 32;
const ENTRY: usize = 24;
const NONE: u32 = u32::MAX;
/// Name, size of a record, least and most records.
type Section = (&'static [u8; 4], usize, usize, usize);
const CAR_SECTIONS: [Section; 9] = [
    (b"PART", 68, 5, MAX_PARTS),
    (b"MESH", 20, 5, MAX_MESHES),
    (b"MATL", 56, 1, MAX_MATERIALS),
    (b"PICT", 24, 0, MAX_PICTURES),
    (b"COLR", 100, 1, MAX_COLOURS),
    (b"EYE ", 24, 0, 1),
    (b"VERT", 48, 1, MAX_VERTICES),
    (b"INDX", 4, 3, MAX_TRIANGLES * 3),
    (b"BLCK", 16, 0, MAX_FILE_BYTES / 16),
];
const DESIGN_SECTIONS: [Section; 3] = [
    (b"DSGN", 4, 1, MAX_MATERIALS),
    (b"PICT", 24, 1, MAX_PICTURES),
    (b"BLCK", 16, 1, MAX_FILE_BYTES / 16),
];

fn refuse<T>(why: impl Into<String>) -> Result<T, Error> {
    Err(Error(why.into()))
}

/// `Ok` when it holds, else the reason.
fn rule(holds: bool, why: impl FnOnce() -> String) -> Result<(), Error> {
    if holds { Ok(()) } else { Err(Error(why())) }
}

// Reading. A `Records` is only made by `sections`, so every place below its count lies inside the file.

#[derive(Clone, Copy)]
struct Records<'a> {
    bytes: &'a [u8],
    size: usize,
}

impl<'a> Records<'a> {
    fn len(self) -> usize {
        self.bytes.len() / self.size
    }
    fn iter(self) -> impl Iterator<Item = Record<'a>> + Clone {
        self.bytes.chunks_exact(self.size).map(Record)
    }
    fn range(self, first: u32, count: u32) -> Records<'a> {
        Records { bytes: &self.bytes[first as usize * self.size..][..count as usize * self.size], ..self }
    }
}

#[derive(Clone, Copy)]
struct Record<'a>(&'a [u8]);

impl Record<'_> {
    fn u32(self, at: usize) -> u32 {
        u32::from_le_bytes(self.0[at..at + 4].try_into().unwrap())
    }
    fn u64(self, at: usize) -> u64 {
        u64::from_le_bytes(self.0[at..at + 8].try_into().unwrap())
    }
    fn f32s<const N: usize>(self, at: usize) -> [f32; N] {
        std::array::from_fn(|i| f32::from_bits(self.u32(at + 4 * i)))
    }
    fn f32(self, at: usize) -> f32 {
        f32::from_bits(self.u32(at))
    }
}

fn sections<'a, const N: usize>(
    file: &'a [u8],
    magic: &[u8; 8],
    wanted: &[Section; N],
) -> Result<[Records<'a>; N], Error> {
    rule(file.len() >= 8 && file[..8] == *magic, || {
        format!("this is no {} file", if magic == CAR { "car" } else { "paint design" })
    })?;
    let head = Record(file);
    let start = HEADER + N * ENTRY;
    rule(file.len() >= start, || "the file is cut short".into())?;
    rule(head.u32(8) == VERSION, || {
        format!("its format has version {}, this program knows version {VERSION}; is GT Beyond up to date?", head.u32(8))
    })?;
    rule(file.len() <= MAX_FILE_BYTES, || format!("the file is larger than {} MiB", MAX_FILE_BYTES >> 20))?;
    rule(head.u64(16) == file.len() as u64, || {
        format!("the file is cut short or has something added: it has {} bytes and says {}", file.len(), head.u64(16))
    })?;
    rule(head.u32(12) == crc32fast::hash(&file[16..]), || "the file is damaged: its checksum is wrong".into())?;
    rule(head.u32(24) as usize == N && head.u32(28) == 0, || "it has sections this program does not know".into())?;
    let mut end = start;
    let mut found = [Records { bytes: &[], size: 1 }; N];
    for (i, &(name, size, least, most)) in wanted.iter().enumerate() {
        let entry = Record(&file[HEADER + i * ENTRY..][..ENTRY]);
        let shown = String::from_utf8_lossy(name);
        rule(entry.0[..4] == *name, || format!("section {shown} is not where it belongs"))?;
        let count = entry.u32(4) as usize;
        rule((least..=most).contains(&count), || {
            format!("section {shown} has {count} entries; {least} to {most} are allowed")
        })?;
        let before = end;
        let from = end.next_multiple_of(16);
        // Both fit: `end` is at most 64 MiB, `count * size` was bounded just now.
        end = from + count * size;
        rule(entry.u64(8) == from as u64 && entry.u64(16) == (count * size) as u64, || {
            format!("section {shown} is not where it belongs")
        })?;
        rule(end <= file.len(), || format!("section {shown} is longer than the file"))?;
        rule(file[before..from].iter().all(|&b| b == 0), || format!("there is something before section {shown}"))?;
        found[i] = Records { bytes: &file[from..end], size };
    }
    rule(end == file.len(), || "there is something behind the last section".into())?;
    Ok(found)
}

fn within(values: &[f32], least: f32, most: f32) -> bool {
    values.iter().all(|v| (least..=most).contains(v))
}

fn unit(v: [f32; 3]) -> bool {
    (0.9801..=1.0201).contains(&(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]))
}

/// Whether a car file is whole and keeps every rule of the format. Copies nothing.
pub fn check(file: &[u8]) -> Result<(), Error> {
    checked(file).map(drop)
}

/// Whether a car file or a paint design's, which is checked, has what the readers before [`SINCE`] refuse: paint with holes,
/// materials lit as the game lights its own, and one picture for several materials of a design.
pub fn is_newer(file: &[u8]) -> Result<bool, Error> {
    if file.starts_with(DESIGN) {
        let [materials, pictures, _] = checked_design(file)?;
        return Ok(materials.len() != pictures.len());
    }
    let [_, _, materials, ..] = checked(file)?;
    Ok(materials.iter().any(|m| m.u32(4) & 4 != 0 || (m.u32(4) & 2 != 0 && m.u32(0) == MaterialKind::Paint as u32)))
}

/// Checks a car file and gives the numbers of its colours that have a paint design ([`design_file`]).
pub fn designs(file: &[u8]) -> Result<Vec<usize>, Error> {
    let [_, _, _, _, colours, ..] = checked(file)?;
    Ok(colours.iter().enumerate().filter(|(_, c)| c.u32(96) != 0).map(|(n, _)| n).collect())
}

fn checked(file: &[u8]) -> Result<[Records<'_>; 9], Error> {
    let all = sections(file, CAR, &CAR_SECTIONS)?;
    let [parts, meshes, materials, pictures, colours, eye, vertices, indices, blocks] = all;

    let mut kinds = [0usize; 16];
    let mut next = 0;
    for (n, part) in parts.iter().enumerate() {
        let (kind, levels) = (part.u32(0), part.u32(4));
        rule(kind < 16, || format!("part {n} is of a kind this program does not know"))?;
        kinds[kind as usize] += 1;
        rule((1..=if kind >= 12 { 1 } else { MAX_LEVELS as u32 }).contains(&levels), || {
            format!("part {n} has {levels} levels of detail; 1 to 4 are allowed, 1 in the interior")
        })?;
        rule(part.u32(8) as usize == next, || format!("part {n} does not begin where the one before ends"))?;
        for level in 0..MAX_LEVELS {
            let count = part.u32(12 + 4 * level) as usize;
            rule((count > 0) == (level < levels as usize) && count <= meshes.len() - next, || {
                format!("level {level} of part {n} has {count} meshes, which cannot be")
            })?;
            next += count;
        }
        rule(within(&part.f32s::<3>(28), -MAX_REACH, MAX_REACH), || {
            format!("the pivot of part {n} is no number or more than {MAX_REACH} m away")
        })?;
        if kind >= 13 {
            let values = part.f32s::<2>(60);
            rule(unit(part.f32s(40)), || format!("part {n} (steering wheel or needle) needs an axis of length 1"))?;
            rule(within(&part.f32s::<2>(52), -100.0, 100.0), || format!("the angles of part {n} are no angles"))?;
            rule(within(&values, -100_000.0, 100_000.0) && values[0] < values[1], || {
                format!("the values of part {n} must be two numbers, the smaller one first")
            })?;
        } else {
            rule(part.0[40..].iter().all(|&b| b == 0), || {
                format!("part {n} turns, but only a steering wheel and needles do")
            })?;
        }
    }
    rule(next == meshes.len(), || "there are meshes that belong to no part".into())?;
    rule(kinds[0] > 0, || "the car has no body".into())?;
    rule(kinds[1..5] == [1; 4], || "the car needs exactly one of each of the four wheels".into())?;
    rule(kinds[13..].iter().all(|&n| n <= 1), || {
        "the car has more than one steering wheel or needle of one kind".into()
    })?;

    let (mut vertex, mut index) = (0, 0);
    for (n, mesh) in meshes.iter().enumerate() {
        rule((mesh.u32(0) as usize) < materials.len(), || format!("mesh {n} has a material that is not there"))?;
        let (count, corners) = (mesh.u32(8), mesh.u32(16));
        rule(mesh.u32(4) as usize == vertex && mesh.u32(12) as usize == index, || {
            format!("mesh {n} does not begin where the one before ends")
        })?;
        rule(count > 0 && count as usize <= vertices.len() - vertex, || {
            format!("mesh {n} has {count} vertices, which cannot be")
        })?;
        rule(corners > 0 && corners % 3 == 0 && corners as usize <= indices.len() - index, || {
            format!("mesh {n} has {corners} corners, which cannot be")
        })?;
        let used = indices.range(index as u32, corners);
        rule(used.iter().all(|i| i.u32(0) < count), || format!("a triangle of mesh {n} has a vertex that is not there"))?;
        vertex += count as usize;
        index += corners as usize;
    }
    rule(vertex == vertices.len() && index == indices.len(), || {
        "there are vertices or triangles that belong to no mesh".into()
    })?;
    for (n, v) in vertices.iter().enumerate() {
        rule(within(&v.f32s::<3>(0), -MAX_REACH, MAX_REACH), || {
            format!("vertex {n} is no number or more than {MAX_REACH} m away; is the car's size right?")
        })?;
        rule(unit(v.f32s(12)) && unit(v.f32s(24)) && v.f32(36).abs() == 1.0, || {
            format!("the normal or tangent of vertex {n} has not length 1")
        })?;
        rule(within(&v.f32s::<2>(40), -10_000.0, 10_000.0), || {
            format!("vertex {n} has no usable place in its picture")
        })?;
    }

    let format = |n: u32| if n == NONE { None } else { pictures.iter().nth(n as usize).map(|p| p.u32(0)) };
    for (n, m) in materials.iter().enumerate() {
        let (kind, flags) = (m.u32(0), m.u32(4));
        rule(kind < 7 && flags < 8, || format!("material {n} is of a kind this program does not know"))?;
        rule(flags & 2 == 0 || kind != 3, || format!("material {n}: glass cannot be cut out"))?;
        rule(within(&m.f32s::<4>(8), 0.0, 1.0) && within(&m.f32s::<2>(36), 0.0, 1.0), || {
            format!("material {n}: colour, roughness and metal go from 0 to 1")
        })?;
        rule(within(&m.f32s::<3>(24), 0.0, 100.0), || format!("material {n}: glow goes from 0 to 100"))?;
        for (at, wanted) in [(44, 0), (48, 1), (52, 1)] {
            rule(m.u32(at) == NONE || format(m.u32(at)) == Some(wanted), || {
                format!("material {n} has a picture that is not there or not of the right format")
            })?;
        }
    }
    check_pictures(pictures, blocks)?;

    for (n, c) in colours.iter().enumerate() {
        rule(name(c).is_some(), || format!("colour {n} has no usable name"))?;
        rule(within(&c.f32s::<8>(64), 0.0, 1.0), || format!("colour {n}: every number goes from 0 to 1"))?;
        rule(c.u32(96) < 2, || format!("colour {n} has something this program does not know"))?;
    }
    for eye in eye.iter() {
        let direction = eye.f32s(12);
        rule(within(&eye.f32s::<3>(0), -MAX_REACH, MAX_REACH) && unit(direction) && within(&direction[1..2], -0.99, 0.99), || {
            "the driver's eye needs a place in the car and a direction of length 1 that is not straight up or down".into()
        })?;
    }
    Ok(all)
}

fn check_pictures(pictures: Records<'_>, blocks: Records<'_>) -> Result<(), Error> {
    let mut next = 0;
    for (n, p) in pictures.iter().enumerate() {
        let (width, height, count) = (p.u32(4), p.u32(8), p.u32(20) as usize);
        rule(p.u32(0) < 2, || format!("picture {n} is of a format this program does not know"))?;
        rule((1..=MAX_PICTURE_SIDE).contains(&width) && (1..=MAX_PICTURE_SIDE).contains(&height), || {
            format!("picture {n} is {width} x {height}; 1 to {MAX_PICTURE_SIDE} pixels are allowed for each side")
        })?;
        rule(p.u32(12) as usize == sizes(width, height).count() && count == block_count(width, height), || {
            format!("picture {n} does not have all its smaller sizes")
        })?;
        rule(p.u32(16) as usize == next && count <= blocks.len() - next, || {
            format!("picture {n} does not begin where the one before ends")
        })?;
        next += count;
    }
    rule(next == blocks.len(), || "there is picture data that belongs to no picture".into())
}

fn name(colour: Record<'_>) -> Option<&str> {
    let field = &colour.0[..64];
    let end = field.iter().position(|&b| b == 0).filter(|&n| n > 0)?;
    let name = std::str::from_utf8(&field[..end]).ok()?;
    (field[end..].iter().all(|&b| b == 0) && !name.chars().any(char::is_control)).then_some(name)
}

/// Every size of a picture, down to 1x1.
pub(crate) fn sizes(width: u32, height: u32) -> impl Iterator<Item = (u32, u32)> {
    (0..32 - width.max(height).leading_zeros()).map(move |n| ((width >> n).max(1), (height >> n).max(1)))
}

pub(crate) fn block_count(width: u32, height: u32) -> usize {
    sizes(width, height).map(|(w, h)| w.div_ceil(4) as usize * h.div_ceil(4) as usize).sum()
}

/// Reads a car file, after [`check`].
pub fn read(file: &[u8]) -> Result<Car, Error> {
    let [parts, meshes, materials, pictures, colours, eye, vertices, indices, blocks] = checked(file)?;
    let mesh = |m: Record<'_>| Mesh {
        material: m.u32(0),
        vertices: vertices
            .range(m.u32(4), m.u32(8))
            .iter()
            .map(|v| Vertex { position: v.f32s(0), normal: v.f32s(12), tangent: v.f32s(24), uv: v.f32s(40) })
            .collect(),
        indices: indices.range(m.u32(12), m.u32(16)).iter().map(|i| i.u32(0)).collect(),
    };
    let picture = |n| (n != NONE).then_some(n);
    Ok(Car {
        parts: parts
            .iter()
            .map(|p| {
                let mut first = p.u32(8);
                Part {
                    kind: PART_KINDS[p.u32(0) as usize],
                    pivot: p.f32s(28),
                    turn: (p.u32(0) >= 13).then(|| Turn { axis: p.f32s(40), angles: p.f32s(52), values: p.f32s(60) }),
                    levels: (0..p.u32(4) as usize)
                        .map(|level| {
                            let count = p.u32(12 + 4 * level);
                            first += count;
                            meshes.range(first - count, count).iter().map(mesh).collect()
                        })
                        .collect(),
                }
            })
            .collect(),
        materials: materials
            .iter()
            .map(|m| Material {
                kind: MATERIAL_KINDS[m.u32(0) as usize],
                colour: m.f32s(8),
                glow: m.f32s(24),
                roughness: m.f32(36),
                metal: m.f32(40),
                colour_picture: picture(m.u32(44)),
                normal_picture: picture(m.u32(48)),
                surface_picture: picture(m.u32(52)),
                two_sided: m.u32(4) & 1 != 0,
                cut_out: m.u32(4) & 2 != 0,
                game_light: m.u32(4) & 4 != 0,
            })
            .collect(),
        pictures: pictures.iter().map(|p| read_picture(p, blocks)).collect(),
        colours: colours
            .iter()
            .map(|c| Colour {
                name: name(c).unwrap_or_default().to_string(),
                paint: c.f32s(64),
                metallic: c.f32(76),
                pearl: c.f32s(80),
                pearl_strength: c.f32(92),
                design: c.u32(96) != 0,
            })
            .collect(),
        eye: eye.iter().next().map(|e| Eye { position: e.f32s(0), direction: e.f32s(12) }),
    })
}

fn read_picture(p: Record<'_>, blocks: Records<'_>) -> Picture {
    Picture {
        format: if p.u32(0) == 0 { PictureFormat::Colour } else { PictureFormat::Pair },
        width: p.u32(4),
        height: p.u32(8),
        blocks: blocks.range(p.u32(16), p.u32(20)).bytes.to_vec(),
    }
}

/// Whether a paint design's file is whole and keeps every rule of the format. Copies nothing.
pub fn check_design(file: &[u8]) -> Result<(), Error> {
    checked_design(file).map(drop)
}

fn checked_design(file: &[u8]) -> Result<[Records<'_>; 3], Error> {
    let all = sections(file, DESIGN, &DESIGN_SECTIONS)?;
    let [materials, pictures, blocks] = all;
    rule(materials.len() == pictures.len() || pictures.len() == 1, || {
        "each of its materials needs one picture, or all together one".into()
    })?;
    let mut last = None;
    for m in materials.iter().map(|m| m.u32(0)) {
        rule((m as usize) < MAX_MATERIALS && Some(m) > last, || "its materials are not in rising order".into())?;
        last = Some(m);
    }
    check_pictures(pictures, blocks)?;
    rule(pictures.iter().all(|p| p.u32(0) == 0), || "one of its pictures is no colour picture".into())?;
    Ok(all)
}

/// Reads a paint design's file, after [`check_design`].
pub fn read_design(file: &[u8]) -> Result<PaintDesign, Error> {
    let [materials, pictures, blocks] = checked_design(file)?;
    let pictures: Vec<_> = pictures.iter().map(|p| Arc::new(read_picture(p, blocks))).collect();
    Ok(PaintDesign { pictures: materials.iter().zip(pictures.iter().cycle()).map(|(m, p)| (m.u32(0), p.clone())).collect() })
}

const PART_KINDS: [PartKind; 16] = {
    use PartKind::*;
    [
        Body, WheelFrontLeft, WheelFrontRight, WheelRearLeft, WheelRearRight, Glass, HeadLight, TailLight, BrakeLight,
        ReverseLight, Indicator, NumberPlate, Interior, SteeringWheel, SpeedNeedle, EngineSpeedNeedle,
    ]
};
const MATERIAL_KINDS: [MaterialKind; 7] = {
    use MaterialKind::*;
    [Paint, Metal, Chrome, Glass, Rubber, Plastic, Light]
};

// Writing.

struct Out {
    bytes: Vec<u8>,
    sections: usize,
}

impl Out {
    fn new(magic: &[u8; 8], sections: usize, size: usize) -> Result<Out, Error> {
        rule(size <= MAX_FILE_BYTES, || {
            format!(
                "the file would have {} MiB; at most {} are allowed: use smaller pictures or fewer triangles",
                size.div_ceil(1 << 20),
                MAX_FILE_BYTES >> 20
            )
        })?;
        let mut bytes = Vec::with_capacity(size);
        bytes.extend(magic);
        bytes.resize(HEADER + sections * ENTRY, 0);
        bytes[8..12].copy_from_slice(&VERSION.to_le_bytes());
        bytes[24..28].copy_from_slice(&(sections as u32).to_le_bytes());
        Ok(Out { bytes, sections: 0 })
    }

    fn section(&mut self, &(name, size, ..): &Section, fill: impl FnOnce(&mut Out)) {
        let from = self.bytes.len().next_multiple_of(16);
        self.bytes.resize(from, 0);
        fill(self);
        let length = self.bytes.len() - from;
        let entry = &mut self.bytes[HEADER + self.sections * ENTRY..][..ENTRY];
        entry[..4].copy_from_slice(name);
        entry[4..8].copy_from_slice(&((length / size) as u32).to_le_bytes());
        entry[8..16].copy_from_slice(&(from as u64).to_le_bytes());
        entry[16..].copy_from_slice(&(length as u64).to_le_bytes());
        self.sections += 1;
    }

    fn u32s(&mut self, values: impl IntoIterator<Item = u32>) {
        self.bytes.extend(values.into_iter().flat_map(u32::to_le_bytes));
    }

    fn f32s(&mut self, values: &[f32]) {
        self.bytes.extend(values.iter().flat_map(|v| v.to_le_bytes()));
    }

    fn pictures<'a>(&mut self, section: &Section, pictures: impl Iterator<Item = &'a Picture>) {
        self.section(section, |out| {
            let mut first = 0;
            for p in pictures {
                let count = (p.blocks.len() / 16) as u32;
                out.u32s([p.format as u32, p.width, p.height, sizes(p.width, p.height).count() as u32, first, count]);
                first += count;
            }
        });
    }

    fn blocks<'a>(&mut self, section: &Section, pictures: impl Iterator<Item = &'a Picture>) {
        self.section(section, |out| pictures.for_each(|p| out.bytes.extend(&p.blocks)));
    }

    fn finish(mut self) -> Vec<u8> {
        let size = self.bytes.len() as u64;
        self.bytes[16..24].copy_from_slice(&size.to_le_bytes());
        let crc = crc32fast::hash(&self.bytes[16..]);
        self.bytes[12..16].copy_from_slice(&crc.to_le_bytes());
        self.bytes
    }
}

/// Size of a file with this many records, as if every section had 15 bytes of padding.
fn size_of_file<const N: usize>(sections: &[Section; N], counts: [usize; N]) -> usize {
    sections.iter().zip(counts).fold(HEADER + N * (ENTRY + 15), |sum, (s, n)| sum.saturating_add(s.1.saturating_mul(n)))
}

fn check_blocks(picture: &Picture, n: usize) -> Result<usize, Error> {
    let sides = 1..=MAX_PICTURE_SIDE;
    rule(sides.contains(&picture.width) && sides.contains(&picture.height), || {
        format!(
            "picture {n} is {} x {}; 1 to {MAX_PICTURE_SIDE} pixels are allowed for each side",
            picture.width, picture.height
        )
    })?;
    rule(picture.blocks.len() == 16 * block_count(picture.width, picture.height), || {
        format!("picture {n} does not have all its smaller sizes")
    })?;
    Ok(picture.blocks.len() / 16)
}

/// The car as a file. Missing normals and tangents are made. The same car gives the same bytes.
pub fn write(car: &Car) -> Result<Vec<u8>, Error> {
    let mut meshes: Vec<Cow<'_, Mesh>> = Vec::new();
    for (n, part) in car.parts.iter().enumerate() {
        rule((1..=MAX_LEVELS).contains(&part.levels.len()), || {
            format!("part {n} has {} levels of detail; 1 to {MAX_LEVELS} are allowed", part.levels.len())
        })?;
        for mesh in part.levels.iter().flatten() {
            let why = |what: &str| format!("a mesh of part {n} {what}");
            rule(!mesh.indices.is_empty(), || why("has no triangles"))?;
            rule(mesh.indices.iter().all(|&i| (i as usize) < mesh.vertices.len()), || {
                why("has a triangle with a vertex that is not there")
            })?;
            rule(mesh.indices.len() % 3 == 0, || why("has a triangle without three corners"))?;
            rule(mesh.vertices.len() <= MAX_VERTICES && mesh.indices.len() <= 3 * MAX_TRIANGLES, || {
                why(&format!("is too large: {MAX_VERTICES} vertices and {MAX_TRIANGLES} triangles are allowed"))
            })?;
            meshes.push(completed(mesh));
        }
    }
    let mut blocks = 0;
    for (n, picture) in car.pictures.iter().enumerate() {
        blocks += check_blocks(picture, n)?;
    }
    for (n, colour) in car.colours.iter().enumerate() {
        rule(colour.name.len() <= MAX_NAME_BYTES && !colour.name.contains('\0'), || {
            format!("the name of colour {n} is longer than {MAX_NAME_BYTES} bytes or has a letter that is none")
        })?;
    }
    let vertices = meshes.iter().map(|m| m.vertices.len()).sum();
    let indices = meshes.iter().map(|m| m.indices.len()).sum();
    let counts = [
        car.parts.len(), meshes.len(), car.materials.len(), car.pictures.len(), car.colours.len(),
        usize::from(car.eye.is_some()), vertices, indices, blocks,
    ];
    let [part, mesh, material, picture, colour, eye, vertex, index, block] = &CAR_SECTIONS;
    let mut out = Out::new(CAR, CAR_SECTIONS.len(), size_of_file(&CAR_SECTIONS, counts))?;
    out.section(part, |out| {
        let mut first = 0;
        for p in &car.parts {
            let count = |level: usize| p.levels.get(level).map_or(0, |l: &Vec<Mesh>| l.len() as u32);
            out.u32s([p.kind as u32, p.levels.len() as u32, first, count(0), count(1), count(2), count(3)]);
            first += (0..MAX_LEVELS).map(count).sum::<u32>();
            out.f32s(&p.pivot);
            let turn = p.turn.unwrap_or(Turn { axis: [0.0; 3], angles: [0.0; 2], values: [0.0; 2] });
            out.f32s(&turn.axis);
            out.f32s(&turn.angles);
            out.f32s(&turn.values);
        }
    });
    out.section(mesh, |out| {
        let mut first = [0, 0];
        for m in &meshes {
            let count = [m.vertices.len() as u32, m.indices.len() as u32];
            out.u32s([m.material, first[0], count[0], first[1], count[1]]);
            // Too many are refused below; the sums must only not stop the program.
            first = [first[0].wrapping_add(count[0]), first[1].wrapping_add(count[1])];
        }
    });
    out.section(material, |out| {
        for m in &car.materials {
            out.u32s([m.kind as u32, u32::from(m.two_sided) | u32::from(m.cut_out) << 1 | u32::from(m.game_light) << 2]);
            out.f32s(&m.colour);
            out.f32s(&m.glow);
            out.f32s(&[m.roughness, m.metal]);
            out.u32s([m.colour_picture, m.normal_picture, m.surface_picture].map(|p| p.unwrap_or(NONE)));
        }
    });
    out.pictures(picture, car.pictures.iter());
    out.section(colour, |out| {
        for c in &car.colours {
            let end = out.bytes.len() + 64;
            out.bytes.extend(c.name.as_bytes());
            out.bytes.resize(end, 0);
            out.f32s(&c.paint);
            out.f32s(&[c.metallic]);
            out.f32s(&c.pearl);
            out.f32s(&[c.pearl_strength]);
            out.u32s([u32::from(c.design)]);
        }
    });
    out.section(eye, |out| {
        if let Some(e) = &car.eye {
            out.f32s(&e.position);
            out.f32s(&e.direction);
        }
    });
    out.section(vertex, |out| {
        for v in meshes.iter().flat_map(|m| &m.vertices) {
            out.f32s(&v.position);
            out.f32s(&v.normal);
            out.f32s(&v.tangent);
            out.f32s(&v.uv);
        }
    });
    out.section(index, |out| meshes.iter().for_each(|m| out.u32s(m.indices.iter().copied())));
    out.blocks(block, car.pictures.iter());
    let file = out.finish();
    check(&file)?; // every other rule, in one place
    Ok(file)
}

/// The paint design as a file.
pub fn write_design(design: &PaintDesign) -> Result<Vec<u8>, Error> {
    let count = design.pictures.len();
    if count == 0 {
        return refuse("a paint design needs a picture");
    }
    // A car whose paint is laid out as one has the same large picture on all of it.
    let first = &design.pictures[0].1;
    let shared = design.pictures.iter().all(|(_, picture)| Arc::ptr_eq(picture, first) || picture == first);
    let pictures = || design.pictures.iter().map(|(_, picture)| &**picture).take(if shared { 1 } else { count });
    let mut blocks = 0;
    for (n, picture) in pictures().enumerate() {
        blocks += check_blocks(picture, n)?;
    }
    let [material, picture, block] = &DESIGN_SECTIONS;
    let mut out = Out::new(DESIGN, DESIGN_SECTIONS.len(), size_of_file(&DESIGN_SECTIONS, [count, pictures().count(), blocks]))?;
    out.section(material, |out| out.u32s(design.pictures.iter().map(|p| p.0)));
    out.pictures(picture, pictures());
    out.blocks(block, pictures());
    let file = out.finish();
    check_design(&file)?;
    Ok(file)
}
