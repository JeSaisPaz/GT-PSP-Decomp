//! The numbers of mods' new cars and brands. The game works a number out from the id alone
//! (`runtime/mod/tables/content.cpp`, `mod_car_number`, `mod_brand_number`), so that it is the same on every PC: saves
//! and replays keep it. When two ids give one number, the one that came later gets a free number, which is kept in the
//! data folder for good and given to the game in `profile.resolved.json`. The save names a car by id and mod, never by
//! number; a brand's number it keeps.

use std::collections::{BTreeMap, BTreeSet};
use std::fs;
use std::io;
use std::path::Path;

use serde::{Deserialize, Serialize};

use crate::Manifest;
use crate::resolver::BUILT_PATCHES;
use crate::settings::write_atomic;
use crate::table_patch::TablePatch;

/// In the data folder. It stays with the saves when GT Beyond is uninstalled.
pub const FILE: &str = "car-numbers.json";
const SCHEMA: &str = "gt.car_numbers.v1";
/// The numbers one kind of thing may have: `count` of them from `first`.
#[derive(Clone, Copy)]
struct Range {
    first: u32,
    count: u32,
}

/// The game's own cars end far below.
const CARS: Range = Range { first: 0x4000, count: 0xBF00 };
/// The game's own brands end at 114; the car table keeps a brand in one byte.
const BRANDS: Range = Range { first: 128, count: 128 };

impl Range {
    fn natural(self, id: &str) -> u32 {
        let hash = id.bytes().fold(2166136261u32, |h, b| (h ^ u32::from(b)).wrapping_mul(16777619));
        self.first + hash % self.count
    }
}

/// The number the game gives a car of this id by itself.
pub fn natural_car(id: &str) -> u32 {
    CARS.natural(id)
}

/// The same for a brand.
pub fn natural_brand(id: &str) -> u32 {
    BRANDS.natural(id)
}

/// The ids of the new cars and brands of some mods.
#[derive(Debug, Default, PartialEq, Eq)]
pub struct NewIds {
    pub cars: BTreeSet<String>,
    pub brands: BTreeSet<String>,
}

/// What `manifest` adds. A patch file that cannot be read adds nothing: the game would not start.
pub fn new_ids(manifest: &Manifest) -> NewIds {
    let mut ids = NewIds::default();
    if manifest.root.is_empty() {
        return ids;
    }
    for rel in manifest.patches.iter().map(String::as_str).chain([BUILT_PATCHES]) {
        let text = fs::read_to_string(Path::new(&manifest.root).join(rel));
        if let Some(patch) = text.ok().and_then(|text| TablePatch::parse(&text).ok()) {
            patch.new_ids("car", &mut ids.cars);
            patch.new_ids("maker", &mut ids.brands);
        }
    }
    ids
}

#[derive(Default, Serialize, Deserialize)]
struct Numbers {
    schema: String,
    #[serde(default)]
    cars: BTreeMap<String, u32>,
    #[serde(default)]
    brands: BTreeMap<String, u32>,
}

fn whole(known: &BTreeMap<String, u32>, range: Range) -> bool {
    let mut seen = BTreeSet::new();
    known.values().all(|&n| (range.first..range.first + range.count).contains(&n) && seen.insert(n))
}

/// Everything ever numbered. A damaged file is set aside and made anew.
fn read(path: &Path) -> io::Result<Numbers> {
    let bytes = match fs::read(path) {
        Ok(bytes) => bytes,
        Err(e) if e.kind() == io::ErrorKind::NotFound => return Ok(Numbers::default()),
        Err(e) => return Err(e),
    };
    let file = serde_json::from_slice::<Numbers>(&bytes)
        .ok()
        .filter(|file| file.schema == SCHEMA && whole(&file.cars, CARS) && whole(&file.brands, BRANDS));
    match file {
        Some(file) => Ok(file),
        None => {
            fs::rename(path, path.with_extension("json.bad"))?;
            Ok(Numbers::default())
        }
    }
}

/// Notes the `ids` not yet in `known`; what was noted before never changes. True when there were some.
fn note(known: &mut BTreeMap<String, u32>, ids: &BTreeSet<String>, range: Range) -> bool {
    let mut taken: BTreeSet<u32> = known.values().copied().collect();
    let new: Vec<&String> = ids.iter().filter(|id| !known.contains_key(*id)).collect();
    // First every new one whose own number is free, so that none is moved onto the number of another one.
    let mut moved = Vec::new();
    for &id in &new {
        if taken.insert(range.natural(id)) {
            known.insert(id.clone(), range.natural(id));
        } else {
            moved.push(id);
        }
    }
    for id in moved {
        let at = range.natural(id) - range.first;
        // All numbers taken: it is left to the game, which names it in its log.
        let free = (1..range.count).map(|step| range.first + (at + step) % range.count).find(|n| !taken.contains(n));
        if let Some(free) = free {
            taken.insert(free);
            known.insert(id.clone(), free);
        }
    }
    !new.is_empty()
}

/// The numbers of the `ids` that do not have the one their id gives.
#[derive(Debug, Default, PartialEq, Eq)]
pub struct Moved {
    pub cars: BTreeMap<String, u32>,
    pub brands: BTreeMap<String, u32>,
}

/// What the game has to be told of `ids`. Those seen for the first time are noted in the data folder `data_root`.
pub fn assign(data_root: &Path, ids: &NewIds) -> io::Result<Moved> {
    if *ids == NewIds::default() {
        return Ok(Moved::default());
    }
    let path = data_root.join(FILE);
    let mut file = read(&path)?;
    let cars = note(&mut file.cars, &ids.cars, CARS);
    let brands = note(&mut file.brands, &ids.brands, BRANDS);
    if cars || brands {
        file.schema = SCHEMA.to_string();
        let text = serde_json::to_string_pretty(&file).expect("numbers serialize") + "\n";
        write_atomic(&path, text.as_bytes())?;
    }
    let moved = |known: BTreeMap<String, u32>, wanted: &BTreeSet<String>, range: Range| {
        known.into_iter().filter(|(id, n)| wanted.contains(id) && *n != range.natural(id)).collect()
    };
    Ok(Moved { cars: moved(file.cars, &ids.cars, CARS), brands: moved(file.brands, &ids.brands, BRANDS) })
}
