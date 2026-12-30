//! Resolved profile JSON format (`profile.resolved.json`).

use serde::{Deserialize, Serialize};

use crate::{Manifest, RawHook, ScriptPatch};

pub const PROFILE_VERSION: u32 = 1;

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ResolvedProfile {
    pub version: u32,
    pub game: String,
    pub api_version: String,
    pub mods: Vec<ResolvedMod>,
    /// New cars and brands that do not have the number their id gives ([`crate::car_numbers`]).
    #[serde(default, skip_serializing_if = "std::collections::BTreeMap::is_empty")]
    pub car_numbers: std::collections::BTreeMap<String, u32>,
    #[serde(default, skip_serializing_if = "std::collections::BTreeMap::is_empty")]
    pub brand_numbers: std::collections::BTreeMap<String, u32>,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ResolvedMod {
    pub id: String,
    pub name: String,
    pub version: String,
    pub path: String,
    /// Where the files converted from the player's disc image lie: a folder with `tracks/`, `pictures/`, `sounds/`.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub converted: Option<String>,
    pub order: u32,
    #[serde(rename = "unsafe")]
    pub is_unsafe: bool,
    pub enhancement: bool,
    #[serde(default)]
    pub permissions: Vec<String>,
    pub scripts: Vec<String>,
    pub patches: Vec<String>,
    pub script_patches: Vec<ScriptPatch>,
    pub raw_hooks: Vec<RawHook>,
    pub recipes: Vec<String>,
    pub data_dir: String,
}

impl ResolvedProfile {
    /// Deterministic pretty JSON with a trailing newline: the persisted format bytes.
    pub fn to_json(&self) -> String {
        let mut out = serde_json::to_string_pretty(self).expect("resolved profile serializes");
        out.push('\n');
        out
    }
}

/// Convert a manifest into its mod entry at `order`.
pub(crate) fn mod_entry(manifest: &Manifest, order: u32, data_root: &str) -> ResolvedMod {
    let data_root = data_root.trim_end_matches('/');
    let data_dir = if data_root.is_empty() {
        manifest.id.clone()
    } else {
        format!("{data_root}/{}", manifest.id)
    };
    ResolvedMod {
        id: manifest.id.clone(),
        name: manifest.name.clone(),
        version: manifest.version.clone(),
        path: manifest.root.replace('\\', "/"),
        converted: manifest.converted.clone(),
        order,
        is_unsafe: manifest.effective_unsafe(),
        enhancement: manifest.enhancement,
        permissions: manifest.permissions.clone(),
        scripts: manifest.scripts.clone(),
        patches: manifest.patches.clone(),
        script_patches: manifest.script_patches.clone(),
        raw_hooks: manifest.raw_hooks.clone(),
        recipes: manifest.recipes.clone(),
        data_dir,
    }
}

