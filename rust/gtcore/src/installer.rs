//! Declarative recipe installer (C17): checksum-verified sources, built-in
//! converter steps, confined outputs and an integrity-checked content cache.

use std::collections::BTreeMap;
use std::fs;
use std::io::Write;
use std::path::Path;

use serde::{Deserialize, Serialize};

use crate::converters::{self, ConverterRegistry};
use crate::recipe::{Recipe, StepOp, valid_safe_relative_path};
use crate::{CoreError, Result, sha256_hex};

pub const CACHE_SCHEMA: &str = "gt.recipe.cache.v1";
pub const E_INSTALL_IO: &str = "E_INSTALL_IO";
pub const E_INSTALL_DEST: &str = "E_INSTALL_DEST";
pub const E_CACHE_INTEGRITY: &str = "E_CACHE_INTEGRITY";

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct InstalledOutput {
    pub path: String,
    pub sha256: String,
    pub bytes: u64,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct InstallReport {
    pub recipe_id: String,
    pub source_sha256: String,
    pub source_path: String,
    pub cache_key: String,
    pub cache_hit: bool,
    pub converters_run: usize,
    pub outputs: Vec<InstalledOutput>,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
struct CacheMeta {
    schema: String,
    recipe_hash: String,
    source_sha256: String,
    cache_key: String,
    outputs: Vec<InstalledOutput>,
}

pub struct Installer {
    registry: ConverterRegistry,
}

impl Default for Installer {
    fn default() -> Self {
        Self::new()
    }
}

impl Installer {
    pub fn new() -> Self {
        Self {
            registry: ConverterRegistry::builtin(),
        }
    }

    pub fn with_registry(registry: ConverterRegistry) -> Self {
        Self { registry }
    }

    pub fn cache_key(recipe: &Recipe) -> String {
        sha256_hex(
            format!(
                "{CACHE_SCHEMA}\n{}\n{}\n{}",
                recipe.hash(),
                recipe.source.sha256,
                recipe.source.format.as_str()
            )
            .as_bytes(),
        )
    }

    /// Validate and install `recipe` from `source_path`, writing confined
    /// outputs under `dest_dir` (the mod's writable data directory).
    /// `cache_dir` stores content-addressed converter results keyed by recipe
    /// hash + source checksum.
    pub fn install(
        &self,
        recipe: &Recipe,
        source_path: &Path,
        dest_dir: &Path,
        cache_dir: &Path,
    ) -> Result<InstallReport> {
        recipe.validate_with(|op, name| self.registry.has(op, name))?;
        converters::verify_source(source_path, recipe.source.format, &recipe.source.sha256)?;
        let recipe_hash = recipe.hash();
        let cache_key = Self::cache_key(recipe);
        let entry_dir = cache_dir.join(&cache_key);
        let meta_path = entry_dir.join("meta.json");

        if meta_path.is_file() {
            return self.install_from_cache(recipe, &recipe_hash, &cache_key, source_path, dest_dir, &entry_dir, &meta_path);
        }

        let mut artifacts: BTreeMap<String, Vec<u8>> = BTreeMap::new();
        let mut converters_run = 0usize;
        for step in &recipe.steps {
            let bytes = match step.op {
                StepOp::Extract => converters::extract_source_bytes(source_path, recipe.source.format, &step.input)?,
                StepOp::Convert | StepOp::Reencode => {
                    let Some(input) = artifacts.get(&step.input) else {
                        return Err(CoreError::new(
                            crate::recipe::E_RECIPE_GRAPH,
                            format!("artifact '{}' is not available", step.input),
                        ));
                    };
                    let converter = step.converter.as_deref().unwrap_or("");
                    self.registry.apply(step.op, converter, input)?
                }
            };
            converters_run += 1;
            artifacts.insert(step.output.clone(), bytes);
        }

        let mut outputs = Vec::new();
        for output in &recipe.outputs {
            if !valid_safe_relative_path(&output.path) {
                return Err(CoreError::new(
                    E_INSTALL_DEST,
                    format!("unsafe output path '{}'", output.path),
                ));
            }
            let Some(bytes) = artifacts.get(&output.artifact) else {
                return Err(CoreError::new(
                    crate::recipe::E_RECIPE_GRAPH,
                    format!("artifact '{}' was not produced", output.artifact),
                ));
            };
            write_confined(dest_dir, &output.path, bytes)?;
            outputs.push(InstalledOutput {
                path: output.path.clone(),
                sha256: sha256_hex(bytes),
                bytes: bytes.len() as u64,
            });
        }

        let meta = CacheMeta {
            schema: CACHE_SCHEMA.to_string(),
            recipe_hash: recipe_hash.clone(),
            source_sha256: recipe.source.sha256.clone(),
            cache_key: cache_key.clone(),
            outputs: outputs.clone(),
        };
        write_cache_entry(&entry_dir, &meta, &artifacts, recipe)?;

        Ok(InstallReport {
            recipe_id: recipe.id.clone(),
            source_sha256: recipe.source.sha256.clone(),
            source_path: source_path.to_string_lossy().replace('\\', "/"),
            cache_key,
            cache_hit: false,
            converters_run,
            outputs,
        })
    }

    fn install_from_cache(
        &self,
        recipe: &Recipe,
        recipe_hash: &str,
        cache_key: &str,
        source_path: &Path,
        dest_dir: &Path,
        entry_dir: &Path,
        meta_path: &Path,
    ) -> Result<InstallReport> {
        let text = fs::read_to_string(meta_path)
            .map_err(|e| CoreError::new(E_CACHE_INTEGRITY, format!("{}: {e}", meta_path.display())))?;
        let meta: CacheMeta = serde_json::from_str(&text)
            .map_err(|e| CoreError::new(E_CACHE_INTEGRITY, format!("cache metadata invalid: {e}")))?;
        if meta.schema != CACHE_SCHEMA
            || meta.recipe_hash != recipe_hash
            || meta.source_sha256 != recipe.source.sha256
            || meta.cache_key != cache_key
        {
            return Err(CoreError::new(
                E_CACHE_INTEGRITY,
                "cache metadata does not match the recipe/source key",
            ));
        }
        if meta.outputs.len() != recipe.outputs.len() {
            return Err(CoreError::new(E_CACHE_INTEGRITY, "cache output count mismatch"));
        }
        let mut outputs = Vec::new();
        for expected in &meta.outputs {
            if !valid_safe_relative_path(&expected.path) {
                return Err(CoreError::new(E_INSTALL_DEST, format!("unsafe cached path '{}'", expected.path)));
            }
            let cached_path = entry_dir.join("files").join(&expected.path);
            let bytes = fs::read(&cached_path)
                .map_err(|e| CoreError::new(E_CACHE_INTEGRITY, format!("{}: {e}", cached_path.display())))?;
            let digest = sha256_hex(&bytes);
            if digest != expected.sha256 || bytes.len() as u64 != expected.bytes {
                return Err(CoreError::new(
                    E_CACHE_INTEGRITY,
                    format!("cached output '{}' failed integrity check", expected.path),
                ));
            }
            write_confined(dest_dir, &expected.path, &bytes)?;
            outputs.push(expected.clone());
        }
        Ok(InstallReport {
            recipe_id: recipe.id.clone(),
            source_sha256: recipe.source.sha256.clone(),
            source_path: source_path.to_string_lossy().replace('\\', "/"),
            cache_key: cache_key.to_string(),
            cache_hit: true,
            converters_run: 0,
            outputs,
        })
    }
}

fn write_confined(dest_dir: &Path, rel: &str, bytes: &[u8]) -> Result<()> {
    if !valid_safe_relative_path(rel) {
        return Err(CoreError::new(E_INSTALL_DEST, format!("unsafe output path '{rel}'")));
    }
    let target = dest_dir.join(rel);
    if let Some(parent) = target.parent() {
        fs::create_dir_all(parent)
            .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", parent.display())))?;
    }
    let tmp = target.with_extension(format!("tmp-{}", std::process::id()));
    {
        let mut file = fs::File::create(&tmp)
            .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", tmp.display())))?;
        file.write_all(bytes)
            .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", tmp.display())))?;
        file.sync_all()
            .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", tmp.display())))?;
    }
    fs::rename(&tmp, &target)
        .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", target.display())))?;
    Ok(())
}

fn write_cache_entry(
    entry_dir: &Path,
    meta: &CacheMeta,
    artifacts: &BTreeMap<String, Vec<u8>>,
    recipe: &Recipe,
) -> Result<()> {
    let files_dir = entry_dir.join("files");
    for output in &recipe.outputs {
        if !valid_safe_relative_path(&output.path) {
            return Err(CoreError::new(E_INSTALL_DEST, format!("unsafe output path '{}'", output.path)));
        }
        let Some(bytes) = artifacts.get(&output.artifact) else {
            return Err(CoreError::new(crate::recipe::E_RECIPE_GRAPH, "missing artifact for cache"));
        };
        write_confined(&files_dir, &output.path, bytes)?;
    }
    fs::create_dir_all(entry_dir)
        .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", entry_dir.display())))?;
    let meta_text = serde_json::to_string_pretty(meta).expect("cache meta serialize") + "\n";
    let tmp = entry_dir.join(format!("meta.tmp-{}", std::process::id()));
    {
        let mut file = fs::File::create(&tmp)
            .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", tmp.display())))?;
        file.write_all(meta_text.as_bytes())
            .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", tmp.display())))?;
        file.sync_all()
            .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", tmp.display())))?;
    }
    fs::rename(&tmp, entry_dir.join("meta.json"))
        .map_err(|e| CoreError::new(E_INSTALL_IO, format!("{}: {e}", entry_dir.display())))?;
    Ok(())
}

/// Convenience helper: build a recipe for extracting one stored GT.VOL file.
pub fn extract_vol_recipe(
    recipe_id: &str,
    title: &str,
    vol_sha256: &str,
    entry_path: &str,
    output_path: &str,
) -> Recipe {
    Recipe {
        schema: crate::recipe::RECIPE_SCHEMA.to_string(),
        id: recipe_id.to_string(),
        title: title.to_string(),
        source: crate::recipe::RecipeSource {
            format: crate::recipe::SourceFormat::GtPspVol,
            sha256: vol_sha256.to_string(),
        },
        steps: vec![crate::recipe::RecipeStep {
            op: StepOp::Extract,
            converter: None,
            input: entry_path.to_string(),
            output: "extracted".to_string(),
        }],
        outputs: vec![crate::recipe::RecipeOutput {
            artifact: "extracted".to_string(),
            path: output_path.to_string(),
        }],
    }
}
