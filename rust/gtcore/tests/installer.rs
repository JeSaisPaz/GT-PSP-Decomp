use std::fs;
use std::path::{Path, PathBuf};

use gtcore::converters::{self, ConverterRegistry};
use gtcore::installer::{E_CACHE_INTEGRITY, Installer, extract_vol_recipe};
use gtcore::recipe::{
    E_RECIPE_CONVERTER, RECIPE_SCHEMA, Recipe, RecipeOutput, RecipeSource, RecipeStep,
    SourceFormat, StepOp,
};

fn temp_dir(name: &str) -> PathBuf {
    let dir = std::env::temp_dir().join(format!("gtcore-installer-{}-{name}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    dir
}

fn recipe_for(source_format: SourceFormat, sha256: &str, input: &str, output: &str) -> Recipe {
    Recipe {
        schema: RECIPE_SCHEMA.to_string(),
        id: "fixture_extract".to_string(),
        title: "Fixture extraction".to_string(),
        source: RecipeSource {
            format: source_format,
            sha256: sha256.to_string(),
        },
        steps: vec![
            RecipeStep {
                op: StepOp::Extract,
                converter: None,
                input: input.to_string(),
                output: "raw".to_string(),
            },
            RecipeStep {
                op: StepOp::Convert,
                converter: Some("latin1-to-utf8".to_string()),
                input: "raw".to_string(),
                output: "utf8".to_string(),
            },
            RecipeStep {
                op: StepOp::Reencode,
                converter: Some("zstd-compress".to_string()),
                input: "utf8".to_string(),
                output: "packed".to_string(),
            },
        ],
        outputs: vec![RecipeOutput {
            artifact: "packed".to_string(),
            path: output.to_string(),
        }],
    }
}

#[test]
fn extract_convert_reencode_cache_hit_and_integrity() {
    let root = temp_dir("scenario");
    let source = root.join("source");
    fs::create_dir_all(source.join("text")).unwrap();
    fs::write(source.join("text/sample.txt"), b"caf\xE9\n").unwrap();
    fs::write(source.join("readme.bin"), b"other").unwrap();
    let digest = converters::source_digest(&source, SourceFormat::ExtractedDir).unwrap();
    let recipe = recipe_for(SourceFormat::ExtractedDir, &digest, "text/sample.txt", "converted/sample.zst");
    recipe.validate().unwrap();

    let cache = root.join("cache");
    let installer = Installer::new();
    let dest1 = root.join("mod1");
    let first = installer.install(&recipe, &source, &dest1, &cache).unwrap();
    assert!(!first.cache_hit);
    assert_eq!(first.converters_run, 3);
    assert_eq!(first.outputs.len(), 1);
    let out1 = fs::read(dest1.join("converted/sample.zst")).unwrap();
    let decompressed = zstd::stream::decode_all(out1.as_slice()).unwrap();
    assert_eq!(decompressed, "café\n".as_bytes());
    assert_eq!(first.outputs[0].sha256, gtcore::sha256_hex(&out1));
    assert_eq!(first.outputs[0].bytes, out1.len() as u64);
    // Source is read-only and unchanged.
    assert_eq!(fs::read(source.join("text/sample.txt")).unwrap(), b"caf\xE9\n");
    // Output is confined to the destination directory.
    assert!(!dest1.parent().unwrap().join("converted").exists());

    // Second install hits the cache and runs no converters; output bytes match.
    let dest2 = root.join("mod2");
    let second = installer.install(&recipe, &source, &dest2, &cache).unwrap();
    assert!(second.cache_hit);
    assert_eq!(second.converters_run, 0);
    assert_eq!(second.cache_key, first.cache_key);
    assert_eq!(second.outputs, first.outputs);
    assert_eq!(fs::read(dest2.join("converted/sample.zst")).unwrap(), out1);

    // Deterministic cache key and bytes across independent cache/dest dirs.
    let cache_b = root.join("cache_b");
    let dest_b = root.join("mod_b");
    let third = installer.install(&recipe, &source, &dest_b, &cache_b).unwrap();
    assert!(!third.cache_hit);
    assert_eq!(third.cache_key, first.cache_key);
    assert_eq!(third.outputs[0].sha256, first.outputs[0].sha256);
    assert_eq!(fs::read(dest_b.join("converted/sample.zst")).unwrap(), out1);

    // Corrupting a cached artifact fails integrity instead of skipping verification.
    let cached_file = cache.join(&first.cache_key).join("files/converted/sample.zst");
    fs::write(&cached_file, b"corrupted").unwrap();
    let corrupt = installer.install(&recipe, &source, &root.join("mod3"), &cache).unwrap_err();
    assert_eq!(corrupt.code, E_CACHE_INTEGRITY);

    let _ = fs::remove_dir_all(root);
}

#[test]
fn wrong_source_checksum_is_refused_before_conversion() {
    let root = temp_dir("checksum");
    let source = root.join("source");
    fs::create_dir_all(&source).unwrap();
    fs::write(source.join("file.bin"), b"content").unwrap();
    let digest = converters::source_digest(&source, SourceFormat::ExtractedDir).unwrap();
    let recipe = recipe_for(
        SourceFormat::ExtractedDir,
        &"0".repeat(64),
        "file.bin",
        "out/file.zst",
    );
    let wrong_digest = recipe.clone();
    let _ = digest;
    let error = Installer::new()
        .install(&wrong_digest, &source, &root.join("dest"), &root.join("cache"))
        .unwrap_err();
    assert_eq!(error.code, converters::E_SOURCE_CHECKSUM);
    assert!(!root.join("dest/out/file.zst").exists());
    let _ = fs::remove_dir_all(root);
}

#[test]
fn custom_registered_converter_is_used_by_installer() {
    let root = temp_dir("custom");
    let source = root.join("source");
    fs::create_dir_all(&source).unwrap();
    fs::write(source.join("in.txt"), b"abcdef").unwrap();
    let digest = converters::source_digest(&source, SourceFormat::ExtractedDir).unwrap();
    let recipe = Recipe {
        schema: RECIPE_SCHEMA.to_string(),
        id: "custom_plugin".to_string(),
        title: "Custom plugin converter".to_string(),
        source: RecipeSource {
            format: SourceFormat::ExtractedDir,
            sha256: digest,
        },
        steps: vec![
            RecipeStep {
                op: StepOp::Extract,
                converter: None,
                input: "in.txt".to_string(),
                output: "raw".to_string(),
            },
            RecipeStep {
                op: StepOp::Convert,
                converter: Some("reverse-bytes".to_string()),
                input: "raw".to_string(),
                output: "reversed".to_string(),
            },
        ],
        outputs: vec![RecipeOutput {
            artifact: "reversed".to_string(),
            path: "out.txt".to_string(),
        }],
    };
    // Built-in-only installer rejects the unknown converter.
    assert_eq!(
        Installer::new()
            .install(&recipe, &source, &root.join("dest"), &root.join("cache"))
            .unwrap_err()
            .code,
        E_RECIPE_CONVERTER
    );
    let mut registry = ConverterRegistry::builtin();
    registry.register(StepOp::Convert, "reverse-bytes", Box::new(|input| {
        let mut out = input.to_vec();
        out.reverse();
        Ok(out)
    }));
    let report = Installer::with_registry(registry)
        .install(&recipe, &source, &root.join("dest"), &root.join("cache"))
        .unwrap();
    assert_eq!(report.converters_run, 2);
    assert_eq!(fs::read(root.join("dest/out.txt")).unwrap(), b"fedcba");
    let _ = fs::remove_dir_all(root);
}

#[test]
fn gt_vol_sample_extraction_uses_checksum_and_cache() {
    let repo = Path::new(env!("CARGO_MANIFEST_DIR")).join("../..");
    let vol = repo.join("work/vol/GT.VOL");
    if !vol.is_file() {
        // Fallback fixture: extracted-directory source, same converter path.
        let root = temp_dir("fallback");
        let extracted = root.join("extracted");
        fs::create_dir_all(extracted.join("scripts")).unwrap();
        fs::write(extracted.join("scripts/sample.txt"), b"fallback extract").unwrap();
        let digest = converters::source_digest(&extracted, SourceFormat::ExtractedDir).unwrap();
        let recipe = recipe_for(SourceFormat::ExtractedDir, &digest, "scripts/sample.txt", "out/sample.zst");
        let report = Installer::new()
            .install(&recipe, &extracted, &root.join("dest"), &root.join("cache"))
            .unwrap();
        assert_eq!(report.converters_run, 3);
        let _ = fs::remove_dir_all(root);
        return;
    }
    let vol_sha = "cec270722e48f713a5773701b0cd34486764ff0edcb9f54827c72870e73b335b";
    let recipe = extract_vol_recipe(
        "gt_vol_raceinfo_tbd",
        "GT.VOL RaceInfo table",
        vol_sha,
        "specdb/GT_PSP_JP2817/RaceInfo.tbd",
        "specdb/RaceInfo.tbd",
    );
    recipe.validate().unwrap();
    let root = temp_dir("vol");
    let installer = Installer::new();
    let first = installer
        .install(&recipe, &vol, &root.join("mod"), &root.join("cache"))
        .unwrap();
    assert!(!first.cache_hit);
    assert_eq!(first.converters_run, 1);
    assert_eq!(first.outputs.len(), 1);
    let bytes = fs::read(root.join("mod/specdb/RaceInfo.tbd")).unwrap();
    assert_eq!(bytes.len(), 216);
    let second = installer
        .install(&recipe, &vol, &root.join("mod2"), &root.join("cache"))
        .unwrap();
    assert!(second.cache_hit);
    assert_eq!(second.converters_run, 0);
    assert_eq!(second.outputs, first.outputs);
    let _ = fs::remove_dir_all(root);
}
