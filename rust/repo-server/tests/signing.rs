//! The owner's signatures, taking a whole mod down, and a database of an older server.

mod common;

use common::*;
use gtcore::approval::{Keys, SigningKey, approval_text};
use gtmod::admin::Client;
use repo_server::auth::sha256_hex;
use repo_server::db::Db;
use serde_json::{Value, json};

const REVIEWER: &str = "signing-reviewer";

fn owner_key() -> SigningKey {
    SigningKey::from_hex(&"11".repeat(32)).unwrap()
}

async fn start(name: &str) -> Harness {
    let keys = Keys::parse(&owner_key().public_hex()).unwrap();
    start_harness_with(name, |config| {
        config.owner_keys = keys;
        config.reviewer_token_sha256 = Some(sha256_hex(REVIEWER.as_bytes()));
    })
    .await
}

async fn publish(h: &Harness, token: &str, path: &str, id: &str, version: &str) -> u16 {
    let package = make_package(&h.root, id, id, version, "", &[("data.bin", b"\0data")]);
    http(&h.base, "POST", path, Some(token), Some(package), Some("application/octet-stream")).await.status
}

/// The owner's and the reviewer's client block; the server runs on this runtime.
async fn admin<T: Send + 'static>(h: &Harness, token: &str, work: impl FnOnce(Client) -> T + Send + 'static) -> T {
    let (base, token) = (h.base.clone(), token.to_string());
    tokio::task::spawn_blocking(move || work(Client::new(&base, &token).unwrap())).await.unwrap()
}

async fn page(h: &Harness, id: &str) -> Value {
    http(&h.base, "GET", &format!("/mods/{id}"), None, None, None).await.json()
}

#[tokio::test]
async fn only_the_owners_key_makes_a_signature() {
    let h = start("sign").await;
    let alice = h.login("s-alice", "100", "alice").await;
    let owner = h.login("s-admin", "42", "admin").await;
    assert_eq!(publish(&h, &alice, "/mods", "s-mod", "1.0.0").await, 201);

    // Another key: the server keeps nothing of it, and says so.
    let said = admin(&h, &owner, |client| {
        let stranger = SigningKey::from_hex(&"22".repeat(32)).unwrap();
        client.approve(&stranger, "s-mod", "1.0.0", "ok").unwrap_err()
    })
    .await;
    assert!(said.contains("NOT signed"), "{said}");
    assert_eq!(page(&h, "s-mod").await["versions"][0]["signature"], Value::Null);

    admin(&h, &owner, |client| client.approve(&owner_key(), "s-mod", "1.0.0", "ok").unwrap()).await;
    let version = page(&h, "s-mod").await["versions"][0].clone();
    let keys = Keys::parse(&owner_key().public_hex()).unwrap();
    let text = approval_text("s-mod", "1.0.0", version["sha256"].as_str().unwrap(), false);
    assert!(keys.verify(&text, version["signature"].as_str().unwrap()), "{version}");
    let known = http(&h.base, "GET", "/mods/s-mod/known", None, None, None).await.json();
    let list: Vec<gtcore::approval::Known> = serde_json::from_value(known["known"].clone()).unwrap();
    assert!(!list[0].files.is_empty() && keys.cover("s-mod", &list[0].files, &list));

    // The reviewer's token can neither sign nor see what waits to be signed.
    let body = json!({"signature": "00", "known": {"signature": "00", "files": []}}).to_string().into_bytes();
    let path = "/admin/mods/s-mod/1.0.0/signature";
    assert_eq!(http(&h.base, "POST", path, Some(REVIEWER), Some(body), Some("application/json")).await.status, 401);
    assert_eq!(http(&h.base, "GET", "/admin/live", Some(REVIEWER), None, None).await.status, 401);

    // Taken back and let through again by the model: the signature is gone with the owner's approval.
    admin(&h, &owner, |client| client.decide("s-mod", "1.0.0", "reject", "no").unwrap()).await;
    admin(&h, &owner, |client| client.decide("s-mod", "1.0.0", "approve", "yes").unwrap()).await;
    assert_eq!(page(&h, "s-mod").await["versions"][0]["signature"], Value::Null);
}

#[tokio::test]
async fn a_whole_mod_is_taken_down_and_given_back() {
    let h = start("takedown").await;
    let alice = h.login("t-alice", "100", "alice").await;
    let owner = h.login("t-admin", "42", "admin").await;
    for version in ["1.0.0", "2.0.0"] {
        let path = if version == "1.0.0" { "/mods" } else { "/mods/t-mod/versions" };
        assert_eq!(publish(&h, &alice, path, "t-mod", version).await, 201);
        h.approve("t-mod", version);
    }
    // One more that waits.
    let package = make_package(&h.root, "t3", "t-mod", "3.0.0", "permissions = [\"fs\"]\n", &[]);
    let path = "/mods/t-mod/versions";
    assert_eq!(http(&h.base, "POST", path, Some(&alice), Some(package), Some("application/octet-stream")).await.status, 201);

    let down = admin(&h, &owner, |client| client.takedown("t-mod", true, "stolen").unwrap()).await;
    assert_eq!(down["versions"], json!(["1.0.0", "2.0.0"]));
    let shown = page(&h, "t-mod").await;
    let pulled: Vec<bool> = shown["versions"].as_array().unwrap().iter().map(|v| v["pulled"] == true).collect();
    assert_eq!(pulled, [true, true], "{shown}");
    assert_eq!(http(&h.base, "GET", "/mods", None, None, None).await.json()["total"], 0);
    for path in ["/mods/t-mod/1.0.0/download", "/mods/t-mod/2.0.0/download", "/mods/t-mod/known"] {
        assert_eq!(http(&h.base, "GET", path, None, None, None).await.status, 404, "{path}");
    }
    assert_eq!(publish(&h, &alice, "/mods/t-mod/versions", "t-mod", "4.0.0").await, 409);
    let waiting = admin(&h, &owner, |client| client.decide("t-mod", "3.0.0", "approve", "ok").unwrap_err()).await;
    assert!(waiting.contains("mod_taken_down"), "{waiting}");
    assert!(admin(&h, &owner, |client| client.takedown("t-mod", true, "").is_err()).await, "needs a reason");

    admin(&h, &owner, |client| client.takedown("t-mod", false, "").unwrap()).await;
    assert_eq!(http(&h.base, "GET", "/mods/t-mod/2.0.0/download", None, None, None).await.status, 200);
    // The next update waits for him again, although nothing in it is new.
    assert_eq!(publish(&h, &alice, "/mods/t-mod/versions", "t-mod", "4.0.0").await, 201);
    let shown = page(&h, "t-mod").await;
    assert!(shown["versions"].as_array().unwrap().iter().all(|v| v["version"] != "4.0.0"), "{shown}");
}

#[test]
fn a_database_of_an_older_server_keeps_its_mods() {
    let root = temp_root("old-database");
    let path = root.join("repo.sqlite3");
    let path = path.to_str().unwrap();
    let db = Db::open(path).unwrap();
    db.conn()
        .execute_batch(
            "ALTER TABLE mod_versions DROP COLUMN signature;
             ALTER TABLE mod_versions DROP COLUMN known;
             ALTER TABLE mods DROP COLUMN takedown;
             ALTER TABLE users DROP COLUMN always_check;
             DROP TABLE mod_pages;
             DROP TABLE pictures;
             INSERT INTO users (github_id, login, created_at, updated_at) VALUES ('1', 'a', 0, 0);
             INSERT INTO mods (id, owner_id, name, author, latest_version, created_at, updated_at)
                 VALUES ('m', 1, 'M', 'a', '1.0.0', 0, 0);
             INSERT INTO mod_versions (mod_id, version, sha256, package_path, size, scan_json, created_at, review_state)
                 VALUES ('m', '1.0.0', 'x', '', 1, '{}', 0, 'approved');",
        )
        .unwrap();
    drop(db);
    let db = Db::open(path).unwrap();
    assert!(db.find_mod("m").unwrap().unwrap().takedown.is_none());
    assert!(db.find_version("m", "1.0.0").unwrap().unwrap().signature.is_none());
    let always_check: i64 = db.conn().query_row("SELECT always_check FROM users", [], |r| r.get(0)).unwrap();
    assert_eq!(always_check, 0);
    assert_eq!(repo_server::pages::live_page(&db, "m").unwrap_err().code, "page_not_found");
    let _ = std::fs::remove_dir_all(root);
}
