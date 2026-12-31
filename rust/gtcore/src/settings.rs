//! The settings the launcher and the game share: renderer mode, resolution, enhancements,
//! RAM setting, controls file, build target, screen mode, monitor, language and input
//! options. Persisted atomically as JSON; v1 and v2 files load and are saved as v3. The game
//! writes the same file (`runtime/platform/pc_settings.cpp`); a member it leaves out has its
//! default.

use std::fs;
use std::io::{self, Write};
use std::path::Path;

use serde::{Deserialize, Serialize};

use crate::art::Lang;
use crate::recipe::valid_safe_relative_path;
use crate::{CoreError, Result, ResolvedProfile};

pub const SETTINGS_SCHEMA: &str = "gt.settings.v3";
const OLD_SCHEMAS: [&str; 2] = ["gt.settings.v1", "gt.settings.v2"];
pub const RECOMPILED_MIN_RAM_MB: u32 = 32;
pub const RECOMPILED_MAX_RAM_MB: u32 = 512;
pub const NATIVE64_MIN_RAM_MB: u32 = 1024;
/// Picture heights on screen; 0 stands for the monitor's own.
pub const MIN_RESOLUTION: u32 = 272;
pub const MAX_RESOLUTION: u32 = 4320;
pub const MAX_MONITOR: u32 = 15;
pub const MAX_PAD_DEADZONE: u8 = 50;
pub const MIN_STEER_SENSITIVITY: u16 = 50;
pub const MAX_STEER_SENSITIVITY: u16 = 200;
pub const MIN_PEDAL_FULL_AT: u8 = 30;
pub const MAX_PEDAL_FULL_AT: u8 = 100;
pub const MAX_ANISOTROPY: u8 = 16;
pub const MAX_FPS: u16 = 1000;
pub const MAX_PATH_BYTES: usize = 4096;
/// The longest card name Vulkan reports.
pub const MAX_CARD_BYTES: usize = 256;

pub const E_SETTINGS_PARSE: &str = "E_SETTINGS_PARSE";
pub const E_SETTINGS_IO: &str = "E_SETTINGS_IO";
pub const E_SETTINGS_FIELD: &str = "E_SETTINGS_FIELD";
pub const E_SETTINGS_RAM: &str = "E_SETTINGS_RAM";
pub const E_SETTINGS_EXACT: &str = "E_SETTINGS_EXACT";
pub const E_ENHANCEMENT_REQUIRES_GPU: &str = "E_ENHANCEMENT_REQUIRES_GPU";

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "lowercase")]
pub enum RendererMode {
    Exact,
    /// What a new player gets; the game falls back to Exact on a PC whose GPU cannot draw it.
    #[default]
    Gpu,
}

impl RendererMode {
    pub fn as_str(self) -> &'static str {
        match self {
            RendererMode::Exact => "exact",
            RendererMode::Gpu => "gpu",
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "lowercase")]
pub enum BuildTarget {
    #[default]
    Recompiled,
    Native64,
}

/// `Lower` leaves out what costs a slow graphics card most: normals, highlights, shadows of lamps.
#[derive(Debug, Clone, Copy, Default, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum TrackDetail {
    #[default]
    Full,
    Lower,
}

/// Of the game's own cars; those of mods always have `Modern`.
#[derive(Debug, Clone, Copy, Default, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum CarLighting {
    #[default]
    Original,
    Modern,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "lowercase")]
pub enum ScreenMode {
    #[default]
    Windowed,
    /// A window without frame covering the screen.
    Borderless,
    Fullscreen,
}

/// The menu language of a locale name such as `fr_FR.UTF-8`; English for any other.
pub fn language_of(locale: &str) -> Lang {
    match locale.get(..2).map(str::to_ascii_lowercase).as_deref() {
        Some("es") => Lang::Es,
        Some("fr") => Lang::Fr,
        Some("zh") => Lang::Zh,
        _ => Lang::En,
    }
}

/// The language of this computer: the locale variables', else (on Windows) the display's.
pub fn system_language() -> Lang {
    ["LC_ALL", "LC_MESSAGES", "LANG"]
        .iter()
        .find_map(|name| std::env::var(name).ok().filter(|locale| !locale.is_empty()))
        .map_or_else(display_language, |locale| language_of(&locale))
}

#[cfg(windows)]
fn display_language() -> Lang {
    #[link(name = "kernel32")]
    unsafe extern "system" {
        safe fn GetUserDefaultUILanguage() -> u16;
    }
    // The low ten bits are the primary language.
    match GetUserDefaultUILanguage() & 0x3ff {
        0x04 => Lang::Zh,
        0x0a => Lang::Es,
        0x0c => Lang::Fr,
        _ => Lang::En,
    }
}

#[cfg(not(windows))]
fn display_language() -> Lang {
    Lang::En
}

/// Settings; `schema` is the persisted format version tag.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Settings {
    pub schema: String,
    #[serde(default)]
    pub renderer: RendererMode,
    /// Height of the picture on screen, 0 for the monitor's. The GPU draws at the multiple
    /// of 272 lines that covers it.
    #[serde(default)]
    pub resolution: u32,
    /// v1 and v2 chose a multiple of the PSP's picture instead: read and dropped.
    #[serde(default, skip_serializing, rename = "resolution_scale")]
    old_scale: Option<u32>,
    #[serde(default)]
    pub enhancements: bool,
    #[serde(default = "default_ram")]
    pub ram_mb: u32,
    #[serde(default = "default_controls")]
    pub controls: String,
    #[serde(default)]
    pub build_target: BuildTarget,
    #[serde(default)]
    pub screen_mode: ScreenMode,
    #[serde(default = "system_language")]
    pub language: Lang,
    /// Index of the display the game opens on.
    #[serde(default)]
    pub monitor: u32,
    #[serde(default = "yes")]
    pub mouse_menu: bool,
    /// The haze of the courses starts farther out, with the GPU renderer. Older files hold a
    /// level: 0 as the game, 1 far, 2 farthest.
    #[serde(default = "yes", deserialize_with = "switch_or_level")]
    pub clear_air: bool,
    /// Picture effects of the GPU renderer: 0 off, 1 FXAA, 2 SMAA.
    #[serde(default = "two")]
    pub antialiasing: u8,
    /// 0 or 1, as are `bloom` and `vignette`.
    #[serde(default)]
    pub colour_grade: u8,
    #[serde(default)]
    pub bloom: u8,
    #[serde(default)]
    pub vignette: u8,
    /// How much of a mod's race track the GPU renderer draws.
    #[serde(default)]
    pub track_detail: TrackDetail,
    /// How the GPU renderer lights the game's own cars.
    #[serde(default)]
    pub car_lighting: CarLighting,
    /// Part of the name of the graphics card the GPU renderer draws on; empty = the fastest kind.
    #[serde(default)]
    pub graphics_card: String,
    /// Menus, logos, gauges and text from the game's own drawings, with the GPU renderer.
    #[serde(default = "yes")]
    pub hd_art: bool,
    /// Sharper track textures from the joined HD tracks store, with the GPU renderer.
    #[serde(default = "yes")]
    pub hd_tracks: bool,
    /// An HD texture pack (zip or folder) for the GPU renderer; empty = off.
    #[serde(default)]
    pub hd_textures: String,
    /// Texture samples along slanted surfaces with the GPU renderer; 1 filters as the PSP does.
    #[serde(default = "one")]
    pub anisotropy: u8,
    /// Pictures a second with the GPU renderer, also between the game's 60; 0 = off.
    #[serde(default)]
    pub fps: u16,
    /// Sharp magnified pictures with the GPU renderer: 1 text and 2D images, 2 all; 0 = off.
    #[serde(default)]
    pub upscale_textures: u8,
    /// Stick dead zone, percent of its travel.
    #[serde(default = "default_deadzone")]
    pub pad_deadzone: u8,
    /// Percent; 200 reaches full lock at half travel.
    #[serde(default = "default_sensitivity")]
    pub steer_sensitivity: u16,
    /// The share of a trigger's way, in percent, that already gives full throttle or brake.
    #[serde(default = "default_pedal")]
    pub pedal_full_at: u8,
}

fn yes() -> bool {
    true
}
fn two() -> u8 {
    2
}
fn switch_or_level<'de, D: serde::Deserializer<'de>>(from: D) -> std::result::Result<bool, D::Error> {
    #[derive(Deserialize)]
    #[serde(untagged)]
    enum Stored {
        Switch(bool),
        Level(u8),
    }
    match Stored::deserialize(from)? {
        Stored::Switch(on) => Ok(on),
        Stored::Level(level @ 0..=2) => Ok(level > 0),
        Stored::Level(level) => Err(serde::de::Error::custom(format!("clear_air must be a switch, got {level}"))),
    }
}
fn one() -> u8 {
    1
}
fn default_ram() -> u32 {
    RECOMPILED_MIN_RAM_MB
}
fn default_controls() -> String {
    "controls.ini".to_string()
}

fn valid_controls(path: &str) -> bool {
    path.len() <= 260 && valid_safe_relative_path(path)
}

fn default_deadzone() -> u8 {
    20
}
fn default_sensitivity() -> u16 {
    100
}
fn default_pedal() -> u8 {
    MAX_PEDAL_FULL_AT
}

impl Default for Settings {
    fn default() -> Self {
        Self::default_for(BuildTarget::Recompiled)
    }
}

impl Settings {
    pub fn default_for(target: BuildTarget) -> Self {
        let ram_mb = match target {
            BuildTarget::Recompiled => RECOMPILED_MIN_RAM_MB,
            BuildTarget::Native64 => NATIVE64_MIN_RAM_MB,
        };
        Self {
            schema: SETTINGS_SCHEMA.to_string(),
            renderer: RendererMode::default(),
            resolution: 0,
            old_scale: None,
            enhancements: false,
            ram_mb,
            controls: default_controls(),
            build_target: target,
            screen_mode: ScreenMode::Windowed,
            language: system_language(),
            monitor: 0,
            mouse_menu: true,
            clear_air: true,
            antialiasing: 2,
            colour_grade: 0,
            bloom: 0,
            vignette: 0,
            track_detail: TrackDetail::Full,
            car_lighting: CarLighting::Original,
            graphics_card: String::new(),
            hd_art: true,
            hd_tracks: true,
            hd_textures: String::new(),
            anisotropy: 1,
            fps: 0,
            upscale_textures: 0,
            pad_deadzone: default_deadzone(),
            steer_sensitivity: default_sensitivity(),
            pedal_full_at: default_pedal(),
        }
    }

    /// Validate field values and mode/build constraints.
    pub fn validate(&self) -> Result<()> {
        if self.schema != SETTINGS_SCHEMA {
            return Err(CoreError::new(
                E_SETTINGS_FIELD,
                format!("unsupported settings schema '{}'", self.schema),
            ));
        }
        let field = |ok: bool, what: String| {
            if ok { Ok(()) } else { Err(CoreError::new(E_SETTINGS_FIELD, what)) }
        };
        field(
            self.resolution == 0 || (MIN_RESOLUTION..=MAX_RESOLUTION).contains(&self.resolution),
            format!("resolution must be 0 or {MIN_RESOLUTION}..={MAX_RESOLUTION}, got {}", self.resolution),
        )?;
        field(self.monitor <= MAX_MONITOR, format!("monitor must be 0..={MAX_MONITOR}, got {}", self.monitor))?;
        field(
            (1..=MAX_ANISOTROPY).contains(&self.anisotropy),
            format!("anisotropy must be 1..={MAX_ANISOTROPY}, got {}", self.anisotropy),
        )?;
        field(self.fps <= MAX_FPS, format!("fps must be 0..={MAX_FPS}, got {}", self.fps))?;
        for (name, value, max) in [
            ("antialiasing", self.antialiasing, 2),
            ("colour_grade", self.colour_grade, 1),
            ("bloom", self.bloom, 1),
            ("vignette", self.vignette, 1),
        ] {
            field(value <= max, format!("{name} must be 0..={max}, got {value}"))?;
        }
        field(
            self.graphics_card.len() <= MAX_CARD_BYTES && !self.graphics_card.contains(['\0', '\n', '\r']),
            format!("graphics_card must be part of a card's name, at most {MAX_CARD_BYTES} bytes"),
        )?;
        field(
            self.hd_textures.len() <= MAX_PATH_BYTES && !self.hd_textures.contains(['\0', '\n', '\r']),
            "hd_textures must be a file path without NUL/newlines".to_string(),
        )?;
        field(
            self.upscale_textures <= 2,
            format!("upscale_textures must be 0..=2, got {}", self.upscale_textures),
        )?;
        field(
            self.pad_deadzone <= MAX_PAD_DEADZONE,
            format!("pad_deadzone must be 0..={MAX_PAD_DEADZONE}, got {}", self.pad_deadzone),
        )?;
        field(
            (MIN_STEER_SENSITIVITY..=MAX_STEER_SENSITIVITY).contains(&self.steer_sensitivity),
            format!(
                "steer_sensitivity must be {MIN_STEER_SENSITIVITY}..={MAX_STEER_SENSITIVITY}, got {}",
                self.steer_sensitivity
            ),
        )?;
        field(
            (MIN_PEDAL_FULL_AT..=MAX_PEDAL_FULL_AT).contains(&self.pedal_full_at),
            format!("pedal_full_at must be {MIN_PEDAL_FULL_AT}..={MAX_PEDAL_FULL_AT}, got {}", self.pedal_full_at),
        )?;
        field(
            valid_controls(&self.controls),
            "controls must name a file in the game's folder, at most 260 bytes".to_string(),
        )?;
        if self.renderer == RendererMode::Exact && self.enhancements {
            return Err(CoreError::new(
                E_SETTINGS_EXACT,
                "Exact renderer cannot enable enhancements; select GPU mode",
            ));
        }
        match self.build_target {
            BuildTarget::Recompiled => {
                if self.ram_mb < RECOMPILED_MIN_RAM_MB || self.ram_mb > RECOMPILED_MAX_RAM_MB {
                    return Err(CoreError::new(
                        E_SETTINGS_RAM,
                        format!(
                            "recompiled RAM setting must be {RECOMPILED_MIN_RAM_MB}..={RECOMPILED_MAX_RAM_MB} MiB, got {}",
                            self.ram_mb
                        ),
                    ));
                }
            }
            BuildTarget::Native64 => {
                if self.ram_mb < NATIVE64_MIN_RAM_MB {
                    return Err(CoreError::new(
                        E_SETTINGS_RAM,
                        format!(
                            "native64 RAM setting must be at least {NATIVE64_MIN_RAM_MB} MiB, got {}",
                            self.ram_mb
                        ),
                    ));
                }
            }
        }
        Ok(())
    }

    /// Validate against a resolved profile: enhancement mods require non-Exact.
    pub fn validate_for_profile(&self, profile: &ResolvedProfile) -> Result<()> {
        self.validate()?;
        if self.renderer == RendererMode::Exact && profile.mods.iter().any(|m| m.enhancement) {
            return Err(CoreError::new(
                E_ENHANCEMENT_REQUIRES_GPU,
                "enabled enhancement mods require renderer 'gpu' (Original cannot run them)",
            ));
        }
        Ok(())
    }

    /// Return the effective settings for a profile: enabling an enhancement mod
    /// forces the Vulkan/GPU renderer, also for a player who chose Original.
    pub fn effective_for_profile(&self, profile: &ResolvedProfile) -> Result<Settings> {
        self.validate()?;
        let mut effective = self.clone();
        if profile.mods.iter().any(|m| m.enhancement) && effective.renderer == RendererMode::Exact {
            effective.renderer = RendererMode::Gpu;
        }
        Ok(effective)
    }

    pub fn to_json(&self) -> String {
        let mut out = serde_json::to_string_pretty(self).expect("settings serialize");
        out.push('\n');
        out
    }

    pub fn from_json(text: &str) -> Result<Self> {
        let mut settings: Settings = serde_json::from_str(text)
            .map_err(|e| CoreError::new(E_SETTINGS_PARSE, e.to_string()))?;
        if OLD_SCHEMAS.contains(&settings.schema.as_str()) {
            settings.schema = SETTINGS_SCHEMA.to_string();
        }
        settings.old_scale = None;
        // Only a file changed by hand has another path; the rest of it is still the player's choice.
        if !valid_controls(&settings.controls) {
            settings.controls = default_controls();
        }
        settings.validate()?;
        Ok(settings)
    }

    pub fn load(path: &Path) -> Result<Self> {
        let text = fs::read_to_string(path)
            .map_err(|e| CoreError::new(E_SETTINGS_IO, format!("{}: {e}", path.display())))?;
        Self::from_json(&text)
    }

    /// [`Settings::load`], or the defaults when there is no file or it cannot be understood: one a
    /// power cut left, or of a newer release, is no reason to keep the player out. `set_aside`
    /// keeps such a file as `<path>.bad`, as the game does.
    pub fn load_or_default(path: &Path, set_aside: bool) -> Result<Self> {
        let bytes = match fs::read(path) {
            Ok(bytes) => bytes,
            Err(e) if e.kind() == io::ErrorKind::NotFound => return Ok(Self::default()),
            Err(e) => return Err(CoreError::new(E_SETTINGS_IO, format!("{}: {e}", path.display()))),
        };
        // Bytes that are no text fail as JSON too.
        Self::from_json(&String::from_utf8_lossy(&bytes)).or_else(|error| {
            eprintln!("{}: {error}; using the defaults", path.display());
            if set_aside {
                let mut bad = path.as_os_str().to_owned();
                bad.push(".bad");
                fs::rename(path, bad).map_err(|e| CoreError::new(E_SETTINGS_IO, format!("{}: {e}", path.display())))?;
            }
            Ok(Self::default())
        })
    }

    /// Persist atomically (temp file + fsync + rename).
    pub fn save_atomic(&self, path: &Path) -> Result<()> {
        self.validate()?;
        write_atomic(path, self.to_json().as_bytes())
            .map_err(|e| CoreError::new(E_SETTINGS_IO, format!("{}: {e}", path.display())))
    }
}

/// Re-read the file (the defaults when there is none), change it and write it atomically, so
/// that what the game or another screen wrote since is kept. Original (the exact renderer)
/// has no enhancements, whatever was chosen before. A damaged file is set aside first
/// ([`Settings::load_or_default`]).
pub fn update(path: &Path, change: impl FnOnce(&mut Settings)) -> Result<Settings> {
    let mut settings = Settings::load_or_default(path, true)?;
    change(&mut settings);
    if settings.renderer == RendererMode::Exact {
        settings.enhancements = false;
    }
    settings.save_atomic(path)?;
    Ok(settings)
}

/// Replace the file at `path` with `bytes`: its folder is made, and a reader sees the old
/// file or the whole new one.
pub fn write_atomic(path: &Path, bytes: &[u8]) -> io::Result<()> {
    if let Some(parent) = path.parent()
        && !parent.as_os_str().is_empty()
    {
        fs::create_dir_all(parent)?;
    }
    let tmp = path.with_extension(format!("tmp-{}", std::process::id()));
    let mut file = fs::File::create(&tmp)?;
    file.write_all(bytes)?;
    file.sync_all()?;
    drop(file);
    fs::rename(&tmp, path)
}
