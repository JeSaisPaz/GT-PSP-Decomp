//! The cars that installed mods add (`addCar` of gtts:data), as far as their patch files say: whose body each has.

use std::collections::BTreeMap;
use std::fs;
use std::path::Path;

use crate::Manifest;
use crate::livery;
use crate::resolver::BUILT_PATCHES;
use crate::table_patch::groups_of;

/// `<mod id>:<car id>` where a car may be another mod's: the first version of the library that knows it.
pub const SINCE: (u64, u64) = (1, 7);

/// The mod and the car's id there, or `None` for a car of the game.
pub fn of_mod(car: &str) -> Option<(&str, &str)> {
    car.split_once(':')
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ModCar {
    pub id: String,
    pub name: String,
    pub body: Body,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Body {
    /// `cars/<name>.gtcar` in the mod's folder.
    File(String),
    /// That of the car it is like: one of the game's, or `<mod id>:<car id>`.
    Like(String),
    /// One the launcher painted for a livery of the mod.
    Painted,
}

/// The cars of `manifest`'s mod by their ids. A patch file that cannot be read adds none: the game would not start.
pub fn cars_of(manifest: &Manifest) -> Vec<ModCar> {
    let mut cars = BTreeMap::new();
    for rel in manifest.patches.iter().map(String::as_str).chain([BUILT_PATCHES]) {
        let text = fs::read_to_string(Path::new(&manifest.root).join(rel)).unwrap_or_default();
        let Ok(patch) = serde_json::from_str::<serde_json::Value>(&text) else { continue };
        for op in groups_of(&patch, &["car"]).filter_map(|group| group["ops"].as_array()).flatten() {
            let field = |name: &str| op["fields"][name].as_str();
            let (Some(id), Some(like)) = (op["row"].as_str(), field("like")) else { continue };
            let body = match field("model") {
                Some(model) if livery::made(model).is_some() => Body::Painted,
                Some(model) => Body::File(model.into()),
                None => Body::Like(like.into()),
            };
            // The last one of an id wins, as in the game.
            cars.insert(id.to_string(), ModCar { id: id.into(), name: field("name").unwrap_or(id).into(), body });
        }
    }
    cars.into_values().collect()
}
