//! Declarative installer recipes (C17). Recipes name a checksum-verified source
//! disc/volume/directory, ordered built-in converter steps and confined outputs.
//! Arbitrary commands, scripts and unknown fields are rejected.

use std::collections::BTreeSet;

use serde::{Deserialize, Serialize};

use crate::converters;
use crate::{CoreError, Result, sha256_hex};

pub const RECIPE_SCHEMA: &str = "gt.recipe.v1";

pub const E_RECIPE_PARSE: &str = "E_RECIPE_PARSE";
pub const E_RECIPE_FIELD: &str = "E_RECIPE_FIELD";
pub const E_RECIPE_PATH: &str = "E_RECIPE_PATH";
pub const E_RECIPE_CONVERTER: &str = "E_RECIPE_CONVERTER";
pub const E_RECIPE_GRAPH: &str = "E_RECIPE_GRAPH";

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "kebab-case")]
pub enum SourceFormat {
    GtPspIso,
    GtPspVol,
    ExtractedDir,
}

impl SourceFormat {
    pub fn as_str(self) -> &'static str {
        match self {
            SourceFormat::GtPspIso => "gt-psp-iso",
            SourceFormat::GtPspVol => "gt-psp-vol",
            SourceFormat::ExtractedDir => "extracted-dir",
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct RecipeSource {
    pub format: SourceFormat,
    /// Lowercase 64-hex SHA-256 of the source file (ISO/GT.VOL) or the
    /// deterministic extracted-directory digest (`source_digest`).
    pub sha256: String,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum StepOp {
    Extract,
    Convert,
    Reencode,
}

impl StepOp {
    pub fn as_str(self) -> &'static str {
        match self {
            StepOp::Extract => "extract",
            StepOp::Convert => "convert",
            StepOp::Reencode => "reencode",
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct RecipeStep {
    pub op: StepOp,
    /// Built-in byte converter for `convert`/`reencode` steps. Ignored for
    /// `extract` (which reads a source path through the format reader).
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub converter: Option<String>,
    /// Source path for `extract`; artifact name for `convert`/`reencode`.
    pub input: String,
    /// New artifact name produced by this step.
    pub output: String,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct RecipeOutput {
    pub artifact: String,
    /// Relative output path confined to the mod's writable data directory.
    pub path: String,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Recipe {
    pub schema: String,
    pub id: String,
    #[serde(default)]
    pub title: String,
    pub source: RecipeSource,
    pub steps: Vec<RecipeStep>,
    pub outputs: Vec<RecipeOutput>,
}

pub fn valid_recipe_id(id: &str) -> bool {
    let mut bytes = id.bytes();
    let Some(first) = bytes.next() else {
        return false;
    };
    id.len() <= 64
        && (first.is_ascii_lowercase() || first.is_ascii_digit())
        && bytes.all(|b| b.is_ascii_lowercase() || b.is_ascii_digit() || matches!(b, b'.' | b'_' | b'-'))
}

pub fn valid_artifact_name(name: &str) -> bool {
    let mut bytes = name.bytes();
    let Some(first) = bytes.next() else {
        return false;
    };
    name.len() <= 64
        && (first.is_ascii_alphabetic() || first == b'_')
        && bytes.all(|b| b.is_ascii_alphanumeric() || b == b'_' || b == b'-')
}

/// Safe relative path: no absolute prefixes, backslashes, colons, empty or
/// `.`/`..` segments. Used for both source inputs and confined outputs.
pub fn valid_safe_relative_path(path: &str) -> bool {
    if path.is_empty() || path.len() > 260 || path.starts_with('/') || path.contains('\\') || path.contains(':') {
        return false;
    }
    path.split('/').all(|part| !part.is_empty() && part != "." && part != "..")
}

pub fn valid_sha256_hex(value: &str) -> bool {
    value.len() == 64 && value.bytes().all(|b| b.is_ascii_hexdigit() && !b.is_ascii_uppercase())
}

impl Recipe {
    pub fn parse_str(text: &str) -> Result<Recipe> {
        let recipe: Recipe = serde_json::from_str(text)
            .map_err(|e| CoreError::new(E_RECIPE_PARSE, e.to_string()))?;
        recipe.validate()?;
        Ok(recipe)
    }

    pub fn from_value(value: &serde_json::Value) -> Result<Recipe> {
        let recipe: Recipe = serde_json::from_value(value.clone())
            .map_err(|e| CoreError::new(E_RECIPE_PARSE, e.to_string()))?;
        recipe.validate()?;
        Ok(recipe)
    }

    pub fn validate(&self) -> Result<()> {
        self.validate_with(|op, name| converters::builtin_has(op, name))
    }

    pub fn validate_with<F>(&self, converter_known: F) -> Result<()>
    where
        F: Fn(StepOp, &str) -> bool,
    {
        if self.schema != RECIPE_SCHEMA {
            return Err(CoreError::new(
                E_RECIPE_FIELD,
                format!("unsupported recipe schema '{}'", self.schema),
            ));
        }
        if !valid_recipe_id(&self.id) {
            return Err(CoreError::new(
                E_RECIPE_FIELD,
                format!("invalid recipe id '{}'", self.id),
            ));
        }
        if self.title.len() > 128 {
            return Err(CoreError::new(E_RECIPE_FIELD, "title exceeds 128 characters"));
        }
        if !valid_sha256_hex(&self.source.sha256) {
            return Err(CoreError::new(
                E_RECIPE_FIELD,
                "source.sha256 must be lowercase 64-hex SHA-256",
            ));
        }
        if self.steps.is_empty() || self.steps.len() > 64 {
            return Err(CoreError::new(E_RECIPE_FIELD, "recipe must have 1 to 64 steps"));
        }
        if self.outputs.is_empty() || self.outputs.len() > 64 {
            return Err(CoreError::new(E_RECIPE_FIELD, "recipe must declare 1 to 64 outputs"));
        }
        let mut artifacts = BTreeSet::new();
        for (index, step) in self.steps.iter().enumerate() {
            if !valid_artifact_name(&step.output) {
                return Err(CoreError::new(
                    E_RECIPE_FIELD,
                    format!("step {index}: invalid artifact output '{}'", step.output),
                ));
            }
            match step.op {
                StepOp::Extract => {
                    if step.converter.is_some() {
                        return Err(CoreError::new(
                            E_RECIPE_FIELD,
                            format!("step {index}: extract must not name a converter"),
                        ));
                    }
                    if !valid_safe_relative_path(&step.input) {
                        return Err(CoreError::new(
                            E_RECIPE_PATH,
                            format!("step {index}: unsafe source path '{}'", step.input),
                        ));
                    }
                }
                StepOp::Convert | StepOp::Reencode => {
                    if !artifacts.contains(&step.input) {
                        return Err(CoreError::new(
                            E_RECIPE_GRAPH,
                            format!("step {index}: input artifact '{}' is not produced before use", step.input),
                        ));
                    }
                    let Some(converter) = step.converter.as_deref() else {
                        return Err(CoreError::new(
                            E_RECIPE_CONVERTER,
                            format!("step {index}: {} requires a built-in converter", step.op.as_str()),
                        ));
                    };
                    if !converter_known(step.op, converter) {
                        return Err(CoreError::new(
                            E_RECIPE_CONVERTER,
                            format!(
                                "step {index}: unknown or disallowed converter '{converter}' for {}",
                                step.op.as_str()
                            ),
                        ));
                    }
                }
            }
            if !artifacts.insert(step.output.clone()) {
                return Err(CoreError::new(
                    E_RECIPE_GRAPH,
                    format!("step {index}: artifact '{}' is produced more than once", step.output),
                ));
            }
        }
        let mut output_paths = BTreeSet::new();
        for (index, output) in self.outputs.iter().enumerate() {
            if !artifacts.contains(&output.artifact) {
                return Err(CoreError::new(
                    E_RECIPE_GRAPH,
                    format!("output {index}: artifact '{}' was not produced", output.artifact),
                ));
            }
            if !valid_safe_relative_path(&output.path) {
                return Err(CoreError::new(
                    E_RECIPE_PATH,
                    format!("output {index}: unsafe output path '{}'", output.path),
                ));
            }
            if !output_paths.insert(output.path.clone()) {
                return Err(CoreError::new(
                    E_RECIPE_FIELD,
                    format!("output {index}: duplicate output path '{}'", output.path),
                ));
            }
        }
        Ok(())
    }

    pub fn to_json(&self) -> String {
        let mut out = serde_json::to_string_pretty(self).expect("recipe serialize");
        out.push('\n');
        out
    }

    pub fn hash(&self) -> String {
        let canonical = serde_json::to_string(self).expect("recipe serialize");
        sha256_hex(canonical.as_bytes())
    }
}
