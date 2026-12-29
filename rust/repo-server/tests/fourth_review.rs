//! The findings of the fourth security review, of 2026-12-25.

mod common;

use std::io::{BufRead, BufReader, Read, Write};
use std::net::TcpStream;
use std::process::{Child, Command, Stdio};
use std::time::Duration;

use common::*;
use repo_server::auth::sha256_hex;
use serde_json::{Value, json};

const REVIEWER: &str = "reviewer-test-token";
/// What the launcher reads of a mod's page or the list (`rust/launcher/src/source.rs`).
const LAUNCHER_LIMIT: usize = 1024 * 1024;

async fn start(name: &str) -> Harness {
    start_harness_with(name, |config| config.reviewer_token_sha256 = Some(sha256_hex(REVIEWER.as_bytes()))).await
}

async fn upload(h: &Harness, token: &str, id: &str, version: &str, toml: &str, files: &[(&str, &[u8])]) -> HttpResponse {
    let package = make_package(&h.root, &format!("{id}-{version}"), id, version, toml, files);
    let first = h.state.db.find_mod(id).unwrap().is_none();
    let path = if first { "/mods".to_string() } else { format!("/mods/{id}/versions") };
    http(&h.base, "POST", &path, Some(token), Some(package), Some("application/octet-stream")).await
}

async fn publish(h: &Harness, token: &str, id: &str, version: &str, toml: &str, files: &[(&str, &[u8])]) -> Value {
    let reply = upload(h, token, id, version, toml, files).await;
    assert_eq!(reply.status, 201, "{}", String::from_utf8_lossy(&reply.body));
    reply.json()
}

async fn post(h: &Harness, path: &str, token: Option<&str>, body: Value) -> u16 {
    http(&h.base, "POST", path, token, Some(body.to_string().into_bytes()), Some("application/json")).await.status
}

async fn decide(h: &Harness, id: &str, version: &str, token: &str, decision: &str) -> u16 {
    let path = format!("/admin/mods/{id}/{version}/review");
    post(h, &path, Some(token), json!({"decision": decision, "reason": "because"})).await
}

fn state(h: &Harness, id: &str, version: &str) -> (String, bool) {
    let row = h.state.db.find_version(id, version).unwrap().unwrap();
    (row.review_state, row.pulled)
}

#[tokio::test]
async fn an_update_that_changes_what_the_game_reads_waits() {
    let h = start("f-data").await;
    let alice = h.login("d-alice", "100", "alice").await;
    let patch = |price: u32| {
        format!(r#"{{"format":"gt.specdb.row.v1","table":"GENERIC_CAR","ops":[{{"op":"upsert","row":1,"fields":{{"price":{price}}}}}]}}"#)
            .into_bytes()
    };
    let (one, two) = (patch(1), patch(2));
    publish(&h, &alice, "d-mod", "1.0.0", "", &[("patches/a.json", &one)]).await;
    h.approve("d-mod", "1.0.0");
    let same: &[(&str, &[u8])] = &[("patches/a.json", &one), ("notes.txt", b"new words")];
    assert_eq!(publish(&h, &alice, "d-mod", "1.1.0", "", same).await["review_state"], "approved");
    let changed: [(&str, &[u8]); 4] = [
        ("patches/a.json", &two),
        ("build/patches/patches.json", &one),
        ("GT.VOL/textdata/gt5m/carlist.xml", b"<list/>"),
        ("PSP_GAME/USRDIR/x.txt", b"text"),
    ];
    for (index, file) in changed.into_iter().enumerate() {
        let version = format!("1.2.{index}");
        assert_eq!(publish(&h, &alice, "d-mod", &version, "", &[file]).await["review_state"], "pending", "{}", file.0);
        h.state.db.conn().execute("DELETE FROM mod_versions WHERE version = ?1", [&version]).unwrap();
    }
    assert_eq!(upload(&h, &alice, "d-mod", "1.3.0", "", &[("patches/a.json", b"broken")]).await.status, 422);
}

#[tokio::test]
async fn the_pages_of_the_longest_mods_stay_under_the_launchers_limit() {
    let h = start("f-pages").await;
    let alice = h.login("p-alice", "100", "alice").await;
    // The most a mod may say, in characters of four bytes.
    let (name, text) = ("\u{1f697}".repeat(100), "\u{1f697}".repeat(4000));
    publish(&h, &alice, "p-mod", "1.0.0", &format!("description = \"{text}\"\n"), &[]).await;
    h.approve("p-mod", "1.0.0");
    // 198 more versions with the longest numbers.
    h.state
        .db
        .conn()
        .execute_batch(&format!(
            "WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i + 1 FROM n WHERE i < 198)
             INSERT INTO mod_versions (mod_id, version, sha256, package_path, size, scan_json, created_at, review_state)
             SELECT mod_id, printf('1.0.1-%058d', i), sha256, 'x' || i, 1000000, scan_json, created_at, 'approved'
             FROM mod_versions, n WHERE version = '1.0.0';
             UPDATE mods SET name = '{name}', author = '{name}';
             UPDATE mod_versions SET signature = hex(zeroblob(64));"
        ))
        .unwrap();
    assert_eq!(publish(&h, &alice, "p-mod", "2.0.0", &format!("description = \"{text}\"\n"), &[]).await["review_state"], "approved");
    // The page does not read the scan reports: these could not be read as text.
    h.state.db.conn().execute("UPDATE mod_versions SET scan_json = x'00'", []).unwrap();
    let page = http(&h.base, "GET", "/mods/p-mod", None, None, None).await;
    assert_eq!(page.json()["versions"].as_array().unwrap().len(), 200);
    assert!(page.body.len() < LAUNCHER_LIMIT, "{} bytes", page.body.len());
    let full = upload(&h, &alice, "p-mod", "2.0.1", "", &[]).await;
    assert_eq!((full.status, full.json()["error"]["code"].clone()), (409, json!("too_many_versions")));

    h.state
        .db
        .conn()
        .execute_batch(&format!(
            "WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i + 1 FROM n WHERE i < 40)
             INSERT INTO mods (id, owner_id, name, summary, author, latest_version, status, unsafe, enhancement, permissions, created_at, updated_at, takedown)
             SELECT 'p-mod-' || i, owner_id, name, '{text}', author, latest_version, status, unsafe, enhancement, permissions, created_at, updated_at, takedown
             FROM mods, n WHERE id = 'p-mod';
             INSERT INTO mod_versions (mod_id, version, sha256, package_path, size, scan_json, created_at, review_state)
             SELECT m.id, '1.0.0', '', m.id, 1, '{{}}', 0, 'approved' FROM mods m WHERE m.id != 'p-mod';"
        ))
        .unwrap();
    let list = http(&h.base, "GET", "/mods?page=1", None, None, None).await;
    assert_eq!(list.json()["mods"].as_array().unwrap().len(), 20);
    assert!(list.body.len() < LAUNCHER_LIMIT, "{} bytes", list.body.len());
}

#[tokio::test]
async fn a_live_version_put_back_into_review_leaves_the_players_at_once() {
    let h = start("f-reopen").await;
    let alice = h.login("o-alice", "100", "alice").await;
    let admin = h.login("o-admin", "42", "admin").await;
    for (id, second) in [("o-own", &admin), ("o-rev", &REVIEWER.to_string())] {
        publish(&h, &alice, id, "1.0.0", "", &[]).await;
        h.approve(id, "1.0.0");
        assert_eq!(publish(&h, &alice, id, "2.0.0", "", &[]).await["review_state"], "approved");
        assert_eq!(decide(&h, id, "1.0.0", &admin, "pending").await, 200);
        assert_eq!(state(&h, id, "1.0.0"), ("pending".to_string(), true), "{id}");
        assert_eq!(state(&h, id, "2.0.0"), ("pending".to_string(), true), "nobody reviewed it");
        // Whoever takes the second step, players keep hearing that it is pulled.
        decide(&h, id, "1.0.0", second, "reject").await;
        let page = http(&h.base, "GET", &format!("/mods/{id}"), None, None, None).await.json();
        let pulled = page["versions"].as_array().unwrap().iter().any(|v| v["version"] == "1.0.0" && v["pulled"] == true);
        assert!(pulled, "{page}");
        assert_eq!(decide(&h, id, "1.0.0", &admin, "approve").await, 200);
        assert_eq!(state(&h, id, "1.0.0"), ("approved".to_string(), false));
    }
}

#[tokio::test]
async fn a_ban_deletes_what_the_account_has_waiting() {
    let h = start("f-ban").await;
    let alice = h.login("b-alice", "100", "alice").await;
    let bob = h.login("b-bob", "101", "bob").await;
    let admin = h.login("b-admin", "42", "admin").await;
    publish(&h, &alice, "b-live", "1.0.0", "", &[]).await;
    h.approve("b-live", "1.0.0");
    publish(&h, &alice, "b-wait", "1.0.0", "", &[]).await;
    publish(&h, &bob, "b-other", "1.0.0", "", &[]).await;
    let owner = h.state.db.find_mod("b-wait").unwrap().unwrap().owner_id;
    assert_eq!(post(&h, &format!("/admin/users/{owner}/ban"), Some(&admin), json!({"banned": true})).await, 200);
    assert_eq!(count_stored_packages(&h.root), 2);
    assert!(h.state.db.find_mod("b-wait").unwrap().is_none());
    assert_eq!(state(&h, "b-live", "1.0.0"), ("approved".to_string(), false));
    assert_eq!(state(&h, "b-other", "1.0.0"), ("pending".to_string(), false));

    // A ban in the middle of an upload counts too.
    let package = make_package(&h.root, "late", "b-late", "1.0.0", "", &[]);
    let head = format!("POST /mods HTTP/1.1\r\nHost: x\r\nAuthorization: Bearer {bob}\r\nContent-Length: {}\r\n\r\n", package.len());
    let mut stream = TcpStream::connect(h.base.strip_prefix("http://").unwrap()).unwrap();
    stream.write_all(head.as_bytes()).unwrap();
    stream.write_all(&package[..100]).unwrap();
    tokio::time::sleep(Duration::from_millis(300)).await;
    let owner = h.state.db.find_mod("b-other").unwrap().unwrap().owner_id;
    assert_eq!(post(&h, &format!("/admin/users/{owner}/ban"), Some(&admin), json!({"banned": true})).await, 200);
    let status = tokio::task::spawn_blocking(move || {
        stream.write_all(&package[100..]).unwrap();
        let mut status = [0; 12];
        stream.read_exact(&mut status).unwrap();
        String::from_utf8_lossy(&status).into_owned()
    });
    assert_eq!(status.await.unwrap(), "HTTP/1.1 403");
    assert_eq!(count_stored_packages(&h.root), 1);
}

#[tokio::test]
async fn anonymous_reports_cannot_fill_the_disk() {
    let h = start("f-reports").await;
    let alice = h.login("r-alice", "100", "alice").await;
    publish(&h, &alice, "r-mod", "1.0.0", "", &[]).await;
    h.approve("r-mod", "1.0.0");
    h.state
        .db
        .conn()
        .execute_batch(
            "INSERT INTO reports (mod_id, version, reporter_key, reason, created_at) VALUES ('r-mod', '1.0.0', 'user:9', 'x', 0);
             WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i + 1 FROM n WHERE i < 2000)
             INSERT INTO reports (mod_id, version, reporter_key, reason, created_at) SELECT 'r-mod', '1.0.0', 'ip:' || i, 'x', 0 FROM n;",
        )
        .unwrap();
    // Reporting still needs no sign-in.
    assert_eq!(post(&h, "/mods/r-mod/1.0.0/report", None, json!({"reason": "new"})).await, 201);
    let count = |filter: &str| -> i64 {
        h.state.db.conn().query_row(&format!("SELECT COUNT(*) FROM reports WHERE {filter}"), [], |r| r.get(0)).unwrap()
    };
    assert_eq!(count("reporter_key LIKE 'ip:%'"), 2000);
    assert_eq!((count("reason = 'new'"), count("reporter_key = 'ip:1'"), count("reporter_key = 'user:9'")), (1, 0, 1));
}

#[tokio::test]
async fn a_flood_of_reports_leaves_those_about_other_mods() {
    let h = start("f-flood").await;
    let alice = h.login("l-alice", "100", "alice").await;
    publish(&h, &alice, "l-mod", "1.0.0", "", &[]).await;
    h.approve("l-mod", "1.0.0");
    h.state
        .db
        .conn()
        .execute_batch(
            "INSERT INTO reports (mod_id, version, reporter_key, reason, created_at) VALUES ('quiet', '1.0.0', 'ip:real', 'virus', 0);
             WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i + 1 FROM n WHERE i < 1999)
             INSERT INTO reports (mod_id, version, reporter_key, reason, created_at) SELECT 'loud' || (i % 2), '1.0.0', 'ip:' || i, 'x', 0 FROM n;",
        )
        .unwrap();
    for reason in ["one", "two", "three"] {
        assert_eq!(post(&h, "/mods/l-mod/1.0.0/report", None, json!({"reason": reason})).await, 201);
    }
    let count = |filter: &str| -> i64 {
        h.state.db.conn().query_row(&format!("SELECT COUNT(*) FROM reports WHERE {filter}"), [], |r| r.get(0)).unwrap()
    };
    assert_eq!((count("1"), count("mod_id = 'quiet'"), count("mod_id = 'l-mod'")), (2000, 1, 3));
}

#[tokio::test]
async fn only_an_approved_version_is_given_back() {
    let h = start("f-unpull").await;
    let alice = h.login("g-alice", "100", "alice").await;
    let admin = h.login("g-admin", "42", "admin").await;
    publish(&h, &alice, "g-mod", "1.0.0", "", &[]).await;
    h.approve("g-mod", "1.0.0");
    let pull = |pulled: bool| json!({"pulled": pulled});
    let path = "/admin/mods/g-mod/1.0.0/pull";
    for decision in ["pending", "reject"] {
        assert_eq!(decide(&h, "g-mod", "1.0.0", &admin, decision).await, 200);
        assert_eq!(post(&h, path, Some(&admin), pull(false)).await, 409, "{decision}");
        assert!(state(&h, "g-mod", "1.0.0").1, "players must keep hearing that it is pulled");
    }
    h.approve("g-mod", "1.0.0");
    assert_eq!(post(&h, path, Some(&admin), pull(true)).await, 200);
    assert_eq!(post(&h, path, Some(&admin), pull(false)).await, 200);
    assert_eq!(state(&h, "g-mod", "1.0.0"), ("approved".to_string(), false));
}

#[tokio::test]
async fn after_a_version_was_put_back_into_review_the_next_update_waits() {
    let h = start("f-trust").await;
    let alice = h.login("t-alice", "100", "alice").await;
    let admin = h.login("t-admin", "42", "admin").await;
    for version in ["1.0.0", "2.0.0"] {
        publish(&h, &alice, "t-mod", version, "", &[]).await;
        h.approve("t-mod", version);
    }
    assert_eq!(decide(&h, "t-mod", "2.0.0", &admin, "pending").await, 200);
    assert_eq!(state(&h, "t-mod", "1.0.0"), ("approved".to_string(), false));
    assert_eq!(publish(&h, &alice, "t-mod", "3.0.0", "", &[]).await["review_state"], "pending");
}

/// The program itself on the harness's files, giving up stalled connections after a second.
struct Server(Child, String);

impl Server {
    fn spawn(h: &Harness) -> Self {
        let mut child = Command::new(env!("CARGO_BIN_EXE_repo-server"))
            .env("GT_BIND", "127.0.0.1:0")
            .env("GT_DB_PATH", &h.state.config.db_path)
            .env("GT_STORAGE_DIR", &h.state.config.storage_dir)
            .env("GT_GITHUB_CLIENT_ID", "x")
            .env("GT_GITHUB_CLIENT_SECRET", "y")
            .env("GT_STALL_SECS", "1")
            .stderr(Stdio::piped())
            .spawn()
            .unwrap();
        let mut line = String::new();
        BufReader::new(child.stderr.take().unwrap()).read_line(&mut line).unwrap();
        let address = line.trim().rsplit(' ').next().unwrap().to_string();
        Self(child, address)
    }

    /// Sends `request` and nothing more; what comes back once `wait` is over, until the end.
    fn answer(&self, request: &str, wait: Duration) -> std::io::Result<usize> {
        let mut stream = TcpStream::connect(&self.1).unwrap();
        stream.set_read_timeout(Some(Duration::from_secs(8))).unwrap();
        stream.write_all(request.as_bytes()).unwrap();
        std::thread::sleep(wait);
        let (mut all, mut chunk) = (0, vec![0; 65536]);
        loop {
            match stream.read(&mut chunk) {
                Ok(0) => return Ok(all),
                Ok(n) => all += n,
                Err(e) if e.kind() == std::io::ErrorKind::ConnectionReset => return Ok(all),
                Err(e) => return Err(e),
            }
        }
    }
}

impl Drop for Server {
    fn drop(&mut self) {
        let _ = self.0.kill();
        let _ = self.0.wait();
    }
}

#[tokio::test]
async fn a_connection_that_stalls_is_given_up() {
    let h = start("f-stall").await;
    let alice = h.login("s-alice", "100", "alice").await;
    let mut x = 0x2545_f491_4f6c_dd1du64;
    let mut noise = |_| {
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        (x >> 24) as u8
    };
    let (one, two): (Vec<u8>, Vec<u8>) = ((0..14 << 20).map(&mut noise).collect(), (0..14 << 20).map(&mut noise).collect());
    publish(&h, &alice, "s-mod", "1.0.0", "", &[("assets/1.bin", &one), ("assets/2.bin", &two)]).await;
    h.approve("s-mod", "1.0.0");
    let server = Server::spawn(&h);
    tokio::task::spawn_blocking(move || {
        let now = Duration::ZERO;
        let headers = server.answer("GET /health HTTP/1.1\r\nHost: x\r\n", now).is_ok();
        let body = "POST /auth/exchange HTTP/1.1\r\nHost: x\r\nContent-Type: application/json\r\nContent-Length: 90\r\n\r\n{";
        let body = server.answer(body, now).is_ok();
        let download = "GET /mods/s-mod/1.0.0/download HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n";
        assert!(server.answer(download, now).unwrap() > 28 << 20, "a client that reads gets all of it");
        let got = server.answer(download, Duration::from_secs(6)).unwrap();
        // Given up: headers and a small body that never end, and a download nobody reads.
        assert_eq!((headers, body, got < 28 << 20), (true, true, true));
    })
    .await
    .unwrap();
}
