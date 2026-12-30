//! The test track of the renderer trial as a `.gttrack`, with day, dusk and night:
//!     cargo run --release -p gttrack --example from_trial -- <trial's render folder> <out.gttrack>
//! The folder holds `out/oval.trk` (scene.py: models, materials, pictures, lamps) and `out/{day,dusk,night}.env`
//! (env.py: the skies). The road, walls and start are those of the trial's flat oval (oval.py), made here.

use std::f64::consts::PI;
use std::path::{Path, PathBuf};
use std::sync::Arc;

use gttrack::*;

// oval.py
const Y: f32 = 10.0;
const STRAIGHT: f64 = 600.0;
const RADIUS: f64 = 150.0;
const HALF: f64 = 8.0;
const LENGTH: f64 = 2.0 * STRAIGHT + 2.0 * PI * RADIUS;

/// The middle of the road `d` metres along: x, z and the heading (0 is +Z, rising turns left), and whether in a bend.
fn at(d: f64) -> (f64, f64, f64, bool) {
    let mut d = d.rem_euclid(LENGTH);
    if d < STRAIGHT / 2.0 {
        return (0.0, d, 0.0, false);
    }
    d -= STRAIGHT / 2.0;
    if d < PI * RADIUS {
        let a = d / RADIUS;
        return (
            RADIUS - RADIUS * a.cos(),
            STRAIGHT / 2.0 + RADIUS * a.sin(),
            a,
            true,
        );
    }
    d -= PI * RADIUS;
    if d < STRAIGHT {
        return (2.0 * RADIUS, STRAIGHT / 2.0 - d, PI, false);
    }
    d -= STRAIGHT;
    if d < PI * RADIUS {
        let a = d / RADIUS;
        return (
            RADIUS + RADIUS * a.cos(),
            -STRAIGHT / 2.0 - RADIUS * a.sin(),
            PI + a,
            true,
        );
    }
    (0.0, -STRAIGHT / 2.0 + d - PI * RADIUS, 0.0, false)
}

/// `r` metres right of the middle, `d` along, `up` above the road.
fn off(d: f64, r: f64, up: f32) -> Point {
    let (x, z, h, _) = at(d);
    [(x - r * h.cos()) as f32, Y + up, (z + r * h.sin()) as f32]
}

fn pose(d: f64, r: f64) -> Pose {
    let h = at(d).2;
    Pose {
        at: off(d, r, 0.0),
        ahead: [h.sin() as f32, 0.0, h.cos() as f32],
    }
}

fn road() -> Road {
    const SEGMENTS: u32 = 216;
    const OFFSETS: [f64; 5] = [-36.0, -HALF, 0.0, HALF, 36.0];
    let mut road = Road::default();
    for i in 0..SEGMENTS {
        road.points
            .extend(OFFSETS.map(|r| off(LENGTH * f64::from(i) / f64::from(SEGMENTS), r, 0.0)));
    }
    let k = OFFSETS.len() as u32;
    for i in 0..SEGMENTS {
        for j in 0..k - 1 {
            let (a, c) = (i * k + j, (i + 1) % SEGMENTS * k + j);
            let surface = if j == 1 || j == 2 {
                Surface::Tarmac
            } else {
                Surface::Grass
            };
            for mut corners in [[a, a + 1, c], [a + 1, c + 1, c]] {
                let [p, q, r] = corners.map(|v| road.points[v as usize]);
                if (q[2] - p[2]) * (r[0] - p[0]) - (q[0] - p[0]) * (r[2] - p[2]) < 0.0 {
                    corners.swap(1, 2);
                }
                road.triangles.push(Triangle { corners, surface });
            }
        }
    }
    road
}

fn wall(r: f64) -> Wall {
    let mut points: Vec<Point> = (0..216)
        .map(|i| off(LENGTH * f64::from(i) / 216.0, r, 0.0))
        .collect();
    let area: f32 = (0..points.len())
        .map(|i| {
            let (p, q) = (points[i], points[(i + 1) % points.len()]);
            p[0] * q[2] - q[0] * p[2]
        })
        .sum();
    if (area > 0.0) == (r > 0.0) {
        points.reverse();
    }
    Wall {
        points,
        closed: true,
    }
}

/// The trial's file, read from its start to its end.
struct Trial {
    bytes: Vec<u8>,
    next: usize,
}

impl Trial {
    fn take(&mut self, n: usize) -> &[u8] {
        self.next += n;
        &self.bytes[self.next - n..self.next]
    }
    fn u32s<const N: usize>(&mut self) -> [u32; N] {
        let bytes = self.take(4 * N);
        std::array::from_fn(|i| u32::from_le_bytes(bytes[4 * i..][..4].try_into().unwrap()))
    }
    fn f32s<const N: usize>(&mut self) -> [f32; N] {
        self.u32s::<N>().map(f32::from_bits)
    }
    fn align(&mut self) {
        self.next = self.next.next_multiple_of(16);
    }
}

/// The trial let some normals and tangents have no length; the format does not.
fn repaired(vertex: &[u8; Vertex::SIZE]) -> [u8; Vertex::SIZE] {
    let mut out = *vertex;
    let normal: [f64; 3] = std::array::from_fn(|i| {
        f64::from(i16::from_le_bytes([vertex[12 + 2 * i], vertex[13 + 2 * i]])) / 32767.0
    });
    let tangent: [f64; 3] = std::array::from_fn(|i| f64::from(vertex[20 + i] as i8) / 127.0);
    let length = |v: [f64; 3]| v.iter().map(|a| a * a).sum::<f64>().sqrt();
    let unit = |v: [f64; 3], otherwise: [f64; 3]| {
        let l = length(v);
        if l > 0.1 { v.map(|a| a / l) } else { otherwise }
    };
    let n = unit(normal, [0.0, 1.0, 0.0]);
    if (length(normal) - 1.0).abs() > 0.005 {
        for i in 0..3 {
            out[12 + 2 * i..][..2]
                .copy_from_slice(&((n[i] * 32767.0).round() as i16).to_le_bytes());
        }
    }
    if (length(tangent) - 1.0).abs() > 0.015 {
        // Along x, or z for a normal along x, made square to the normal.
        let axis = if n[0].abs() < 0.9 {
            [1.0, 0.0, 0.0]
        } else {
            [0.0, 0.0, 1.0]
        };
        let along = axis.iter().zip(n).map(|(a, b)| a * b).sum::<f64>();
        let square = std::array::from_fn(|i| axis[i] - n[i] * along);
        let t = unit(tangent, unit(square, axis));
        for i in 0..3 {
            out[20 + i] = (t[i] * 127.0).round() as i8 as u8;
        }
    }
    if out[23] as i8 != -127 {
        out[23] = 127;
    }
    for c in &mut out[32..35] {
        *c = (curved(f32::from(*c) / 255.0) * 255.0).round() as u8;
    }
    out
}

/// The trial drew vertex colour times a placed model's tint to the power of 1.6; the format multiplies them plainly.
fn curved(colour: f32) -> f32 {
    colour.powf(1.6)
}

/// What scene.py wrote, as the scenery of a track. Meshes' data, their indices counted from their own first vertex,
/// go into `scratch`; pictures stay where they lie in the trial's file.
struct Scenery {
    models: Vec<Model>,
    placed: Vec<Placed>,
    materials: Vec<Material>,
    pictures: Vec<Picture>,
    lamps: Vec<Lamp>,
}

fn scenery(path: &Arc<Path>, scratch: &Path) -> std::io::Result<Scenery> {
    let mut t = Trial {
        bytes: std::fs::read(path)?,
        next: 0,
    };
    assert_eq!(t.take(8), b"GTTRIAL2", "not a scene of the trial");
    let [
        vertices,
        indices,
        parts,
        models,
        placed,
        materials,
        pictures,
        lamps,
        grid_w,
        grid_h,
        listed,
        _,
    ] = t.u32s();
    t.take(12);
    let optional = |n: u32| (n != u32::MAX).then_some(n);
    let materials = (0..materials)
        .map(|_| {
            let [r, g, b, roughness, metal, bump, glow, specular] = t.f32s();
            let [flags, colour, normal, surface, light, ..] = t.u32s::<8>();
            Material {
                tint: [r, g, b],
                roughness,
                metal,
                bump,
                glow,
                specular,
                cut_out: flags & 1 != 0,
                two_sided: flags & 2 != 0,
                leaf: flags & 4 != 0,
                glow_by_colour: flags & 8 != 0,
                colour_picture: optional(colour),
                normal_picture: optional(normal),
                surface_picture: optional(surface),
                glow_picture: optional(light),
            }
        })
        .collect();
    // Material, first index, indices.
    let parts: Vec<[u32; 3]> = (0..parts).map(|_| t.u32s()).collect();
    // For each model its versions: distance, first in `list`, count.
    let models: Vec<Vec<(f32, u32, u32)>> = (0..models)
        .map(|_| {
            t.take(16);
            let [levels] = t.u32s();
            let all: [(f32, u32, u32); 4] = std::array::from_fn(|_| {
                let [far, first, count] = t.u32s();
                (f32::from_bits(far), first, count)
            });
            all[..levels as usize].to_vec()
        })
        .collect();
    let [count] = t.u32s();
    let list: Vec<u32> = (0..count).map(|_| t.u32s::<1>()[0]).collect();
    let placed = (0..placed)
        .map(|_| {
            let [model] = t.u32s();
            let [x, y, z, yaw, scale, _] = t.f32s();
            let [tint] = t.u32s();
            let (sin, cos) = yaw.sin_cos();
            let matrix = [
                [scale * cos, 0.0, scale * sin, x],
                [0.0, scale, 0.0, y],
                [-scale * sin, 0.0, scale * cos, z],
            ];
            let tint = std::array::from_fn(|i| curved(((tint >> (8 * i)) & 255) as f32 / 200.0));
            Placed {
                model,
                matrix,
                tint,
            }
        })
        .collect();
    let lamps = (0..lamps)
        .map(|_| {
            let [x, y, z, reach, dx, dy, dz, outer, r, g, b, inner] = t.f32s();
            // The trial's strength of dusk; the night is as much brighter by its exposure.
            let cone = [inner, outer];
            Lamp {
                at: [x, y, z],
                direction: [dx, dy, dz],
                colour: [r, g, b],
                strength: 1100.0,
                cone,
                reach,
            }
        })
        .collect();
    t.take(4 * (2 * grid_w * grid_h + listed) as usize);
    let headers: Vec<[u32; 4]> = (0..pictures).map(|_| t.u32s()).collect();
    t.align();
    let vertex_data = t.next;
    t.take(vertices as usize * Vertex::SIZE);
    t.align();
    let index_data = t.next;
    t.take(indices as usize * 4);
    t.align();
    let pictures = headers
        .iter()
        .map(|&[width, height, format, len]| {
            let data = Source {
                file: path.clone(),
                offset: t.next as u64,
                len: u64::from(len),
            };
            t.take(len as usize);
            let format = if format == 0 {
                PictureFormat::Colour
            } else {
                PictureFormat::Pair
            };
            Picture {
                format,
                width,
                height,
                data,
            }
        })
        .collect();

    let mut out = Vec::new();
    let file: Arc<Path> = scratch.into();
    let meshes: Vec<Option<Mesh>> = parts
        .iter()
        .map(|&[material, first, count]| {
            if count == 0 {
                return None;
            }
            let corners: Vec<u32> = (t.bytes[index_data + 4 * first as usize..]
                [..4 * count as usize]
                .as_chunks::<4>()
                .0
                .iter())
            .map(|c| u32::from_le_bytes(*c))
            .collect();
            let (low, high) = (
                *corners.iter().min().unwrap(),
                *corners.iter().max().unwrap(),
            );
            let mut source = |bytes: &mut dyn Iterator<Item = u8>| {
                let offset = out.len();
                out.extend(bytes);
                Source {
                    file: file.clone(),
                    offset: offset as u64,
                    len: (out.len() - offset) as u64,
                }
            };
            let data = &t.bytes[vertex_data + low as usize * Vertex::SIZE..]
                [..(high - low + 1) as usize * Vertex::SIZE];
            let vertices = source(
                &mut data
                    .as_chunks::<{ Vertex::SIZE }>()
                    .0
                    .iter()
                    .flat_map(repaired),
            );
            let indices = source(&mut corners.iter().flat_map(|c| (c - low).to_le_bytes()));
            Some(Mesh {
                material,
                vertices,
                indices,
            })
        })
        .collect();
    std::fs::write(scratch, out)?;
    let models = models
        .iter()
        .map(|levels| Model {
            levels: levels
                .iter()
                .map(|&(far, first, count)| Level {
                    far,
                    meshes: list[first as usize..][..count as usize]
                        .iter()
                        .filter_map(|&part| meshes[part as usize].clone())
                        .collect(),
                })
                .collect(),
        })
        .collect();
    Ok(Scenery {
        models,
        placed,
        materials,
        pictures,
        lamps,
    })
}

/// `VK_FORMAT_E5B9G9R9_UFLOAT_PACK32`.
fn rgb9e5(colour: [f32; 3]) -> u32 {
    let colour = colour.map(|c| c.clamp(0.0, 65408.0));
    let most = colour[0].max(colour[1]).max(colour[2]);
    let mut exponent = (most.log2().floor() as i32).max(-16) + 16;
    let mut step = 2f32.powi(exponent - 24);
    if (most / step + 0.5).floor() == 512.0 {
        (exponent, step) = (exponent + 1, step * 2.0);
    }
    let [r, g, b] = colour.map(|c| (c / step + 0.5).floor() as u32);
    r | g << 9 | b << 18 | (exponent as u32) << 27
}

/// The largest size of the trial's sky (BC7, sRGB, c / (1 + c)) as light again, divided by `exposure`, into `out`.
fn sky(env: &Path, exposure: f32, out: &mut Vec<u8>) -> std::io::Result<(u32, u32)> {
    let bytes = std::fs::read(env)?;
    assert_eq!(&bytes[..8], b"GTENV001", "not a light of the trial");
    let number = |at: usize| u32::from_le_bytes(bytes[at..at + 4].try_into().unwrap());
    let (width, height) = (number(192), number(196));
    let blocks = &bytes[208..][..(width.div_ceil(4) * height.div_ceil(4) * 16) as usize];
    let linear: [f32; 256] = std::array::from_fn(|v| {
        let v = v as f32 / 255.0;
        if v <= 0.04045 {
            v / 12.92
        } else {
            ((v + 0.055) / 1.055).powf(2.4)
        }
    });
    let mut pixels = vec![0u32; (width * height) as usize];
    for (n, block) in blocks.as_chunks::<16>().0.iter().enumerate() {
        let (left, top) = (
            n as u32 % width.div_ceil(4) * 4,
            n as u32 / width.div_ceil(4) * 4,
        );
        let mut rgba = [0; 64];
        bcdec_rs::bc7(block, &mut rgba, 16);
        for (i, pixel) in rgba.as_chunks::<4>().0.iter().enumerate() {
            let (x, y) = (left + i as u32 % 4, top + i as u32 / 4);
            if x < width && y < height {
                let light = std::array::from_fn(|c| {
                    let q = linear[usize::from(pixel[c])];
                    q / (1.0 - q).max(0.02) / exposure
                });
                pixels[(y * width + x) as usize] = rgb9e5(light);
            }
        }
    }
    out.extend(pixels.iter().flat_map(|p| p.to_le_bytes()));
    Ok((width, height))
}

/// The road from above, white on nothing.
fn map(side: u32) -> Vec<u8> {
    let mut pixels = vec![0; (side * side * 4) as usize];
    let (scale, middle) = (
        f64::from(side) / (STRAIGHT + 2.0 * RADIUS + 100.0),
        f64::from(side) / 2.0,
    );
    for step in 0..(LENGTH * 2.0) as u32 {
        let (x, z, ..) = at(f64::from(step) / 2.0);
        // +X is the driver's left when he heads +Z, up the picture.
        let (px, py) = (middle - (x - RADIUS) * scale, middle - z * scale);
        for dy in -3i32..=3 {
            for dx in -3i32..=3 {
                if dx * dx + dy * dy <= 9 {
                    let at = ((py as i32 + dy) * side as i32 + px as i32 + dx) as usize * 4;
                    pixels[at..at + 4].fill(255);
                }
            }
        }
    }
    pixels
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let mut args = std::env::args_os().skip(1).map(PathBuf::from);
    let (Some(render), Some(to)) = (args.next(), args.next()) else {
        return Err("usage: from_trial <trial's render folder> <out.gttrack>".into());
    };
    let trial: Arc<Path> = render.join("out/oval.trk").into();
    let scratch = to.with_extension("meshes");
    let Scenery {
        models,
        placed,
        materials,
        pictures,
        lamps,
    } = scenery(&trial, &scratch)?;

    // The skies and the map, one after the other in one file.
    let others: Arc<Path> = to.with_extension("pictures").into();
    let mut bytes = Vec::new();
    let image = |from: usize, to: usize, width, height| Image {
        width,
        height,
        data: Source {
            file: others.clone(),
            offset: from as u64,
            len: (to - from) as u64,
        },
    };
    let names = |en: &str, fr: &str| -> Names {
        [("en", en), ("fr", fr)]
            .map(|(l, n)| (l.into(), n.into()))
            .into()
    };
    // The trial lit the lamps at night 4200 / 1100 as strong as at dusk.
    let mut times = Vec::new();
    for (name, en, fr, exposure, lamps_on) in [
        ("day", "Day", "Jour", 1.0, false),
        ("dusk", "Dusk", "Soir", 1.0, true),
        ("night", "Night", "Nuit", 4200.0 / 1100.0, true),
    ] {
        let from = bytes.len();
        let (width, height) = sky(
            &render.join(format!("out/{name}.env")),
            exposure,
            &mut bytes,
        )?;
        times.push(TimeOfDay {
            names: names(en, fr),
            sky: image(from, bytes.len(), width, height),
            turn: 0.0,
            exposure,
            lamps_on,
        });
    }
    let from = bytes.len();
    bytes.extend(map(512));
    let map = image(from, bytes.len(), 512, 512);
    std::fs::write(&others, bytes)?;

    let across: Vec<Cross> = (0..214)
        .map(|i| {
            let d = LENGTH * f64::from(i) / 214.0;
            Cross {
                at: d as f32,
                left: off(d, -HALF, 0.0),
                middle: off(d, 0.0, 0.0),
                right: off(d, HALF, 0.0),
            }
        })
        .collect();
    let solved = across
        .iter()
        .map(|c| {
            let bend = at(f64::from(c.at)).3;
            let (radius, speed) = if bend {
                (RADIUS as f32, 45.0)
            } else {
                (f32::INFINITY, 60.0)
            };
            LinePoint {
                at: c.at,
                place: c.middle,
                radius,
                speed,
            }
        })
        .collect();
    let cameras = (0..14)
        .map(|i| {
            let (from, until) = (
                LENGTH * f64::from(i) / 14.0,
                LENGTH * f64::from(i + 1) / 14.0,
            );
            let middle = (from + until) / 2.0;
            Camera {
                at: off(middle + 25.0, if i % 2 == 0 { 11.5 } else { -11.0 }, 2.0),
                target: Some(off(middle, 0.0, 0.5)),
                fov: 35.0,
                from: from as f32,
                to: until as f32,
            }
        })
        .collect();

    let track = Track {
        facts: Facts {
            names: names("Modern Oval (test)", "Ovale moderne (essai)"),
            country: String::new(),
            ground: Ground::Tarmac,
            reverse: false,
        },
        road: road(),
        walls: vec![wall(-30.0), wall(30.0)],
        start: Start {
            line: Gate {
                left: off(0.0, -HALF, 0.0),
                right: off(0.0, HALF, 0.0),
            },
            finish: None,
            grid: std::array::from_fn(|i| {
                pose(-12.0 - 8.0 * i as f64, if i % 2 == 0 { -3.0 } else { 3.0 })
            }),
            pit: Vec::new(),
        },
        course: Course {
            open: false,
            length: LENGTH as f32,
            across,
        },
        lines: vec![Line {
            fixed: Vec::new(),
            solved,
        }],
        cameras,
        models,
        placed,
        materials,
        pictures,
        lamps,
        times,
        map,
        menu: Vec::new(),
    };
    let mut out = std::io::BufWriter::new(std::fs::File::create(&to)?);
    let summary = write(&track, &mut out)?;
    drop(out);
    let checked = Reader::open(&to)?.check(&Job::default())?;
    assert_eq!(checked, summary);
    std::fs::remove_file(scratch)?;
    std::fs::remove_file(others)?;
    println!("{}: {summary:?}", to.display());
    Ok(())
}
