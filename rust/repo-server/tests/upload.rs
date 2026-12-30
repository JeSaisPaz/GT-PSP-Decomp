mod common;

use common::*;
use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtcore::scan::{E_SCAN_LIMIT, E_SCAN_RECIPE};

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
async fn executables_are_rejected_structurally() {
    let h = start_harness("upload-struct").await;
    let alice = h.login("upload-struct-code", "100", "alice").await;
    let cases: &[(&str, &[u8], &str)] = &[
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

/// Packing refuses these, so the package is made by hand, as somebody who wants them uploaded would.
#[tokio::test]
async fn what_is_of_a_game_disc_or_converted_from_one_is_rejected() {
    let h = start_harness("upload-disc").await;
    let alice = h.login("upload-disc-code", "100", "alice").await;
    let cases: [(&str, &[u8]); 2] = [
        // A volume of Gran Turismo 3, and a track with the mark of a converted one in its header.
        ("assets/asset.bin", b"\xAD\x90\xB9\xAC\x02\x00\x02\x00"),
        ("tracks/ring.gttrack", b"gttrack\0\x01\0\0\0\x1b\0\0\0\0\0\0\0\0\0\0\0\x01\0\0\0"),
    ];
    for (rel, bytes) in cases {
        let toml = format!("id = \"disc-mod\"\nname = \"d\"\nversion = \"0.1.0\"\n{}", MOD_MANIFEST_BASE.replace("^1\"", "^1.8\""));
        let entries = [
            ZipInput { name: "mod.toml".to_string(), data: toml.into_bytes(), deflate: true },
            ZipInput { name: format!("{rel}.zst"), data: zstd::encode_all(bytes, 3).unwrap(), deflate: false },
        ];
        let out = h.root.join("disc.gtmod");
        write_zip_atomic(&out, &entries, &Limits::default()).unwrap();
        assert_rejected(&h, &alice, std::fs::read(&out).unwrap(), "E_SCAN_DISC").await;
    }
}

#[tokio::test]
async fn an_archive_bomb_is_rejected_without_storage() {
    let h = start_harness("upload-known").await;
    let alice = h.login("upload-known-code", "100", "alice").await;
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

#[tokio::test]
async fn a_car_id_stays_with_the_author_who_brought_it_and_a_brand_is_for_everybody() {
    let h = start_harness("upload-ids").await;
    let alice = h.login("ids-alice", "100", "alice").await;
    let bob = h.login("ids-bob", "200", "bob").await;
    let package = |id: &str, version: &str, table: &str, row: &str| {
        let patch = format!(
            r#"{{"format":"gt.content.v1","table":"{table}","ops":[{{"op":"upsert","row":"{row}","fields":{{"name":"X"}}}}]}}"#
        );
        make_package(&h.root, id, id, version, "", &[("patches/new.json", patch.as_bytes())])
    };
    let send = async |token: &str, path: &str, package: Vec<u8>| {
        http(&h.base, "POST", path, Some(token), Some(package), Some("application/octet-stream")).await
    };
    let code = |response: &HttpResponse| response.json()["error"]["code"].as_str().unwrap_or_default().to_string();

    assert_eq!(send(&alice, "/mods", package("alice-car", "1.0.0", "car", "falcon")).await.status, 201);
    // Many authors add cars of one new brand.
    assert_eq!(send(&alice, "/mods", package("alice-brand", "1.0.0", "maker", "acme_works")).await.status, 201);
    assert_eq!(send(&bob, "/mods", package("bob-brand", "1.0.0", "maker", "acme_works")).await.status, 201);
    // Waiting for review already counts, and the message names the mod.
    let taken = send(&bob, "/mods", package("bob-car", "1.0.0", "car", "falcon")).await;
    assert_eq!((taken.status, code(&taken)), (409, "car_id_taken".to_string()));
    let message = taken.json()["error"]["message"].as_str().unwrap().to_string();
    assert!(message.contains("alice-car") && message.contains("'falcon'"), "{message}");
    // Nor by an update of a mod that had another car.
    assert_eq!(send(&bob, "/mods", package("bob-car", "1.0.0", "car", "eagle")).await.status, 201);
    let taken = send(&bob, "/mods/bob-car/versions", package("bob-car", "1.1.0", "car", "falcon")).await;
    assert_eq!(code(&taken), "car_id_taken");
    // Its own author may use it again, and two mods that have one id from before keep being updated.
    assert_eq!(send(&alice, "/mods", package("alice-two", "1.0.0", "car", "falcon")).await.status, 201);
    let stored = rusqlite::Connection::open(&h.state.config.db_path).unwrap();
    stored.execute("UPDATE mod_versions SET scan_json = json_set(scan_json, '$.cars', json('[\"falcon\"]')) WHERE mod_id = 'bob-car'", []).unwrap();
    assert_eq!(send(&bob, "/mods/bob-car/versions", package("bob-car", "1.2.0", "car", "falcon")).await.status, 201);
    // A mod that was rejected holds nothing.
    let owner = h.state.db.upsert_user("42", "admin", true, 0).unwrap();
    assert_eq!(send(&alice, "/mods", package("alice-gone", "1.0.0", "car", "heron")).await.status, 201);
    h.state.db.review("alice-gone", "1.0.0", owner.id, true, "reject", "no", 0).unwrap();
    assert_eq!(send(&bob, "/mods", package("bob-heron", "1.0.0", "car", "heron")).await.status, 201);
}
