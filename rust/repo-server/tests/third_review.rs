//! The findings of the third security review of 2026-12-24.

mod common;

use std::io::{Read, Write};
use std::time::{Duration, Instant};

use axum::routing::post;
use axum::{Json, Router};
use common::*;
use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtmod::admin::{Client, Model};
use repo_server::auth::sha256_hex;
use serde_json::{Value, json};

const REVIEWER: &str = "reviewer-test-token";

async fn start(name: &str) -> Harness {
    start_harness_with(name, |config| config.reviewer_token_sha256 = Some(sha256_hex(REVIEWER.as_bytes()))).await
}

async fn publish(h: &Harness, token: &str, id: &str, version: &str, toml: &str, files: &[(&str, &[u8])]) -> Value {
    let package = make_package(&h.root, &format!("{id}-{version}"), id, version, toml, files);
    let first = h.state.db.find_mod(id).unwrap().is_none();
    let path = if first { "/mods".to_string() } else { format!("/mods/{id}/versions") };
    let reply = http(&h.base, "POST", &path, Some(token), Some(package), Some("application/octet-stream")).await;
    assert_eq!(reply.status, 201, "{}", String::from_utf8_lossy(&reply.body));
    reply.json()
}

async fn decide(h: &Harness, id: &str, version: &str, token: &str, decision: &str) -> u16 {
    let path = format!("/admin/mods/{id}/{version}/review");
    let body = json!({"decision": decision, "reason": "because"}).to_string().into_bytes();
    http(&h.base, "POST", &path, Some(token), Some(body), Some("application/json")).await.status
}

/// Bytes that do not compress.
fn noise(len: usize) -> Vec<u8> {
    let mut x = 0x2545_f491_4f6c_dd1du64;
    (0..len)
        .map(|_| {
            x ^= x << 13;
            x ^= x >> 7;
            x ^= x << 17;
            (x >> 24) as u8
        })
        .collect()
}

/// A whole upload on a connection of its own, its answer not read.
fn send(base: &str, token: &str, body: &[u8]) -> std::net::TcpStream {
    let mut stream = std::net::TcpStream::connect(base.strip_prefix("http://").unwrap()).unwrap();
    let head = format!(
        "POST /mods HTTP/1.1\r\nHost: x\r\nAuthorization: Bearer {token}\r\nContent-Length: {}\r\n\r\n",
        body.len()
    );
    stream.write_all(head.as_bytes()).unwrap();
    stream.write_all(body).unwrap();
    stream
}

async fn until(what: &str, mut done: impl FnMut() -> bool) {
    let end = Instant::now() + Duration::from_secs(20);
    while !done() {
        assert!(Instant::now() < end, "{what}");
        tokio::time::sleep(Duration::from_millis(5)).await;
    }
}

#[tokio::test]
async fn an_id_the_review_tool_cannot_ask_about_is_not_accepted() {
    let h = start("t-id").await;
    let alice = h.login("i-alice", "100", "alice").await;
    for id in ["a..b", "a.", "con", "nul.x"] {
        // Our own packer refuses such an id, so this package is made by hand.
        let toml = format!("id = \"{id}\"\nname = \"n\"\nversion = \"1.0.0\"\n{MOD_MANIFEST_BASE}");
        let file = h.root.join("odd.gtmod");
        let entry = ZipInput { name: "mod.toml".to_string(), data: toml.into_bytes(), deflate: true };
        write_zip_atomic(&file, &[entry], &Limits::default()).unwrap();
        let package = std::fs::read(file).unwrap();
        let reply = http(&h.base, "POST", "/mods", Some(&alice), Some(package), Some("application/octet-stream")).await;
        assert_eq!(reply.status, 422, "{id}");
    }
}

#[tokio::test]
async fn one_entry_that_cannot_be_reviewed_does_not_stop_the_run() {
    let h = start("t-run").await;
    let alice = h.login("r-alice", "100", "alice").await;
    for id in ["first-mod", "second-mod"] {
        let dir = make_mod_dir(&h.root, id, id, "1.0.0", "", &[]);
        std::fs::remove_dir_all(dir.join("scripts")).unwrap();
        std::fs::remove_dir_all(dir.join("build/adc/scripts")).unwrap();
        let file = h.root.join(format!("{id}.gtmod"));
        gtcore::package::pack_dir(&dir, &file).unwrap();
        let package = std::fs::read(file).unwrap();
        let reply = http(&h.base, "POST", "/mods", Some(&alice), Some(package), Some("application/octet-stream")).await;
        assert_eq!(reply.status, 201);
    }
    // A row from before the rule for ids was made stricter.
    h.state
        .db
        .conn()
        .execute_batch(
            "PRAGMA foreign_keys = OFF;
             UPDATE mods SET id = 'a..b' WHERE id = 'first-mod';
             UPDATE mod_versions SET mod_id = 'a..b' WHERE mod_id = 'first-mod';
             PRAGMA foreign_keys = ON;",
        )
        .unwrap();
    let verdict = json!({"choices": [{"message": {"content": r#"{"decision":"approve","reason":"fine"}"#}}]});
    let app = Router::new().route("/v1", post(move || async move { Json(verdict) }));
    let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await.unwrap();
    let url = format!("http://{}/v1", listener.local_addr().unwrap());
    tokio::spawn(async move { axum::serve(listener, app).await.unwrap() });
    let base = h.base.clone();
    let report = tokio::task::spawn_blocking(move || {
        Client::new(&base, REVIEWER).unwrap().review(&Model::new(&url, "m", "k").unwrap())
    })
    .await
    .unwrap()
    .unwrap();
    assert_eq!(report["reviewed"][0]["outcome"], "left_for_owner", "{report}");
    assert_eq!(h.state.db.find_version("second-mod", "1.0.0").unwrap().unwrap().review_state, "approved");
}

#[tokio::test]
async fn an_abandoned_upload_leaves_nothing_in_quarantine() {
    let h = start("t-abandon").await;
    let alice = h.login("a-alice", "100", "alice").await;
    let blob = noise(2 << 20);
    let names: Vec<String> = (0..8).map(|i| format!("assets/{i}.bin")).collect();
    let files: Vec<(&str, &[u8])> = names.iter().map(|n| (n.as_str(), blob.as_slice())).collect();
    let package = make_package(&h.root, "big", "big-mod", "1.0.0", "", &files);
    let whole = package.len() as u64;
    let sizes = || -> Vec<u64> {
        let dir = std::fs::read_dir(&h.state.config.quarantine_dir).unwrap();
        dir.flatten().filter_map(|e| e.metadata().ok()).map(|m| m.len()).collect()
    };
    let (base, token) = (h.base.clone(), alice.clone());
    let stream = tokio::task::spawn_blocking(move || send(&base, &token, &package)).await.unwrap();
    until("the upload never reached quarantine", || sizes().contains(&whole)).await;
    drop(stream);
    until("the abandoned upload is still in quarantine", || sizes().is_empty()).await;
    assert!(h.state.db.find_mod("big-mod").unwrap().is_none(), "it was given up before it was stored");
}

#[tokio::test]
async fn uploads_that_wait_for_a_scan_count_as_being_received() {
    let h = start_harness_with("t-waiting", |config| config.max_receiving_uploads = 1).await;
    let alice = h.login("w-alice", "100", "alice").await;
    let bob = h.login("w-bob", "101", "bob").await;
    let scans = h.state.config.max_concurrent_scans as u32;
    let busy = h.state.package_semaphore.clone().acquire_many_owned(scans).await.unwrap();
    let package = make_package(&h.root, "w", "w-mod", "1.0.0", "", &[]);
    let base = h.base.clone();
    let (mut waiting, second) = tokio::task::spawn_blocking(move || {
        let waiting = send(&base, &alice, &package);
        std::thread::sleep(Duration::from_millis(500));
        let mut second = send(&base, &bob, b"PK");
        second.set_read_timeout(Some(Duration::from_secs(5))).unwrap();
        let mut status = [0; 12];
        second.read_exact(&mut status).expect("an answer while the first upload waits");
        (waiting, String::from_utf8_lossy(&status).into_owned())
    })
    .await
    .unwrap();
    assert_eq!(second, "HTTP/1.1 503");
    drop(busy);
    let first = tokio::task::spawn_blocking(move || {
        let mut status = [0; 12];
        waiting.read_exact(&mut status).unwrap();
        String::from_utf8_lossy(&status).into_owned()
    });
    assert_eq!(first.await.unwrap(), "HTTP/1.1 201");
}

#[tokio::test]
async fn a_sign_in_without_a_challenge_does_not_start() {
    let h = start("t-pkce").await;
    let start = format!(
        "/auth/github/start?redirect_uri={}&state=client-state-123456",
        percent_encode("http://127.0.0.1:45678/cb")
    );
    assert_eq!(http(&h.base, "GET", &start, None, None, None).await.status, 400);
}

#[tokio::test]
async fn rejecting_a_waiting_version_recalls_the_unreviewed_ones_after_it() {
    let h = start("t-reject").await;
    let alice = h.login("j-alice", "100", "alice").await;
    publish(&h, &alice, "j-mod", "1.0.0", "", &[]).await;
    h.approve("j-mod", "1.0.0");
    assert_eq!(publish(&h, &alice, "j-mod", "2.0.0", "permissions = [\"net\"]\n", &[]).await["review_state"], "pending");
    assert_eq!(publish(&h, &alice, "j-mod", "3.0.0", "", &[]).await["review_state"], "approved");
    assert_eq!(decide(&h, "j-mod", "2.0.0", REVIEWER, "reject").await, 200);
    let state = |version: &str| {
        let row = h.state.db.find_version("j-mod", version).unwrap().unwrap();
        (row.review_state, row.pulled)
    };
    assert_eq!(state("1.0.0"), ("approved".to_string(), false));
    // Nobody ever had 2.0.0, so there is nothing to take back from players.
    assert_eq!(state("2.0.0"), ("rejected".to_string(), false));
    assert_eq!(state("3.0.0"), ("pending".to_string(), true));
}

#[tokio::test]
async fn an_update_with_a_file_nobody_could_read_waits() {
    let h = start("t-binary").await;
    let alice = h.login("n-alice", "100", "alice").await;
    let (old, new) = (b"\0picture one".as_slice(), b"\0picture two".as_slice());
    publish(&h, &alice, "n-mod", "1.0.0", "", &[("icon.png", old)]).await;
    h.approve("n-mod", "1.0.0");
    let text: &[(&str, &[u8])] = &[("icon.png", old), ("notes.txt", b"new words")];
    assert_eq!(publish(&h, &alice, "n-mod", "1.1.0", "", text).await["review_state"], "approved");
    assert_eq!(publish(&h, &alice, "n-mod", "1.2.0", "", &[("icon.png", new)]).await["review_state"], "pending");
    let module: &[(&str, &[u8])] = &[("icon.png", old), ("build/adc/scripts/main.adc", b"ADCH012\0other code")];
    assert_eq!(publish(&h, &alice, "n-mod", "1.3.0", "", module).await["review_state"], "pending");
    // A file the owner approved in one place is not approved in another.
    let moved: &[(&str, &[u8])] = &[("icon.png", old), ("GT.VOL/piece/x.img", old)];
    assert_eq!(publish(&h, &alice, "n-mod", "1.4.0", "", moved).await["review_state"], "pending");
    // Only his approval makes a file known.
    assert_eq!(decide(&h, "n-mod", "1.2.0", REVIEWER, "approve").await, 200);
    assert_eq!(publish(&h, &alice, "n-mod", "1.5.0", "", &[("icon.png", new)]).await["review_state"], "pending");
    h.approve("n-mod", "1.2.0");
    assert_eq!(publish(&h, &alice, "n-mod", "1.6.0", "", &[("icon.png", new)]).await["review_state"], "approved");
}
