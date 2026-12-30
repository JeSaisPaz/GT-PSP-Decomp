//! `cars/<car id>/car.toml` and `brands/<brand id>.toml`: what the author says about a car. Every number is checked
//! here, so whoever gets a [`CarFile`] may trust it.

use std::collections::BTreeMap;

use serde::{Deserialize, Serialize};
use serde_json::{Map, Value as Json};

use crate::problem::{E_VALUE, Problem, Result, toml_problem};

pub const FORMAT: u32 = 1;
/// Colours a car can have (`gt.car.v1`).
pub const MAX_COLOURS: usize = 32;
/// No part of a car lies further away, in metres (`gt.car.v1`).
pub const MAX_REACH: f32 = 50.0;

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct CarFile {
    pub format: u32,
    pub car: About,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub data: Option<Data>,
    #[serde(default)]
    pub fit: Fit,
    #[serde(default)]
    pub wheels: Wheels,
    /// Where the driver's eyes are, in the finished space, looking straight ahead; for a car with an interior.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub eye: Option<[f32; 3]>,
    /// Node of `model.glb` = what it is; a node that is not named is body.
    #[serde(default)]
    pub parts: BTreeMap<String, Kind>,
    /// Node of the steering wheel or a needle = how it turns.
    #[serde(default)]
    pub turns: BTreeMap<String, Turn>,
    /// Material of `model.glb` = what the author changed about it.
    #[serde(default)]
    pub materials: BTreeMap<String, Material>,
    #[serde(default)]
    pub colours: Vec<Colour>,
    /// Engine sound; the area of sounds knows its fields.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub engine: Option<Map<String, Json>>,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct About {
    pub name: String,
    /// The game's car it takes its driving data and its cockpit from.
    pub like: String,
    /// `like` itself gets this model; no new car.
    #[serde(default)]
    pub replaces: bool,
    /// A brand of the game or of `brands/`; absent = the brand of `like`.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub maker: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub price: Option<u32>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub year: Option<u16>,
}

/// Driving values that differ from `like`.
#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Data {
    /// PS.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub power: Option<u16>,
    /// kg.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub weight: Option<u16>,
    /// FF, FR, MR, RR or 4WD.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub drive: Option<String>,
    /// Part (gearbox, suspension ...) = the game's car it comes from.
    #[serde(default, skip_serializing_if = "BTreeMap::is_empty")]
    pub take: BTreeMap<String, String>,
    /// Raw fields of the game's tables, `CHASSIS = { mass = 900 }`.
    #[serde(default, skip_serializing_if = "BTreeMap::is_empty")]
    pub tables: BTreeMap<String, Map<String, Json>>,
}

/// How `model.glb` is laid into the car's space: scaled, turned about x, then y, then z, then moved.
#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(default, deny_unknown_fields)]
pub struct Fit {
    pub scale: f32,
    /// Degrees.
    pub turn: [f32; 3],
    /// Metres.
    #[serde(rename = "move")]
    pub shift: [f32; 3],
}

impl Default for Fit {
    fn default() -> Self {
        Fit { scale: 1.0, turn: [0.0; 3], shift: [0.0; 3] }
    }
}

/// The wheels the author marked, in the finished space.
#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Wheels {
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub fl: Option<Wheel>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub fr: Option<Wheel>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub rl: Option<Wheel>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub rr: Option<Wheel>,
}

impl Wheels {
    pub fn each(&self) -> [(&'static str, Option<&Wheel>); 4] {
        [("fl", self.fl.as_ref()), ("fr", self.fr.as_ref()), ("rl", self.rl.as_ref()), ("rr", self.rr.as_ref())]
    }
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Wheel {
    pub centre: [f32; 3],
    pub radius: f32,
    #[serde(default = "tyre_width")]
    pub width: f32,
    /// Nodes of `model.glb` that turn with it.
    #[serde(default)]
    pub parts: Vec<String>,
}

fn tyre_width() -> f32 {
    0.2
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum Kind {
    Body,
    Wheel,
    Glass,
    HeadLight,
    TailLight,
    BrakeLight,
    ReverseLight,
    Indicator,
    Plate,
    Interior,
    SteeringWheel,
    NeedleSpeed,
    NeedleRpm,
    /// Left out of the car.
    Hidden,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Turn {
    /// Where its axle lies, in the finished space; absent = the middle of the part.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub pivot: Option<[f32; 3]>,
    pub axis: [f32; 3],
    /// Degrees away from how the model stands, at the two values.
    pub angles: [f32; 2],
    /// km/h, turns per minute, or -1 and 1 for the front wheels fully to the right and to the left.
    pub values: [f32; 2],
}

#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
#[serde(default, deny_unknown_fields)]
pub struct Material {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub kind: Option<Finish>,
    /// `#rrggbb` or `#rrggbbaa`.
    #[serde(skip_serializing_if = "Option::is_none")]
    pub colour: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub rough: Option<f32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub metal: Option<f32>,
    /// How much light it gives off when it is on (lamps, dials).
    #[serde(skip_serializing_if = "Option::is_none")]
    pub glow: Option<f32>,
    /// A picture beside `car.toml` in place of the material's own.
    #[serde(skip_serializing_if = "Option::is_none")]
    pub picture: Option<String>,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum Finish {
    Paint,
    Metal,
    Chrome,
    Glass,
    Rubber,
    Plastic,
    Light,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Colour {
    pub name: String,
    pub colour: String,
    #[serde(default)]
    pub metallic: f32,
    /// The colour the paint turns to seen from the side, and how much of it.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub pearl_colour: Option<String>,
    #[serde(default)]
    pub pearl: f32,
    /// Paint design: material = picture beside `car.toml`.
    #[serde(default, skip_serializing_if = "BTreeMap::is_empty")]
    pub design: BTreeMap<String, String>,
    /// Pictures, text and stripes on the colour, in the finished space; the fields are those of [`crate::Layer`].
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub layers: Vec<Map<String, Json>>,
}

/// `brands/<brand id>.toml`.
#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct BrandFile {
    pub name: String,
    /// JP, US, GB, DE, FR, IT, AU, KR, BE, NL, SE or ES.
    pub country: String,
    /// A PNG of the project.
    pub logo: String,
    /// Its dealer is in town once in this many days of the game.
    #[serde(default = "every_second_day")]
    pub every_days: u16,
}

fn every_second_day() -> u16 {
    2
}

pub const COUNTRIES: [&str; 12] = ["JP", "US", "GB", "DE", "FR", "IT", "AU", "KR", "BE", "NL", "SE", "ES"];
pub const DRIVES: [&str; 5] = ["FF", "FR", "MR", "RR", "4WD"];

/// The id of a car or brand is a folder's name and a word of the game's tables: 1 to 32 of a-z, 0-9 and _.
pub fn check_id(id: &str) -> Result<()> {
    if !id.is_empty() && id.len() <= 32 && id.bytes().all(|b| b.is_ascii_lowercase() || b.is_ascii_digit() || b == b'_') {
        return Ok(());
    }
    Err(Problem::new(E_VALUE, format!("\"{id}\" cannot be an id: use 1 to 32 small letters, digits and _.")))
}

pub use gtcore::livery::colour;

impl CarFile {
    /// `text` as a car, or everything that is wrong with it.
    pub fn parse(file: &str, text: &str) -> std::result::Result<CarFile, Vec<Problem>> {
        let car: CarFile =
            toml_edit::de::from_str(text).map_err(|e| vec![toml_problem(file, text, e.message(), e.span())])?;
        let mut found = Found { file, problems: Vec::new() };
        car.check(&mut found);
        if found.problems.is_empty() { Ok(car) } else { Err(found.problems) }
    }

    fn check(&self, found: &mut Found) {
        if self.format != FORMAT {
            found.say("format", format!("this car was made by another version of the Studio (format {})", self.format));
        }
        found.name("car.name", &self.car.name, 64);
        found.id("car.like", &self.car.like);
        if let Some(maker) = &self.car.maker {
            found.id("car.maker", maker);
        }
        found.whole("car.price", self.car.price, 0, 100_000_000);
        found.whole("car.year", self.car.year.map(u32::from), 1880, 2100);
        if let Some(data) = &self.data {
            found.whole("data.power", data.power.map(u32::from), 1, 5000);
            found.whole("data.weight", data.weight.map(u32::from), 100, 10_000);
            if data.drive.as_deref().is_some_and(|d| !DRIVES.contains(&d)) {
                found.say("data.drive", format!("it is one of {}", DRIVES.join(", ")));
            }
        }
        found.number("fit.scale", self.fit.scale, 0.000_01, 10_000.0);
        found.numbers("fit.turn", &self.fit.turn, -360.0, 360.0);
        found.numbers("fit.move", &self.fit.shift, -10_000.0, 10_000.0);
        for (name, wheel) in self.wheels.each() {
            let Some(wheel) = wheel else { continue };
            found.numbers(&format!("wheels.{name}.centre"), &wheel.centre, -MAX_REACH, MAX_REACH);
            found.number(&format!("wheels.{name}.radius"), wheel.radius, 0.05, 2.0);
            found.number(&format!("wheels.{name}.width"), wheel.width, 0.01, 2.0);
        }
        found.numbers("eye", &self.eye.unwrap_or_default(), -MAX_REACH, MAX_REACH);
        for (node, turn) in &self.turns {
            let key = format!("turns.{node}");
            found.numbers(&format!("{key}.pivot"), &turn.pivot.unwrap_or_default(), -MAX_REACH, MAX_REACH);
            found.numbers(&format!("{key}.axis"), &turn.axis, -1.0, 1.0);
            if turn.axis.iter().map(|v| v * v).sum::<f32>() < 0.01 {
                found.say(&format!("{key}.axis"), "it has no direction");
            }
            found.numbers(&format!("{key}.angles"), &turn.angles, -3600.0, 3600.0);
            found.numbers(&format!("{key}.values"), &turn.values, -100_000.0, 100_000.0);
            if turn.values[0] >= turn.values[1] {
                found.say(&format!("{key}.values"), "the first value has to be the smaller one");
            }
        }
        for (name, material) in &self.materials {
            let key = format!("materials.{name}");
            found.colour(&format!("{key}.colour"), material.colour.as_deref());
            found.number(&format!("{key}.rough"), material.rough.unwrap_or(0.0), 0.0, 1.0);
            found.number(&format!("{key}.metal"), material.metal.unwrap_or(0.0), 0.0, 1.0);
            found.number(&format!("{key}.glow"), material.glow.unwrap_or(0.0), 0.0, 100.0);
        }
        if self.colours.len() > MAX_COLOURS {
            found.say("colours", format!("a car has at most {MAX_COLOURS} colours"));
        }
        for (n, colour) in self.colours.iter().enumerate() {
            let key = format!("colours.{n}");
            found.name(&format!("{key}.name"), &colour.name, 63);
            found.colour(&format!("{key}.colour"), Some(&colour.colour));
            found.colour(&format!("{key}.pearl_colour"), colour.pearl_colour.as_deref());
            found.number(&format!("{key}.metallic"), colour.metallic, 0.0, 1.0);
            found.number(&format!("{key}.pearl"), colour.pearl, 0.0, 1.0);
        }
    }
}

impl BrandFile {
    pub fn parse(file: &str, text: &str) -> std::result::Result<BrandFile, Vec<Problem>> {
        let brand: BrandFile =
            toml_edit::de::from_str(text).map_err(|e| vec![toml_problem(file, text, e.message(), e.span())])?;
        let mut found = Found { file, problems: Vec::new() };
        found.name("name", &brand.name, 40);
        if !COUNTRIES.contains(&brand.country.as_str()) {
            found.say("country", format!("it is one of {}", COUNTRIES.join(", ")));
        }
        found.whole("every_days", Some(brand.every_days.into()), 1, 350);
        if found.problems.is_empty() { Ok(brand) } else { Err(found.problems) }
    }
}

struct Found<'a> {
    file: &'a str,
    problems: Vec<Problem>,
}

impl Found<'_> {
    fn say(&mut self, key: &str, why: impl std::fmt::Display) {
        self.problems.push(Problem::new(E_VALUE, format!("{key}: {why}.")).at(self.file).key(key));
    }

    fn name(&mut self, key: &str, name: &str, most: usize) {
        if name.trim().is_empty() || name.len() > most || name.chars().any(char::is_control) {
            self.say(key, format!("a name has 1 to {most} letters"));
        }
    }

    fn id(&mut self, key: &str, id: &str) {
        if check_id(id).is_err() {
            self.say(key, format!("\"{id}\" is not an id (small letters, digits and _)"));
        }
    }

    fn whole(&mut self, key: &str, value: Option<u32>, least: u32, most: u32) {
        if value.is_some_and(|v| !(least..=most).contains(&v)) {
            self.say(key, format!("it lies between {least} and {most}"));
        }
    }

    // Also refuses NaN.
    fn number(&mut self, key: &str, value: f32, least: f32, most: f32) {
        if !(least..=most).contains(&value) {
            self.say(key, format!("it lies between {least} and {most}"));
        }
    }

    fn numbers(&mut self, key: &str, values: &[f32], least: f32, most: f32) {
        if values.iter().any(|v| !(least..=most).contains(v)) {
            self.say(key, format!("each number lies between {least} and {most}"));
        }
    }

    fn colour(&mut self, key: &str, text: Option<&str>) {
        if text.is_some_and(|text| colour(text).is_none()) {
            self.say(key, "a colour is written #rrggbb");
        }
    }
}

/// A new `car.toml`.
pub fn new_text(name: &str, like: &str, maker: Option<&str>) -> String {
    let word = |text: &str| toml_edit::Value::from(text).to_string();
    let maker = maker.map(|m| format!("maker = {}\n", word(m))).unwrap_or_default();
    format!("format = {FORMAT}\n\n[car]\nname = {}\nlike = {}\n{maker}", word(name), word(like))
}
