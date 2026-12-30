//! Liveries: `liveries/<id>.toml`, format `gt.livery.v1` (`schemas/livery.schema.json`). A livery is layers of paint for a
//! car the player has: the launcher makes the painted car on his PC from his own game. A mod with a livery therefore
//! never holds a model; its car names `made:<id>` as its model and picture.

use std::collections::BTreeMap;
use std::fs;
use std::path::Path;

use serde::{Deserialize, Serialize};

use crate::archive::{Limits, validate_entry_name};
use crate::manifest::{is_valid_mod_id, steers_text};
use crate::{CoreError, Manifest, Result, mod_cars, picture, scan, sha256_hex, sound};

pub const SCHEMA: &str = "gt.livery.v1";
pub const FOLDER: &str = "liveries/";
/// `made:<id>` in place of a file is what the launcher painted with the livery `<id>` of the same mod.
pub const MADE: &str = "made:";
/// The launcher paints and keeps each.
pub const MAX_LIVERIES: usize = 100;
/// Over the base colour.
pub const MAX_LAYERS: usize = 64;
const MAX_FILE_BYTES: usize = 256 << 10;
/// The library's version of the first GT Beyond that paints liveries.
pub const SINCE: (u64, u64) = (1, 6);
/// Metres.
const FARTHEST: f64 = 1000.0;
const SMALLEST: f64 = 0.0001;

pub const E_LIVERY: &str = "E_LIVERY";
/// A car model, a finished paint design or a file of the game in a mod with a livery.
pub const E_LIVERY_MODEL: &str = "E_LIVERY_MODEL";

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Livery {
    /// The name of its file without `.toml`.
    #[serde(skip)]
    pub id: String,
    pub schema: String,
    /// What players read, behind the name of the car.
    pub name: String,
    /// The car it is for: one of the game's, or `<mod id>:<car id>`.
    pub car: String,
    /// SHA-256 of the model it was made on: the game's file of the car in `car/hq/`, or the mod's `.gtcar`.
    pub car_sha256: String,
    /// The colour the paint has where nothing else is, `#rrggbb`.
    pub base: String,
    /// The layers lie over the pictures the car has on its paint; else over `base` alone.
    #[serde(default = "yes", skip_serializing_if = "is_true")]
    pub over_original: bool,
    #[serde(default, rename = "layer", skip_serializing_if = "Vec::is_empty")]
    pub layers: Vec<Layer>,
}

#[derive(Debug, Clone, Copy, Default, Serialize, Deserialize, PartialEq, Eq)]
#[serde(rename_all = "snake_case")]
pub enum LayerKind {
    /// The one colour under all layers. A livery has it as `base`.
    #[default]
    Base,
    Stripes,
    Picture,
    Text,
    Shape,
}

/// Fills the whole size of its layer, stretched to it.
#[derive(Debug, Clone, Copy, Serialize, Deserialize, PartialEq, Eq)]
#[serde(rename_all = "snake_case")]
pub enum Shape {
    Square,
    Circle,
    Ring,
    /// One corner up.
    Triangle,
    /// With five points, one of them up.
    Star,
}

/// One paint layer. [`check_layer`] looks at the fields its `kind` uses.
#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Layer {
    pub kind: LayerKind,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub colour: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub file: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub text: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub shape: Option<Shape>,
    /// Metres, in the car's space.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub position: Option<[f64; 3]>,
    /// Away from the car.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub direction: Option<[f64; 3]>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub size: Option<[f64; 2]>,
    /// Degrees.
    #[serde(default, skip_serializing_if = "is_zero")]
    pub turn: f64,
    /// Also on the other side of the car.
    #[serde(default, alias = "mirrored", skip_serializing_if = "is_false")]
    pub mirror: bool,
    #[serde(default = "full_opacity", skip_serializing_if = "is_full_opacity")]
    pub opacity: f64,
    /// Of stripes.
    #[serde(default = "two_stripes", skip_serializing_if = "is_two_stripes")]
    pub count: usize,
}

fn yes() -> bool {
    true
}

fn is_true(value: &bool) -> bool {
    *value
}

fn is_false(value: &bool) -> bool {
    !*value
}

fn is_zero(value: &f64) -> bool {
    *value == 0.0
}

fn full_opacity() -> f64 {
    1.0
}

fn is_full_opacity(value: &f64) -> bool {
    *value == 1.0
}

fn two_stripes() -> usize {
    2
}

fn is_two_stripes(value: &usize) -> bool {
    *value == 2
}

impl Layer {
    pub fn base(colour: impl Into<String>) -> Self {
        Self { colour: Some(colour.into()), ..Self::empty(LayerKind::Base) }
    }

    pub fn picture(file: impl Into<String>, position: [f64; 3], direction: [f64; 3], size: [f64; 2]) -> Self {
        Self { file: Some(file.into()), ..Self::placed(LayerKind::Picture, position, direction, size) }
    }

    pub fn text(text: impl Into<String>, position: [f64; 3], direction: [f64; 3], size: [f64; 2]) -> Self {
        Self {
            text: Some(text.into()),
            colour: Some("#000000".into()),
            ..Self::placed(LayerKind::Text, position, direction, size)
        }
    }

    pub fn stripes(colour: impl Into<String>, position: [f64; 3], direction: [f64; 3], size: [f64; 2], count: usize) -> Self {
        Self { colour: Some(colour.into()), count, ..Self::placed(LayerKind::Stripes, position, direction, size) }
    }

    pub fn shape(colour: impl Into<String>, shape: Shape, position: [f64; 3], direction: [f64; 3], size: [f64; 2]) -> Self {
        Self { colour: Some(colour.into()), shape: Some(shape), ..Self::placed(LayerKind::Shape, position, direction, size) }
    }

    fn placed(kind: LayerKind, position: [f64; 3], direction: [f64; 3], size: [f64; 2]) -> Self {
        Self { position: Some(position), direction: Some(direction), size: Some(size), ..Self::empty(kind) }
    }

    fn empty(kind: LayerKind) -> Self {
        Self {
            kind,
            colour: None,
            file: None,
            text: None,
            shape: None,
            position: None,
            direction: None,
            size: None,
            turn: 0.0,
            mirror: false,
            opacity: full_opacity(),
            count: two_stripes(),
        }
    }
}

/// `#rrggbb` or `#rrggbbaa` as sRGB bytes with alpha.
pub fn colour(text: &str) -> Option<[u8; 4]> {
    let hex = text.strip_prefix('#').filter(|hex| hex.bytes().all(|b| b.is_ascii_hexdigit()))?;
    let byte = |i: usize| u8::from_str_radix(hex.get(i * 2..i * 2 + 2)?, 16).ok();
    match hex.len() {
        6 => Some([byte(0)?, byte(1)?, byte(2)?, 255]),
        8 => Some([byte(0)?, byte(1)?, byte(2)?, byte(3)?]),
        _ => None,
    }
}

/// Something wrong with the value at `key`.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Flaw {
    pub code: &'static str,
    pub key: String,
    pub message: &'static str,
}

/// What is wrong with a layer, whose keys begin with `at`.
pub fn check_layer(layer: &Layer, at: &str) -> Vec<Flaw> {
    let mut flaws = Vec::new();
    let mut flaw = |code, field: &str, message| flaws.push(Flaw { code, key: format!("{at}.{field}"), message });
    match layer.colour.as_deref() {
        Some(text) if colour(text).is_none() => flaw("E_PAINT_COLOUR", "colour", "Use a colour like #ff0000 or #ff000080."),
        None if layer.kind != LayerKind::Picture => flaw("E_PAINT_COLOUR", "colour", "Choose a colour for this layer."),
        _ => {}
    }
    match layer.kind {
        LayerKind::Base => return flaws,
        LayerKind::Stripes if !(1..=16).contains(&layer.count) => flaw("E_PAINT_STRIPES", "count", "Use between 1 and 16 stripes."),
        LayerKind::Stripes => {}
        LayerKind::Shape if layer.shape.is_none() => flaw("E_PAINT_SHAPE", "shape", "Choose a shape: square, circle, ring, triangle or star."),
        LayerKind::Shape => {}
        LayerKind::Picture => match layer.file.as_deref() {
            None => flaw("E_PAINT_FILE", "file", "Choose a PNG picture for this sticker."),
            Some(file) if !file.to_ascii_lowercase().ends_with(".png") || validate_entry_name(file, &Limits::default()).is_err() => {
                flaw("E_PAINT_PATH", "file", "Choose a PNG path inside the project, without '..' or an absolute path.")
            }
            Some(_) => {}
        },
        LayerKind::Text => match layer.text.as_deref() {
            None => flaw("E_PAINT_TEXT", "text", "Write the text for this sticker."),
            Some(text) if text.trim().is_empty() || text.chars().count() > 256 => {
                flaw("E_PAINT_TEXT", "text", "Write between 1 and 256 characters.")
            }
            Some(_) => {}
        },
    }
    match layer.position {
        None => flaw("E_PAINT_POSITION", "position", "Give the sticker a position on the body in metres."),
        Some(p) if !p.iter().all(|v| v.abs() <= FARTHEST) => {
            flaw("E_PAINT_POSITION", "position", "The position must be within 1000 metres of the car.")
        }
        Some(_) => {}
    }
    match layer.direction {
        None => flaw("E_PAINT_DIRECTION", "direction", "Give the outward direction of the sticker."),
        Some(d) if !(1e-12..=1e12).contains(&d.iter().map(|v| v * v).sum::<f64>()) => {
            flaw("E_PAINT_DIRECTION", "direction", "The direction must be a finite, non-zero vector.")
        }
        Some(_) => {}
    }
    match layer.size {
        None => flaw("E_PAINT_SIZE", "size", "Give the sticker width and height in metres."),
        Some(s) if !s.iter().all(|v| (SMALLEST..=FARTHEST).contains(v)) => {
            flaw("E_PAINT_SIZE", "size", "The sticker width and height must be from 0.1 millimetres to 1000 metres.")
        }
        Some(_) => {}
    }
    if !(layer.turn.abs() <= 36000.0) {
        flaw("E_PAINT_TURN", "turn", "The turn must be an angle in degrees, at most 100 times around.");
    }
    if !(0.0..=1.0).contains(&layer.opacity) {
        flaw("E_PAINT_OPACITY", "opacity", "The opacity must be between 0 and 1.");
    }
    flaws
}

/// The id in `made:<id>`, or `None` for the name of a file.
pub fn made(name: &str) -> Option<&str> {
    name.strip_prefix(MADE)
}

/// Why the car `made:<id>` cannot be painted, as far as the mod's files say; `read` gives a file of the mod.
pub fn check_made(id: &str, read: impl Fn(&str) -> Option<Vec<u8>>) -> std::result::Result<(), String> {
    if !is_car_id(id) {
        return Err("after made: stands the id of a livery of the mod".into());
    }
    let path = format!("{FOLDER}{id}.toml");
    let file = read(&path).ok_or_else(|| format!("the mod has no livery {path}"))?;
    Livery::parse(&path, &file).map(drop).map_err(|e| e.message)
}

/// The id of the car a livery makes on `car`. The save names the car by it, so it stays as it is, and a livery of the
/// same name on another car makes another one: the player's car keeps its shape.
pub fn car_id(mod_id: &str, livery: &str, car: &str) -> String {
    let hash = sha256_hex(format!("{mod_id}/{livery}/{car}").as_bytes());
    format!("l_{livery:.20}_{:.8}", hash)
}

/// 1 to 32 of `[a-z0-9_]`, as the game takes the id of a car.
fn is_car_id(id: &str) -> bool {
    (1..=32).contains(&id.len()) && id.bytes().all(|b| b.is_ascii_lowercase() || b.is_ascii_digit() || b == b'_')
}

fn refuse<T>(path: &str, message: impl std::fmt::Display) -> Result<T> {
    Err(CoreError::new(E_LIVERY, format!("{path}: {message}")))
}

impl Livery {
    /// The file `path` of a mod, relative to its folder with `/`. Whether its pictures are there is not looked at.
    pub fn parse(path: &str, bytes: &[u8]) -> Result<Self> {
        let Some(id) = path.strip_prefix(FOLDER).and_then(|name| name.strip_suffix(".toml")).filter(|id| is_car_id(id)) else {
            return refuse(path, "a livery is liveries/<id>.toml, its id 1 to 32 small letters, digits and _");
        };
        if bytes.len() > MAX_FILE_BYTES {
            return refuse(path, format_args!("it is larger than {} KiB", MAX_FILE_BYTES >> 10));
        }
        let text = std::str::from_utf8(bytes).or_else(|_| refuse(path, "it is not UTF-8 text"))?;
        // First, or a later version would only be told that it holds something unknown.
        let table: toml::Table = toml::from_str(text).or_else(|e| refuse(path, e))?;
        if table.get("schema").and_then(toml::Value::as_str) != Some(SCHEMA) {
            return refuse(path, format_args!("schema: this version of GT Beyond knows {SCHEMA} only"));
        }
        // Only old paint files have this word for `mirror`.
        let layers = table.get("layer").and_then(toml::Value::as_array);
        if let Some(n) = layers.and_then(|layers| layers.iter().position(|layer| layer.get("mirrored").is_some())) {
            return refuse(path, format_args!("layer.{n}.mirrored: unknown field; it is called mirror"));
        }
        let mut livery: Livery = toml::from_str(text).or_else(|e| refuse(path, e))?;
        livery.id = id.to_string();
        match livery.flaw() {
            Some((key, message)) => refuse(path, format_args!("{key}: {message}")),
            None => Ok(livery),
        }
    }

    /// As the text of its file.
    pub fn render(&self) -> String {
        toml::to_string(self).expect("a livery is plain TOML")
    }

    /// The mod its car is of, and the car's id there.
    pub fn of_mod(&self) -> Option<(&str, &str)> {
        mod_cars::of_mod(&self.car)
    }

    fn flaw(&self) -> Option<(String, String)> {
        let flaw = |key: &str, message: &str| Some((key.to_string(), message.to_string()));
        if self.name.trim().is_empty() || self.name.len() > 64 || self.name.chars().any(steers_text) {
            return flaw("name", "write 1 to 64 letters; one with an accent counts as two, a Chinese character as three");
        }
        let (of, car) = self.of_mod().map_or((None, self.car.as_str()), |(of, car)| (Some(of), car));
        if !is_car_id(car) || of.is_some_and(|id| !is_valid_mod_id(id)) {
            return flaw("car", "name a car of the game, such as integra_r_98, or <mod id>:<car id>");
        }
        if self.car_sha256.len() != 64 || !self.car_sha256.bytes().all(|b| matches!(b, b'0'..=b'9' | b'a'..=b'f')) {
            return flaw("car_sha256", "it must be 64 small hexadecimal digits");
        }
        if self.base.len() != 7 || colour(&self.base).is_none() {
            return flaw("base", "use a colour like #ff0000");
        }
        if self.layers.len() > MAX_LAYERS {
            return Some(("layer".into(), format!("a livery has at most {MAX_LAYERS} layers")));
        }
        self.layers.iter().enumerate().find_map(|(n, layer)| {
            let at = format!("layer.{n}");
            if layer.kind == LayerKind::Base {
                return Some((format!("{at}.kind"), "the colour under all layers is the livery's base".into()));
            }
            check_layer(layer, &at).into_iter().next().map(|flaw| (flaw.key, flaw.message.into()))
        })
    }
}

/// Whether a file of a mod is a car model, a finished paint design or of the game.
fn is_model(path: &str, bytes: &[u8]) -> bool {
    let lower = path.to_ascii_lowercase();
    // What the scan checks as a sound of the mod.
    let sound = sound::file_name(&lower).or_else(|| sound::replace_file_name(&lower)).or_else(|| sound::engine_name(&lower));
    [".gtcar", ".gtpaint", ".glb", ".gltf"].iter().any(|end| lower.ends_with(end))
        || [&b"gtcar\0"[..], b"gtpaint\0", b"glTF"].iter().any(|start| bytes.starts_with(start))
        || sound.is_none() && scan::game_file(path, bytes).is_some()
}

/// The liveries of a mod, gathered file by file: a package comes without a folder.
#[derive(Default)]
pub struct Gathered {
    liveries: Vec<(String, Result<Livery>)>,
    /// More than there may be.
    too_many: bool,
    /// The PNG files beside them, and what is wrong with each.
    pictures: BTreeMap<String, std::result::Result<(), String>>,
    models: Vec<String>,
}

impl Gathered {
    /// `path` is relative to the mod's folder, with `/`.
    pub fn add_file(&mut self, path: &str, bytes: &[u8]) {
        if is_model(path, bytes) {
            self.models.push(path.to_string());
        }
        // Windows does not tell upper from lower case.
        let lower = path.to_ascii_lowercase();
        if !lower.starts_with(FOLDER) {
            return;
        }
        if lower.ends_with(".toml") {
            if self.liveries.len() == MAX_LIVERIES {
                self.too_many = true;
                return;
            }
            self.liveries.push((path.to_string(), Livery::parse(path, bytes)));
        } else if lower.ends_with(".png") {
            self.pictures.insert(path.to_string(), picture::check_sticker(bytes));
        }
    }

    /// The good ones, and what is wrong with the others, with files beside them or with the manifest for them.
    pub fn finish(mut self, manifest: &Manifest) -> (Vec<Livery>, Vec<(String, CoreError)>) {
        let (mut good, mut wrong) = (Vec::new(), Vec::new());
        if self.liveries.is_empty() {
            return (good, wrong);
        }
        if self.too_many {
            let message = format!("a mod has at most {MAX_LIVERIES} liveries");
            return (good, vec![(FOLDER.into(), CoreError::new(E_LIVERY, message))]);
        }
        let of_mods = self.liveries.iter().any(|(_, livery)| livery.as_ref().is_ok_and(|livery| livery.of_mod().is_some()));
        let (what, since) = if of_mods { ("a livery for a car of another mod", mod_cars::SINCE) } else { ("a livery", SINCE) };
        if !manifest.asks_for(since) {
            let message = format!("mod.toml: a mod with {what} needs api = \"^{}.{}\", so that an older GT Beyond says why it cannot use it", since.0, since.1);
            wrong.push(("mod.toml".into(), CoreError::new(E_LIVERY, message)));
        }
        // A folder gives its files in any order.
        self.models.sort();
        self.liveries.sort_by(|a, b| a.0.cmp(&b.0));
        wrong.extend(self.models.into_iter().map(|path| {
            let message = format!("{path}: a mod with a livery holds no car model and no file of the game; the player's own game has the car");
            (path, CoreError::new(E_LIVERY_MODEL, message))
        }));
        for (path, livery) in self.liveries {
            match livery.and_then(|livery| {
                fits(&path, &livery, &self.pictures, &manifest.depends)?;
                Ok(livery)
            }) {
                Ok(livery) => good.push(livery),
                Err(error) => wrong.push((path, error)),
            }
        }
        (good, wrong)
    }
}

/// Whether what a livery names is there.
fn fits(path: &str, livery: &Livery, pictures: &BTreeMap<String, std::result::Result<(), String>>, depends: &[String]) -> Result<()> {
    if let Some((of, _)) = livery.of_mod()
        && !depends.iter().any(|id| id == of)
    {
        return refuse(path, format_args!("car: the car is of the mod {of}, which has to stand in depends in mod.toml"));
    }
    let named = livery.layers.iter().enumerate().filter(|(_, layer)| layer.kind == LayerKind::Picture);
    for (n, file) in named.filter_map(|(n, layer)| Some((n, layer.file.as_deref()?))) {
        match pictures.get(file) {
            Some(Ok(())) => {}
            Some(Err(why)) => return refuse(path, format_args!("layer.{n}.file: {file}: {why}")),
            None => return refuse(path, format_args!("layer.{n}.file: there is no PNG file {file} in the folder liveries of the mod")),
        }
    }
    Ok(())
}

/// The liveries of a mod's folder, by their ids. The first thing that is wrong refuses them all.
pub fn read(dir: &Path) -> Result<Vec<Livery>> {
    if !dir.join(FOLDER).is_dir() {
        return Ok(Vec::new());
    }
    let failed = |path: &Path, e: std::io::Error| CoreError::new(E_LIVERY, format!("{}: {e}", path.display()));
    let text = fs::read_to_string(dir.join("mod.toml")).map_err(|e| failed(&dir.join("mod.toml"), e))?;
    let manifest = Manifest::parse_str(&text)?;
    let mut found = Gathered::default();
    let mut folders = vec![(dir.to_path_buf(), String::new())];
    while let Some((folder, rel)) = folders.pop() {
        for entry in fs::read_dir(&folder).map_err(|e| failed(&folder, e))? {
            let entry = entry.map_err(|e| failed(&folder, e))?;
            let (path, name) = (entry.path(), entry.file_name().to_string_lossy().into_owned());
            let kind = entry.file_type().map_err(|e| failed(&path, e))?;
            if kind.is_dir() && !matches!(name.as_str(), ".git" | "node_modules" | "target") {
                folders.push((path, format!("{rel}{name}/")));
            } else if kind.is_file() {
                found.add_file(&format!("{rel}{name}"), &fs::read(&path).map_err(|e| failed(&path, e))?);
            }
        }
    }
    let (good, wrong) = found.finish(&manifest);
    match wrong.into_iter().next() {
        Some((_, error)) => Err(error.with_mod(&manifest.id)),
        None => Ok(good),
    }
}
