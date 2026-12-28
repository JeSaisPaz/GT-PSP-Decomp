//! What the Workshop tells of a mod, worked out from the upload itself; the files it refuses; and uploads too large
//! for one request.

mod common;

use common::*;
use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtcore::scan::{E_SCAN_PICTURE, E_SCAN_SOUND, E_SCAN_TEXTS};
use repo_server::state::AppState;
use serde_json::json;

const KIND: Option<&str> = Some("application/octet-stream");

/// A compiled script calling `name`, as its symbol table holds it.
fn calls(name: &str) -> Vec<u8> {
    let mut adc = b"ADCH012\0\x01".to_vec();
    adc.push(name.len() as u8);
    adc.extend(name.as_bytes());
    adc
}

#[tokio::test]
async fn the_listing_says_what_the_server_found_not_what_the_package_claims() {
    let h = start_harness("areas").await;
    let alice = h.login("areas-code", "100", "alice").await;
    // Not packed by gtmod: its list of areas lies.
    let toml = format!("id = \"liar\"\nname = \"Liar\"\nversion = \"1.0.0\"\n{MOD_MANIFEST_BASE}");
    let lie = zstd::stream::encode_all(&br#"{"schema":"gt.areas.v1","areas":["menus"]}"#[..], 3).unwrap();
    let path = h.root.join("liar.gtmod");
    let entry = |name: &str, data: Vec<u8>| ZipInput { name: name.into(), data, deflate: false };
    write_zip_atomic(
        &path,
        &[
            entry("mod.toml", toml.into_bytes()),
            entry("adc/scripts/main.adc", calls("gtts:physics::setPhysics")),
            entry("areas.json.zst", lie),
        ],
        &Limits::default(),
    )
    .unwrap();
    let sent = http(&h.base, "POST", "/mods", Some(&alice), Some(std::fs::read(&path).unwrap()), KIND).await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
    h.approve("liar", "1.0.0");

    let physics = json!(["physics"]);
    assert_eq!(http(&h.base, "GET", "/mods", None, None, None).await.json()["mods"][0]["areas"], physics);
    let page = http(&h.base, "GET", "/mods/liar", None, None, None).await.json();
    assert_eq!((&page["mod_data"]["areas"], &page["versions"][0]["areas"]), (&physics, &physics));

    // A package stored before the scan made the list gets it when the server starts.
    let db = rusqlite::Connection::open(&h.state.config.db_path).unwrap();
    db.execute("UPDATE mod_versions SET scan_json = json_remove(scan_json, '$.areas', '$.areas_rules')", []).unwrap();
    assert!(http(&h.base, "GET", "/mods", None, None, None).await.json()["mods"][0].get("areas").is_none());
    let config = h.state.config.clone();
    tokio::task::spawn_blocking(move || AppState::new(config).map(drop)).await.unwrap().unwrap();
    assert_eq!(http(&h.base, "GET", "/mods", None, None, None).await.json()["mods"][0]["areas"], physics);
}

#[tokio::test]
async fn damaged_and_disguised_files_are_refused() {
    let h = start_harness("kinds").await;
    let alice = h.login("kinds-code", "100", "alice").await;
    let tone = include_bytes!("../../../runtime/mod/tests/data/tone440.ogg");
    let cases: [(&str, &[u8], &str); 5] = [
        ("texts/en.json", b"{\"a\": 1}", E_SCAN_TEXTS),
        ("texts/readme.txt", b"hello", E_SCAN_TEXTS),
        ("sounds/a.ogg", &tone[..tone.len() - 7], E_SCAN_SOUND),
        ("Sounds/a.wav", b"MZ\0\0 not a sound", E_SCAN_SOUND),
        ("pictures/a.png", b"\xff\xd8\xff\xe0 a JPEG", E_SCAN_PICTURE),
    ];
    for (number, (file, bytes, code)) in cases.into_iter().enumerate() {
        let pkg = make_package(&h.root, &format!("k{number}"), &format!("kind-{number}"), "1.0.0", "", &[(file, bytes)]);
        let sent = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), KIND).await;
        assert_eq!(sent.status, 422, "{file}: {}", String::from_utf8_lossy(&sent.body));
        let found = sent.json()["scan"]["violations"].to_string();
        assert!(found.contains(code), "{file}: {found}");
    }
    let good = [("texts/en.json", &b"{\"a\": \"b\"}"[..]), ("sounds/a.ogg", &tone[..])];
    let pkg = make_package(&h.root, "good", "good", "1.0.0", "", &good);
    let sent = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), KIND).await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
}

/// One part of an upload, as the launcher sends it.
async fn part(base: &str, path: &str, token: &str, bytes: &[u8], offset: usize, total: usize) -> (u16, Vec<u8>) {
    let (url, token, bytes) = (format!("{base}{path}"), format!("Bearer {token}"), bytes.to_vec());
    tokio::task::spawn_blocking(move || {
        let agent: ureq::Agent = ureq::Agent::config_builder().http_status_as_error(false).build().into();
        let mut answer = agent
            .post(&url)
            .header("authorization", token)
            .header("x-upload-offset", offset.to_string())
            .header("x-upload-total", total.to_string())
            .send(&bytes[..])
            .unwrap();
        (answer.status().as_u16(), answer.body_mut().read_to_vec().unwrap())
    })
    .await
    .unwrap()
}

#[tokio::test]
async fn a_package_in_parts_is_put_together_and_checked_like_any_other() {
    let h = start_harness_with("parts", |config| {
        config.max_upload_bytes = 64 * 1024;
        config.upload_rate_limit = 3;
    })
    .await;
    let alice = h.login("parts-code", "100", "alice").await;
    let pkg = make_package(&h.root, "parts", "parts", "1.0.0", "", &[("notes.txt", b"hello")]);
    let (all, cut) = (pkg.len(), pkg.len() / 3);

    let (status, body) = part(&h.base, "/mods", &alice, &pkg[..cut], 0, all).await;
    assert_eq!(status, 202, "{}", String::from_utf8_lossy(&body));
    assert_eq!(serde_json::from_slice::<serde_json::Value>(&body).unwrap()["received"], cut);
    assert_eq!(count_stored_packages(&h.root), 0);
    // Out of order: refused, and what is there stays.
    let (status, body) = part(&h.base, "/mods", &alice, &pkg[2 * cut..], 2 * cut, all).await;
    assert_eq!(status, 409, "{}", String::from_utf8_lossy(&body));
    // The parts after the first do not count against the hourly limit of three.
    assert_eq!(part(&h.base, "/mods", &alice, &pkg[cut..2 * cut], cut, all).await.0, 202);
    let (status, body) = part(&h.base, "/mods", &alice, &pkg[2 * cut..], 2 * cut, all).await;
    assert_eq!(status, 201, "{}", String::from_utf8_lossy(&body));
    h.approve("parts", "1.0.0");
    let back = http(&h.base, "GET", "/mods/parts/1.0.0/download", None, None, None).await;
    assert_eq!(back.body, pkg);

    // A whole that would be too large is refused at its first part, and one that grows past what it said.
    assert_eq!(part(&h.base, "/mods", &alice, &pkg[..cut], 0, 64 * 1024 + 1).await.0, 413);
    assert_eq!(part(&h.base, "/mods", &alice, &pkg[..cut], 0, cut - 1).await.0, 413);
}
