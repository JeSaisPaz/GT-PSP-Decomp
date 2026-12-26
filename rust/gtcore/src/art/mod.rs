//! The launcher's art and sounds, converted once from the player's disc: menu images, car
//! pictures with their names and facts, menu clicks and the home music.
//!
//! An asset that is missing or cannot be decoded is logged and left out of `art.json`; the
//! launcher has a plain fallback for every key, so art never blocks setup.

pub mod gpb;
pub mod rt2;
pub mod sgd;
pub mod specdb;
pub mod txs3;
pub mod vol;

use std::collections::BTreeMap;
use std::ffi::OsString;
use std::fs;
use std::io::Write;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};

use serde::{Deserialize, Serialize};

use crate::job::Job;
use crate::{CoreError, Result};

pub use gpb::gpb_entries;
pub use sgd::{Wave, sgd_waves};
pub use txs3::{Image, txs3_to_rgba};
pub use vol::{Vol, read_vol};

pub const E_ART_FORMAT: &str = "E_ART_FORMAT";
pub const E_ART_IO: &str = "E_ART_IO";
pub const ART_SCHEMA: &str = "gt.art.v1";

/// Menu language. The EU disc has no Chinese; Chinese uses the British files.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum Lang {
    En,
    Es,
    Fr,
    Zh,
}

impl Lang {
    /// Folder of the menu projects and name of the description table.
    fn folder(self) -> &'static str {
        match self {
            Lang::En | Lang::Zh => "GB",
            Lang::Es => "ES",
            Lang::Fr => "FR",
        }
    }

    /// Suffix of the SpecDB name tables.
    fn specdb(self) -> &'static str {
        match self {
            Lang::En | Lang::Zh => "british",
            Lang::Es => "spanish",
            Lang::Fr => "french",
        }
    }
}

/// A car of the setup show; its picture is the key `car.<code>`.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ArtCar {
    pub code: String,
    pub name: Option<String>,
    pub fact: Option<String>,
}

/// Where the music repeats, in samples of the WAV file: after sample `end - 1` comes `start`.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
pub struct ArtLoop {
    pub start: u32,
    pub end: u32,
}

/// `art.json`: what was converted, by key, with file names relative to its folder.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ArtManifest {
    pub schema: String,
    pub files: BTreeMap<String, String>,
    pub cars: Vec<ArtCar>,
    /// The loop of `music.home`.
    pub music_loop: Option<ArtLoop>,
}

/// Its `car/` entries name the cars the disc's own presentation shows. Their pictures are one
/// placeholder; the real ones are `car/thumbnail_L/<code>.<colour>`.
const SHOW: (&str, &str) = ("boot", "PresenRoot");
/// The blurred car behind the game's home menu.
const BACKGROUND: (&str, &str, &str) = ("arcade", "GTTopRoot", "image/gt5m/bg/top_b.png");
const SPECDB: &str = "specdb/GT_PSP_JP2817";
/// The home menu (`GTTopRoot` in `arcade.adc`) plays the music group `title` of
/// `sound_gt/library/bgm.lib`, whose one track is this.
const HOME_MUSIC: &str = "sound_gt/track/0149.at3";
const CLICKS: &str = "sound_gt/se/gtpspsys.sgd";

fn bad(message: impl Into<String>) -> CoreError {
    CoreError::new(E_ART_FORMAT, message)
}

fn le16(bytes: &[u8], at: usize) -> Result<u16> {
    let word = bytes.get(at..).and_then(|b| b.first_chunk()).ok_or_else(|| bad("file truncated"))?;
    Ok(u16::from_le_bytes(*word))
}

fn le32(bytes: &[u8], at: usize) -> Result<u32> {
    let word = bytes.get(at..).and_then(|b| b.first_chunk()).ok_or_else(|| bad("file truncated"))?;
    Ok(u32::from_le_bytes(*word))
}

/// The NUL-terminated UTF-8 string at `at`.
fn c_str(bytes: &[u8], at: usize) -> Result<&str> {
    let rest = bytes.get(at..).ok_or_else(|| bad("string out of bounds"))?;
    let end = rest.iter().position(|&b| b == 0).ok_or_else(|| bad("unterminated string"))?;
    std::str::from_utf8(&rest[..end]).map_err(|_| bad("string is not UTF-8"))
}

/// Writes `<path>.part`, then renames it, so a final name never holds half a file.
fn write_atomic(path: &Path, bytes: &[u8]) -> Result<()> {
    let error = |e: std::io::Error| CoreError::new(E_ART_IO, format!("{}: {e}", path.display()));
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent).map_err(error)?;
    }
    let mut part = OsString::from(path);
    part.push(".part");
    let part = PathBuf::from(part);
    fs::write(&part, bytes).map_err(error)?;
    fs::rename(&part, path).map_err(error)
}

fn png_bytes(image: &Image) -> Result<Vec<u8>> {
    let mut out = Vec::new();
    let mut encoder = png::Encoder::new(&mut out, image.w, image.h);
    encoder.set_color(png::ColorType::Rgba);
    encoder.set_depth(png::BitDepth::Eight);
    encoder
        .write_header()
        .and_then(|mut w| w.write_image_data(&image.rgba))
        .map_err(|e| bad(format!("png: {e}")))?;
    Ok(out)
}

/// A 16-bit mono WAV file.
fn wav_bytes(wave: &Wave) -> Vec<u8> {
    let data = wave.pcm.len() as u32 * 2;
    let mut out = Vec::with_capacity(44 + data as usize);
    out.extend_from_slice(b"RIFF");
    out.extend_from_slice(&(36 + data).to_le_bytes());
    out.extend_from_slice(b"WAVEfmt ");
    out.extend_from_slice(&16u32.to_le_bytes());
    out.extend_from_slice(&[1, 0, 1, 0]); // PCM, one channel
    out.extend_from_slice(&wave.rate.to_le_bytes());
    out.extend_from_slice(&(wave.rate * 2).to_le_bytes());
    out.extend_from_slice(&[2, 0, 16, 0]);
    out.extend_from_slice(b"data");
    out.extend_from_slice(&data.to_le_bytes());
    out.extend(wave.pcm.iter().flat_map(|s| s.to_le_bytes()));
    out
}

/// Decodes ATRAC3+ with `gt-at3wav` (`tools/audio`, built by `third_party/build_ffmpeg.sh`),
/// found beside this executable or through `GT_AT3WAV`. It works on pipes, so no path has to
/// survive its C runtime.
fn at3_to_wav(at3: &[u8]) -> Result<Vec<u8>> {
    let tool = match std::env::var_os("GT_AT3WAV") {
        Some(path) => PathBuf::from(path),
        None => std::env::current_exe()
            .unwrap_or_default()
            .with_file_name(format!("gt-at3wav{}", std::env::consts::EXE_SUFFIX)),
    };
    let error = |e: std::io::Error| CoreError::new(E_ART_IO, format!("{}: {e}", tool.display()));
    let mut command = Command::new(&tool);
    command.stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::inherit());
    #[cfg(windows)]
    std::os::windows::process::CommandExt::creation_flags(&mut command, 0x0800_0000); // no console window
    let mut child = command.spawn().map_err(error)?;
    // The tool reads all of its input before it writes, so this cannot deadlock.
    let sent = child.stdin.take().expect("piped").write_all(at3);
    let output = child.wait_with_output().map_err(error)?;
    if !output.status.success() {
        return Err(bad(format!("gt-at3wav: {}", output.status)));
    }
    sent.map_err(error)?;
    Ok(output.stdout)
}

/// The loop of an ATRAC3+ RIFF file (`smpl`), counted like the samples `gt-at3wav` writes:
/// from the offset the `fact` chunk names (`runtime/hle/atrac3p.cpp`).
pub fn at3_loop(riff: &[u8]) -> Option<ArtLoop> {
    let (mut offset, mut found) = (2048, None);
    let mut at = 12;
    // The disc's files end in zero bytes too short to be a chunk.
    while let (Some(tag), Ok(size)) = (riff.get(at..at + 4), le32(riff, at + 4)) {
        let size = size as usize;
        let word = |i: usize| le32(riff, at + 8 + i).ok();
        if tag == b"fact" && size >= 8 {
            offset = word(4).filter(|&o| o != 0).unwrap_or(2048);
        } else if tag == b"smpl" && size >= 52 && word(28)? != 0 {
            found = Some((word(44)?, word(48)?)); // the end is the loop's last sample
        }
        at += 8 + size + (size & 1);
    }
    let (first, last) = found?;
    let (start, end) = (first.checked_sub(offset)?, last.checked_sub(offset)?.checked_add(1)?);
    (start < end).then_some(ArtLoop { start, end })
}

/// File names are built from names found on the disc, so they are held to plain characters.
fn plain_name(name: &str) -> bool {
    !name.is_empty() && name.bytes().all(|b| b.is_ascii_alphanumeric() || b == b'_' || b == b'-')
}

struct Extract<'a> {
    vol: Vol,
    out: &'a Path,
    job: &'a Job,
    files: BTreeMap<String, String>,
    done: u64,
    total: u64,
}

impl Extract<'_> {
    /// One step of the job: converts and writes `<key>.<extension>`. A conversion that fails is
    /// logged and leaves no key; a failed write stops the job.
    fn put(&mut self, key: String, extension: &str, convert: impl FnOnce(&mut Vol) -> Result<Vec<u8>>) -> Result<()> {
        self.job.check()?;
        match convert(&mut self.vol) {
            Ok(bytes) => {
                let file = format!("{key}.{extension}");
                write_atomic(&self.out.join(&file), &bytes)?;
                self.files.insert(key, file);
            }
            Err(error) => eprintln!("art: {key} left out: {error}"),
        }
        self.done += 1;
        self.job.report(self.done, self.total);
        Ok(())
    }

    fn read(&mut self, path: &str) -> Option<Vec<u8>> {
        self.vol.read(path).map_err(|error| eprintln!("art: {error}")).ok()
    }
}

/// The names and facts of the cars, as far as the disc gives them.
fn car_texts(vol: &mut Vol, lang: Lang, cars: &mut [ArtCar]) {
    let (names_in, folder) = (lang.specdb(), lang.folder());
    let names = vol.read(&format!("{SPECDB}/CAR_NAME_{names_in}.dbt")).and_then(|dbt| {
        let idi = vol.read(&format!("{SPECDB}/CAR_NAME_{names_in}.idi"))?;
        let strings = vol.read(&format!("{SPECDB}/{names_in}_StrDB.sdb"))?;
        specdb::car_names(&dbt, &idi, &strings)
    });
    match names {
        Ok(mut names) => cars.iter_mut().for_each(|car| car.name = names.remove(&car.code)),
        Err(error) => eprintln!("art: car names left out: {error}"),
    }
    let table = vol.read(&format!("description/gt5m/{folder}.rt2"));
    match table.as_deref().map_err(Clone::clone).and_then(rt2::rt2_strings) {
        Ok(facts) => cars.iter_mut().for_each(|car| car.fact = facts.get(car.code.as_str()).map(|f| f.to_string())),
        Err(error) => eprintln!("art: car facts left out: {error}"),
    }
}

/// Converts the art of the copied disc (`<disc>/PSP_GAME/USRDIR/GT.VOL`) into `out`, and
/// writes `out/art.json` last.
pub fn extract_art(disc: &Path, out: &Path, lang: Lang, job: &Job) -> Result<ArtManifest> {
    job.check()?;
    let vol = Vol::open(&disc.join("PSP_GAME/USRDIR/GT.VOL"))?;
    fs::create_dir_all(out).map_err(|e| CoreError::new(E_ART_IO, format!("{}: {e}", out.display())))?;
    let mut x = Extract { vol, out, job, files: BTreeMap::new(), done: 0, total: 0 };

    let show = x.read(&format!("projects/gt5m/{}/{}/{}.gpb", SHOW.0, lang.folder(), SHOW.1));
    let entries = show.as_deref().map(gpb_entries).transpose().unwrap_or_else(|error| {
        eprintln!("art: {}: {error}", SHOW.1);
        None
    });
    let cars: Vec<&str> = entries
        .iter()
        .flatten()
        .filter_map(|(name, _)| name.strip_prefix("image/gt5m/car/")?.strip_suffix(".png"))
        .filter(|code| plain_name(code))
        .collect();
    // The background, car pictures, the click bank and the music.
    x.total = (cars.len() + 3) as u64;
    x.put("bg.top".to_string(), "png", |vol| {
        let (project, root, image) = BACKGROUND;
        let menu = vol.read(&format!("projects/gt5m/{project}/{}/{root}.gpb", lang.folder()))?;
        let entries = gpb_entries(&menu)?;
        let (_, data) = entries.iter().find(|(name, _)| *name == image).ok_or_else(|| bad("not on the disc"))?;
        png_bytes(&txs3_to_rgba(data)?)
    })?;

    let mut shown = Vec::new();
    for code in cars {
        let key = format!("car.{code}");
        x.put(key.clone(), "png", |vol| png_bytes(&txs3_to_rgba(&vol.read(&format!("car/thumbnail_L/{code}.00"))?)?))?;
        if x.files.contains_key(&key) {
            shown.push(ArtCar { code: code.to_string(), name: None, fact: None });
        }
    }
    car_texts(&mut x.vol, lang, &mut shown);

    x.job.check()?;
    match x.read(CLICKS).map(|bank| sgd_waves(&bank)) {
        Some(Ok(waves)) => {
            for wave in waves.iter().filter(|w| plain_name(&w.name)) {
                let key = format!("click.{}", wave.name);
                let file = format!("{key}.wav");
                write_atomic(&out.join(&file), &wav_bytes(wave))?;
                x.files.insert(key, file);
            }
        }
        Some(Err(error)) => eprintln!("art: clicks left out: {error}"),
        None => {}
    }
    x.done += 1;
    x.job.report(x.done, x.total);
    let mut music_loop = None;
    x.put("music.home".to_string(), "wav", |vol| {
        let at3 = vol.read(HOME_MUSIC)?;
        let wav = at3_to_wav(&at3)?;
        music_loop = at3_loop(&at3);
        Ok(wav)
    })?;

    x.job.check()?;
    let manifest = ArtManifest { schema: ART_SCHEMA.to_string(), files: x.files, cars: shown, music_loop };
    let json = serde_json::to_vec_pretty(&manifest).map_err(|e| bad(e.to_string()))?;
    write_atomic(&out.join("art.json"), &json)?;
    Ok(manifest)
}
