//! One of the game's own cars, or of another mod's (`modcar.rs`), with a livery on it.

use std::path::Path;

use carread::{CarFiles, ImportedCar, ImportedModel, Palettes};
use carrender::{Camera, RenderOptions};
use gtcore::job::Job;
use gtcore::livery::{Layer, Livery};

use crate::car::{Colour, Finish};
use crate::layouts::Layouts;
use crate::primer::{alike, coloured, paint_among, primers};
use crate::made::E_LIVERY_OTHER_CAR;
use crate::modcar::{self, ModCar, Source};
use crate::{Built, PaintDesign, Problem, Shown, bake_image, build_car, copied, flat};

/// Pixels along a side of the picture that holds all of the paint.
pub(crate) const SIDE: u32 = 2048;
const DESIGN: &str = "livery.png";
/// Bytes of a mod's car from which it is painted alone: with 48 MB of pictures it takes 340 MB, with a million triangles 740.
const LARGE: usize = 16 << 20;

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct PaintedCar {
    /// The `.gtcar` for menus, and its paint: the ending of the file's name, `.0.gtpaint`, and the file.
    pub model: Vec<u8>,
    pub paints: Vec<(String, Vec<u8>)>,
    /// The same for races, `.race.gtcar`: the game has a simpler model there, with the roof of an open car closed. A car of a
    /// mod may have none.
    pub race_model: Option<Vec<u8>>,
    pub race_paints: Vec<(String, Vec<u8>)>,
    /// The game's own car for races in the livery's one colour: the bonnet before the driver's eyes is of it.
    pub race_game: Option<Vec<u8>>,
    /// A PNG for lists of cars.
    pub picture: Vec<u8>,
}

/// Raised whenever the same car and livery give other files than before: what was kept is made again.
pub const PAINTER: u32 = 5;

/// The car of `source` with the livery of a mod, whose folder is `folder`; `layouts` are for that of a mod. A cancelled
/// `job` ends it with `E_CANCELLED`.
pub fn paint_livery(source: impl Into<Source>, livery: &Livery, folder: &Path, layouts: &Layouts, job: &Job) -> Result<PaintedCar, Vec<Problem>> {
    let source = source.into();
    let changed = livery.of_mod().is_some() && source.sha256() != livery.car_sha256;
    let layers = std::iter::once(Layer::base(livery.base.clone())).chain(livery.layers.iter().cloned()).collect();
    let design = PaintDesign { layers, over_original: livery.over_original, ..PaintDesign::default() };
    let (painted, name) = match source {
        Source::Game(files) => (paint_game(files, livery, &design, folder, job), None),
        Source::Mod(car) => (paint_mod(&car, &design, folder, layouts, job), Some(car.name)),
    };
    let (painted, lie) = painted?;
    if changed && lie == 0 && !livery.layers.is_empty() {
        let name = name.unwrap_or_else(|| livery.car.clone());
        let message = format!("{name} has another model since the livery was made, and nothing of the livery lies on it any more.");
        return Err(Problem::new(E_LIVERY_OTHER_CAR, message).into());
    }
    Ok(painted)
}

/// The painted car, and how many of the layers lie on it, as `paint` and `paint_mod` say.
type Painted = Result<(PaintedCar, usize), Vec<Problem>>;

fn paint_mod(car: &ModCar, design: &PaintDesign, folder: &Path, layouts: &Layouts, job: &Job) -> Painted {
    let large = car.bytes().map(<[u8]>::len).sum::<usize>() > LARGE;
    let _turn = large.then(|| layouts.turn.lock().unwrap_or_else(|poisoned| poisoned.into_inner()));
    let mut left = layouts.one;
    let mut paint = |file| modcar::paint(file, &car.name, design, folder, layouts, &mut left, job);
    let (menu, lie) = paint(&car.menu)?;
    let race = car.race.as_ref().map(paint).transpose()?;
    Ok((whole(menu, race.map(|(race, _)| race), job)?, lie))
}

fn paint_game(files: CarFiles, livery: &Livery, design: &PaintDesign, folder: &Path, job: &Job) -> Painted {
    let said = |e: carread::Error| Problem::new(&e.code, e.message);
    let was = if let [only] = &files.car.colours[..] { Some(only.colour.as_str()) } else { None };
    let race_game = if livery.over_original { None } else { carread::recoloured(&files.race_body, |palettes| one_colour(palettes, &livery.base, was)).map_err(said)? };
    let car = carread::convert(files).map_err(said)?;
    let (painted, lie) = paint(&car, design, folder, job)?;
    Ok((PaintedCar { race_game, ..painted }, lie))
}

/// The palettes of the game's own pictures with what is paint in them in the colour `to`. `was`: the colour of the car, if
/// the game sells it in no other.
fn one_colour(palettes: &[Palettes], to: &str, was: Option<&str>) -> Option<Vec<Vec<[u8; 3]>>> {
    let [r, g, b, _] = gtcore::livery::colour(to)?;
    let of_primer = |primer: &image::RgbaImage| primer.pixels().map(|dot| coloured(dot.0, [r, g, b])).collect();
    let as_picture = |palette: &Vec<[u8; 4]>| image::RgbaImage::from_raw(palette.len() as u32, 1, palette.concat());
    if let Some(was) = was {
        let [r, g, b, _] = gtcore::livery::colour(was)?;
        let shiny: Vec<_> = palettes.iter().filter(|all| all.shiny).filter_map(|all| all.colours.first()).flatten().map(|dot| image::Rgba(*dot)).collect();
        let was = paint_among(&shiny, [r, g, b]);
        let first = palettes.iter().map(|all| {
            let mut primer = as_picture(all.colours.first()?)?;
            primer.pixels_mut().for_each(|dot| *dot = if all.shiny { alike(*dot, was) } else { image::Rgba([dot[0], dot[1], dot[2], 0]) });
            Some(of_primer(&primer))
        });
        return first.collect();
    }
    let looks = palettes.iter().map(|all| all.colours.iter().map(as_picture).collect()).collect::<Option<Vec<Vec<_>>>>()?;
    Some(primers(&looks)?.iter().map(of_primer).collect())
}

/// Paints `livery` on `car` in its first colour. Its pictures are files of `folder`. `over_original`: over what the
/// paint shows in the game, else over the colour of the first layer.
pub fn painted_car(car: &ImportedCar, livery: &PaintDesign, folder: &Path, over_original: bool) -> Result<PaintedCar, Vec<Problem>> {
    paint(car, &PaintDesign { over_original, ..livery.clone() }, folder, &Job::default()).map(|(car, _)| car)
}

fn paint(car: &ImportedCar, livery: &PaintDesign, folder: &Path, job: &Job) -> Painted {
    let (menu, unseen) = painted(car, &car.menu, livery, folder, job)?;
    let (race, _) = painted(car, &car.race, livery, folder, job)?;
    Ok((whole(menu, Some(race), job)?, livery.layers.len().saturating_sub(1 + unseen)))
}

fn whole(menu: Built, race: Option<Built>, job: &Job) -> Result<PaintedCar, Vec<Problem>> {
    job.check().map_err(|e| Problem::new(&e.code, e.message))?;
    let options = RenderOptions { width: 896, height: 672, camera: Camera::List, ..RenderOptions::default() };
    let picture = carrender::render_bytes(&Shown::read(&menu)?.glb(0)?, &options).and_then(|picture| picture.encode_png());
    let picture = picture.map_err(|e| Problem::new(&e.code, e.message))?;
    let (model, paints) = files(menu)?;
    let (race_model, race_paints) = race.map(files).transpose()?.unzip();
    Ok(PaintedCar { model, paints, race_model, race_paints: race_paints.unwrap_or_default(), race_game: None, picture })
}

fn painted(car: &ImportedCar, model: &ImportedModel, livery: &PaintDesign, folder: &Path, job: &Job) -> Result<(Built, usize), Vec<Problem>> {
    let go_on = || job.check().map_err(|e| Problem::new(&e.code, e.message));
    go_on()?;
    let mut copy = copied(car, model, 1)?;
    let paint: Vec<String> = copy.car.materials.iter().filter(|(_, is)| is.kind == Some(Finish::Paint)).map(|(name, _)| name.clone()).collect();
    if paint.is_empty() {
        return Err(Problem::new("E_LIVERY_NO_PAINT", format!("{} has no paint a livery could lie on.", car.car.name)).into());
    }
    let flat = flat(&copy.glb, &copy.car, livery.over_original)?;
    go_on()?;
    let baked = bake_image(&flat.marked.0, livery, folder, SIDE)?;
    go_on()?;
    // Nobody sees the colour's name; a .gtcar has room for 63 bytes of it.
    let name = &car.car.name;
    copy.car.colours = vec![Colour {
        name: name[..name.floor_char_boundary(63)].to_string(),
        colour: livery.layers.first().and_then(|base| base.colour.clone()).unwrap_or_default(),
        metallic: livery.metallic as f32,
        pearl_colour: None,
        pearl: livery.pearl as f32,
        design: paint.into_iter().map(|material| (material, DESIGN.to_string())).collect(),
        layers: Vec::new(),
    }];
    let built = build_car(&car.car.id, &copy.car, &flat.model, &[], &|name| (name == DESIGN).then(|| baked.png.clone()))?;
    Ok((built, baked.unseen.len()))
}

fn files(built: Built) -> Result<(Vec<u8>, Vec<(String, Vec<u8>)>), Problem> {
    let mut files = built.files.into_iter();
    let (name, model) = files.next().ok_or_else(|| Problem::new("E_CAR_BUILD", "The car was not built."))?;
    let start = name.strip_suffix(".gtcar").unwrap_or(&name).len();
    Ok((model, files.map(|(name, bytes)| (name[start..].to_string(), bytes)).collect()))
}

#[cfg(test)]
mod tests {
    use super::*;

    /// The Shelby Cobra 427: its swatch is a darker and more violet blue than any of its pictures.
    #[test]
    fn the_paint_of_a_car_need_not_be_as_its_swatch() {
        let of = |dots: &[[u8; 3]], shiny| Palettes { shiny, colours: vec![dots.iter().map(|[r, g, b]| [*r, *g, *b, 128]).collect()] };
        let body = of(&[[24, 58, 83], [23, 53, 76], [21, 51, 72], [16, 38, 54], [8, 19, 27], [170, 170, 170]], true);
        let seats = of(&[[24, 58, 83]], false);
        let new = one_colour(&[body, seats], "#ff0000", Some("#0a193c")).unwrap();
        assert!(new[0][..5].iter().all(|[r, g, b]| *r > 60 && *g < 5 && *b < 5), "{new:?}");
        assert!(new[0][..3].iter().all(|[r, ..]| *r > 200), "as light as the paint itself: {new:?}");
        assert_eq!((new[0][5], new[1][0]), ([170; 3], [24, 58, 83]));
    }
}
