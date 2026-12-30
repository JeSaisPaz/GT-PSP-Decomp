//! A small track, all made here: a ring of 502 m with a pit lane, both racing lines, cameras, two models (one in two
//! versions), lamps, a day and a night.
#![allow(dead_code)] // not every test uses all of it

use std::f64::consts::TAU;
use std::path::Path;
use std::sync::Arc;

use gttrack::*;

const RADIUS: f64 = 80.0;

/// The bytes of the large things, one after the other in one file.
struct Assets {
    file: Arc<Path>,
    bytes: Vec<u8>,
}

impl Assets {
    fn add(&mut self, bytes: impl IntoIterator<Item = u8>) -> Source {
        let offset = self.bytes.len();
        self.bytes.extend(bytes);
        Source {
            file: self.file.clone(),
            offset: offset as u64,
            len: (self.bytes.len() - offset) as u64,
        }
    }
}

/// The place `r` metres from the middle, `angle` round the ring: at 0 it is +X and one drives towards +Z.
fn place(r: f64, angle: f64, y: f32) -> Point {
    [
        (r * libm::cos(angle)) as f32,
        y,
        (r * libm::sin(angle)) as f32,
    ]
}

fn ahead(angle: f64) -> [f32; 3] {
    [-libm::sin(angle) as f32, 0.0, libm::cos(angle) as f32]
}

/// A flat square of side `size` in y = `y`, facing up.
fn square(assets: &mut Assets, material: u32, size: f32, y: f32) -> Mesh {
    let corners = [(0.0, 0.0), (0.0, 1.0), (1.0, 1.0), (1.0, 0.0)];
    let vertices = assets.add(corners.iter().flat_map(|&(u, v): &(f32, f32)| {
        Vertex {
            position: [(u - 0.5) * size, y, (v - 0.5) * size],
            normal: [0, 32767, 0, 0],
            tangent: [127, 0, 0, 127],
            uv: [u, v],
            colour: [255; 4],
        }
        .bytes()
    }));
    let indices = assets.add([0u32, 1, 2, 0, 2, 3].iter().flat_map(|i| i.to_le_bytes()));
    Mesh {
        material,
        vertices,
        indices,
    }
}

fn names(en: &str, fr: &str) -> Names {
    [("en", en), ("fr", fr)]
        .map(|(l, n)| (l.to_string(), n.to_string()))
        .into()
}

/// The track, with its large things in `dir/ring.assets`.
pub fn ring(dir: &Path) -> Track {
    let mut assets = Assets {
        file: dir.join("ring.assets").into(),
        bytes: Vec::new(),
    };
    let length = (TAU * RADIUS) as f32;

    const SEGMENTS: u32 = 32;
    let mut road = Road::default();
    for i in 0..SEGMENTS {
        let angle = TAU * f64::from(i) / f64::from(SEGMENTS);
        road.points
            .extend([72.0, 80.0, 88.0, 96.0].map(|r| place(r, angle, 0.0)));
        for (strip, surface) in [Surface::Tarmac, Surface::Tarmac, Surface::Grass]
            .into_iter()
            .enumerate()
        {
            let (a, b) = (
                4 * i + strip as u32,
                4 * ((i + 1) % SEGMENTS) + strip as u32,
            );
            road.triangles.push(Triangle {
                corners: [a, b, a + 1],
                surface,
            });
            road.triangles.push(Triangle {
                corners: [a + 1, b, b + 1],
                surface,
            });
        }
    }
    let wall = |r| Wall {
        points: (0..SEGMENTS)
            .map(|i| place(r, TAU * f64::from(i) / f64::from(SEGMENTS), 0.0))
            .collect(),
        closed: true,
    };

    let across: Vec<Cross> = (0..50)
        .map(|i| {
            let angle = TAU * f64::from(i) / 50.0;
            Cross {
                at: length * i as f32 / 50.0,
                left: place(88.0, angle, 0.0),
                middle: place(80.0, angle, 0.0),
                right: place(72.0, angle, 0.0),
            }
        })
        .collect();
    let line = |radius| Line {
        fixed: vec![
            Fixed {
                at: 100.0,
                side: 0.2,
            },
            Fixed {
                at: 300.0,
                side: 0.8,
            },
        ],
        solved: across
            .iter()
            .map(|c| LinePoint {
                at: c.at,
                place: c.middle,
                radius,
                speed: 30.0,
            })
            .collect(),
    };

    let grid = std::array::from_fn(|i| {
        let angle = -(6.0 + 8.0 * i as f64) / RADIUS;
        Pose {
            at: place(if i % 2 == 0 { 83.0 } else { 77.0 }, angle, 0.0),
            ahead: ahead(angle),
        }
    });
    let camera = |angle, target, from, to| Camera {
        at: place(105.0, angle, 4.0),
        target,
        fov: 40.0,
        from,
        to,
    };

    let models = vec![
        Model {
            levels: vec![
                Level {
                    far: 100.0,
                    meshes: vec![
                        square(&mut assets, 0, 10.0, 2.0),
                        square(&mut assets, 1, 4.0, 3.0),
                    ],
                },
                Level {
                    far: 1e9,
                    meshes: vec![square(&mut assets, 0, 10.0, 2.0)],
                },
            ],
        },
        Model {
            levels: vec![Level {
                far: 500.0,
                meshes: vec![square(&mut assets, 1, 2.0, 0.5)],
            }],
        },
    ];
    let placed = [(0, 0.0, 1.0), (1, 2.0, 1.5), (1, 4.0, 0.5)]
        .map(|(model, angle, scale)| {
            let [x, y, z] = place(120.0, angle, 0.0);
            let matrix = [
                [scale, 0.0, 0.0, x],
                [0.0, scale, 0.0, y],
                [0.0, 0.0, scale, z],
            ];
            Placed {
                model,
                matrix,
                tint: [1.0, 0.9, 0.8],
            }
        })
        .to_vec();

    // Pictures of any blocks: nothing here looks at them.
    let pictures = vec![
        Picture {
            format: PictureFormat::Colour,
            width: 8,
            height: 8,
            data: assets.add((0..7 * 16).map(|i| i as u8)),
        },
        Picture {
            format: PictureFormat::Pair,
            width: 4,
            height: 4,
            data: assets.add((0..3 * 16).map(|i| i as u8)),
        },
    ];
    let plain = Material {
        tint: [1.0; 3],
        roughness: 0.8,
        metal: 0.0,
        bump: 1.0,
        glow: 0.0,
        specular: 0.04,
        cut_out: false,
        two_sided: false,
        leaf: false,
        glow_by_colour: false,
        colour_picture: Some(0),
        normal_picture: Some(1),
        surface_picture: None,
        glow_picture: None,
    };
    let leaves = Material {
        cut_out: true,
        two_sided: true,
        leaf: true,
        normal_picture: None,
        ..plain
    };
    let lamps = [0.5, 2.5, 4.5]
        .map(|angle| Lamp {
            at: place(RADIUS, angle, 10.0),
            direction: [0.0, -1.0, 0.0],
            colour: [1.0, 0.9, 0.7],
            strength: 1000.0,
            cone: [0.9, 0.5],
            reach: 30.0,
        })
        .to_vec();

    let mut sky = |light: u8| Image {
        width: 8,
        height: 4,
        data: assets.add([light; 8 * 4 * 4]),
    };
    let times = vec![
        TimeOfDay {
            names: names("Day", "Jour"),
            sky: sky(90),
            turn: 0.0,
            exposure: 1.0,
            lamps_on: false,
        },
        TimeOfDay {
            names: names("Night", "Nuit"),
            sky: sky(10),
            turn: 1.5,
            exposure: 4.0,
            lamps_on: true,
        },
    ];
    let map = Image {
        width: 16,
        height: 16,
        data: assets.add([200; 16 * 16 * 4]),
    };
    let menu = vec![Image {
        width: 8,
        height: 8,
        data: assets.add([100; 8 * 8 * 4]),
    }];

    std::fs::write(&assets.file, &assets.bytes).unwrap();
    Track {
        facts: Facts {
            names: names("Test Ring", "Anneau d'essai"),
            country: "CH".into(),
            ground: Ground::Tarmac,
            reverse: true,
        },
        road,
        walls: vec![wall(100.0), wall(66.0)],
        start: Start {
            line: Gate {
                left: place(88.0, 0.0, 0.0),
                right: place(72.0, 0.0, 0.0),
            },
            finish: None,
            grid,
            pit: [-0.3, 0.0, 0.3]
                .map(|angle| place(69.0, angle, 0.0))
                .to_vec(),
        },
        course: Course {
            open: false,
            length,
            across: across.clone(),
        },
        lines: vec![line(-80.0), line(f32::INFINITY)],
        cameras: vec![
            camera(1.0, Some(place(80.0, 1.2, 0.5)), 0.0, 150.0),
            camera(3.0, None, 150.0, 350.0),
            camera(5.5, Some(place(80.0, 5.8, 0.5)), 350.0, 10.0),
        ],
        models,
        placed,
        materials: vec![plain, leaves],
        pictures,
        lamps,
        times,
        map,
        menu,
    }
}

/// The same place made a track from A to B: the course starts before the line and runs on behind the finish.
pub fn a_to_b(dir: &Path) -> Track {
    let mut track = ring(dir);
    track.course.open = true;
    track.course.length = 500.0;
    for (i, cross) in track.course.across.iter_mut().enumerate() {
        cross.at = i as f32 * 20.0 - 40.0;
    }
    track.facts.reverse = false;
    track.lines.truncate(1);
    for (point, cross) in track.lines[0].solved.iter_mut().zip(&track.course.across) {
        point.at = cross.at;
    }
    track.cameras.truncate(2);
    track.start.finish = Some(Gate {
        left: [88.0, 0.0, -3.0],
        right: [72.0, 0.0, -3.0],
    });
    track
}

pub fn written(track: &Track) -> Vec<u8> {
    let mut file = Vec::new();
    write(track, &mut file).unwrap();
    file
}

/// Writes a track of `bytes` or a little more (up to 1.5 GiB; none has under 30 KB) to `to`: what it has besides
/// [`ring`] are pictures. The first `noise` bytes of those do not compress, the rest is zeros.
pub fn write_large(to: &Path, bytes: u64, noise: u64, seed: u64) {
    let folder = to.parent().unwrap();
    std::fs::create_dir_all(folder).unwrap();
    let (assets, blocks) = (folder.join("ring.assets"), folder.join("large.blocks"));
    let mut track = ring(folder);
    let side: u32 = if bytes < 1 << 20 { 32 } else { 1024 };
    let one: u64 = (0..=side.ilog2())
        .map(|n| u64::from((side >> n).div_ceil(4)).pow(2) * 16)
        .sum();
    let small = written(&track).len() as u64;
    let count = bytes.saturating_sub(small).div_ceil(one);
    let mut file = std::io::BufWriter::new(std::fs::File::create(&blocks).unwrap());
    let mut x = 0x2545_f491_4f6c_dd1d ^ seed;
    for _ in 0..noise.min(count * one) / 8 {
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        std::io::Write::write_all(&mut file, &x.to_le_bytes()).unwrap();
    }
    file.into_inner().unwrap().set_len(count * one).unwrap();
    track.pictures.extend((0..count).map(|n| Picture {
        format: PictureFormat::Colour,
        width: side,
        height: side,
        data: Source {
            file: blocks.clone().into(),
            offset: n * one,
            len: one,
        },
    }));
    let mut out = std::io::BufWriter::new(std::fs::File::create(to).unwrap());
    write(&track, &mut out).unwrap();
    std::io::Write::flush(&mut out).unwrap();
    std::fs::remove_file(assets).unwrap();
    std::fs::remove_file(blocks).unwrap();
}
