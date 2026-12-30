//! A whole car put together from the game's files.

use std::collections::{BTreeMap, HashMap, HashSet};

use serde::{Deserialize, Serialize};

use crate::Error;
use crate::bytes::Bytes;
use crate::model::{Cover, Model, Shine, Strip, Surface, Vertex, unit};
use crate::picture::{Picture, Source};

/// Far more than the game's largest car needs, for files that lie.
const MAX_DOTS: usize = 32 << 20;
const MAX_COLOURS: usize = 64;
const MAX_MATERIALS: usize = 4096;
/// The alpha of what is not glass in a picture of windows, of 0x80.
const SOLID: u8 = 0x7E;

/// A car in the Studio's space.
#[derive(Debug, Clone, PartialEq)]
pub struct Scene {
    /// Names of the colours the car comes in; each material has one look, or one for each colour.
    pub colours: Vec<String>,
    pub pictures: Vec<Picture>,
    pub materials: Vec<Material>,
    pub nodes: Vec<Node>,
    /// Front left, front right, rear left, rear right.
    pub wheels: Vec<Wheel>,
    /// Where the driver's eyes are.
    pub eye: Option<[f32; 3]>,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Material {
    pub name: String,
    pub kind: MaterialKind,
    pub alpha: Alpha,
    pub double_sided: bool,
    /// Whether the picture goes on beyond its edges, across and down.
    pub repeats: [bool; 2],
    pub rough: f32,
    /// How much of the surroundings the game adds to it, 0 to 1.
    pub reflects: f32,
    /// Seen only while its lamp is on.
    pub glows: bool,
    /// Of the first colour.
    pub shine: Shine,
    pub looks: Vec<Look>,
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Look {
    pub picture: Option<usize>,
    /// Multiplies the picture; as light, not as stored.
    pub colour: [f32; 3],
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum MaterialKind {
    /// A shining surface of the body.
    Paint,
    Glass,
    Light,
    /// What shines on a wheel.
    Metal,
    /// The tyre.
    Rubber,
    /// Everything that cannot be told.
    Plastic,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub enum Alpha {
    Solid,
    Cutout,
    Blend,
}

/// What a part is, in the words of `car.toml`.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum Part {
    Body,
    Glass,
    HeadLight,
    TailLight,
    BrakeLight,
    Wheel,
    Interior,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Node {
    /// Unique in the scene.
    pub name: String,
    pub part: Part,
    pub place: [f32; 3],
    pub meshes: Vec<Mesh>,
}

/// Triangles of one material.
#[derive(Debug, Clone, PartialEq)]
pub struct Mesh {
    pub material: usize,
    pub positions: Vec<[f32; 3]>,
    pub normals: Vec<[f32; 3]>,
    /// Empty when the material has no picture.
    pub uvs: Vec<[f32; 2]>,
    /// Empty when the points have no colour of their own.
    pub colours: Vec<[u8; 4]>,
    pub triangles: Vec<[u32; 3]>,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct Wheel {
    /// `fl`, `fr`, `rl` or `rr`.
    pub name: String,
    pub centre: [f32; 3],
    pub radius: f32,
    pub width: f32,
    /// Names of its nodes.
    pub parts: Vec<String>,
}

/// Where the wheels stand, from the game's tables, in metres.
#[derive(Debug, Clone, Copy, PartialEq, Serialize, Deserialize)]
pub struct Stance {
    pub wheelbase: f32,
    /// Front and rear.
    pub track: [f32; 2],
    /// How high the body's zero is above the ground.
    pub ride: f32,
}

/// One car from its files of `car/hq` or `car/race` (`body`), `wheel/hq` or `wheel/race`, and `car/info`.
/// Where the wheels stand is not in these files: it is measured at the wheel arches.
pub fn read_car(body: &[u8], wheel: &[u8], info: &[u8]) -> Result<Scene, Error> {
    let mut builder = Builder::default();
    builder.body(body)?;
    builder.wheels(wheel, None)?;
    builder.finish(info, 0.0)
}

/// `id` tells the files of a car apart.
#[derive(Clone, Copy)]
struct File<'a> {
    model: Model<'a>,
    id: usize,
}

#[derive(Default)]
pub(crate) struct Builder {
    colours: usize,
    dots: usize,
    files: usize,
    pictures: Vec<Picture>,
    /// The least alpha in each picture.
    clearest: Vec<u8>,
    /// By file, source and what the alpha is used for.
    known_pictures: HashMap<(usize, Source, Cover), usize>,
    materials: Vec<Material>,
    known_materials: BTreeMap<(usize, Surface, Part), usize>,
    nodes: Vec<Node>,
    wheels: Vec<Wheel>,
    /// Boxes around the brake lights, in the game's space.
    lamps: Vec<([f32; 3], [f32; 3])>,
    /// For a race. Its wheels mirror less: measured beside the game's own.
    race: bool,
    /// The surface of the wheel in hand that reaches farthest out.
    tyre: Option<Surface>,
    /// Solid surfaces of the body that lie on its windows: the dark a pane is drawn over, and no paint.
    behind_panes: Vec<Surface>,
}

impl Builder {
    pub fn new(race: bool) -> Self {
        Self { race, ..Self::default() }
    }

    fn open<'a>(&mut self, file: &'a [u8]) -> Result<File<'a>, Error> {
        let model = Model::new(file)?;
        if model.colours() == 0 || model.colours() > MAX_COLOURS {
            return Err(Error::damaged(format!("{} colours", model.colours())));
        }
        self.files += 1;
        Ok(File { model, id: self.files })
    }

    pub fn body(&mut self, file: &[u8]) -> Result<(), Error> {
        let body = self.open(file)?;
        self.colours = self.colours.max(body.model.colours());
        // Node 0 is the car, 1 to 4 are its shadows, 5 is the car from afar (`car/race` only).
        let strips = body.model.draw(0, false)?;
        let braking = braking(&body)?;
        let [side, top, front, rear] = strips
            .iter()
            .flat_map(|s| &s.vertices)
            .fold([0.0f32; 4], |[s, t, f, r], v| {
                let [x, y, z] = v.position;
                [s.max(x.abs()), t.max(y), f.max(-z), r.max(z)]
            });
        self.behind_panes = behind_panes(&strips);
        let mut parts: BTreeMap<Part, Vec<Strip>> = BTreeMap::new();
        for mut strip in strips {
            let Surface { cover, reflects, .. } = strip.surface;
            let all = |test: &dyn Fn(&Vertex) -> bool| strip.vertices.iter().all(test);
            let part = if changes(&strip, &braking) || self.is_lamp(&strip) {
                Part::BrakeLight
            } else if reflects && matches!(cover, Cover::Blend | Cover::Blend2) {
                // Glass below the windows at either end covers a light.
                if all(&|v| v.position[1] < 0.62 * top && -v.position[2] > 0.55 * front) {
                    Part::HeadLight
                } else if all(&|v| v.position[1] < 0.72 * top && v.position[2] > 0.7 * rear && v.position[0].abs() > 0.3 * side) {
                    Part::TailLight
                } else {
                    Part::Glass
                }
            } else {
                Part::Body
            };
            // The pictures of windows have the pillars and seals around them too, which are paint.
            if part == Part::Glass && self.is_framed(body, strip.surface)? {
                let surface = Surface { cover: Cover::Frame, ..strip.surface };
                parts.entry(Part::Body).or_default().push(Strip { surface, vertices: strip.vertices.clone() });
                strip.surface.cover = Cover::Pane;
            }
            parts.entry(part).or_default().push(strip);
        }
        for (part, strips) in parts {
            self.add(body, part.name().to_string(), part, [0.0; 3], strips, true)?;
        }
        Ok(())
    }

    /// Notes where the brake lights of `file` are: the body of `car/hq` often does not tell them apart.
    pub fn lamps_of(&mut self, file: &[u8]) -> Result<(), Error> {
        let body = self.open(file)?;
        let braking = braking(&body)?;
        let strips = body.model.draw(0, false)?;
        self.lamps = strips.iter().filter(|s| changes(s, &braking)).take(256).map(extent).collect();
        Ok(())
    }

    /// What the body in `file`, of `car/race`, has only while it brakes, a little in front of the lamps.
    pub fn brake_glow(&mut self, file: &[u8]) -> Result<(), Error> {
        let body = self.open(file)?;
        let rest: Vec<Strip> = body.model.draw(0, false)?;
        let rest: Braking = rest.iter().flat_map(|s| s.vertices.iter().map(|v| (bits(v), s.surface.picture, s.surface.material))).collect();
        let mut strips = body.model.draw(0, true)?;
        strips.retain(|s| changes(s, &rest));
        for strip in &mut strips {
            strip.surface.cover = Cover::Glow;
            for vertex in &mut strip.vertices {
                let out = vertex.normal.unwrap_or([0.0, 0.0, 1.0]);
                (0..3).for_each(|i| vertex.position[i] += 0.008 * out[i]);
            }
        }
        if strips.is_empty() {
            return Ok(());
        }
        self.add(body, "brake_glow".to_string(), Part::BrakeLight, [0.0; 3], strips, true)
    }

    fn is_framed(&self, body: File, surface: Surface) -> Result<bool, Error> {
        let Some(picture) = surface.picture else { return Ok(false) };
        let picture = body.model.picture(body.model.source(picture, 0)?)?;
        let solid = picture.rgba.chunks_exact(4).filter(|dot| dot[3] >= SOLID).count() * 4;
        Ok(surface.cover == Cover::Blend2 && solid > picture.rgba.len() / 50 && solid < picture.rgba.len())
    }

    fn is_lamp(&self, strip: &Strip) -> bool {
        let (low, high) = extent(strip);
        self.lamps.iter().any(|(from, to)| (0..3).all(|i| low[i] > from[i] - 0.02 && high[i] < to[i] + 0.02))
    }

    /// The four wheels, standing as `stance` says or, without it, where the body has room for them.
    pub fn wheels(&mut self, file: &[u8], stance: Option<Stance>) -> Result<(), Error> {
        let wheel = self.open(file)?;
        let mut wheels = Vec::new();
        for node in 0..4 {
            let strips = wheel.model.draw(node, false)?;
            let points = || strips.iter().flat_map(|s| &s.vertices).map(|v| v.position);
            let radius = points().map(|p| libm::hypotf(p[1], p[2])).fold(0.0, f32::max);
            let (low, high) = points().map(|p| p[0]).fold((f32::MAX, f32::MIN), |(l, h), x| (l.min(x), h.max(x)));
            if radius <= 0.0 {
                return Err(Error::damaged("a wheel without triangles"));
            }
            wheels.push((strips, radius, low, high));
        }
        let stance = stance.unwrap_or_else(|| {
            self.measure_stance([wheels[0].1, wheels[2].1], [wheels[0].3 - wheels[0].2, wheels[2].3 - wheels[2].2])
        });
        for (node, (mut strips, radius, low, high)) in wheels.into_iter().enumerate() {
            // The wheel for the menus is open behind the spokes; the one for races has something dark there, and so have both here.
            let depth = strips.iter().filter(|s| s.surface.reflects).flat_map(|s| &s.vertices);
            let (deep, wide) = depth.map(|v| v.position).fold((f32::MIN, 0.0f32), |(d, w), p| (d.max(p[0]), w.max(libm::hypotf(p[1], p[2]))));
            if wide > 0.0 {
                strips.push(dark_behind(deep + 0.01, 0.97 * wide));
            }
            // The file has the hub's inner face near 0; a wheel turns about its middle.
            for vertex in strips.iter_mut().flat_map(|s| &mut s.vertices) {
                vertex.position[0] -= (low + high) / 2.0;
            }
            let reach = |s: &Strip| s.vertices.iter().map(|v| libm::hypotf(v.position[1], v.position[2])).fold(0.0, f32::max);
            self.tyre = strips.iter().max_by(|a, b| reach(a).total_cmp(&reach(b))).map(|s| s.surface);
            let name = ["fl", "fr", "rl", "rr"][node];
            let (left, front) = (node % 2 == 0, node < 2);
            let centre = [
                stance.track[usize::from(!front)] / 2.0 * if left { 1.0 } else { -1.0 },
                radius,
                stance.wheelbase / 2.0 * if front { 1.0 } else { -1.0 },
            ];
            let part = format!("wheel_{name}");
            // The game turns the right wheels half round.
            self.add(wheel, part.clone(), Part::Wheel, centre, strips, left)?;
            self.wheels.push(Wheel { name: name.to_string(), centre, radius, width: high - low, parts: vec![part] });
        }
        Ok(())
    }

    /// The middle of the axles is at 0 in every body, so one number places all wheels along the car: the one
    /// that leaves the most room between them and the sides of the body. Front values first.
    fn measure_stance(&self, radius: [f32; 2], width: [f32; 2]) -> Stance {
        let points = || self.nodes.iter().flat_map(|n| &n.meshes).flat_map(|m| &m.positions);
        let half = points().map(|p| p[0].abs()).fold(0.0, f32::max);
        let ends = points().fold([0.0f32; 2], |[f, r], p| [f.max(p[2]), r.max(-p[2])]);
        let sides: Vec<_> = points().filter(|p| p[0].abs() > 0.8 * half && p[1] < 1.0).collect();
        // Distance of the nearest point of the sides from the front (0) or the rear (1) wheel's middle.
        let away = |p: &[f32; 3], end: usize, at: f32| libm::hypotf(p[1] - radius[end], if end == 0 { p[2] - at } else { p[2] + at });
        let room = |end: usize, at: f32| sides.iter().map(|p| away(p, end, at)).fold(f32::MAX, f32::min);
        // The game's wheelbases are 0.50 to 0.73 of the length.
        let length = (ends[0] + ends[1]).min(50.0);
        let (mut at, mut best) = (0.29 * length, 0.0);
        let mut try_at = 0.25 * length;
        while try_at < 0.365 * length {
            let room = (room(0, try_at) / radius[0]).min(room(1, try_at) / radius[1]);
            if room > best {
                (at, best) = (try_at, room);
            }
            try_at += 0.005;
        }
        let track = [0, 1].map(|end| {
            let near = room(end, at) + 0.05;
            let lip = sides.iter().filter(|p| away(p, end, at) < near).map(|p| p[0].abs()).fold(0.0, f32::max);
            // The game's own tables put the tyre's outer face 16 mm inside the arch, on average.
            (2.0 * lip - width[end] - 0.033).max(half)
        });
        Stance { wheelbase: 2.0 * at, track, ride: 0.0 }
    }

    /// `info`: the car's file of `car/info`; `ride`: how high the body stands.
    pub fn finish(mut self, info: &[u8], ride: f32) -> Result<Scene, Error> {
        for point in self.nodes.iter_mut().filter(|n| n.part != Part::Wheel).flat_map(|n| &mut n.meshes).flat_map(|m| &mut m.positions) {
            point[1] += ride;
        }
        self.draw_out_borders();
        Ok(Scene {
            eye: eye(info)?.map(|[x, y, z]| [x, y + ride, z]),
            colours: (1..=self.colours).map(|n| format!("Colour {n}")).collect(),
            pictures: self.pictures,
            materials: self.materials,
            nodes: self.nodes,
            wheels: self.wheels,
        })
    }

    /// A `.gtcar` repeats every picture. Where the game draws out the border instead, the picture gets as much border as
    /// the triangles ask for and a little more, for the smaller sizes of it.
    fn draw_out_borders(&mut self) {
        let mut made: HashMap<(usize, [i64; 4]), usize> = HashMap::new();
        for index in 0..self.materials.len() {
            let repeats = self.materials[index].repeats;
            let Some(first) = self.materials[index].looks.iter().find_map(|l| l.picture) else { continue };
            if repeats == [true; 2] {
                continue;
            }
            let side = [self.pictures[first].width as i64, self.pictures[first].height as i64];
            let meshes = || self.nodes.iter().flat_map(|n| &n.meshes).filter(|m| m.material == index);
            let mut bounds = [0i64, 0, side[0], side[1]];
            for axis in 0..2 {
                if repeats[axis] {
                    continue;
                }
                let (low, high) = meshes().flat_map(|m| &m.uvs).fold((f32::MAX, f32::MIN), |(l, h), uv| (l.min(uv[axis]), h.max(uv[axis])));
                let more = (side[axis] / 16).max(4);
                // Farther out there is only more of the same border.
                let low = ((low * side[axis] as f32).floor() as i64).clamp(-8 * side[axis], 0) - more;
                let high = ((high * side[axis] as f32).ceil() as i64).clamp(side[axis], 9 * side[axis]) + more;
                bounds[axis] = low;
                bounds[axis + 2] = (high - low + 3) / 4 * 4;
            }
            let [left, top, width, height] = bounds;
            if self.materials[index].looks.iter().filter_map(|l| l.picture).any(|p| [self.pictures[p].width as i64, self.pictures[p].height as i64] != side) {
                continue;
            }
            for look in &mut self.materials[index].looks {
                let Some(from) = look.picture else { continue };
                look.picture = Some(*made.entry((from, bounds)).or_insert_with(|| {
                    let picture = &self.pictures[from];
                    let mut rgba = Vec::with_capacity((width * height * 4) as usize);
                    for y in 0..height {
                        for x in 0..width {
                            let at = |v: i64, axis: usize| if repeats[axis] { v.rem_euclid(side[axis]) } else { v.clamp(0, side[axis] - 1) };
                            let dot = ((at(y + top, 1) * side[0] + at(x + left, 0)) * 4) as usize;
                            rgba.extend(&picture.rgba[dot..dot + 4]);
                        }
                    }
                    self.pictures.push(Picture { width: width as u32, height: height as u32, rgba });
                    self.pictures.len() - 1
                }));
            }
            self.materials[index].repeats = [true; 2];
            for uv in self.nodes.iter_mut().flat_map(|n| &mut n.meshes).filter(|m| m.material == index).flat_map(|m| &mut m.uvs) {
                for axis in 0..2 {
                    uv[axis] = (uv[axis] * side[axis] as f32 - bounds[axis] as f32) / bounds[axis + 2] as f32;
                }
            }
        }
    }

    /// `turned`: the game's cars drive towards -Z, ours towards +Z.
    #[allow(clippy::too_many_arguments)]
    fn add(
        &mut self,
        from: File,
        name: String,
        part: Part,
        place: [f32; 3],
        strips: Vec<Strip>,
        turned: bool,
    ) -> Result<(), Error> {
        let mut meshes: BTreeMap<usize, Welded> = BTreeMap::new();
        for strip in strips {
            let material = match self.known_materials.get(&(from.id, strip.surface, part)) {
                Some(&material) => material,
                None => self.material(from, strip.surface, part)?,
            };
            meshes.entry(material).or_default().strip(&strip.vertices, turned);
        }
        let meshes = meshes.into_iter().map(|(material, welded)| welded.mesh(material)).filter(|m| !m.triangles.is_empty()).collect();
        self.nodes.push(Node { name, part, place, meshes });
        Ok(())
    }

    fn material(&mut self, from: File, surface: Surface, part: Part) -> Result<usize, Error> {
        if self.materials.len() >= MAX_MATERIALS {
            return Err(Error::damaged("too many materials"));
        }
        let dark = if surface.cover == Cover::Dark { 0.0 } else { 1.0 };
        let plain = Shine { diffuse: [dark; 3], glow: 0.0, ambient: dark, highlight: 0.0, power: 1.0 };
        let shine = surface.material.map_or(Ok(plain), |m| from.model.shine(m, 0))?;
        let mut looks = Vec::with_capacity(self.colours);
        for colour in 0..self.colours {
            let diffuse = surface.material.map_or(Ok(plain), |m| from.model.shine(m, colour))?.diffuse;
            let picture = surface.picture.map(|p| self.picture(from, p, colour, surface.cover)).transpose()?;
            looks.push(Look { picture, colour: diffuse.map(light) });
        }
        if looks.iter().all(|look| *look == looks[0]) {
            looks.truncate(1);
        }
        let clearest = looks.iter().filter_map(|l| l.picture).map(|p| self.clearest[p]).min().unwrap_or(255);
        let alpha = match surface.cover {
            Cover::Solid | Cover::Dark => Alpha::Solid,
            Cover::Frame if clearest < 255 => Alpha::Cutout,
            Cover::Cutout | Cover::Glow if clearest == 0 => Alpha::Cutout,
            Cover::Cutout | Cover::Frame | Cover::Glow => Alpha::Solid,
            _ if clearest < 255 => Alpha::Blend,
            _ => Alpha::Solid,
        };
        let kind = match part {
            Part::Glass => MaterialKind::Glass,
            // Only glass is drawn half through.
            _ if alpha == Alpha::Blend => MaterialKind::Glass,
            Part::HeadLight | Part::TailLight | Part::BrakeLight => MaterialKind::Light,
            Part::Body if surface.reflects && !self.behind_panes.contains(&surface) => MaterialKind::Paint,
            Part::Wheel if self.tyre == Some(surface) => MaterialKind::Rubber,
            Part::Wheel if surface.reflects => MaterialKind::Metal,
            _ => MaterialKind::Plastic,
        };
        let index = self.materials.len();
        self.materials.push(Material {
            name: format!("{} {}", kind.name(), index + 1),
            kind,
            alpha,
            double_sided: surface.double_sided,
            repeats: surface.picture.map_or(Ok([false; 2]), |p| from.model.repeats(usize::from(p)))?,
            rough: match kind {
                MaterialKind::Rubber => 0.9,
                _ if surface.reflects => 0.2,
                // The game gives it a highlight, but nothing is reflected in it.
                _ => (2.0 / (shine.power + 2.0)).sqrt().max(0.9),
            },
            reflects: match (surface.reflects, part) {
                (false, _) => 0.0,
                (true, Part::Wheel) if self.race => 0.25,
                (true, _) => 1.0,
            },
            glows: surface.cover == Cover::Glow,
            shine,
            looks,
        });
        self.known_materials.insert((from.id, surface, part), index);
        Ok(index)
    }

    fn picture(&mut self, from: File, index: u16, colour: usize, cover: Cover) -> Result<usize, Error> {
        let source = from.model.source(index, colour)?;
        if let Some(&known) = self.known_pictures.get(&(from.id, source, cover)) {
            return Ok(known);
        }
        let mut picture = from.model.picture(source)?;
        self.dots += picture.rgba.len() / 4;
        if self.dots > MAX_DOTS {
            return Err(Error::damaged("too many pictures"));
        }
        for dot in picture.rgba.chunks_exact_mut(4) {
            match cover {
                Cover::Solid | Cover::Dark => dot[3] = 255,
                Cover::Cutout | Cover::Glow => dot[3] = if dot[3] == 0 { 0 } else { 255 },
                Cover::Blend => {}
                Cover::Frame => dot[3] = if dot[3] >= SOLID { 255 } else { 0 },
                Cover::Pane => dot[3] = if dot[3] >= SOLID { 0 } else { dot[3].saturating_mul(2) },
                Cover::Blend2 => dot[3] = dot[3].saturating_mul(2),
                // Light that is added: bright dots cover, dark ones do not.
                Cover::Add => {
                    let most = dot[..3].iter().copied().max().unwrap_or(0).max(1);
                    for part in &mut dot[..3] {
                        *part = (u16::from(*part) * 255 / u16::from(most)) as u8;
                    }
                    dot[3] = (u16::from(most) * u16::from(dot[3].saturating_mul(2)) / 255) as u8;
                }
            }
        }
        if cover == Cover::Frame {
            under_the_pane(&mut picture);
        }
        colour_the_clear(&mut picture);
        self.clearest.push(picture.rgba.chunks_exact(4).map(|dot| dot[3]).min().unwrap_or(255));
        self.pictures.push(picture);
        self.known_pictures.insert((from.id, source, cover), self.pictures.len() - 1);
        Ok(self.pictures.len() - 1)
    }
}

/// A round black wall across the wheel.
fn dark_behind(depth: f32, radius: f32) -> Strip {
    const CORNERS: usize = 24;
    let at = |n: usize| {
        let turn = n as f32 / CORNERS as f32 * std::f32::consts::TAU;
        Vertex { position: [depth, radius * libm::sinf(turn), radius * libm::cosf(turn)], normal: Some([-1.0, 0.0, 0.0]), uv: Some([0.0; 2]), colour: None }
    };
    // Between one side of the round and the other.
    let vertices = (0..=CORNERS).map(|n| at(if n % 2 == 0 { n / 2 } else { CORNERS - n.div_ceil(2) })).take(CORNERS).collect();
    Strip { surface: Surface { picture: None, material: None, cover: Cover::Dark, double_sided: true, reflects: false }, vertices }
}

/// Lets the frame reach one dot under the pane, or a line of light shows between the two. The dot
/// itself stays glass, being less than half solid: on some cars all of a windscreen is that one dot.
fn under_the_pane(picture: &mut Picture) {
    const UNDER: u8 = 100;
    let (w, h) = (picture.width as usize, picture.height as usize);
    let frame: Vec<bool> = picture.rgba.chunks_exact(4).map(|dot| dot[3] != 0).collect();
    for at in 0..w * h {
        let (x, y) = (at % w, at / w);
        if !frame[at] && (y.saturating_sub(1)..=(y + 1).min(h - 1)).any(|y| frame[y * w + x.saturating_sub(1)..=y * w + (x + 1).min(w - 1)].contains(&true)) {
            picture.rgba[at * 4 + 3] = UNDER;
        }
    }
}

/// Lets what is clear take the colour beside it: half of it shows at the edge.
fn colour_the_clear(picture: &mut Picture) {
    let (w, h) = (picture.width as usize, picture.height as usize);
    let mut known: Vec<bool> = picture.rgba.chunks_exact(4).map(|dot| dot[3] != 0).collect();
    for _ in 0..8 {
        let before = known.clone();
        for at in (0..w * h).filter(|&at| !before[at]) {
            let (x, y) = (at % w, at / w);
            let beside = [(x > 0).then(|| at - 1), (x + 1 < w).then(|| at + 1), (y > 0).then(|| at - w), (y + 1 < h).then(|| at + w)];
            let beside: Vec<usize> = beside.into_iter().flatten().filter(|&n| before[n]).collect();
            if beside.is_empty() {
                continue;
            }
            for i in 0..3 {
                picture.rgba[at * 4 + i] = (beside.iter().map(|n| usize::from(picture.rgba[n * 4 + i])).sum::<usize>() / beside.len()) as u8;
            }
            known[at] = true;
        }
    }
}

/// The solid surfaces of which every strip is one of a see-through surface too.
fn behind_panes(strips: &[Strip]) -> Vec<Surface> {
    let places = |strip: &Strip| strip.vertices.iter().map(|v| v.position.map(f32::to_bits)).collect::<Vec<_>>();
    let panes: HashSet<_> = strips.iter().filter(|s| s.surface.reflects && s.surface.cover == Cover::Blend2).map(places).collect();
    let mut found: Vec<Surface> = Vec::new();
    let mut paint: Vec<Surface> = Vec::new();
    for strip in strips.iter().filter(|s| s.surface.reflects && matches!(s.surface.cover, Cover::Solid | Cover::Cutout)) {
        let list = if panes.contains(&places(strip)) { &mut found } else { &mut paint };
        if !list.contains(&strip.surface) {
            list.push(strip.surface);
        }
    }
    found.retain(|surface| !paint.contains(surface));
    found
}

/// The driver's eyes: camera 26 of the car. The file has the way from there to the car's origin.
fn eye(info: &[u8]) -> Result<Option<[f32; 3]>, Error> {
    const DRIVER: usize = 26;
    let b = Bytes(info);
    if !info.starts_with(b"CAR4") {
        return Err(Error::damaged("the file about the car is another one"));
    }
    let main = b.at(0x10)?;
    let (cameras, at) = (b.at(main + 0x40)?, b.at(main + 0x44)?);
    if cameras <= DRIVER {
        return Ok(None);
    }
    let [x, y, z] = b.floats(at + DRIVER * 0x20)?;
    Ok(Some([x, -y, z]).filter(|p| p.iter().all(|v| v.abs() < 50.0) && p[1] > 0.0))
}

impl Part {
    fn name(self) -> &'static str {
        match self {
            Part::Body => "body",
            Part::Glass => "glass",
            Part::HeadLight => "head_light",
            Part::TailLight => "tail_light",
            Part::BrakeLight => "brake_light",
            Part::Wheel => "wheel",
            Part::Interior => "interior",
        }
    }
}

impl MaterialKind {
    fn name(self) -> &'static str {
        match self {
            MaterialKind::Paint => "Paint",
            MaterialKind::Glass => "Glass",
            MaterialKind::Light => "Light",
            MaterialKind::Metal => "Metal",
            MaterialKind::Rubber => "Rubber",
            MaterialKind::Plastic => "Plain",
        }
    }
}

/// A stored colour (sRGB) as light.
pub(crate) fn light(c: f32) -> f32 {
    if c <= 0.04045 { c / 12.92 } else { libm::powf((c + 0.055) / 1.055, 2.4) }
}

/// Every point the car has while braking, with its picture and material.
type Braking = HashSet<([u32; 3], Option<u16>, Option<u16>)>;

fn braking(body: &File) -> Result<Braking, Error> {
    let strips = body.model.draw(0, true)?;
    Ok(strips.iter().flat_map(|s| s.vertices.iter().map(|v| (bits(v), s.surface.picture, s.surface.material))).collect())
}

/// Whether a strip looks different while braking: then it is a brake light.
fn changes(strip: &Strip, braking: &Braking) -> bool {
    strip.vertices.iter().all(|v| !braking.contains(&(bits(v), strip.surface.picture, strip.surface.material)))
}

/// The least and the greatest coordinates.
fn extent(strip: &Strip) -> ([f32; 3], [f32; 3]) {
    strip.vertices.iter().fold(([f32::MAX; 3], [f32::MIN; 3]), |(low, high), v| {
        ([0, 1, 2].map(|i| v.position[i].min(low[i])), [0, 1, 2].map(|i| v.position[i].max(high[i])))
    })
}

fn bits(vertex: &Vertex) -> [u32; 3] {
    vertex.position.map(f32::to_bits)
}

/// Joins strips into triangles over shared points.
#[derive(Default)]
struct Welded {
    known: HashMap<[u32; 9], u32>,
    points: Vec<Vertex>,
    triangles: Vec<[u32; 3]>,
}

impl Welded {
    fn strip(&mut self, strip: &[Vertex], turned: bool) {
        let turn = |p: [f32; 3]| if turned { [-p[0], p[1], -p[2]] } else { p };
        let indexes: Vec<u32> = strip
            .iter()
            .map(|v| {
                let v = Vertex { position: turn(v.position), normal: v.normal.map(turn), ..*v };
                let ([x, y, z], [i, j, k], [s, t]) = (v.position, v.normal.unwrap_or_default(), v.uv.unwrap_or_default());
                let key = [x, y, z, i, j, k, s, t].map(f32::to_bits);
                let colour = v.colour.map_or(0, u32::from_le_bytes);
                let key = std::array::from_fn(|n| *key.get(n).unwrap_or(&colour));
                *self.known.entry(key).or_insert_with(|| {
                    self.points.push(v);
                    self.points.len() as u32 - 1
                })
            })
            .collect();
        for (i, corner) in indexes.windows(3).enumerate() {
            let [a, b, c] = [corner[0], corner[1], corner[2]];
            if a != b && b != c && a != c {
                self.triangles.push(if i % 2 == 0 { [a, b, c] } else { [b, a, c] });
            }
        }
    }

    fn mesh(self, material: usize) -> Mesh {
        let points = &self.points;
        let mut normals = vec![[0.0f32; 3]; points.len()];
        // Surfaces that the game draws without light have no normals: take them from the triangles.
        for t in &self.triangles {
            let [a, b, c] = t.map(|i| points[i as usize].position);
            let (u, v) = ([0, 1, 2].map(|i| b[i] - a[i]), [0, 1, 2].map(|i| c[i] - a[i]));
            for &corner in t {
                for (i, part) in normals[corner as usize].iter_mut().enumerate() {
                    *part += u[(i + 1) % 3] * v[(i + 2) % 3] - u[(i + 2) % 3] * v[(i + 1) % 3];
                }
            }
        }
        // A triangle of one dot of its picture has no size there, and some graphics cards cannot work with that.
        let mut uvs: Vec<[f32; 2]> = points.iter().filter_map(|p| p.uv).collect();
        if uvs.len() == points.len() {
            for t in &self.triangles {
                if points[t[0] as usize].uv == points[t[1] as usize].uv && points[t[0] as usize].uv == points[t[2] as usize].uv {
                    for corner in t.map(|i| i as usize) {
                        let ([u, v], [x, y, z]) = (points[corner].uv.unwrap_or_default(), points[corner].position);
                        uvs[corner] = [u + 1e-3 * (x + z), v + 1e-3 * y];
                    }
                }
            }
        }
        Mesh {
            material,
            positions: points.iter().map(|p| p.position).collect(),
            normals: points.iter().zip(normals).map(|(p, own)| p.normal.unwrap_or_else(|| unit(own))).collect(),
            uvs,
            colours: points.iter().filter_map(|p| p.colour).collect(),
            triangles: self.triangles,
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    /// Two dots, black and white, that the game does not repeat: left and right of them their colour goes on.
    #[test]
    fn a_border_is_in_the_picture_when_the_car_repeats_it() {
        let mut builder = Builder::default();
        builder.pictures.push(Picture { width: 2, height: 1, rgba: vec![0, 0, 0, 255, 255, 255, 255, 255] });
        let look = Look { picture: Some(0), colour: [1.0; 3] };
        builder.materials.push(Material {
            name: "Paint 1".into(),
            kind: MaterialKind::Paint,
            alpha: Alpha::Solid,
            double_sided: false,
            repeats: [false, true],
            rough: 0.2,
            reflects: 1.0,
            glows: false,
            shine: Shine { diffuse: [1.0; 3], glow: 0.0, ambient: 1.0, highlight: 0.0, power: 1.0 },
            looks: vec![look],
        });
        let uvs = vec![[-2.0, 0.5], [0.25, 0.5], [0.75, 0.5], [3.0, 0.5], [f32::NAN, 0.5]];
        let mesh = Mesh { material: 0, positions: vec![[0.0; 3]; 5], normals: Vec::new(), uvs, colours: Vec::new(), triangles: Vec::new() };
        builder.nodes.push(Node { name: "body".into(), part: Part::Body, place: [0.0; 3], meshes: vec![mesh] });
        builder.draw_out_borders();
        let picture = &builder.pictures[builder.materials[0].looks[0].picture.unwrap()];
        let red = |uv: &[f32; 2]| picture.rgba[(uv[0] * picture.width as f32) as usize * 4];
        let uvs = &builder.nodes[0].meshes[0].uvs;
        assert!(uvs[..4].iter().all(|uv| (0.0..1.0).contains(&uv[0])), "{uvs:?}");
        assert_eq!(uvs[..4].iter().map(red).collect::<Vec<_>>(), [0, 0, 255, 255]);
        assert_eq!(builder.materials[0].repeats, [true; 2]);
    }

    #[test]
    fn what_lies_behind_a_window_is_no_paint() {
        let surface = |picture, cover| Surface { picture: Some(picture), material: None, cover, double_sided: false, reflects: true };
        let strip = |surface, z: f32| {
            let vertices = [[0.0, 1.0, z], [1.0, 1.0, z], [0.0, 2.0, z]].map(|position| Vertex { position, normal: None, uv: None, colour: None });
            Strip { surface, vertices: vertices.to_vec() }
        };
        let [dark, body, pane] = [surface(1, Cover::Solid), surface(2, Cover::Solid), surface(3, Cover::Blend2)];
        // The body's picture is on a window's place too, but not only there.
        let strips = [strip(dark, 0.0), strip(pane, 0.0), strip(body, 1.0), strip(body, 0.0)];
        assert_eq!(behind_panes(&strips), [dark]);
        assert_eq!(behind_panes(&[strip(dark, 0.0), strip(body, 1.0)]), []);
    }

    /// The middle of the first MX-5's windscreen is one row of its picture and nothing else.
    #[test]
    fn a_frame_reaches_under_its_pane() {
        let mut picture = Picture { width: 4, height: 1, rgba: [255, 0, 0, 0].iter().flat_map(|a| [9, 9, 9, *a]).collect() };
        under_the_pane(&mut picture);
        let alpha: Vec<u8> = picture.rgba.chunks(4).map(|dot| dot[3]).collect();
        // Half solid lies between the first dot and the second, nearer to the second, which itself is glass.
        assert!(alpha[0] == 255 && (80..128).contains(&alpha[1]) && alpha[2..] == [0, 0], "{alpha:?}");
    }
}
