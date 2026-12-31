//! Launcher profile management and deterministic launch plans (C16).
//!
//! Profiles (presets) are JSON files (`gt.profile.v2`, v1 still loads) holding
//! enabled mod ids, an explicit priority order and pinned versions; resolution always delegates to `gtcore::resolve`.
//! Launch plans write `profile.resolved.json` and describe how the game is started (launch
//! contract 1: `runtime/app/launch_options.*`, which refuses a flag it does not know).

use std::collections::BTreeMap;
use std::fs;
use std::io::Write;
use std::path::{Component, Path, PathBuf};

use serde::{Deserialize, Serialize};

use crate::art::Lang;
use crate::settings::{RendererMode, Settings, write_atomic};
use crate::{
    CoreError, Manifest, ResolvedProfile, Result, car_numbers, livery, resolve, sha256_hex, track,
};

pub const PROFILE_SCHEMA: &str = "gt.profile.v2";
pub const PROFILE_SCHEMA_V1: &str = "gt.profile.v1";
/// The preset that always exists, without mods; it cannot be edited or deleted.
pub const VANILLA_ID: &str = "vanilla";
/// Mods the launcher ships itself. They do not count as "mods active".
pub const BUILTIN_MODS: &[&str] = &[];
pub const LAUNCH_PLAN_SCHEMA: &str = "gt.launch_plan.v2";

pub const E_PROFILE_PARSE: &str = "E_PROFILE_PARSE";
pub const E_PROFILE_IO: &str = "E_PROFILE_IO";
pub const E_PROFILE_FIELD: &str = "E_PROFILE_FIELD";
pub const E_PROFILE_MOD_MISSING: &str = "E_PROFILE_MOD_MISSING";
pub const E_PROFILE_EXISTS: &str = "E_PROFILE_EXISTS";
pub const E_PROFILE_LOCKED: &str = "E_PROFILE_LOCKED";
pub const E_SAVE_DIR_OVERLAP: &str = "E_SAVE_DIR_OVERLAP";
pub const E_LAUNCH_IO: &str = "E_LAUNCH_IO";

pub fn valid_profile_id(id: &str) -> bool {
    !id.is_empty()
        && id.len() <= 64
        && id != "."
        && id != ".."
        && id
            .bytes()
            .all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'-' | b'.'))
}

/// The mod version a preset stays on.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct ModPin {
    pub version: String,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub sha256: Option<String>,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct ProfileConfig {
    pub schema: String,
    pub id: String,
    pub name: String,
    pub enabled: Vec<String>,
    pub order: Vec<String>,
    #[serde(default)]
    pub pins: BTreeMap<String, ModPin>,
}

impl ProfileConfig {
    pub fn new(id: impl Into<String>, name: impl Into<String>) -> Self {
        Self {
            schema: PROFILE_SCHEMA.to_string(),
            id: id.into(),
            name: name.into(),
            enabled: Vec::new(),
            order: Vec::new(),
            pins: BTreeMap::new(),
        }
    }

    pub fn validate(&self) -> Result<()> {
        if self.schema != PROFILE_SCHEMA {
            return Err(CoreError::new(
                E_PROFILE_FIELD,
                format!("unsupported profile schema '{}'", self.schema),
            ));
        }
        if !valid_profile_id(&self.id) {
            return Err(CoreError::new(
                E_PROFILE_FIELD,
                format!(
                    "invalid profile id '{}' (allowed: [A-Za-z0-9_.-]{{1,64}}, not . or ..)",
                    self.id
                ),
            ));
        }
        if self.name.trim().is_empty() || self.name.len() > 128 {
            return Err(CoreError::new(
                E_PROFILE_FIELD,
                "profile name must be non-empty and at most 128 bytes",
            ));
        }
        let mut seen = std::collections::BTreeSet::new();
        for id in &self.enabled {
            if id.is_empty() || id.len() > 64 {
                return Err(CoreError::new(
                    E_PROFILE_FIELD,
                    format!("invalid enabled mod id '{id}'"),
                ));
            }
            if !seen.insert(id.as_str()) {
                return Err(CoreError::new(
                    E_PROFILE_FIELD,
                    format!("duplicate enabled mod id '{id}'"),
                ));
            }
        }
        let mut ordered = std::collections::BTreeSet::new();
        for id in &self.order {
            if !seen.contains(id.as_str()) {
                return Err(CoreError::new(
                    E_PROFILE_FIELD,
                    format!("order references disabled mod '{id}'"),
                ));
            }
            if !ordered.insert(id.as_str()) {
                return Err(CoreError::new(
                    E_PROFILE_FIELD,
                    format!("order lists mod '{id}' more than once"),
                ));
            }
        }
        for (id, pin) in &self.pins {
            if !seen.contains(id.as_str()) || semver::Version::parse(&pin.version).is_err() {
                return Err(CoreError::new(
                    E_PROFILE_FIELD,
                    format!("invalid pin '{}' for mod '{id}'", pin.version),
                ));
            }
        }
        Ok(())
    }

    /// Enable a mod; new mods are appended to the explicit order.
    pub fn enable(&mut self, mod_id: &str) {
        if !self.enabled.iter().any(|id| id == mod_id) {
            self.enabled.push(mod_id.to_string());
            self.order.push(mod_id.to_string());
        }
    }

    /// Disable a mod and remove it from explicit order.
    pub fn disable(&mut self, mod_id: &str) {
        self.enabled.retain(|id| id != mod_id);
        self.order.retain(|id| id != mod_id);
        self.pins.remove(mod_id);
    }

    /// Replace the explicit order. Only enabled ids are accepted.
    pub fn set_order(&mut self, order: &[String]) -> Result<()> {
        for id in order {
            if !self.enabled.iter().any(|e| e == id) {
                return Err(CoreError::new(
                    E_PROFILE_FIELD,
                    format!("order references disabled mod '{id}'"),
                ));
            }
        }
        if order.len() != order.iter().collect::<std::collections::BTreeSet<_>>().len() {
            return Err(CoreError::new(
                E_PROFILE_FIELD,
                "order lists a mod more than once",
            ));
        }
        self.order = order.to_vec();
        Ok(())
    }

    /// Move an enabled mod earlier/later in the explicit order.
    pub fn move_mod(&mut self, mod_id: &str, delta: isize) -> Result<()> {
        let Some(pos) = self.order.iter().position(|id| id == mod_id) else {
            return Err(CoreError::new(
                E_PROFILE_FIELD,
                format!("mod '{mod_id}' is not in the explicit order"),
            ));
        };
        let target = (pos as isize + delta).clamp(0, self.order.len().saturating_sub(1) as isize) as usize;
        if target != pos {
            let item = self.order.remove(pos);
            self.order.insert(target, item);
        }
        Ok(())
    }

    pub fn to_json(&self) -> String {
        let mut out = serde_json::to_string_pretty(self).expect("profile serialize");
        out.push('\n');
        out
    }

    pub fn from_json(text: &str) -> Result<Self> {
        let mut profile: ProfileConfig = serde_json::from_str(text)
            .map_err(|e| CoreError::new(E_PROFILE_PARSE, e.to_string()))?;
        if profile.schema == PROFILE_SCHEMA_V1 {
            profile.schema = PROFILE_SCHEMA.to_string();
        }
        profile.validate()?;
        Ok(profile)
    }
}

/// Profile storage under `<root>/<profile_id>/profile.json`.
#[derive(Debug, Clone)]
pub struct ProfileStore {
    root: PathBuf,
}

impl ProfileStore {
    pub fn new(root: impl Into<PathBuf>) -> Self {
        Self { root: root.into() }
    }

    pub fn root(&self) -> &Path {
        &self.root
    }

    pub fn profile_path(&self, id: &str) -> PathBuf {
        self.root.join(id).join("profile.json")
    }

    pub fn load(&self, id: &str) -> Result<ProfileConfig> {
        if !valid_profile_id(id) {
            return Err(CoreError::new(E_PROFILE_FIELD, format!("invalid profile id '{id}'")));
        }
        if id == VANILLA_ID {
            return Ok(ProfileConfig::new(VANILLA_ID, "Vanilla"));
        }
        let path = self.profile_path(id);
        let text = fs::read_to_string(&path)
            .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", path.display())))?;
        ProfileConfig::from_json(&text)
    }

    fn refuse_vanilla(id: &str) -> Result<()> {
        if id == VANILLA_ID {
            return Err(CoreError::new(E_PROFILE_LOCKED, "the Vanilla preset cannot be changed or deleted"));
        }
        Ok(())
    }

    pub fn save(&self, profile: &ProfileConfig) -> Result<()> {
        Self::refuse_vanilla(&profile.id)?;
        profile.validate()?;
        let path = self.profile_path(&profile.id);
        if let Some(parent) = path.parent() {
            fs::create_dir_all(parent)
                .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", parent.display())))?;
        }
        let tmp = path.with_extension(format!("tmp-{}", std::process::id()));
        {
            let mut file = fs::File::create(&tmp)
                .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", tmp.display())))?;
            file.write_all(profile.to_json().as_bytes())
                .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", tmp.display())))?;
            file.sync_all()
                .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", tmp.display())))?;
        }
        fs::rename(&tmp, &path)
            .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", path.display())))?;
        Ok(())
    }

    pub fn create(&self, id: &str, name: &str) -> Result<ProfileConfig> {
        let path = self.profile_path(id);
        if path.exists() {
            return Err(CoreError::new(
                E_PROFILE_EXISTS,
                format!("profile '{id}' already exists"),
            ));
        }
        let profile = ProfileConfig::new(id, name);
        self.save(&profile)?;
        Ok(profile)
    }

    /// Remove the preset. Its save folder stays where it is.
    pub fn delete(&self, id: &str) -> Result<()> {
        Self::refuse_vanilla(id)?;
        if !valid_profile_id(id) {
            return Err(CoreError::new(E_PROFILE_FIELD, format!("invalid profile id '{id}'")));
        }
        let path = self.profile_path(id);
        fs::remove_file(&path)
            .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", path.display())))
    }

    /// The presets that can be read; [`ProfileStore::list_all`] names the others.
    pub fn list(&self) -> Result<Vec<ProfileConfig>> {
        Ok(self.list_all()?.into_iter().filter_map(|(_, profile)| profile.ok()).collect())
    }

    /// Every preset by its id, or why it cannot be read: a damaged one does not hide the rest.
    pub fn list_all(&self) -> Result<Vec<(String, Result<ProfileConfig>)>> {
        if !self.root.is_dir() {
            return Ok(Vec::new());
        }
        let mut ids = Vec::new();
        for entry in fs::read_dir(&self.root)
            .map_err(|e| CoreError::new(E_PROFILE_IO, format!("{}: {e}", self.root.display())))?
        {
            let entry = entry.map_err(|e| CoreError::new(E_PROFILE_IO, e.to_string()))?;
            if !entry.path().is_dir() {
                continue;
            }
            let Some(name) = entry.file_name().to_str().map(|s| s.to_string()) else {
                continue;
            };
            if self.profile_path(&name).is_file() {
                ids.push(name);
            }
        }
        ids.sort();
        Ok(ids
            .into_iter()
            .map(|id| {
                let profile = self.load(&id);
                (id, profile)
            })
            .collect())
    }
}

/// The installed mods: every readable version of each, oldest first.
#[derive(Debug, Default)]
pub struct Library {
    pub mods: BTreeMap<String, Vec<Manifest>>,
    /// Folders that could not be loaded; the others are unaffected.
    pub errors: Vec<(PathBuf, CoreError)>,
}

impl Library {
    /// `version` of mod `id`, or the newest one.
    pub fn get(&self, id: &str, version: Option<&str>) -> Option<&Manifest> {
        let versions = self.mods.get(id)?;
        match version {
            Some(version) => versions.iter().find(|m| m.version == version),
            None => versions.last(),
        }
    }
}

fn subdirs(dir: &Path, errors: &mut Vec<(PathBuf, CoreError)>) -> Vec<(String, PathBuf)> {
    let entries = match fs::read_dir(dir) {
        Ok(entries) => entries,
        Err(e) => {
            if e.kind() != std::io::ErrorKind::NotFound {
                let error = CoreError::new(crate::E_MANIFEST_IO, e.to_string());
                errors.push((dir.to_path_buf(), error));
            }
            return Vec::new();
        }
    };
    let mut out: Vec<(String, PathBuf)> = entries
        .filter_map(|e| e.ok())
        .map(|e| (e.file_name().to_string_lossy().into_owned(), e.path()))
        // Dot folders are what a killed install leaves behind.
        .filter(|(name, path)| !name.starts_with('.') && path.is_dir())
        .collect();
    out.sort();
    out
}

/// Load `<root>/<id>/<version>/` and legacy `<root>/<any>/` mod folders. The
/// versioned folder wins when both hold the same version.
pub fn load_library(root: &Path) -> Library {
    let mut errors = Vec::new();
    let mut legacy = Vec::new();
    let mut versioned = Vec::new();
    for (name, dir) in subdirs(root, &mut errors) {
        if dir.join("mod.toml").is_file() {
            match Manifest::load(&dir) {
                Ok(manifest) => legacy.push(manifest),
                Err(e) => errors.push((dir.clone(), e)),
            }
        }
        for (version, sub) in subdirs(&dir, &mut errors) {
            if semver::Version::parse(&version).is_err() || !sub.join("mod.toml").is_file() {
                continue;
            }
            match Manifest::load(&sub) {
                Ok(m) if m.id == name && m.version == version => versioned.push(m),
                Ok(m) => {
                    let message = format!("folder holds '{}' {}, not '{name}' {version}", m.id, m.version);
                    errors.push((sub, CoreError::new(crate::E_MANIFEST_FIELD, message)));
                }
                Err(e) => errors.push((sub, e)),
            }
        }
    }
    let mut by_id: BTreeMap<String, BTreeMap<semver::Version, Manifest>> = BTreeMap::new();
    for manifest in legacy.into_iter().chain(versioned) {
        let version = semver::Version::parse(&manifest.version).expect("Manifest::load validates it");
        by_id.entry(manifest.id.clone()).or_default().insert(version, manifest);
    }
    let mods = by_id
        .into_iter()
        .map(|(id, versions)| (id, versions.into_values().collect()))
        .collect();
    Library { mods, errors }
}

/// The preset's enabled mods: the pinned version of each, else the newest.
pub fn select(profile: &ProfileConfig, library: &Library) -> Result<Vec<Manifest>> {
    profile
        .enabled
        .iter()
        .map(|id| {
            let pin = profile.pins.get(id).map(|p| p.version.as_str());
            library.get(id, pin).cloned().ok_or_else(|| {
                let version = pin.map(|v| format!(" version {v}")).unwrap_or_default();
                CoreError::new(E_PROFILE_MOD_MISSING, format!("enabled mod '{id}'{version} is not installed"))
                    .with_mod(id.clone())
            })
        })
        .collect()
}

/// Whether any of `ids` is a mod of the player's own, not one of `builtin`.
pub fn mods_active<'a>(ids: impl IntoIterator<Item = &'a str>, builtin: &[&str]) -> bool {
    ids.into_iter().any(|id| !builtin.contains(&id))
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ModBadge {
    pub id: String,
    pub name: String,
    pub version: String,
    pub path: String,
    #[serde(rename = "unsafe")]
    pub is_unsafe: bool,
    pub enhancement: bool,
    pub permissions: Vec<String>,
    pub recipes: Vec<String>,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize, Default)]
pub struct ProfileBadges {
    pub mods: Vec<ModBadge>,
    pub unsafe_ids: Vec<String>,
    pub enhancement_ids: Vec<String>,
    pub permission_ids: BTreeMap<String, Vec<String>>,
    pub any_unsafe: bool,
    pub any_enhancement: bool,
    pub any_permissions: bool,
}

pub fn profile_badges(profile: &ResolvedProfile, manifests: &[Manifest]) -> ProfileBadges {
    let by_id: BTreeMap<&str, &Manifest> = manifests.iter().map(|m| (m.id.as_str(), m)).collect();
    let mut badges = ProfileBadges::default();
    for resolved in &profile.mods {
        let manifest = by_id.get(resolved.id.as_str()).copied();
        let permissions = manifest.map(|m| m.permissions.clone()).unwrap_or_default();
        let recipes = manifest.map(|m| m.recipes.clone()).unwrap_or_default();
        let is_unsafe = resolved.is_unsafe || manifest.map(|m| m.effective_unsafe()).unwrap_or(false);
        let enhancement = resolved.enhancement || manifest.map(|m| m.enhancement).unwrap_or(false);
        if is_unsafe {
            badges.unsafe_ids.push(resolved.id.clone());
            badges.any_unsafe = true;
        }
        if enhancement {
            badges.enhancement_ids.push(resolved.id.clone());
            badges.any_enhancement = true;
        }
        if !permissions.is_empty() {
            badges.permission_ids.insert(resolved.id.clone(), permissions.clone());
            badges.any_permissions = true;
        }
        badges.mods.push(ModBadge {
            id: resolved.id.clone(),
            name: resolved.name.clone(),
            version: resolved.version.clone(),
            path: resolved.path.clone(),
            is_unsafe,
            enhancement,
            permissions,
            recipes,
        });
    }
    badges
}

/// Resolve a profile against loaded manifests using gtcore's resolver.
pub fn resolve_profile(
    profile: &ProfileConfig,
    manifests: &[Manifest],
    data_root: &Path,
) -> Result<ResolvedProfile> {
    profile.validate()?;
    let mut selected = Vec::new();
    for id in &profile.enabled {
        let Some(manifest) = manifests.iter().find(|m| &m.id == id) else {
            return Err(CoreError::new(
                E_PROFILE_MOD_MISSING,
                format!("enabled mod '{id}' is not present in the mod library"),
            )
            .with_mod(id.clone()));
        };
        selected.push(manifest.clone());
    }
    let data_root = data_root.to_string_lossy().replace('\\', "/");
    resolve(&selected, &profile.order, &data_root)
}

fn lexical_abs(path: &Path) -> PathBuf {
    let abs = std::path::absolute(path).unwrap_or_else(|_| path.to_path_buf());
    abs.components().collect()
}

fn paths_overlap(a: &Path, b: &Path) -> bool {
    let a = lexical_abs(a);
    let b = lexical_abs(b);
    a == b || a.starts_with(&b) || b.starts_with(&a)
}

/// Per-profile save root following C5/C6 rules: vanilla uses the standard
/// memstick root when no mods are active; modded profiles live under
/// `<data_root>/profiles/<id>/memstick` and never overlap vanilla saves.
pub fn save_dir_for(
    profile_id: &str,
    data_root: &Path,
    standard_memstick: &Path,
    mods_active: bool,
) -> Result<PathBuf> {
    if !valid_profile_id(profile_id) {
        return Err(CoreError::new(E_PROFILE_FIELD, format!("invalid profile id '{profile_id}'")));
    }
    if profile_id == VANILLA_ID && !mods_active {
        return Ok(standard_memstick.to_path_buf());
    }
    let dir_id = if profile_id == VANILLA_ID { "modded" } else { profile_id };
    let dir = data_root.join("profiles").join(dir_id).join("memstick");
    if paths_overlap(&dir, standard_memstick) {
        return Err(CoreError::new(
            E_SAVE_DIR_OVERLAP,
            format!(
                "modded save directory {} overlaps vanilla memstick {}",
                dir.display(),
                standard_memstick.display()
            ),
        ));
    }
    Ok(dir)
}

/// The game's program and the files it reads besides the disc.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct GameFiles {
    pub executable: PathBuf,
    pub elf: PathBuf,
    pub fonts: PathBuf,
    pub recip_tables: PathBuf,
    /// The game's own files with our changes, `--builtin` (the PC Options page); a built game
    /// has it when its build made one.
    pub builtin: Option<PathBuf>,
    /// The folder the game runs in: it reads `schemas/patches` (needed even without mods)
    /// and `extracted/vol` (table patches) from there.
    pub folder: PathBuf,
}

impl GameFiles {
    /// What the builder leaves in `<data>/build`; its `build.json` names the program and the
    /// ELF.
    pub fn built(data: &Path) -> Result<Self> {
        #[derive(Deserialize)]
        struct Built {
            executable: String,
            elf: String,
        }
        let build = data.join("build");
        let mut files = Self {
            executable: build.join("gt_native"),
            elf: build.join("EBOOT.dec.BIN"),
            fonts: build.join("fonts"),
            recip_tables: build.join("recip_tables.txt"),
            builtin: Some(build.join("builtin")).filter(|dir| dir.is_dir()),
            folder: data.join("game"),
        };
        let manifest = build.join("build.json");
        let fail = |e: String| CoreError::new(E_LAUNCH_IO, format!("{}: {e}", manifest.display()));
        let bytes = match fs::read(&manifest) {
            Ok(bytes) => bytes,
            Err(error) if error.kind() == std::io::ErrorKind::NotFound => return Ok(files),
            Err(error) => return Err(fail(error.to_string())),
        };
        let built: Built = serde_json::from_slice(&bytes).map_err(|e| fail(e.to_string()))?;
        let inside = |relative: &str| {
            let path = Path::new(relative);
            if !path.components().all(|c| matches!(c, Component::Normal(_) | Component::CurDir)) {
                return Err(fail(format!("path outside the build folder: {relative}")));
            }
            Ok(build.join(path))
        };
        files.executable = inside(&built.executable)?;
        // The host's fonts are shipped beside it.
        files.fonts = files.executable.with_file_name("fonts");
        files.elf = inside(&built.elf)?;
        Ok(files)
    }

    /// A developer's `gt_native`, before there is a builder: the files are those of the
    /// checkout around it, the nearest folder above that has `build/EBOOT.dec.BIN`.
    pub fn development(executable: &Path) -> Result<Self> {
        let fail = |what: String| CoreError::new(E_LAUNCH_IO, format!("{}: {what}", executable.display()));
        let executable = std::path::absolute(executable).map_err(|e| fail(e.to_string()))?;
        let root = executable
            .ancestors()
            .skip(1)
            .find(|folder| folder.join("build/EBOOT.dec.BIN").is_file())
            .ok_or_else(|| fail("no folder above it has build/EBOOT.dec.BIN".into()))?;
        let fonts = root.join("work/psp-fonts");
        Ok(Self {
            elf: root.join("build/EBOOT.dec.BIN"),
            fonts: if fonts.is_dir() { fonts } else { root.join("runtime/fonts") },
            recip_tables: root.join("work/hw/ge/recip_tables.txt"),
            builtin: None,
            folder: root.to_path_buf(),
            executable,
        })
    }
}

/// `data_root` holds `disc/` (the player's data), `game/` (its controls and, for a built game,
/// its working folder) and `logs/`.
#[derive(Debug, Clone)]
pub struct LaunchPaths {
    pub data_root: PathBuf,
    pub standard_memstick: PathBuf,
    /// The settings file the game reads and writes back.
    pub settings: PathBuf,
    pub game: GameFiles,
}

/// A mod of the preset that is not in the game this time.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct LeftOut {
    pub mod_id: String,
    pub name: String,
    #[serde(flatten)]
    pub why: WhyLeftOut,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(tag = "why", rename_all = "snake_case")]
pub enum WhyLeftOut {
    NotInstalled,
    /// `other` is the name of the mod it needs that is not on, or its id if it is not installed.
    Needs { other: String },
    /// Its `api` asks for a newer library than this one, or for an older.
    NewerApi,
    OlderApi,
    /// No image of the disc of `game` was picked; asked again next time.
    NoDisc { game: String },
    /// The image is of a disc the mod does not know: what was found and the labels of what it knows.
    UnknownDisc { title: String, region: String, version: String, knows: Vec<String> },
    /// The converter failed; `message` are its words or ours. Tried again when the player asks or something changes.
    Convert { code: String, message: String },
    /// Megabytes the conversion needs at most and that are free.
    DiskFull { need: u64, free: u64 },
    /// The player cancelled the conversion.
    ConvertCancelled,
}

impl WhyLeftOut {
    /// The player chose this himself just now: he is not asked whether to play without the mod.
    pub fn chosen(&self) -> bool {
        matches!(self, Self::NoDisc { .. } | Self::ConvertCancelled)
    }
}

impl std::fmt::Display for LeftOut {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        let name = &self.name;
        match &self.why {
            WhyLeftOut::NotInstalled => write!(f, "{name} is not installed"),
            WhyLeftOut::Needs { other } => write!(f, "{name} needs the mod {other}, which is not on"),
            WhyLeftOut::NewerApi => write!(f, "{name} needs a newer GT Beyond"),
            WhyLeftOut::OlderApi => write!(f, "{name} was made for an older GT Beyond and needs an update"),
            WhyLeftOut::NoDisc { game } => write!(f, "{name} needs the disc image of {game}"),
            WhyLeftOut::UnknownDisc { title, region, version, knows } => {
                write!(f, "{name} does not know this disc ({title}, {region}, {version}); it knows: {}", knows.join(", "))
            }
            WhyLeftOut::Convert { code, message } => write!(f, "{name} could not be converted: {message} ({code})"),
            WhyLeftOut::DiskFull { need, free } => {
                write!(f, "{name} needs {need} MB on this disk to convert, and {free} MB are free")
            }
            WhyLeftOut::ConvertCancelled => write!(f, "{name}: converting was cancelled"),
        }
    }
}

/// Takes the mods out that are for another version of the library, those that need one that is not among them, and those that
/// need them. `name`: what a mod that is not on is called.
pub fn leave_out(manifests: &mut Vec<Manifest>, name: impl Fn(&str) -> String) -> Vec<LeftOut> {
    let mut left = Vec::new();
    manifests.retain(|one| {
        let fits = one.check_api().is_ok();
        if !fits {
            let why = if one.is_for_newer() { WhyLeftOut::NewerApi } else { WhyLeftOut::OlderApi };
            left.push(LeftOut { mod_id: one.id.clone(), name: one.name.clone(), why });
        }
        fits
    });
    while let Some((at, needs)) = manifests.iter().enumerate().find_map(|(at, one)| {
        let needs = one.depends.iter().find(|id| manifests.iter().all(|other| other.id != **id))?;
        Some((at, name(needs)))
    }) {
        let out = manifests.remove(at);
        left.push(LeftOut { mod_id: out.id, name: out.name, why: WhyLeftOut::Needs { other: needs } });
    }
    left
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct LaunchPlan {
    pub schema: String,
    pub profile_id: String,
    pub profile_resolved_path: String,
    pub profile_resolved_sha256: String,
    pub mods_enabled: bool,
    pub forced_gpu_by_enhancement: bool,
    pub settings: Settings,
    pub save_dir: String,
    pub badges: ProfileBadges,
    pub executable: String,
    pub argv: Vec<String>,
    pub env: BTreeMap<String, String>,
    /// The folder the game runs in.
    pub cwd: String,
    /// The game's log, the file to show after a crash.
    pub log: String,
    /// Where the launcher keeps the cars it painted; only with a mod that has liveries.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub made_dir: Option<String>,
    /// Where it keeps the game's files of mods' tracks (`trackprep`); only with a mod that has one.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub tracks_dir: Option<String>,
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub left_out: Vec<LeftOut>,
}

impl LaunchPlan {
    /// Makes `dir` the save folder the game gets.
    pub fn set_save_dir(&mut self, dir: &Path) -> Result<()> {
        let text = dir.to_string_lossy().replace('\\', "/");
        let value = self
            .argv
            .iter()
            .position(|a| a == "--save-dir")
            .and_then(|i| self.argv.get_mut(i + 1))
            .ok_or_else(|| CoreError::new(E_LAUNCH_IO, "the launch plan names no save folder"))?;
        value.clone_from(&text);
        self.save_dir = text;
        Ok(())
    }

    pub fn to_json(&self) -> String {
        let mut out = serde_json::to_string_pretty(self).expect("launch plan serialize");
        out.push('\n');
        out
    }
}

/// Build and persist a launch plan for `profile`.
///
/// The resolved profile is written to
/// `<data_root>/profiles/<profile_id>/profile.resolved.json`. Paths are given to the game
/// as they are given here; to run the plan they must be absolute.
pub fn build_launch_plan(
    profile: &ProfileConfig,
    manifests: &[Manifest],
    settings: &Settings,
    paths: &LaunchPaths,
) -> Result<LaunchPlan> {
    settings.validate()?;
    let data_root = &paths.data_root;
    let profile_data = data_root.join("profiles").join(&profile.id).join("data");
    let mut resolved = resolve_profile(profile, manifests, &profile_data)?;
    // What was played first keeps its number.
    let mut ids = car_numbers::NewIds::default();
    for m in manifests.iter().filter(|m| profile.enabled.contains(&m.id)) {
        let more = car_numbers::new_ids(m);
        ids.cars.extend(more.cars);
        ids.brands.extend(more.brands);
    }
    let moved = car_numbers::assign(data_root, &ids)
        .map_err(|e| CoreError::new(E_LAUNCH_IO, format!("{}: {e}", data_root.join(car_numbers::FILE).display())))?;
    (resolved.car_numbers, resolved.brand_numbers) = (moved.cars, moved.brands);
    let effective = settings.effective_for_profile(&resolved)?;
    let forced_gpu = effective.renderer == RendererMode::Gpu && settings.renderer == RendererMode::Exact;
    let badges = profile_badges(&resolved, manifests);
    let mods_active = mods_active(resolved.mods.iter().map(|m| m.id.as_str()), BUILTIN_MODS);

    let profile_json = resolved.to_json();
    let profile_resolved_sha256 = sha256_hex(profile_json.as_bytes());
    let profile_path = data_root
        .join("profiles")
        .join(&profile.id)
        .join("profile.resolved.json");
    write_atomic(&profile_path, profile_json.as_bytes())
        .map_err(|e| CoreError::new(E_LAUNCH_IO, format!("{}: {e}", profile_path.display())))?;

    let save_dir = save_dir_for(&profile.id, data_root, &paths.standard_memstick, mods_active)?;
    let text = |path: &Path| path.to_string_lossy().replace('\\', "/");
    let save_dir_text = text(&save_dir);
    let profile_resolved_path = text(&profile_path);
    let log = text(&data_root.join("logs/play.log"));
    let executable = text(&paths.game.executable);
    // PSP system language: the disc has no Chinese, so the game runs in English for it.
    let language = match effective.language {
        Lang::En | Lang::Zh => "1",
        Lang::Fr => "2",
        Lang::Es => "3",
    };

    let mut argv = vec![executable.clone()];
    let mut flag = |name: &str, value: Option<&str>| {
        argv.push(name.to_string());
        argv.extend(value.map(str::to_string));
    };
    flag("--game", Some(&text(&data_root.join("disc"))));
    flag("--elf", Some(&text(&paths.game.elf)));
    flag("--log", Some(&log));
    // The game takes screen mode, monitor, resolution and input options from the file; the
    // renderer is ours, as a mod may force the GPU.
    flag("--ge-backend", Some(effective.renderer.as_str()));
    flag("--settings", Some(&text(&paths.settings)));
    if let Some(builtin) = &paths.game.builtin {
        flag("--builtin", Some(&text(builtin)));
    }
    flag("--controls", Some(&text(&data_root.join("game").join(&effective.controls))));
    flag("--music-dir", Some(&text(&data_root.join("music"))));
    flag("--psp-language", Some(language));
    // The game's vanilla stick, which a modded run must not touch; without it the game makes
    // one of its own in its folder and guards that.
    flag("--ms0", Some(&text(&paths.standard_memstick)));
    flag("--save-dir", Some(&save_dir_text));
    flag("--profile", Some(&profile.id));
    flag("--profile-resolved", Some(&profile_resolved_path));
    if mods_active {
        flag("--mods-enabled", None);
    }
    let painted = resolved.mods.iter().any(|m| Path::new(&m.path).join(livery::FOLDER).is_dir());
    let made_dir = painted.then(|| text(&data_root.join("liveries")));
    if let Some(dir) = &made_dir {
        flag("--made-dir", Some(dir));
    }
    let with_tracks = resolved.mods.iter().any(|m| {
        [Some(&m.path), m.converted.as_ref()].into_iter().flatten().any(|folder| Path::new(folder).join(track::FOLDER).is_dir())
    });
    let tracks_dir = with_tracks.then(|| text(&data_root.join("tracks")));
    if let Some(dir) = &tracks_dir {
        flag("--tracks-dir", Some(dir));
    }
    let hd_tracks = data_root.join("hd-tracks");
    if hd_tracks.join("index.tsv").is_file() {
        flag("--hd-tracks", Some(&text(&hd_tracks)));
    }
    // gt_native runs without a window unless told otherwise.
    flag("--window", None);

    let env = BTreeMap::from([
        ("GT_FONT_DIR".to_string(), text(&paths.game.fonts)),
        ("GT_GE_RECIP_TABLES".to_string(), text(&paths.game.recip_tables)),
    ]);

    Ok(LaunchPlan {
        schema: LAUNCH_PLAN_SCHEMA.to_string(),
        profile_id: profile.id.clone(),
        profile_resolved_path,
        profile_resolved_sha256,
        mods_enabled: mods_active,
        forced_gpu_by_enhancement: forced_gpu,
        settings: effective,
        save_dir: save_dir_text,
        badges,
        executable,
        argv,
        env,
        cwd: text(&paths.game.folder),
        log,
        made_dir,
        tracks_dir,
        left_out: Vec::new(),
    })
}
