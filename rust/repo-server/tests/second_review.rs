//! The findings of the second security review of 2026-12-24.

mod common;

use std::io::{Read, Write};
use std::sync::Arc;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::time::{Duration, Instant};

use axum::extract::State;
use axum::routing::post;
use axum::{Json, Router};
use common::*;
use gtmod::admin::{Client, Model};
use repo_server::auth::sha256_hex;
use repo_server::state::AppState;
use serde_json::{Value, json};

const REVIEWER: &str = "reviewer-test-token";

async fn start(name: &str) -> Harness {
    start_harness_with(name, |config| config.reviewer_token_sha256 = Some(sha256_hex(REVIEWER.as_bytes()))).await
}

async fn publish(h: &Harness, token: &str, id: &str, version: &str) -> Value {
    let package = make_package(&h.root, &format!("{id}-{version}"), id, version, "", &[]);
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

async fn counting_model(State(calls): State<Arc<AtomicUsize>>) -> Json<Value> {
    calls.fetch_add(1, Ordering::SeqCst);
    Json(json!({"choices": [{"message": {"content": "I am not sure."}}]}))
}

#[tokio::test]
async fn each_version_goes_to_the_model_once() {
    let h = start("s-once").await;
    let alice = h.login("o-alice", "100", "alice").await;
    let dir = make_mod_dir(&h.root, "once", "once-mod", "1.0.0", "", &[]);
    std::fs::remove_dir_all(dir.join("scripts")).unwrap();
    std::fs::remove_dir_all(dir.join("build/adc/scripts")).unwrap();
    let file = h.root.join("once.gtmod");
    gtcore::package::pack_dir(&dir, &file).unwrap();
    let package = std::fs::read(file).unwrap();
    let reply = http(&h.base, "POST", "/mods", Some(&alice), Some(package), Some("application/octet-stream")).await;
    assert_eq!(reply.status, 201);

    let calls = Arc::new(AtomicUsize::new(0));
    let app = Router::new().route("/v1", post(counting_model)).with_state(calls.clone());
    let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await.unwrap();
    let url = format!("http://{}/v1", listener.local_addr().unwrap());
    tokio::spawn(async move { axum::serve(listener, app).await.unwrap() });
    let base = h.base.clone();
    tokio::task::spawn_blocking(move || {
        let client = Client::new(&base, REVIEWER).unwrap();
        // A model that cannot be reached leaves the version to be asked about again.
        let unreachable = Model::new("http://127.0.0.1:1/v1", "m", "k").unwrap();
        let _ = client.review(&unreachable);
        let model = Model::new(&url, "m", "k").unwrap();
        client.review(&model).unwrap();
        client.review(&model).unwrap();
    })
    .await
    .unwrap();
    assert_eq!(calls.load(Ordering::SeqCst), 1);
}

#[tokio::test]
async fn updates_go_live_unseen_only_once_the_owner_approved_a_version() {
    let h = start("s-owner").await;
    let alice = h.login("w-alice", "100", "alice").await;
    let admin = h.login("w-admin", "42", "admin").await;
    publish(&h, &alice, "w-mod", "1.0.0").await;
    assert_eq!(decide(&h, "w-mod", "1.0.0", REVIEWER, "approve").await, 200);
    assert_eq!(publish(&h, &alice, "w-mod", "1.1.0").await["review_state"], "pending");
    assert_eq!(decide(&h, "w-mod", "1.1.0", &admin, "approve").await, 200);
    assert_eq!(publish(&h, &alice, "w-mod", "1.2.0").await["review_state"], "approved");
}

#[tokio::test]
async fn a_pull_recalls_what_only_the_model_approved_after_it() {
    let h = start("s-recall").await;
    let alice = h.login("c-alice", "100", "alice").await;
    let admin = h.login("c-admin", "42", "admin").await;
    publish(&h, &alice, "c-mod", "1.0.0").await;
    h.approve("c-mod", "1.0.0");
    publish(&h, &alice, "c-mod", "2.0.0").await;
    let pull = |version: &str| format!("/admin/mods/c-mod/{version}/pull");
    let body = json!({"pulled": true}).to_string().into_bytes();
    // After a first pull, 3.0.0 waits and only the model looks at it.
    let reply = http(&h.base, "POST", &pull("2.0.0"), Some(&admin), Some(body.clone()), Some("application/json")).await;
    assert_eq!(reply.status, 200);
    assert_eq!(publish(&h, &alice, "c-mod", "3.0.0").await["review_state"], "pending");
    assert_eq!(decide(&h, "c-mod", "3.0.0", REVIEWER, "approve").await, 200);
    let reply = http(&h.base, "POST", &pull("1.0.0"), Some(&admin), Some(body), Some("application/json")).await;
    assert_eq!(reply.status, 200);
    let third = h.state.db.find_version("c-mod", "3.0.0").unwrap().unwrap();
    assert_eq!((third.review_state.as_str(), third.pulled), ("pending", true));
}

/// Headers of an upload and the first bytes of its body; the rest never comes.
fn slow_upload(base: &str, token: &str) -> std::net::TcpStream {
    let mut stream = std::net::TcpStream::connect(base.strip_prefix("http://").unwrap()).unwrap();
    let request = format!(
        "POST /mods HTTP/1.1\r\nHost: x\r\nAuthorization: Bearer {token}\r\nContent-Length: 100000\r\n\r\nPK"
    );
    stream.write_all(request.as_bytes()).unwrap();
    stream
}

#[tokio::test]
async fn slow_uploads_do_not_hold_the_scan_slots() {
    let h = start("s-slow").await;
    let alice = h.login("u-alice", "100", "alice").await;
    let bob = h.login("u-bob", "101", "bob").await;
    let carol = h.login("u-carol", "102", "carol").await;
    let _open = [slow_upload(&h.base, &bob), slow_upload(&h.base, &carol)];
    tokio::time::sleep(Duration::from_millis(500)).await;
    publish(&h, &alice, "u-mod", "1.0.0").await;
}

#[tokio::test]
async fn an_upload_slower_than_the_minimum_rate_is_cut_off() {
    let h = start("s-rate").await;
    let alice = h.login("t-alice", "100", "alice").await;
    let base = h.base.clone();
    let (status, took) = tokio::task::spawn_blocking(move || {
        let start = Instant::now();
        let mut stream = slow_upload(&base, &alice);
        stream.set_read_timeout(Some(Duration::from_secs(20))).unwrap();
        let mut status = [0; 12];
        stream.read_exact(&mut status).expect("an answer to the stalled upload");
        (String::from_utf8_lossy(&status).into_owned(), start.elapsed())
    })
    .await
    .unwrap();
    assert_eq!(status, "HTTP/1.1 408", "after {took:?}");
}

#[tokio::test]
async fn a_start_without_the_database_keeps_the_packages() {
    let h = start("s-lost").await;
    let alice = h.login("d-alice", "100", "alice").await;
    publish(&h, &alice, "d-mod", "1.0.0").await;
    let mut config = h.state.config.clone();
    config.db_path = h.root.join("gone.sqlite3").to_string_lossy().into_owned();
    assert!(AppState::new(config).is_err());
    assert_eq!(count_stored_packages(&h.root), 1);
}

/// `sqlite3` as far as `backup.sh` uses it.
const SQLITE3: &str = r#"#!/usr/bin/env python3
import sqlite3, sys
db, command = sys.argv[1], sys.argv[2]
source = sqlite3.connect(db)
if command.startswith(".backup "):
    target = sqlite3.connect(command.split("'")[1])
    source.backup(target)
else:
    for row in source.execute(command):
        print("|".join(str(v) for v in row))
"#;

/// Runs `backup.sh` on the server's data, into `backups` beside it.
fn run_backup(root: &std::path::Path) -> std::process::Output {
    use std::os::unix::fs::PermissionsExt;
    let shim = root.join("bin/sqlite3");
    std::fs::create_dir_all(shim.parent().unwrap()).unwrap();
    std::fs::write(&shim, SQLITE3).unwrap();
    std::fs::set_permissions(&shim, std::fs::Permissions::from_mode(0o755)).unwrap();
    let out = root.join("backups");
    std::fs::create_dir_all(&out).unwrap();
    std::process::Command::new("sh")
        .arg(concat!(env!("CARGO_MANIFEST_DIR"), "/deploy/backup.sh"))
        .env("PATH", format!("{}:{}", shim.parent().unwrap().display(), std::env::var("PATH").unwrap()))
        .env("GT_DATA", root)
        .env("GT_BACKUP_DIR", &out)
        .output()
        .unwrap()
}

#[tokio::test]
async fn the_backup_has_every_small_package_and_no_large_one() {
    let h = start("s-backup-large").await;
    let alice = h.login("bl-alice", "100", "alice").await;
    for (id, len) in [("small-mod", None), ("full-mod", Some(256 << 20)), ("track-mod", Some((256 << 20) + 1))] {
        publish(&h, &alice, id, "1.0.0").await;
        let stored = h.root.join(format!("storage/mods/{id}/1.0.0.gtmod"));
        if let Some(len) = len {
            std::fs::File::options().write(true).open(stored).unwrap().set_len(len).unwrap();
        }
    }
    let ran = run_backup(&h.root);
    assert!(ran.status.success(), "{}", String::from_utf8_lossy(&ran.stderr));
    let copied = |id: &str| h.root.join(format!("backups/mods/{id}/1.0.0.gtmod")).metadata().map(|m| m.len()).ok();
    assert!(copied("small-mod").is_some());
    assert_eq!((copied("full-mod"), copied("track-mod")), (Some(256 << 20), None));
    // The database names it all the same.
    let snapshots = std::fs::read_dir(h.root.join("backups")).unwrap().flatten();
    assert!(snapshots.into_iter().any(|e| e.file_name().to_string_lossy().ends_with(".tar.gz")));
    std::fs::remove_dir_all(&h.root).unwrap();
}

#[tokio::test]
async fn the_backup_forgets_purged_packages() {
    use std::os::unix::fs::PermissionsExt;
    let h = start("s-backup").await;
    let alice = h.login("b-alice", "100", "alice").await;
    publish(&h, &alice, "keep-mod", "1.0.0").await;
    publish(&h, &alice, "gone-mod", "1.0.0").await;
    let (out, data) = (h.root.join("backups"), h.root.clone());
    let run = || run_backup(&h.root);
    let backup = || assert!(run().status.success());
    // A picture of a page and one of a post, and one of each that the database does not know.
    for file in ["pages/keep-mod/a.png", "posts/1.jpg", "pages/keep-mod/b.png", "posts/2.jpg"] {
        let file = data.join("storage").join(file);
        std::fs::create_dir_all(file.parent().unwrap()).unwrap();
        std::fs::write(file, "picture").unwrap();
    }
    let sql = "INSERT INTO pictures SELECT value, 1, 7, 0 FROM json_each('[\"pages/keep-mod/a.png\", \"posts/1.jpg\"]')";
    h.state.db.conn().execute(sql, []).unwrap();
    backup();
    let copied = |file: &str| out.join(file).exists();
    assert!(copied("pages/keep-mod/a.png") && copied("posts/1.jpg"));
    assert!(!copied("pages/keep-mod/b.png") && !copied("posts/2.jpg"));
    let copy = |id: &str| out.join(format!("mods/{id}/1.0.0.gtmod"));
    assert!(copy("keep-mod").exists() && copy("gone-mod").exists());
    // A copy that broke off is newer than its source, and shorter.
    let whole = std::fs::read(copy("keep-mod")).unwrap();
    std::fs::write(copy("keep-mod"), &whole[..100]).unwrap();
    assert_eq!(decide(&h, "gone-mod", "1.0.0", REVIEWER, "reject").await, 200);
    h.state.sweep(h.state.now() + h.state.config.rejected_keep_secs + 1);
    backup();
    assert!(std::fs::read(copy("keep-mod")).unwrap() == whole);
    assert!(!copy("gone-mod").exists());
    // A copy that cannot be made is no backup.
    std::fs::remove_file(copy("keep-mod")).unwrap();
    let source = data.join("storage/mods/keep-mod/1.0.0.gtmod");
    std::fs::set_permissions(source, std::fs::Permissions::from_mode(0o000)).unwrap();
    assert!(!run().status.success());
}
