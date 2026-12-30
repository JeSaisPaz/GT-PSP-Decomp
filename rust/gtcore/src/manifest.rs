//! `mod.toml` parsing, validation and auto-discovery.

use std::fs;
use std::io::Read;
use std::path::{Path, PathBuf};

use serde::{Deserialize, Serialize};

use crate::archive::{Limits, validate_entry_name};
use crate::{
    CoreError, E_GAME_MISMATCH, E_MANIFEST_FIELD, E_MANIFEST_IO, E_MANIFEST_PARSE, GAME_ID, Result,
};

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum PatchLevel {
    Module,
    Function,
    Method,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct ScriptPatch {
    pub target: String,
    pub level: PatchLevel,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub class: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub symbol: Option<String>,
    pub script: String,
    pub export: String,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum HookMode {
    Before,
    After,
    Replace,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct RawHook {
    pub function: String,
    pub mode: HookMode,
    pub script: String,
    pub export: String,
}

/// The first version of the library with `[disc]`.
pub const DISC_SINCE: (u64, u64) = (1, 8);
/// The most a converter may be.
pub const MAX_CONVERTER_BYTES: u64 = 16 << 20;

/// `[disc]` of `mod.toml`: docs/specs/2026-12-30-disc-images-design.md.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct DiscSpec {
    /// The player is asked once for all mods with the same word.
    pub game: String,
    /// The game's name as the player is asked for it.
    pub name: String,
    /// The WebAssembly module, a path in the mod.
    pub converter: String,
    /// `tracks`, `pictures`, `sounds`.
    pub makes: Vec<String>,
    /// MiB it needs at most.
    pub space: u64,
    pub versions: Vec<DiscVersion>,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct DiscVersion {
    pub label: String,
    pub boot: String,
    /// [`crate::disc_image::DiscImage::part`].
    pub part: String,
}

impl DiscSpec {
    fn validate(&self) -> Result<(), String> {
        let plain = |text: &str, most| {
            !text.trim().is_empty() && text.chars().count() <= most && !text.chars().any(steers_text)
        };
        let word = |b: u8| b.is_ascii_lowercase() || b.is_ascii_digit() || b == b'-';
        if !(1..=32).contains(&self.game.len()) || !self.game.bytes().all(word) {
            return Err("disc.game is 1 to 32 of a-z, 0-9 and -".into());
        }
        if !plain(&self.name, 100) {
            return Err("disc.name is 1 to 100 plain characters".into());
        }
        if !is_safe_relative_path(&self.converter) || !self.converter.ends_with(".wasm") {
            return Err("disc.converter is a .wasm file of the mod".into());
        }
        let known = |kind: &String| matches!(kind.as_str(), "tracks" | "pictures" | "sounds");
        if self.makes.is_empty() || !self.makes.iter().all(known) {
            return Err("disc.makes lists tracks, pictures or sounds".into());
        }
        if !(1..=5120).contains(&self.space) {
            return Err("disc.space is 1 to 5120 MiB".into());
        }
        if !(1..=64).contains(&self.versions.len()) {
            return Err("disc.versions lists 1 to 64 versions of the disc".into());
        }
        for version in &self.versions {
            if !plain(&version.label, 64) || !crate::disc_image::boot_name(&version.boot) {
                return Err("a disc version has a label and the name of the boot program, such as SCES_502.94".into());
            }
            let hex = |b: u8| b.is_ascii_digit() || (b'a'..=b'f').contains(&b);
            if version.part.len() != 64 || !version.part.bytes().all(hex) {
                return Err(format!("disc version '{}': part is 64 small hex digits", version.label));
            }
        }
        Ok(())
    }
}

/// Parsed `mod.toml`. Field names match the TOML exactly; unknown keys are rejected.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Manifest {
    pub id: String,
    pub name: String,
    pub version: String,
    pub author: String,
    /// What the mod does, for its page in the Workshop.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub description: Option<String>,
    /// Where its car models and replaced pictures come from; the Workshop wants it for those.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub source: Option<String>,
    pub game: String,
    pub api: String,
    #[serde(default)]
    pub depends: Vec<String>,
    #[serde(default)]
    pub conflicts: Vec<String>,
    #[serde(default)]
    pub load_after: Vec<String>,
    #[serde(default)]
    pub load_before: Vec<String>,
    #[serde(default, rename = "unsafe")]
    pub is_unsafe: bool,
    #[serde(default)]
    pub enhancement: bool,
    #[serde(default)]
    pub recipes: Vec<String>,
    #[serde(default)]
    pub permissions: Vec<String>,
    #[serde(default)]
    pub data_entry: Option<String>,
    #[serde(default)]
    pub script_patches: Vec<ScriptPatch>,
    #[serde(default)]
    pub raw_hooks: Vec<RawHook>,
    /// Content it makes on the player's PC from a disc image he owns.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub disc: Option<DiscSpec>,

    /// Caller-supplied mod root path, normalized to `/` separators.
    #[serde(skip)]
    pub root: String,
    /// Auto-discovered `scripts/**/*.ts` that the game starts (see [`exports_main`]), relative to the mod root, sorted.
    #[serde(skip)]
    pub scripts: Vec<String>,
    /// Auto-discovered `patches/**/*.json`, relative to the mod root, sorted.
    #[serde(skip)]
    pub patches: Vec<String>,
    /// The mod folder holds a game script under `GT.VOL/` (see [`is_game_script`]).
    #[serde(skip)]
    pub replaces_scripts: bool,
    /// Where the files converted from the disc lie, set by the launcher for a game.
    #[serde(skip)]
    pub converted: Option<String>,
}

impl Manifest {
    /// Parse and validate a `mod.toml` string. No directory discovery is performed.
    pub fn parse_str(input: &str) -> Result<Manifest> {
        let manifest: Manifest =
            toml::from_str(input).map_err(|e| CoreError::new(E_MANIFEST_PARSE, e.to_string()))?;
        manifest.validate()?;
        Ok(manifest)
    }

    /// Load `<dir>/mod.toml`, validate it, and auto-discover scripts and patches.
    pub fn load(dir: impl AsRef<Path>) -> Result<Manifest> {
        let dir = dir.as_ref();
        let toml_path = dir.join("mod.toml");
        let text = fs::read_to_string(&toml_path).map_err(|e| {
            CoreError::new(E_MANIFEST_IO, format!("{}: {e}", toml_path.display()))
        })?;
        let mut manifest: Manifest = toml::from_str(&text).map_err(|e| {
            CoreError::new(E_MANIFEST_PARSE, format!("{}: {e}", toml_path.display()))
        })?;
        manifest.validate()?;
        manifest.root = normalize_path(dir);
        manifest.scripts = scripts_of(dir, &manifest)?;
        manifest.patches = discover(dir, "patches", "json")?;
        manifest.replaces_scripts = holds_game_script(dir)?;
        Ok(manifest)
    }

    /// Replace the root label stored in the manifest (used when tests load by absolute path).
    pub fn with_root_label(mut self, label: impl Into<String>) -> Self {
        self.root = label.into().replace('\\', "/");
        self
    }

    /// Effective `unsafe` flag: a raw hook or a replaced game script forces it.
    pub fn effective_unsafe(&self) -> bool {
        self.is_unsafe || !self.raw_hooks.is_empty() || self.replaces_scripts
    }

    /// Whether the player is asked before this mod may run.
    pub fn needs_permission(&self) -> bool {
        !self.permissions.is_empty() || self.effective_unsafe()
    }

    /// Whether no version of the gtts library before `since` fits the mod's `api`.
    pub fn asks_for(&self, since: (u64, u64)) -> bool {
        use semver::Op;
        let least = |op| matches!(op, Op::Exact | Op::GreaterEq | Op::Tilde | Op::Caret | Op::Wildcard);
        semver::VersionReq::parse(&self.api).is_ok_and(|api| api.comparators.iter().any(|c| least(c.op) && (c.major, c.minor.unwrap_or(0)) >= since))
    }

    /// Of a mod that [`Self::check_api`] refuses: whether a newer library than this one would do.
    pub fn is_for_newer(&self) -> bool {
        let host = semver::Version::parse(crate::API_VERSION).expect("API_VERSION is valid semver");
        self.asks_for((host.major, host.minor + 1))
    }

    /// Refuses a mod whose `api` asks for another version of the gtts library than this one.
    pub fn check_api(&self) -> Result<(), CoreError> {
        let requirement = semver::VersionReq::parse(&self.api).map_err(|e| {
            CoreError::new(crate::E_MANIFEST_FIELD, format!("api '{}': {e}", self.api)).with_mod(&self.id)
        })?;
        let host = semver::Version::parse(crate::API_VERSION).expect("API_VERSION is valid semver");
        if requirement.matches(&host) {
            return Ok(());
        }
        let message = format!("mod '{}' requires api '{}', host api is {host}", self.id, self.api);
        Err(CoreError::new(crate::E_API_INCOMPATIBLE, message).with_mod(&self.id))
    }

    /// What a mod must keep to beyond [`Self::validate`] before it is packed and published. A mod installed before
    /// there was such a rule still loads.
    pub fn check_publishable(&self) -> Result<()> {
        let fail = |msg: String| Err(CoreError::new(E_MANIFEST_FIELD, msg).with_mod(&self.id));
        if !is_release_version(&self.version) {
            return fail(format!(
                "version '{}' cannot be published: write it in small letters, such as 1.1.0-rc1",
                self.version
            ));
        }
        for (field, text) in [("name", &self.name), ("author", &self.author)] {
            if text.chars().any(is_invisible) {
                return fail(format!("{field} holds a character that cannot be seen"));
            }
        }
        Ok(())
    }

    pub fn validate(&self) -> Result<()> {
        let fail = |msg: String| Err(CoreError::new(E_MANIFEST_FIELD, msg).with_mod(&self.id));

        if !is_valid_mod_id(&self.id) {
            return fail(format!("invalid mod id '{}'", self.id));
        }
        for (field, text, most) in [
            ("name", self.name.as_str(), 100),
            ("author", self.author.as_str(), 100),
            ("description", self.description.as_deref().unwrap_or_default(), 4000),
            ("source", self.source.as_deref().unwrap_or_default(), 500),
        ] {
            if text.chars().count() > most {
                return fail(format!("{field} is longer than {most} characters"));
            }
            if text.chars().any(|c| steers_text(c) && !(c == '\n' && field == "description")) {
                return fail(format!("{field} holds control characters"));
            }
        }
        if self.name.trim().is_empty() {
            return fail("name must not be empty".into());
        }
        if semver::Version::parse(&self.version).is_err() {
            return fail(format!("version '{}' is not valid semver", self.version));
        }
        if self.author.trim().is_empty() {
            return fail("author must not be empty".into());
        }
        if self.game != GAME_ID {
            return Err(CoreError::new(
                E_GAME_MISMATCH,
                format!("game '{}' is not '{GAME_ID}'", self.game),
            )
            .with_mod(&self.id));
        }
        if semver::VersionReq::parse(&self.api).is_err() {
            return fail(format!("api '{}' is not a valid semver requirement", self.api));
        }

        for (field, values) in [
            ("depends", &self.depends),
            ("conflicts", &self.conflicts),
            ("load_after", &self.load_after),
            ("load_before", &self.load_before),
        ] {
            for value in values {
                if !is_valid_mod_id(value) {
                    return fail(format!("{field}: invalid mod id '{value}'"));
                }
            }
        }
        for value in &self.recipes {
            if value.trim().is_empty() {
                return fail("recipes: entry must not be empty".into());
            }
        }

        for patch in &self.script_patches {
            if patch.target.trim().is_empty() {
                return fail("script_patches: target must not be empty".into());
            }
            if !is_safe_relative_path(&patch.script) {
                return fail(format!(
                    "script_patches: script '{}' must be a safe relative path",
                    patch.script
                ));
            }
            if patch.export.trim().is_empty() {
                return fail("script_patches: export must not be empty".into());
            }
            for (name, value) in [("class", &patch.class), ("symbol", &patch.symbol)] {
                if let Some(value) = value
                    && value.trim().is_empty()
                {
                    return fail(format!("script_patches: {name} must not be empty"));
                }
            }
            let shape_ok = match patch.level {
                PatchLevel::Module => patch.class.is_none() && patch.symbol.is_none(),
                PatchLevel::Function => patch.class.is_none() && patch.symbol.is_some(),
                PatchLevel::Method => patch.class.is_some() && patch.symbol.is_some(),
            };
            if !shape_ok {
                return fail(format!(
                    "script_patches: level '{:?}' has invalid class/symbol combination",
                    patch.level
                ));
            }
        }

        for hook in &self.raw_hooks {
            if hook.function.trim().is_empty() {
                return fail("raw_hooks: function must not be empty".into());
            }
            if !is_safe_relative_path(&hook.script) {
                return fail(format!(
                    "raw_hooks: script '{}' must be a safe relative path",
                    hook.script
                ));
            }
            if hook.export.trim().is_empty() {
                return fail("raw_hooks: export must not be empty".into());
            }
        }

        if let Some(disc) = &self.disc {
            disc.validate().or_else(fail)?;
            if !self.asks_for(DISC_SINCE) {
                let (major, minor) = DISC_SINCE;
                return fail(format!("a mod with [disc] needs api = \"^{major}.{minor}\""));
            }
        }

        for permission in &self.permissions {
            if !matches!(permission.as_str(), "fs" | "json" | "net" | "mem") {
                return fail(format!("permissions: unknown permission '{permission}'"));
            }
        }
        if let Some(entry) = &self.data_entry
            && !is_safe_relative_path(entry)
        {
            return fail(format!(
                "data_entry '{}' must be a safe relative path",
                entry
            ));
        }

        Ok(())
    }
}

/// Whether `c` steers a terminal or turns the direction of the text around it.
pub fn steers_text(c: char) -> bool {
    c.is_control() || matches!(c, '\u{200e}' | '\u{200f}' | '\u{202a}'..='\u{202e}' | '\u{2066}'..='\u{2069}')
}

/// A mod id is also a folder name on every system and a part of an address in the Workshop, where
/// `..` is refused.
pub fn is_valid_mod_id(id: &str) -> bool {
    if validate_entry_name(id, &Limits::default()).is_err() {
        return false;
    }
    let mut bytes = id.bytes();
    let Some(first) = bytes.next() else {
        return false;
    };
    if id.len() > 64 || !(first.is_ascii_lowercase() || first.is_ascii_digit()) {
        return false;
    }
    bytes.all(|b| b.is_ascii_lowercase() || b.is_ascii_digit() || matches!(b, b'.' | b'_' | b'-'))
}

fn is_safe_relative_path(path: &str) -> bool {
    validate_entry_name(path, &Limits::default()).is_ok()
}

/// A version the Workshop publishes and every launcher takes: also a folder name on every system, so lower case
/// (Windows does not tell the two apart) and not ending like a checksum file.
pub fn is_release_version(version: &str) -> bool {
    version.len() <= 64
        && !version.bytes().any(|b| b.is_ascii_uppercase())
        && !version.ends_with(".sha256")
        && semver::Version::parse(version).is_ok()
}

/// Which of two versions is the newer one, for the Workshop's server and the launcher alike. What is no version is
/// older than any.
pub fn compare_versions(a: &str, b: &str) -> std::cmp::Ordering {
    semver::Version::parse(a).ok().cmp(&semver::Version::parse(b).ok())
}

/// Whether `c` takes no place in a line, so that two names with and without it look the same.
fn is_invisible(c: char) -> bool {
    matches!(c, '\u{ad}' | '\u{34f}' | '\u{61c}' | '\u{115f}' | '\u{1160}' | '\u{17b4}' | '\u{17b5}' | '\u{180b}'..='\u{180f}'
        | '\u{200b}'..='\u{200f}' | '\u{2060}'..='\u{206f}' | '\u{2800}' | '\u{3164}' | '\u{feff}' | '\u{ffa0}'
        | '\u{e0000}'..='\u{e0fff}')
}

fn normalize_path(path: &Path) -> String {
    path.to_string_lossy().replace('\\', "/")
}

/// What the game unpacks before use, whatever the volume's directory says (0x0031437c, 0x00321968).
const COMPRESSED_MARKS: [[u8; 4]; 2] = [[0xC5, 0xEE, 0xF7, 0xFF], [0x45, 0xDB, 0xFD, 0xFE]];

/// Whether the mod file at `rel` puts a game script into `GT.VOL`. The game loads `.adc` modules
/// by name and runs them unchecked. A file that comes already compressed may hold one, so it counts:
/// the runtime compresses files itself, no mod needs to. The runtime matches names without case,
/// so this does too (and `runtime/mod/mod_host.cpp` applies the same test).
pub fn is_game_script(rel: &str, head: &[u8]) -> bool {
    rel.split_once('/').is_some_and(|(top, rest)| {
        top.eq_ignore_ascii_case("gt.vol")
            && (rest.to_ascii_lowercase().ends_with(".adc")
                || head.starts_with(b"ADCH")
                || COMPRESSED_MARKS.iter().any(|mark| head.starts_with(mark)))
    })
}

/// Whether a script carries a `@gtts` layout header, or anything that could pass for one. The
/// compiler lets such a header rewrite jumps, slots and names of what the source compiles to, so
/// the text of such a script does not say what runs. Spacing and letter case are ignored.
pub fn has_layout_header(source: &str) -> bool {
    let packed: String = source.chars().filter(|c| !c.is_whitespace()).collect();
    packed.to_ascii_lowercase().contains("@gtts")
}

/// Whether a file of `scripts/` is a script of its own, which the game starts at `main()`, and not one that others
/// import: whether it declares `function main` at its top level, which is all the compiler makes a `main()` of.
/// Comments and texts do not count. True for what this cannot read to its end.
pub fn exports_main(source: &str) -> bool {
    let bytes = source.as_bytes();
    let part_of_name = |b: u8| b.is_ascii_alphanumeric() || b == b'_' || b == b'$' || b >= 0x80;
    let mut open: Vec<u8> = Vec::new(); // `{`, `(`, `[` and, for a template text, `` ` ``
    let mut words = ["", "", ""]; // the last three names, with nothing but space and comments between
    let mut i = 0;
    while let Some(rest) = bytes.get(i..).filter(|rest| !rest.is_empty()) {
        if open.last() == Some(&b'`') {
            match rest {
                [b'\\', ..] => i += 2,
                [b'`', ..] => {
                    open.pop();
                    i += 1;
                }
                [b'$', b'{', ..] => {
                    open.push(b'{');
                    i += 2;
                }
                _ => i += 1,
            }
            continue;
        }
        match rest {
            [b'/', b'/', ..] => i += rest.iter().position(|b| *b == b'\n').unwrap_or(rest.len()),
            [b'/', b'*', ..] => match rest[2..].windows(2).position(|w| w == b"*/") {
                Some(end) => i += end + 4,
                None => return true,
            },
            [quote @ (b'"' | b'\''), ..] => {
                i += 1;
                loop {
                    match bytes.get(i) {
                        None | Some(b'\n') => return true,
                        Some(b'\\') => i += 2,
                        Some(b) => {
                            i += 1;
                            if b == quote {
                                break;
                            }
                        }
                    }
                }
                words = [""; 3];
            }
            [b, ..] if part_of_name(*b) => {
                let end = i + rest.iter().position(|b| !part_of_name(*b)).unwrap_or(rest.len());
                words = [words[1], words[2], &source[i..end]];
                if open.is_empty() && words[1] == "function" && words[2] == "main" && words[0] != "declare" {
                    return true;
                }
                i = end;
            }
            _ => {
                match rest[0] {
                    b @ (b'{' | b'(' | b'[' | b'`') => open.push(b),
                    b'}' | b')' | b']' if open.pop().is_none() => return true,
                    _ => {}
                }
                if !rest[0].is_ascii_whitespace() {
                    words = [""; 3];
                }
                i += 1;
            }
        }
    }
    !open.is_empty()
}

fn holds_game_script(root: &Path) -> Result<bool> {
    let io = |path: &Path, e: std::io::Error| CoreError::new(E_MANIFEST_IO, format!("{}: {e}", path.display()));
    let mut stack: Vec<(PathBuf, String)> = vec![(root.to_path_buf(), String::new())];
    while let Some((dir, rel)) = stack.pop() {
        for entry in fs::read_dir(&dir).map_err(|e| io(&dir, e))? {
            let entry = entry.map_err(|e| io(&dir, e))?;
            let path = entry.path();
            let name = entry.file_name().to_string_lossy().into_owned();
            let child = if rel.is_empty() { name } else { format!("{rel}/{name}") };
            if entry.file_type().map_err(|e| io(&path, e))?.is_dir() {
                // Below the top, only the GT.VOL folders matter.
                if !rel.is_empty() || child.eq_ignore_ascii_case("gt.vol") {
                    stack.push((path, child));
                }
            } else if !rel.is_empty() && path.is_file() {
                let mut head = Vec::with_capacity(4);
                fs::File::open(&path)
                    .and_then(|file| file.take(4).read_to_end(&mut head))
                    .map_err(|e| io(&path, e))?;
                if is_game_script(&child, &head) {
                    return Ok(true);
                }
            }
        }
    }
    Ok(false)
}

/// The files of `scripts/` the game starts, and those `mod.toml` names. The others have no `main()` and are parts of
/// the scripts that import them; when no file has one, all are listed, so that the author reads what is missing. One
/// that cannot be read stays listed.
fn scripts_of(dir: &Path, manifest: &Manifest) -> Result<Vec<String>> {
    let files = discover(dir, "scripts", "ts")?;
    let starts = |file: &&String| fs::read_to_string(dir.join(file)).map_or(true, |text| exports_main(&text));
    let mut scripts: Vec<String> = files.iter().filter(starts).cloned().collect();
    if scripts.is_empty() {
        return Ok(files);
    }
    let named = manifest.script_patches.iter().map(|p| &p.script).chain(manifest.raw_hooks.iter().map(|h| &h.script));
    scripts.extend(named.filter(|file| files.contains(file)).cloned());
    scripts.sort();
    scripts.dedup();
    Ok(scripts)
}

/// The files of `scripts/` that the game does not start: parts of the scripts, when those import them.
pub fn script_parts(dir: &Path, manifest: &Manifest) -> Result<Vec<String>> {
    let mut files = discover(dir, "scripts", "ts")?;
    files.retain(|file| !manifest.scripts.contains(file) && manifest.data_entry.as_ref() != Some(file) && !file.ends_with(".d.ts"));
    Ok(files)
}

fn discover(root: &Path, top: &str, ext: &str) -> Result<Vec<String>> {
    let base = root.join(top);
    let mut out = Vec::new();
    if !base.is_dir() {
        return Ok(out);
    }
    let mut stack: Vec<(PathBuf, String)> = vec![(base, top.to_string())];
    while let Some((dir, rel)) = stack.pop() {
        let entries = fs::read_dir(&dir).map_err(|e| {
            CoreError::new(E_MANIFEST_IO, format!("{}: {e}", dir.display()))
        })?;
        for entry in entries {
            let entry = entry.map_err(|e| {
                CoreError::new(E_MANIFEST_IO, format!("{}: {e}", dir.display()))
            })?;
            let file_type = entry.file_type().map_err(|e| {
                CoreError::new(E_MANIFEST_IO, format!("{}: {e}", entry.path().display()))
            })?;
            let name = entry.file_name().to_string_lossy().into_owned();
            let child_rel = format!("{rel}/{name}");
            if file_type.is_dir() {
                stack.push((entry.path(), child_rel));
            } else if file_type.is_file()
                && entry.path().extension().and_then(|e| e.to_str()) == Some(ext)
            {
                // The game would refuse to start over it.
                validate_entry_name(&child_rel, &Limits::default())
                    .map_err(|e| CoreError::new(E_MANIFEST_FIELD, e.message))?;
                out.push(child_rel);
            }
        }
    }
    out.sort();
    Ok(out)
}
