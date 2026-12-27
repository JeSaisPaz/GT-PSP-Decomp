mod common;

use common::*;
use gtcore::scan::{E_SCAN_ASSET_FORMAT, E_SCAN_LIMIT, E_SCAN_RECIPE};

async fn assert_rejected(h: &Harness, token: &str, pkg: Vec<u8>, expected_code: &str) {
    let resp = http(&h.base, "POST", "/mods", Some(token), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(resp.status, 422, "expected scan rejection: {}", String::from_utf8_lossy(&resp.body));
    let body = resp.json();
    assert_eq!(body["error"]["code"], "scan_rejected");
    assert_eq!(body["scan"]["ok"], false);
    let codes: Vec<&str> = body["scan"]["violations"]
        .as_array()
        .unwrap()
        .iter()
        .filter_map(|v| v["code"].as_str())
        .collect();
    assert!(codes.contains(&expected_code), "expected {expected_code} in {codes:?}");
    assert_eq!(count_stored_packages(&h.root), 0, "rejected upload must not be stored");
}

#[tokio::test]
async fn valid_and_mod_authored_adc_package_is_accepted() {
    let h = start_harness("upload-valid").await;
    let alice = h.login("upload-valid-code", "100", "alice").await;
    let pkg = make_package(&h.root, "valid", "valid-mod", "0.1.0", "", &[("notes.txt", b"hello")]);
    let resp = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg.clone()), Some("application/octet-stream")).await;
    assert_eq!(resp.status, 201, "{}", String::from_utf8_lossy(&resp.body));
    let body = resp.json();
    assert_eq!(body["mod_id"], "valid-mod");
    assert_eq!(body["scan_ok"], true);
    assert_eq!(count_stored_packages(&h.root), 1);
    h.approve("valid-mod", "0.1.0");
    let dl = http(&h.base, "GET", "/mods/valid-mod/0.1.0/download", None, None, None).await;
    assert_eq!(dl.status, 200);
    assert_eq!(dl.body, pkg);
}

#[tokio::test]
async fn recipe_executable_fields_are_rejected_by_upload_scan() {
    let h = start_harness("upload-recipe").await;
    let alice = h.login("upload-recipe-code", "100", "alice").await;
    let bad_recipe = serde_json::json!({
        "schema": "gt.recipe.v1",
        "id": "evil",
        "source": {"format": "extracted-dir", "sha256": "a".repeat(64)},
        "steps": [{"op": "exec", "input": "x", "output": "y"}],
        "outputs": [{"artifact": "y", "path": "out.bin"}]
    });
    let pkg = make_package(
        &h.root,
        "recipe",
        "recipe-mod",
        "0.1.0",
        "recipes = [\"evil\"]\n",
        &[("recipes/evil.json", bad_recipe.to_string().as_bytes())],
    );
    assert_rejected(&h, &alice, pkg, E_SCAN_RECIPE).await;
}

#[tokio::test]
async fn owned_asset_containers_and_executables_are_rejected_structurally() {
    let h = start_harness("upload-struct").await;
    let alice = h.login("upload-struct-code", "100", "alice").await;
    let cases: &[(&str, &[u8], &str)] = &[
        ("gtvol", &[0xF3, 0x19, 0xD3, 0x71, 0, 0, 0, 0], E_SCAN_ASSET_FORMAT),
        ("txs3", b"3SXT\x00\x00\x00\x00", E_SCAN_ASSET_FORMAT),
        ("ldm", b"3LDM\x00\x00\x00\x00", E_SCAN_ASSET_FORMAT),
        ("specdb", b"GTDB\x01\x00\x08\x00", E_SCAN_ASSET_FORMAT),
        ("psmf", b"PSMF0015\x00\x00\x08\x00", E_SCAN_ASSET_FORMAT),
        ("pgf", b"\x00\x00\x88\x01PGF0\x00\x00\x00\x00", E_SCAN_ASSET_FORMAT),
        ("elf", b"\x7fELF\x01\x01\x01\x00", "E_SCAN_EXECUTABLE"),
        ("prx", b"~SCE@\x00\x00\x00\x00", "E_SCAN_EXECUTABLE"),
    ];
    for (index, (name, bytes, code)) in cases.iter().enumerate() {
        let id = format!("bad-{name}");
        let pkg = make_package(
            &h.root,
            &format!("bad{index}"),
            &id,
            "0.1.0",
            "",
            &[("assets/asset.bin", bytes)],
        );
        assert_rejected(&h, &alice, pkg, code).await;
    }
}

#[tokio::test]
async fn known_hash_and_archive_bomb_are_rejected_without_storage() {
    let h = start_harness("upload-known").await;
    let alice = h.login("upload-known-code", "100", "alice").await;
    let known_pkg = make_package(
        &h.root,
        "known",
        "known-mod",
        "0.1.0",
        "",
        &[("assets/copied.bin", KNOWN_ASSET_LEAK)],
    );
    assert_rejected(&h, &alice, known_pkg, "E_SCAN_KNOWN_HASH").await;

    let bomb = make_bomb_package(&h.root, "bomb-mod", "0.1.0");
    assert_rejected(&h, &alice, bomb, E_SCAN_LIMIT).await;
    assert_eq!(count_stored_packages(&h.root), 0);
}


#[tokio::test]
async fn zstd_cumulative_decompression_limit_rejects_without_storage() {
    let h = start_harness_with("upload-zstd-total", |config| {
        config.scan_max_entry_bytes = 3 * 1024 * 1024;
        config.scan_max_total_bytes = 8 * 1024 * 1024;
    }).await;
    let alice = h.login("upload-zstd-code", "100", "alice").await;
    let chunk = vec![b'0'; 3 * 1024 * 1024];
    let dir = make_mod_dir(
        &h.root,
        "zstd",
        "zstd-mod",
        "0.1.0",
        "",
        &[
            ("assets/a.bin", chunk.as_slice()),
            ("assets/b.bin", chunk.as_slice()),
            ("assets/c.bin", chunk.as_slice()),
        ],
    );
    let pkg_path = h.root.join("zstd.gtmod");
    gtcore::package::pack_dir(&dir, &pkg_path).unwrap();
    let pkg = std::fs::read(&pkg_path).unwrap();
    let resp = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(resp.status, 422, "{}", String::from_utf8_lossy(&resp.body));
    let body = resp.json();
    assert_eq!(body["error"]["code"], "scan_rejected");
    let codes: Vec<&str> = body["scan"]["violations"]
        .as_array()
        .unwrap()
        .iter()
        .filter_map(|v| v["code"].as_str())
        .collect();
    assert!(codes.contains(&E_SCAN_LIMIT), "{codes:?}");
    // The areas list is one of the files.
    assert!(body["scan"]["files_scanned"].as_u64().unwrap() <= 4);
    assert_eq!(count_stored_packages(&h.root), 0);
}

#[tokio::test]
async fn uppercase_adc_and_recipe_paths_are_rejected_by_server_scan() {
    let h = start_harness("upload-case").await;
    let alice = h.login("upload-case-code", "100", "alice").await;
    let pkg = make_package(
        &h.root,
        "case",
        "case-mod",
        "0.1.0",
        "",
        &[
            ("build/adc/EVIL.ADC", b"NOTADHOC"),
            ("Recipes/EVIL.EXE", b"not an executable"),
        ],
    );
    let resp = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), Some("application/octet-stream")).await;
    assert_eq!(resp.status, 422);
    let body = resp.json();
    let codes: Vec<&str> = body["scan"]["violations"]
        .as_array()
        .unwrap()
        .iter()
        .filter_map(|v| v["code"].as_str())
        .collect();
    assert!(codes.contains(&"E_SCAN_ADHOC"), "{codes:?}");
    assert!(codes.contains(&"E_SCAN_RECIPE"), "{codes:?}");
    assert_eq!(count_stored_packages(&h.root), 0);
}
