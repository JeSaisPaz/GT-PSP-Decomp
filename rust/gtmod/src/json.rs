//! Stable JSON output shapes for gtmod commands and patch files.

use std::collections::BTreeMap;

use serde::{Deserialize, Serialize};

pub const W_LAYOUT_HEADER: &str = "W_LAYOUT_HEADER";
pub const W_RAW_HOOKS: &str = "W_RAW_HOOKS";
pub const E_USAGE: &str = "E_USAGE";
pub const E_TARGET_EXISTS: &str = "E_TARGET_EXISTS";
pub const E_MANIFEST_FIELD: &str = "E_MANIFEST_FIELD";
pub const E_MOD_NOT_FOUND: &str = "E_MOD_NOT_FOUND";
pub const E_COMPILER: &str = "E_COMPILER";
pub const E_COMPILE: &str = "E_COMPILE";
pub const E_MISSING_PERMISSION: &str = "E_MISSING_PERMISSION";
pub const E_UNSAFE_REQUIRED: &str = "E_UNSAFE_REQUIRED";
pub const E_UNKNOWN_MODULE: &str = "E_UNKNOWN_MODULE";
pub const E_UNKNOWN_EXPORT: &str = "E_UNKNOWN_EXPORT";
pub const E_BUILD_ONLY_MODULE: &str = "E_BUILD_ONLY_MODULE";
pub const E_SANDBOX_IMPORT: &str = "E_SANDBOX_IMPORT";
pub const E_DATA_ENTRY_MISSING: &str = "E_DATA_ENTRY_MISSING";
pub const E_DATA_ENTRY_VM: &str = "E_DATA_ENTRY_VM";
pub const E_DATA_ENTRY_RESULT: &str = "E_DATA_ENTRY_RESULT";
pub const E_DATA_ENTRY_ERROR: &str = "E_DATA_ENTRY_ERROR";
pub const E_API_MANIFEST: &str = "E_API_MANIFEST";
pub const E_API_INCOMPATIBLE: &str = "E_API_INCOMPATIBLE";
pub const E_PATCH_FILE: &str = "E_PATCH_FILE";
pub const E_PATCH_CONFLICT: &str = "E_PATCH_CONFLICT";
pub const E_PICTURE: &str = "E_PICTURE";
pub const E_TEXTS: &str = "E_TEXTS";
pub const E_SOUND: &str = "E_SOUND";
pub const E_BUDGET_OVER: &str = "E_BUDGET_OVER";
pub const E_BUDGET_VM: &str = "E_BUDGET_VM";
pub const E_INTERNAL_INTRINSIC: &str = "E_INTERNAL_INTRINSIC";
pub const E_REQUIRE_FORBIDDEN: &str = "E_REQUIRE_FORBIDDEN";

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct Diagnostic {
    pub code: String,
    pub message: String,
    #[serde(rename = "mod", skip_serializing_if = "Option::is_none")]
    pub mod_id: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub file: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub line: Option<u32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub col: Option<u32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub key: Option<String>,
}

impl Diagnostic {
    pub fn simple(code: &str, message: impl Into<String>) -> Self {
        Diagnostic {
            code: code.to_string(),
            message: message.into(),
            mod_id: None,
            file: None,
            line: None,
            col: None,
            key: None,
        }
    }

    pub fn with_mod(mut self, mod_id: impl Into<String>) -> Self {
        self.mod_id = Some(mod_id.into());
        self
    }

    pub fn with_file(mut self, file: impl Into<String>, line: Option<u32>, col: Option<u32>) -> Self {
        self.file = Some(file.into());
        self.line = line;
        self.col = col;
        self
    }

    pub fn with_key(mut self, key: impl Into<String>) -> Self {
        self.key = Some(key.into());
        self
    }
}

fn de_opt_record<'de, D>(deserializer: D) -> Result<Option<String>, D::Error>
where
    D: serde::Deserializer<'de>,
{
    let value = Option::<serde_json::Value>::deserialize(deserializer)?;
    match value {
        None => Ok(None),
        Some(serde_json::Value::String(s)) => Ok(Some(s)),
        Some(serde_json::Value::Number(n)) => Ok(Some(n.to_string())),
        Some(_) => Err(serde::de::Error::custom("record key must be a string or number")),
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct PatchOp {
    pub op: String,
    #[serde(
        default,
        skip_serializing_if = "Option::is_none",
        deserialize_with = "de_opt_record"
    )]
    pub row: Option<String>,
    #[serde(
        default,
        skip_serializing_if = "Option::is_none",
        deserialize_with = "de_opt_record"
    )]
    pub key: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub fields: Option<BTreeMap<String, serde_json::Value>>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub element: Option<BTreeMap<String, serde_json::Value>>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub value: Option<String>,
}

impl PatchOp {
    pub fn record_key(&self) -> Option<&str> {
        self.row.as_deref().or(self.key.as_deref())
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct PatchGroup {
    pub format: String,
    pub table: String,
    pub ops: Vec<PatchOp>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct PatchFile {
    pub format: String,
    pub r#mod: String,
    pub patches: Vec<PatchGroup>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct ModRef {
    pub id: String,
    pub name: String,
    pub path: String,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct NewResponse {
    pub ok: bool,
    pub command: String,
    #[serde(rename = "mod", skip_serializing_if = "Option::is_none")]
    pub mod_info: Option<ModRef>,
    pub files: Vec<String>,
    pub diagnostics: Vec<Diagnostic>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct BuildMod {
    pub id: String,
    pub version: String,
    /// What players are told the mod changes (`gtcore::areas`), from what was built.
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub areas: Vec<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct Artifacts {
    pub scripts: Vec<String>,
    pub patches: Option<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct BuildData {
    pub entry: Option<String>,
    pub patches: Vec<PatchGroup>,
    #[serde(rename = "patchCount")]
    pub patch_count: usize,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct BuildResponse {
    pub ok: bool,
    pub command: String,
    #[serde(rename = "mod", skip_serializing_if = "Option::is_none")]
    pub mod_info: Option<BuildMod>,
    pub artifacts: Artifacts,
    pub data: BuildData,
    pub diagnostics: Vec<Diagnostic>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct CheckMod {
    pub id: String,
    pub version: String,
    pub path: String,
    pub scripts: usize,
    #[serde(rename = "dataEntry")]
    pub data_entry: Option<String>,
}

fn passed() -> bool {
    true
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct Checks {
    pub manifest: bool,
    pub api: bool,
    pub permissions: bool,
    pub sandbox: bool,
    pub patches: bool,
    pub pictures: bool,
    pub texts: bool,
    /// Left out while true.
    #[serde(default = "passed", skip_serializing_if = "Clone::clone")]
    pub sounds: bool,
    /// What the Workshop's server would say. Left out while true.
    #[serde(default = "passed", skip_serializing_if = "Clone::clone")]
    pub workshop: bool,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub budget: Option<bool>,
}

impl Default for Checks {
    fn default() -> Self {
        Checks {
            manifest: true,
            api: true,
            permissions: true,
            sandbox: true,
            patches: true,
            pictures: true,
            texts: true,
            sounds: true,
            workshop: true,
            budget: None,
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct Conflict {
    pub code: String,
    pub key: String,
    #[serde(rename = "mod")]
    pub mod_id: String,
    #[serde(rename = "otherMod", skip_serializing_if = "Option::is_none")]
    pub other_mod: Option<String>,
    pub format: String,
    pub table: String,
    pub record: String,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct CheckPatches {
    pub count: usize,
    pub conflicts: Vec<Conflict>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct BudgetCounts {
    pub instructions: u64,
    pub steps: u64,
    #[serde(rename = "nativeCalls")]
    pub native_calls: u64,
    pub allocations: u64,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct BudgetHandler {
    #[serde(rename = "mod")]
    pub mod_id: String,
    pub handler: String,
    pub script: String,
    pub counts: BudgetCounts,
    #[serde(rename = "estimatedUs")]
    pub estimated_us: f64,
    #[serde(rename = "overBudget")]
    pub over_budget: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct BudgetReport {
    #[serde(rename = "budgetUs")]
    pub budget_us: f64,
    #[serde(rename = "estimatedUs")]
    pub estimated_us: f64,
    #[serde(rename = "overBudget")]
    pub over_budget: bool,
    #[serde(rename = "nativeBodyIncluded")]
    pub native_body_included: bool,
    #[serde(rename = "modelVersion")]
    pub model_version: String,
    pub note: String,
    pub handlers: Vec<BudgetHandler>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct CheckResponse {
    pub ok: bool,
    pub command: String,
    pub mods: Vec<CheckMod>,
    pub checks: Checks,
    pub patches: CheckPatches,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub budget: Option<BudgetReport>,
    pub diagnostics: Vec<Diagnostic>,
    /// Worth knowing, but nothing is refused for it.
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub warnings: Vec<Diagnostic>,
}

pub fn to_json<T: Serialize>(value: &T) -> String {
    let mut out = serde_json::to_string_pretty(value).expect("response serializes");
    out.push('\n');
    out
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct PackPackage {
    pub path: String,
    pub hash: String,
    pub entries: usize,
    pub bytes: u64,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct PackResponse {
    pub ok: bool,
    pub command: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub package: Option<PackPackage>,
    pub diagnostics: Vec<Diagnostic>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct UnpackPackage {
    pub path: String,
    pub entries: usize,
    pub files: Vec<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct UnpackResponse {
    pub ok: bool,
    pub command: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub package: Option<UnpackPackage>,
    pub diagnostics: Vec<Diagnostic>,
}
