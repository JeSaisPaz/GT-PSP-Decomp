//! A car that another mod brought, with a livery on it. Its model is what that mod's author made: all of it but the paint
//! stays as it is. The author's pictures of the paint may show one spot on several places of the car, so the paint is laid
//! out anew, with what his pictures show.

use std::collections::{BTreeMap, BTreeSet};
use std::path::{Component, Path, PathBuf};
use std::sync::Arc;
use std::time::Duration;

use carread::CarFiles;
use gtcar::{Car, MAX_MATERIALS, MAX_PICTURES, Material, Mesh, MaterialKind, PartKind, Picture, Vertex};
use gtcore::job::Job;
use gtcore::mod_cars::{Body, cars_of, of_mod};
use gtcore::{CoreError, Manifest, table_patch};
use image::RgbaImage;
use serde_json::json;

use crate::bake::{Carry, carried};
use crate::build::linear_colour;
use crate::car::{CarFile, Finish};
use crate::glb::{Geometry, Model};
use crate::layout::laid_out_in;
use crate::layouts::Layouts;
use crate::made::E_LIVERY_OTHER_CAR;
use crate::math::{V2, cross, normalize, sub};
use crate::painted::SIDE;
use crate::show::{Pictures, sizes_of};
use crate::{Built, Layer, Marked, PaintDesign, Problem, bake_image};

/// A car may be like one of another mod, that one like one of a third.
const MOST_MODS: usize = 16;

/// What a livery is painted on.
#[derive(Debug, Clone, PartialEq)]
pub enum Source {
    Game(CarFiles),
    Mod(ModCar),
}

impl From<CarFiles> for Source {
    fn from(files: CarFiles) -> Self {
        Source::Game(files)
    }
}

impl Source {
    /// What a livery knows its car by: the hash of the model.
    pub fn sha256(&self) -> String {
        match self {
            Source::Game(files) => files.sha256(),
            Source::Mod(car) => gtcore::sha256_hex(&car.menu.model),
        }
    }
}

/// A car of a mod with a model of its own.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ModCar {
    pub name: String,
    pub(crate) menu: ModelFile,
    /// The simpler one for races, if the mod has one.
    pub(crate) race: Option<ModelFile>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub(crate) struct ModelFile {
    model: Vec<u8>,
    /// Of the first colour.
    design: Option<Vec<u8>>,
}

/// A car of a mod as an editor shows it: its paint laid out as the painted picture has it.
pub struct ModView {
    /// What each material of `model` is.
    pub car: CarFile,
    pub model: Vec<u8>,
    pub marked: Marked,
    /// The first colour, which lies under the author's own pictures.
    pub colour: String,
    /// The author has pictures on the paint, which one colour takes away.
    pub pictures: bool,
}

impl ModCar {
    /// Stops when `job` is cancelled.
    pub fn view(&self, layouts: &Layouts, job: &Job) -> Result<ModView, Vec<Problem>> {
        let (mut car, own) = self.menu.read()?;
        car.parts.iter_mut().for_each(|part| part.levels.truncate(1));
        let was = car.materials.clone();
        let laid = lay_out(&car, &was, &own, 0, true, &mut |glb| layouts.lay_out(glb, &mut layouts.one.clone(), job))?.ok_or_else(|| no_paint(&self.name))?;
        let colour = first_colour(&car)?.clone();
        // What is painted in the driver's seat is not of the picture.
        for is in car.materials.iter_mut().filter(|is| is.kind == MaterialKind::Paint) {
            let [r, g, b] = colour.paint;
            (is.kind, is.colour) = (MaterialKind::Plastic, [r, g, b, 1.0]);
        }
        let (mut given, mut pictures) = (BTreeMap::new(), false);
        for Shape { at: (part, mesh), geometry, vertices, .. } in laid.shapes()? {
            let mesh = &mut car.parts[part].levels[0][mesh];
            mesh.material = *given.entry(mesh.material).or_insert_with_key(|&old| {
                let of = was[old as usize];
                pictures |= !of.cut_out && (of.colour_picture.is_some() || own.contains_key(&old));
                // The view shows the paint without the author's bumps: their picture has his layout.
                car.materials.push(Material { colour_picture: None, normal_picture: None, surface_picture: None, ..of });
                car.materials.len() as u32 - 1
            });
            put_back(mesh, geometry, &vertices);
        }
        let kind = |kind: MaterialKind| match kind {
            MaterialKind::Paint => Finish::Paint,
            MaterialKind::Metal => Finish::Metal,
            MaterialKind::Chrome => Finish::Chrome,
            MaterialKind::Glass => Finish::Glass,
            MaterialKind::Rubber => Finish::Rubber,
            MaterialKind::Plastic => Finish::Plastic,
            MaterialKind::Light => Finish::Light,
        };
        let materials = car.materials.iter().enumerate().map(|(n, is)| (crate::show::material_name(n), crate::car::Material { kind: Some(kind(is.kind)), ..Default::default() })).collect();
        let about = crate::car::About { name: self.name.clone(), like: String::new(), replaces: false, maker: None, price: None, year: None };
        let shown = CarFile { format: crate::car::FORMAT, car: about, data: None, fit: Default::default(), wheels: Default::default(), eye: None, parts: BTreeMap::new(), turns: BTreeMap::new(), materials, colours: Vec::new(), engine: None };
        Ok(ModView { car: shown, model: crate::show::show(&car, 0, None)?, marked: laid.marked, colour: hex(colour.paint), pictures })
    }

    /// The first colour of its paint, `#rrggbb`.
    pub fn colour(&self) -> Result<String, Problem> {
        Ok(hex(first_colour(&gtcar::read(&self.menu.model).map_err(unreadable)?)?.paint))
    }

    /// All a painted car depends on.
    pub(crate) fn bytes(&self) -> impl Iterator<Item = &[u8]> {
        let files = [Some(&self.menu), self.race.as_ref()].into_iter();
        files.flat_map(|file| [file.map(|file| &file.model[..]), file.and_then(|file| file.design.as_deref())]).map(Option::unwrap_or_default)
    }
}

/// The model of `car`, one of the game's or `<mod id>:<car id>`. `folder`: that of a mod which is on. `game`: the files of a
/// car of the game; many a mod's car has the model of one.
pub fn find(car: &str, folder: &dyn Fn(&str) -> Option<PathBuf>, game: &mut dyn FnMut(&str) -> gtcore::Result<CarFiles>) -> gtcore::Result<Source> {
    let refuse = |why: String| Err(CoreError::new(E_LIVERY_OTHER_CAR, why));
    let mut at = car.to_string();
    for _ in 0..MOST_MODS {
        let Some((of, id)) = of_mod(&at) else { return game(&at).map(Source::Game) };
        let Some(folder) = folder(of) else { return refuse(format!("the mod {of}, whose car it is for, is not on")) };
        let manifest = Manifest::load(&folder)?;
        let Some(found) = cars_of(&manifest).into_iter().find(|one| one.id == id) else {
            return refuse(format!("the mod {of} {} has no car {id}", manifest.version));
        };
        match found.body {
            Body::Painted => return refuse(format!("the car {id} of the mod {of} is painted itself: take the one it was painted on")),
            Body::Like(like) => at = like,
            Body::File(file) => {
                let read = |name: &str| read_of(&folder, name);
                if let Err(why) = table_patch::check_car_model(&file, &manifest, read) {
                    return refuse(format!("{file} of the mod {of}: {why}"));
                }
                let with_design = |name: &str| read(name).map(|model| ModelFile { model, design: read(&gtcar::design_file(name, 0)) });
                let Some(menu) = with_design(&file) else { return refuse(format!("the mod {of} has no file {file}")) };
                return Ok(Source::Mod(ModCar { name: found.name, menu, race: with_design(&gtcar::race_file(&file)) }));
            }
        }
    }
    refuse(format!("{car} is like a car that is like it"))
}

/// The file `name` of the mod in `folder`. A mod installed from a folder may say or hold anything: nothing outside of it is
/// read, and nothing that is no file.
fn read_of(folder: &Path, name: &str) -> Option<Vec<u8>> {
    let plain = Path::new(name).components().all(|part| matches!(part, Component::Normal(_)));
    let file = folder.join(name).canonicalize().ok().filter(|file| plain && file.is_file())?;
    file.starts_with(folder.canonicalize().ok()?).then(|| std::fs::read(file).ok())?
}

/// The paint of one level of detail, laid out flat.
struct Laid {
    /// With the author's layout as TEXCOORD_0 and the place of each vertex in its mesh as TEXCOORD_1.
    marked: Marked,
    set: usize,
    /// The part and the mesh of each of its surfaces.
    meshes: Vec<(usize, usize)>,
}

/// A surface of the paint on its new layout.
struct Shape {
    /// The part and the mesh.
    at: (usize, usize),
    geometry: Geometry,
    /// The author's layout.
    theirs: Vec<V2>,
    /// In the first number, the place each vertex had in its mesh.
    vertices: Vec<V2>,
}

impl Laid {
    fn shapes(&self) -> Result<Vec<Shape>, Problem> {
        let model = Model::parse(&self.marked.0)?;
        let surfaces = model.paint_primitives()?;
        let shape = |(surface, at): (&_, &_)| {
            let layout = |set: usize| Ok::<_, Problem>(model.geometry(surface, Some(set))?.uvs);
            Ok(Shape { at: *at, geometry: model.geometry(surface, Some(self.set))?, theirs: layout(0)?, vertices: layout(1)? })
        };
        surfaces.iter().zip(&self.meshes).map(shape).collect()
    }
}

/// Gives `mesh` its new layout. [`gtcar::write`] makes the tangents, which follow it.
fn put_back(mesh: &mut Mesh, geometry: Geometry, vertices: &[V2]) {
    mesh.vertices = vertices.iter().zip(&geometry.uvs).map(|([was, _], uv)| Vertex { uv: *uv, tangent: [0.0; 4], ..mesh.vertices[*was as usize] }).collect();
    mesh.indices = geometry.indices;
}

type Design = BTreeMap<u32, Arc<Picture>>;

impl ModelFile {
    /// The car, and the pictures of its first colour.
    fn read(&self) -> Result<(Car, Design), Problem> {
        let car = gtcar::read(&self.model).map_err(unreadable)?;
        let own = self.design.as_deref().filter(|_| car.colours.first().is_some_and(|colour| colour.design));
        let own = own.map(gtcar::read_design).transpose().map_err(unreadable)?;
        Ok((car, own.map(|design| design.pictures.into_iter().collect()).unwrap_or_default()))
    }
}

fn first_colour(car: &Car) -> Result<&gtcar::Colour, Problem> {
    car.colours.first().ok_or_else(|| Problem::new("E_CAR_COLOURS", "The car has no colour."))
}

fn no_paint(name: &str) -> Problem {
    Problem::new("E_LIVERY_NO_PAINT", format!("{name} has no paint a livery could lie on."))
}

fn unreadable(e: gtcar::Error) -> Problem {
    Problem::new("E_CAR_BUILD", format!("The car of the mod cannot be read: {}", e.0))
}

fn is_outside(part: &gtcar::Part) -> bool {
    part.kind < PartKind::Interior
}

/// Paints the first colour of `file`, and how many of the layers lie on the car. `over_original` as in [`crate::painted_car`].
/// `left` is what the car has of its time for `layouts`.
pub(crate) fn paint(file: &ModelFile, name: &str, livery: &PaintDesign, folder: &Path, layouts: &Layouts, left: &mut Duration, job: &Job) -> Result<(Built, usize), Vec<Problem>> {
    let (mut car, own) = file.read()?;
    let mut colour = first_colour(&car)?.clone();
    let over_original = livery.over_original;
    let base = if over_original { hex(colour.paint) } else { livery.layers.first().and_then(|base| base.colour.clone()).unwrap_or_default() };
    let livery = PaintDesign { layers: std::iter::once(Layer::base(&*base)).chain(livery.layers.iter().skip(1).cloned()).collect(), over_original, ..Default::default() };

    let was = car.materials.clone();
    let painted = |outside: bool| -> BTreeSet<u32> {
        let parts = car.parts.iter().filter(|part| is_outside(part) == outside);
        parts.flat_map(|part| part.levels.iter().flatten()).map(|mesh| mesh.material).filter(|is| was[*is as usize].kind == MaterialKind::Paint).collect()
    };
    let (outside, inside) = (painted(true), painted(false));
    if outside.is_empty() {
        return Err(no_paint(name).into());
    }
    let mut levels = car.parts.iter().filter(|part| is_outside(part)).map(|part| part.levels.len()).max().unwrap_or(0);
    // A file has room for so many. Without the simpler models the car looks the same.
    if was.len() + outside.len() * levels > MAX_MATERIALS || car.pictures.len() + 4 * levels + inside.len() > MAX_PICTURES {
        car.parts.iter_mut().for_each(|part| part.levels.truncate(1));
        levels = 1;
    }

    // The car has one colour, so its pictures are the paint's own. A design file would hold them once for each material.
    let mut lie = 0;
    for level in 0..levels {
        job.check().map_err(|e| Problem::new(&e.code, e.message))?;
        let Some(laid) = lay_out(&car, &was, &own, level, over_original, &mut |glb| layouts.lay_out(glb, left, job))? else { continue };
        let side = SIDE >> level;
        let baked = bake_image(&laid.marked.0, &livery, folder, side)?;
        if level == 0 {
            lie = livery.layers.len() - 1 - baked.unseen.len();
        }
        let mut dots = image::load_from_memory(&baked.png).map_err(|e| Problem::new("E_PAINT_PNG", e.to_string()))?.to_rgba8();
        let encoded = |dots: &RgbaImage| Picture::colour(side, side, dots).map_err(unreadable);
        let any = |cut: bool| laid.meshes.iter().any(|(part, mesh)| was[car.parts[*part].levels[level][*mesh].material as usize].cut_out == cut);
        // Its alpha is the holes there, elsewhere how much of the paint it covers: where it does not, the paint shines.
        let cut = any(true).then(|| encoded(&dots)).transpose()?;
        let plain = gtcore::livery::colour(&base).ok_or_else(|| Problem::new("E_CAR_COLOUR", format!("'{base}' is no colour.")))?;
        dots.pixels_mut().filter(|dot| dot.0[..3] == plain[..3]).for_each(|dot| dot[3] = 0);
        let over = (any(false) && dots.pixels().any(|dot| dot[3] != 0)).then(|| encoded(&dots)).transpose()?;

        let shapes = laid.shapes()?;
        let old = |(part, mesh): (usize, usize)| car.parts[part].levels[level][mesh].material;
        // His other pictures of the paint, which have his layout.
        let other = |of: fn(&Material) -> Option<u32>, normal: bool| {
            let mut sizes: BTreeMap<u32, Vec<RgbaImage>> = BTreeMap::new();
            for place in shapes.iter().filter_map(|shape| of(&was[old(shape.at) as usize])) {
                sizes.entry(place).or_insert_with(|| sizes_of(&car.pictures[place as usize], normal, side));
            }
            let surfaces: Vec<Carry> = shapes.iter().map(|Shape { at, geometry, theirs, .. }| {
                let sizes = of(&was[old(*at) as usize]).and_then(|place| sizes.get(&place)).map_or(&[][..], Vec::as_slice);
                Carry { geometry, theirs, sizes }
            }).collect();
            (!sizes.is_empty()).then(|| carried(&surfaces, side, normal))
        };
        let normals = other(|is| is.normal_picture, true).map(|dots| Picture::normals(side, side, &dots)).transpose().map_err(unreadable)?;
        let surface = other(|is| is.surface_picture, false).map(|dots| Picture::surface(side, side, &dots)).transpose().map_err(unreadable)?;
        let mut add = |picture: Option<Picture>| picture.map(|picture| {
            car.pictures.push(picture);
            car.pictures.len() as u32 - 1
        });
        let (normals, surface, cut, over) = (add(normals), add(surface), add(cut), add(over));

        let mut given: BTreeMap<u32, u32> = BTreeMap::new();
        for Shape { at: (part, mesh), geometry, vertices, .. } in shapes {
            let mesh = &mut car.parts[part].levels[level][mesh];
            let of = was[mesh.material as usize];
            mesh.material = *given.entry(mesh.material).or_insert_with_key(|&old| {
                let new = Material { colour_picture: if of.cut_out { cut } else { over }, normal_picture: of.normal_picture.and(normals), surface_picture: of.surface_picture.and(surface), ..of };
                let place = if level == 0 && !inside.contains(&old) { old } else { car.materials.len() as u32 };
                match car.materials.get_mut(place as usize) {
                    Some(is) => *is = new,
                    None => car.materials.push(new),
                }
                place
            });
            put_back(mesh, geometry, &vertices);
        }
    }
    for place in inside {
        let is = &mut car.materials[place as usize];
        if !over_original && !is.cut_out {
            is.colour_picture = None;
        } else if let Some(picture) = own.get(&place) {
            is.colour_picture = Some(car.pictures.len() as u32);
            car.pictures.push((**picture).clone());
        }
    }

    if !over_original {
        let [r, g, b, _] = linear_colour(&base, "base")?;
        (colour.paint, colour.pearl_strength) = ([r, g, b], 0.0);
    }
    colour.name = name[..name.floor_char_boundary(63)].to_string();
    colour.design = false;
    car.colours = vec![colour];
    drop_unused_pictures(&mut car);
    let model = gtcar::write(&car).map_err(|e| Problem::new("E_CAR_BUILD", format!("The painted car cannot be written: {}", e.0)))?;
    Ok((Built { files: vec![("car.gtcar".to_string(), model)], warnings: Vec::new() }, lie))
}

type Unwrap<'a> = &'a mut dyn FnMut(&[u8]) -> Result<(Vec<u8>, usize), Vec<Problem>>;

/// `None` for a level without paint.
fn lay_out(car: &Car, materials: &[Material], own: &Design, level: usize, pictures: bool, unwrap: Unwrap) -> Result<Option<Laid>, Vec<Problem>> {
    let mut model = carmesh::Model::default();
    let mut meshes = Vec::new();
    for (p, part) in car.parts.iter().enumerate().filter(|(_, part)| is_outside(part)) {
        for (m, mesh) in part.levels.get(level).into_iter().flatten().enumerate().filter(|(_, mesh)| materials[mesh.material as usize].kind == MaterialKind::Paint) {
            let position = |n: u32| mesh.vertices[n as usize].position;
            let has_area = |[a, b, c]: [u32; 3]| normalize(cross(sub(position(b), position(a)), sub(position(c), position(a)))).is_some();
            let corners = mesh.indices.chunks_exact(3).map(|ids| [ids[0], ids[1], ids[2]]).filter(|ids| has_area(*ids));
            let shape = carmesh::Part {
                name: format!("{p} {m}"),
                positions: mesh.vertices.iter().map(|vertex| std::array::from_fn(|axis| vertex.position[axis] + part.pivot[axis])).collect(),
                normals: mesh.vertices.iter().map(|vertex| vertex.normal).collect(),
                uvs: mesh.vertices.iter().map(|vertex| vertex.uv).collect(),
                uvs1: (0..mesh.vertices.len()).map(|n| [n as f32, 0.0]).collect(),
                triangles: corners.map(|v| carmesh::Triangle { v, material: Some(mesh.material) }).collect(),
                ..Default::default()
            };
            if !shape.triangles.is_empty() {
                model.parts.push(shape);
                meshes.push((p, m));
            }
        }
    }
    if meshes.is_empty() {
        return Ok(None);
    }
    let mut held = Pictures::default();
    for (n, source) in materials.iter().enumerate() {
        let mut extra = json!({ "extras": { "kind": "other" } });
        if source.kind == MaterialKind::Paint {
            extra = json!({ "extras": { "kind": "paint", "light": true }, "alphaMode": if source.cut_out { "MASK" } else { "BLEND" } });
            let design = own.get(&(n as u32));
            let picture = design.map(|picture| &**picture).or_else(|| source.colour_picture.and_then(|place| car.pictures.get(place as usize)));
            if let Some(picture) = picture.filter(|_| pictures || source.cut_out) {
                extra["pbrMetallicRoughness"] = json!({ "baseColorTexture": held.add_once(picture, SIDE)? });
            }
        }
        model.materials.push(carmesh::Material { name: format!("{n}"), extra: Some(extra), ..Default::default() });
    }
    held.put_into(&mut model);
    let (model, set) = unwrap(&carmesh::write_glb(&model))?;
    Ok(Some(Laid { marked: laid_out_in(&model, set)?, set, meshes }))
}

fn drop_unused_pictures(car: &mut Car) {
    let used: BTreeSet<u32> = car.materials.iter().flat_map(|is| [is.colour_picture, is.normal_picture, is.surface_picture]).flatten().collect();
    let new: BTreeMap<u32, u32> = used.iter().zip(0..).map(|(old, new)| (*old, new)).collect();
    let mut place = 0;
    car.pictures.retain(|_| {
        place += 1;
        used.contains(&(place - 1))
    });
    for is in &mut car.materials {
        for held in [&mut is.colour_picture, &mut is.normal_picture, &mut is.surface_picture] {
            *held = held.and_then(|old| new.get(&old).copied());
        }
    }
}

fn hex(light: [f32; 3]) -> String {
    let [r, g, b] = light.map(|light| {
        let x = if light <= 0.003_130_8 { light * 12.92 } else { 1.055 * libm::powf(light, 1.0 / 2.4) - 0.055 };
        (x * 255.0).round() as u8
    });
    format!("#{r:02x}{g:02x}{b:02x}")
}

