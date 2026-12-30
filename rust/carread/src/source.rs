//! Finds the cars where the player has the game: an installed GT Beyond, a disc image, or loose files.

use std::collections::{BTreeMap, HashMap};
use std::fs::File;
use std::io::{Read, Seek, SeekFrom};
use std::path::{Path, PathBuf};

use gtcore::art::specdb::{car_makers, car_names};
use gtcore::art::vol::SBOX;
use gtcore::converters::iso_lookup;
use serde::{Deserialize, Serialize};

use crate::scene::{Builder, Stance};
use crate::{Error, Part, Wheel, tables, to_glb};

const TABLES: &str = "specdb/GT_PSP_JP2817";
/// The game's largest car file is under half a megabyte, its largest table a few.
const MAX_FILE: u64 = 32 << 20;

/// A car of the game, for the list to choose from.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct GameCar {
    /// The game's own id, `s2000_99`.
    pub id: String,
    pub name: String,
    /// The label of its maker, `honda`.
    pub maker: String,
    pub colours: Vec<Colour>,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct Colour {
    pub name: String,
    /// `#rrggbb`, the game's own swatch.
    pub colour: String,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct ImportedCar {
    pub car: GameCar,
    /// The car in menus.
    pub menu: ImportedModel,
    /// The car on the course: simpler, with other wheels, and an open one has its roof closed.
    pub race: ImportedModel,
    /// Where the driver's eyes are.
    pub eye: Option<[f32; 3]>,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct ImportedModel {
    pub glb: Vec<u8>,
    /// Front left, front right, rear left, rear right, in the terms of `car.toml`.
    pub wheels: Vec<Wheel>,
    /// What each node of `glb` is.
    pub parts: BTreeMap<String, Part>,
}

/// The cars in `game`: the data folder of an installed GT Beyond, a disc image, its `GT.VOL`, or a folder with
/// `car/`, `wheel/` and `specdb/`. Sorted by maker and name.
pub fn list_cars(game: &Path) -> Result<Vec<GameCar>, Error> {
    let entries = Tables::read(&mut Files::open(game)?)?.cars;
    let mut cars: Vec<GameCar> = entries.into_values().map(|entry| entry.car).collect();
    cars.sort_by_cached_key(|car| (car.maker.clone(), car.name.to_lowercase(), car.id.clone()));
    Ok(cars)
}

/// The game's files of one car. [`car_files`] only reads and unpacks them, [`convert`] looks inside, so the second
/// can run in a process that may do nothing else.
#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct CarFiles {
    pub car: GameCar,
    pub stance: Stance,
    /// Of `car/hq` and `wheel/hq`: the car in the menus.
    pub body: Vec<u8>,
    pub wheel: Vec<u8>,
    /// Of `car/race` and `wheel/race`: the car on the course.
    pub race_body: Vec<u8>,
    pub race_wheel: Vec<u8>,
    pub info: Vec<u8>,
}

/// A game opened once, for the files of many cars.
pub struct Game {
    files: Files,
    cars: BTreeMap<String, Entry>,
}

impl Game {
    /// `game` as in [`list_cars`].
    pub fn open(game: &Path) -> Result<Self, Error> {
        let mut files = Files::open(game)?;
        let cars = Tables::read(&mut files)?.cars;
        Ok(Self { files, cars })
    }

    /// The files of the car `id` of [`list_cars`].
    pub fn car_files(&mut self, id: &str) -> Result<CarFiles, Error> {
        let Entry { car, model, stance } =
            self.cars.get(id).ok_or_else(|| Error::new("E_PSP_NO_CAR", format!("The game has no car \"{id}\".")))?;
        let mut read = |folder: &str| self.files.read(&format!("{folder}/{model}"));
        Ok(CarFiles {
            car: car.clone(),
            stance: *stance,
            body: read("car/hq")?,
            wheel: read("wheel/hq")?,
            race_body: read("car/race")?,
            race_wheel: read("wheel/race")?,
            info: read("car/info")?,
        })
    }
}

impl CarFiles {
    /// `car_sha256` of a livery for this car.
    pub fn sha256(&self) -> String {
        gtcore::sha256_hex(&self.body)
    }
}

pub fn car_files(game: &Path, id: &str) -> Result<CarFiles, Error> {
    Game::open(game)?.car_files(id)
}

pub fn convert(files: CarFiles) -> Result<ImportedCar, Error> {
    let CarFiles { car, stance, body, wheel, race_body, race_wheel, info } = files;
    let mut eye = None;
    let mut model = |body: &[u8], wheel: &[u8], race: bool| {
        let mut builder = Builder::new(race);
        builder.lamps_of(&race_body)?;
        builder.body(body)?;
        builder.brake_glow(&race_body)?;
        builder.wheels(wheel, Some(stance))?;
        let mut scene = builder.finish(&info, stance.ride)?;
        // A few cars have files for one colour more than the game sells.
        for (name, colour) in scene.colours.iter_mut().zip(&car.colours) {
            name.clone_from(&colour.name);
        }
        eye = scene.eye;
        Ok(ImportedModel {
            glb: to_glb(&scene)?,
            parts: scene.nodes.iter().map(|n| (n.name.clone(), n.part)).collect(),
            wheels: scene.wheels,
        })
    };
    let (menu, race) = (model(&body, &wheel, false)?, model(&race_body, &race_wheel, true)?);
    Ok(ImportedCar { car, menu, race, eye })
}

/// [`car_files`] and [`convert`] in one.
pub fn import_car(game: &Path, id: &str) -> Result<ImportedCar, Error> {
    convert(car_files(game, id)?)
}

struct Entry {
    car: GameCar,
    /// The name of its files in `car/` and `wheel/`.
    model: String,
    stance: Stance,
}

struct Tables {
    cars: BTreeMap<String, Entry>,
}

impl Tables {
    fn read(files: &mut Files) -> Result<Self, Error> {
        let mut read = |name: &str| files.read(&format!("{TABLES}/{name}"));
        let gtcore = |e: gtcore::CoreError| Error::damaged(e);
        let mut full = car_names(&read("CAR_NAME_british.dbt")?, &read("CAR_NAME_british.idi")?, &read("british_StrDB.sdb")?)
            .map_err(gtcore)?;
        let mut makers =
            car_makers(&read("GENERIC_CAR.dbt")?, &read("GENERIC_CAR.idi")?, &read("TUNER.idi")?).map_err(gtcore)?;
        let texts = read("UnistrDB.sdb")?;

        // VARIATION has a row for each colour of a car.
        let mut looks: HashMap<u32, Vec<Vec<u8>>> = HashMap::new();
        for (key, row) in tables::rows(&read("VARIATION.dbt")?)? {
            looks.entry(key).or_default().push(row);
        }
        // The number at + 4 says which colour of the files a row is about.
        for rows in looks.values_mut() {
            rows.sort_by_key(|row| row.get(4..8).map(|n| u32::from_le_bytes([n[0], n[1], n[2], n[3]])));
        }
        let mut by_name = |table: &str| -> Result<HashMap<String, Vec<u8>>, Error> {
            let mut rows: HashMap<u32, Vec<u8>> = tables::rows(&read(&format!("{table}.dbt"))?)?.into_iter().collect();
            let names = tables::names(&read(&format!("{table}.idi"))?)?;
            Ok(names.into_iter().filter_map(|(name, key)| Some((name, rows.remove(&key)?))).collect())
        };
        let (chassis, size) = (by_name("CHASSIS")?, by_name("RACINGMODIFY")?);
        let suspension = by_name("SUSPENSION")?;
        let looks_of = tables::names(&read("VARIATION.idi")?)?;

        let mut cars = BTreeMap::new();
        for (id, key) in looks_of {
            // Only the cars the player can have: the table knows more, without files.
            let (Some(maker), Some(rows)) = (makers.remove(&id), looks.get(&key)) else { continue };
            let word = |row: &[u8], at: usize| crate::bytes::Bytes(row).at(at);
            let first = rows.first().ok_or_else(|| Error::damaged("a car without colours"))?;
            let model = tables::string(&texts, word(first, 0)?)?;
            if model.is_empty() || !model.bytes().all(|c| c.is_ascii_alphanumeric()) {
                return Err(Error::damaged("a car has files with an odd name"));
            }
            let colours = rows
                .iter()
                .enumerate()
                .map(|(i, row)| {
                    let [r, g, b, _] = crate::bytes::Bytes(row).u32(20)?.to_le_bytes();
                    let name = tables::string(&texts, word(row, 12)?)?;
                    // Racing cars have a blank one.
                    let name = if name.trim().is_empty() { format!("Colour {}", i + 1) } else { name };
                    Ok(Colour { name, colour: format!("#{r:02x}{g:02x}{b:02x}") })
                })
                .collect::<Result<_, Error>>()?;
            // Millimetres: CHASSIS + 4 is the wheelbase, RACINGMODIFY + 2 and + 4 the track, front and rear.
            let length = |table: &HashMap<String, Vec<u8>>, name: String, at: usize| -> Result<f32, Error> {
                let row = table.get(&name).ok_or_else(|| Error::damaged(format!("the car {id} has no measures")))?;
                Ok(f32::from(crate::bytes::Bytes(row).u16(at)?) / 1000.0)
            };
            let track = |at| length(&size, format!("rm_{id}_a"), at);
            // Of the front and the rear axle.
            let ride = |at| length(&suspension, format!("su_{id}_a"), at);
            let stance = Stance {
                wheelbase: length(&chassis, format!("ch_{id}_a"), 4)?,
                track: [track(2)?, track(4)?],
                ride: (ride(4)? + ride(10)?) / 2.0,
            };
            let name = full.remove(&id).unwrap_or_else(|| id.clone());
            cars.insert(id.clone(), Entry { car: GameCar { id, name, maker, colours }, model, stance });
        }
        Ok(Self { cars })
    }
}

/// The game's files, by the paths they have in its volume.
enum Files {
    Folder(PathBuf),
    Volume(Volume),
}

impl Files {
    fn open(game: &Path) -> Result<Self, Error> {
        if game.is_file() {
            return Ok(Self::Volume(Volume::open(game)?));
        }
        for inner in ["", "vol", "extracted/vol", "game/extracted/vol"] {
            let folder = game.join(inner);
            if folder.join("car/hq").is_dir() && folder.join(TABLES).is_dir() {
                return Ok(Self::Folder(folder));
            }
        }
        for inner in ["", "USRDIR", "PSP_GAME/USRDIR", "disc/PSP_GAME/USRDIR"] {
            let volume = game.join(inner).join("GT.VOL");
            if volume.is_file() {
                return Ok(Self::Volume(Volume::open(&volume)?));
            }
        }
        Err(Error::new("E_PSP_NO_GAME", "No files of Gran Turismo PSP were found there."))
    }

    fn read(&mut self, path: &str) -> Result<Vec<u8>, Error> {
        match self {
            Self::Folder(folder) => {
                let path = folder.join(path);
                let mut bytes = Vec::new();
                File::open(&path)
                    .and_then(|file| file.take(MAX_FILE + 1).read_to_end(&mut bytes))
                    .map_err(|e| unreadable(&path, e))?;
                if bytes.len() as u64 > MAX_FILE {
                    return Err(Error::damaged(format!("{} is too large", path.display())));
                }
                Ok(bytes)
            }
            Self::Volume(volume) => volume.read(path),
        }
    }
}

fn unreadable(path: &Path, e: std::io::Error) -> Error {
    Error::new("E_PSP_READ", format!("{} cannot be read: {e}", path.display()))
}

/// `GT.VOL`, also inside a disc image. (`gtcore::art::Vol` opens it only as a file of its own; the layout is
/// explained there.)
struct Volume {
    file: File,
    path: PathBuf,
    /// Where the files' data starts, in the file and in the volume.
    data: (u64, u64),
    entries: HashMap<String, Stored>,
}

struct Stored {
    offset: u64,
    packed: bool,
    stored: u64,
    size: u64,
}

impl Volume {
    const MAGIC: [u8; 4] = 0x71D3_19F3u32.to_le_bytes();

    fn open(path: &Path) -> Result<Self, Error> {
        let io = |e| unreadable(path, e);
        let mut file = File::open(path).map_err(io)?;
        let mut magic = [0; 4];
        file.read_exact(&mut magic).map_err(io)?;
        let start = if magic == Self::MAGIC {
            0
        } else {
            let (sector, _) = iso_lookup(&mut file, "PSP_GAME/USRDIR/GT.VOL")
                .map_err(|_| Error::new("E_PSP_NO_GAME", "This is not a disc image of Gran Turismo PSP."))?;
            sector * 0x800
        };
        let mut header = [0; 0x20];
        file.seek(SeekFrom::Start(start)).and_then(|_| file.read_exact(&mut header)).map_err(io)?;
        let field = |at: usize| u32::from_le_bytes([0, 1, 2, 3].map(|i| SBOX[usize::from(header[at + i])]));
        let (contents, data, pages, length) = (u64::from(field(0x10)), u64::from(field(0x14)), field(0x18) as usize, field(0x1C) as usize);
        if header[..4] != Self::MAGIC || length > 64 << 20 || pages < 2 || pages * 2 > length {
            return Err(Error::damaged("the game's volume has an unknown form"));
        }
        let mut toc = vec![0; length];
        file.seek(SeekFrom::Start(start + (1 + contents) * 0x800)).and_then(|_| file.read_exact(&mut toc)).map_err(io)?;
        toc.iter_mut().for_each(|b| *b = SBOX[usize::from(*b)]);
        let mut entries = HashMap::new();
        Contents { b: crate::bytes::Bytes(&toc), seen: vec![false; pages - 1] }.walk(0, "", 0, &mut entries)?;
        let data = (1 + contents + data) * 0x800;
        Ok(Self { file, path: path.to_path_buf(), data: (start + data, data), entries })
    }

    fn read(&mut self, path: &str) -> Result<Vec<u8>, Error> {
        let entry = self.entries.get(path).ok_or_else(|| Error::damaged(format!("the game's volume has no {path}")))?;
        if entry.stored > MAX_FILE || entry.size > MAX_FILE {
            return Err(Error::damaged(format!("{path} is too large")));
        }
        let mut raw = vec![0; entry.stored as usize];
        self.file
            .seek(SeekFrom::Start(self.data.0 + entry.offset))
            .and_then(|_| self.file.read_exact(&mut raw))
            .map_err(|e| unreadable(&self.path, e))?;
        let at = (self.data.1 + entry.offset) as usize;
        raw.iter_mut().enumerate().for_each(|(i, b)| *b ^= SBOX[(at + i) & 0xFF]);
        if entry.packed {
            let mut out = Vec::new();
            flate2::read::DeflateDecoder::new(raw.get(8..).unwrap_or_default())
                .take(entry.size + 1)
                .read_to_end(&mut out)
                .map_err(|_| Error::damaged(format!("{path} cannot be unpacked")))?;
            raw = out;
        }
        if raw.len() as u64 != entry.size {
            return Err(Error::damaged(format!("{path} has a wrong size")));
        }
        Ok(raw)
    }
}

/// The volume's table of contents: a tree of pages.
struct Contents<'a> {
    b: crate::bytes::Bytes<'a>,
    seen: Vec<bool>,
}

impl Contents<'_> {
    fn number(&self, at: &mut usize) -> Result<u64, Error> {
        let mut value = 0;
        loop {
            let byte = self.b.u8(*at)?;
            *at += 1;
            value += u64::from(byte & 0x7F);
            if byte & 0x80 == 0 {
                return Ok(value);
            }
            value = (value + 1) << 7;
            if value > u64::from(u32::MAX) {
                return Err(Error::damaged("a number in the game's volume is too large"));
            }
        }
    }

    fn walk(&mut self, page: usize, folder: &str, depth: usize, out: &mut HashMap<String, Stored>) -> Result<(), Error> {
        if depth > 64 || self.seen.get(page) != Some(&false) {
            return Err(Error::damaged("the game's volume has a broken table of contents"));
        }
        self.seen[page] = true;
        let start = usize::from(self.b.u16(page * 2)?) * 0x40;
        let head = usize::from(self.b.u16(start)? & 0x0FFF);
        let (index, count) = (head & 1 != 0, head >> 1);
        let mut at = start + (12 * count).div_ceil(8);
        for _ in 0..count {
            let kind = usize::from(self.b.u8(at)?);
            at += 1;
            let length = self.number(&mut at)? as usize;
            if length > 255 {
                return Err(Error::damaged("a name in the game's volume is too long"));
            }
            let name = String::from_utf8_lossy(self.b.slice(at, length)?).into_owned();
            at += length;
            if index || kind & 1 != 0 {
                let low = usize::from(self.b.u8(at)?);
                at += 1;
                let (page, folder) = if index {
                    (kind << 8 | low, folder.to_string())
                } else {
                    (kind >> 2 << 8 | low, join(folder, &name))
                };
                self.walk(page, &folder, depth + 1, out)?;
                continue;
            }
            let offset = self.number(&mut at)? * 0x40;
            let stored = self.number(&mut at)?;
            let packed = kind & 2 != 0;
            let size = if packed { self.number(&mut at)? } else { stored };
            out.insert(join(folder, &name), Stored { offset, packed, stored, size });
        }
        Ok(())
    }
}

fn join(folder: &str, name: &str) -> String {
    if folder.is_empty() { name.to_string() } else { format!("{folder}/{name}") }
}
