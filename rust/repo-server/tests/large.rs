//! Mods with tracks, larger than others: who may send them, uploads that go on where they stopped, and room on the
//! server. Here all limits are small; `gigabytes.rs` has a real one.

mod common;
#[path = "../../gttrack/tests/common/mod.rs"]
mod sample;

use std::fs::{self, File};
use std::io::Write;
use std::net::TcpStream;
use std::path::Path;
use std::sync::atomic::Ordering;
use std::sync::{Arc, Mutex};
use std::time::{Duration, SystemTime};

use common::*;
use gtcore::job::{E_CANCELLED, Job};
use gtcore::sha256_hex;
use gtcore::scan::E_SCAN_LIMIT;
use gtmod::admin::Client;
use serde_json::{Value, json};
use workshop_client::publish::{Sent, Session, Step, send, send_in_steps};

const KIB: usize = 1024;
const TRACK: &str = "tracks/harbour.gttrack";
const WITH_TRACK: &str = "source = \"made by hand\"\n";

/// A track of `len` bytes or a little more, which do not compress.
fn track_file(root: &Path, len: usize, seed: u64) -> Vec<u8> {
    let path = root.join("sample/a.gttrack");
    sample::write_large(&path, len as u64, u64::MAX, seed);
    fs::read(path).unwrap()
}

/// A package of a mod for the library that knows tracks.
fn package(h: &Harness, id: &str, version: &str, files: &[(&str, &[u8])]) -> Vec<u8> {
    let dir = make_mod_dir(&h.root, id, id, version, WITH_TRACK, files);
    let toml = fs::read_to_string(dir.join("mod.toml")).unwrap();
    fs::write(dir.join("mod.toml"), toml.replace("\"^1\"", "\"^1.8\"")).unwrap();
    let out = h.root.join(format!("{id}-{version}.gtmod"));
    gtcore::package::pack_dir(&dir, &out).unwrap();
    fs::read(out).unwrap()
}

/// A server on which mods without tracks may have 64 KiB, and those with them 1 MiB.
async fn small(name: &str, configure: impl FnOnce(&mut repo_server::config::Config)) -> Harness {
    start_harness_with(name, |config| {
        config.max_upload_bytes = 64 * KIB;
        config.scan_max_entry_bytes = 48 * KIB as u64;
        config.scan_max_total_bytes = 64 * KIB as u64;
        config.max_large_upload_bytes = 1024 * KIB as u64;
        configure(config);
    })
    .await
}

/// An account with an approved mod.
async fn known(h: &Harness, name: &str, number: &str) -> String {
    let token = h.login(&format!("{name}-code"), number, name).await;
    let first = make_package(&h.root, &format!("{name}-first"), &format!("{name}-first"), "1.0.0", "", &[]);
    let sent = http(&h.base, "POST", "/mods", Some(&token), Some(first), Some("application/octet-stream")).await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
    h.approve(&format!("{name}-first"), "1.0.0");
    token
}

/// One part, as `workshop-client` sends it; `sha256` of `None` is an older program.
async fn part(h: &Harness, path: &str, token: &str, whole: &[u8], from: usize, to: usize, sha256: Option<&str>) -> (u16, Value) {
    let (url, token, bytes, total) = (format!("{}{path}", h.base), format!("Bearer {token}"), whole[from..to].to_vec(), whole.len());
    let sha256 = sha256.map(str::to_string);
    tokio::task::spawn_blocking(move || {
        let agent: ureq::Agent = ureq::Agent::config_builder().http_status_as_error(false).build().into();
        let mut request = agent
            .post(&url)
            .header("authorization", token)
            .header("x-upload-offset", from.to_string())
            .header("x-upload-total", total.to_string());
        if let Some(sha256) = sha256 {
            request = request.header("x-upload-sha256", sha256);
        }
        let mut answer = request.send(&bytes[..]).unwrap();
        (answer.status().as_u16(), serde_json::from_slice(&answer.body_mut().read_to_vec().unwrap()).unwrap())
    })
    .await
    .unwrap()
}

async fn far(h: &Harness, token: &str, sha256: &str) -> HttpResponse {
    http(&h.base, "GET", &format!("/me/uploads/{sha256}"), Some(token), None, None).await
}

/// The status and the answer the check of an upload ends with.
async fn outcome(h: &Harness, token: &str, sha256: &str) -> (u16, Value) {
    for _ in 0..500 {
        let told = far(h, token, sha256).await.json();
        if told["state"] == "ended" {
            return (told["status"].as_u64().unwrap() as u16, told["answer"].clone());
        }
        assert_eq!(told["state"], "checking", "{told}");
        tokio::time::sleep(Duration::from_millis(20)).await;
    }
    panic!("the check never ends");
}

/// The files of uploads in quarantine.
fn waiting(h: &Harness) -> usize {
    fs::read_dir(&h.state.config.quarantine_dir).unwrap().count()
}

#[tokio::test]
async fn only_an_account_with_an_approved_mod_may_send_a_large_one() {
    let h = small("l-who", |_| {}).await;
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &track_file(&h.root, 200 * KIB, 1))]);
    let sha = sha256_hex(&pkg);
    let newcomer = h.login("new-code", "300", "newcomer").await;
    let (status, answer) = part(&h, "/mods", &newcomer, &pkg, 0, 1000, Some(&sha)).await;
    assert_eq!((status, &answer["error"]["code"]), (403, &json!("large_needs_approved_mod")), "{answer}");
    assert_eq!(waiting(&h), 0);

    let alice = known(&h, "alice", "100").await;
    // A program that waits for the answer to its last part would wait too long.
    assert_eq!(part(&h, "/mods", &alice, &pkg, 0, 1000, None).await.0, 413);
    let sent = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg.clone()), None).await;
    assert_eq!(sent.status, 413);
    // The largest of all is a limit too.
    assert_eq!(part(&h, "/mods", &alice, &vec![0; 1024 * KIB + 1], 0, 1000, Some(&sha)).await.0, 413);

    let half = pkg.len() / 2;
    assert_eq!(part(&h, "/mods", &alice, &pkg, 0, half, Some(&sha)).await, (202, json!({"received": half})));
    let told = far(&h, &alice, &sha).await.json();
    assert_eq!(told, json!({"state": "receiving", "received": half, "total": pkg.len()}));
    // It is the account's own.
    assert_eq!(far(&h, &newcomer, &sha).await.status, 404);
    // The answer to the last part does not wait for the check.
    assert_eq!(part(&h, "/mods", &alice, &pkg, half, pkg.len(), Some(&sha)).await, (202, json!({"received": pkg.len()})));
    let (status, answer) = outcome(&h, &alice, &sha).await;
    assert_eq!((status, &answer["mod_id"], &answer["review_state"]), (201, &json!("harbour"), &json!("pending")), "{answer}");
    assert_eq!(waiting(&h), 0);

    h.approve("harbour", "1.0.0");
    let page = http(&h.base, "GET", "/mods/harbour", None, None, None).await.json();
    assert_eq!(page["versions"][0]["size"], pkg.len());
    assert!(page["versions"][0]["unpacked"].as_u64().unwrap() > 200 * KIB as u64, "{page}");
    assert_eq!(http(&h.base, "GET", "/mods/harbour/1.0.0/download", None, None, None).await.body, pkg);
}

#[tokio::test]
async fn the_check_refuses_a_large_mod_without_a_track_and_a_package_for_another_mod() {
    let h = small("l-what", |_| {}).await;
    let alice = known(&h, "alice", "100").await;
    let blobs = [noise(40 * KIB, 1), noise(40 * KIB, 2)];
    let whole = async |path: &str, pkg: &[u8]| {
        let sha = sha256_hex(pkg);
        assert_eq!(part(&h, path, &alice, pkg, 0, pkg.len(), Some(&sha)).await.0, 202);
        outcome(&h, &alice, &sha).await
    };
    let plain = package(&h, "plain", "1.0.0", &[("a.bin", &blobs[0]), ("b.bin", &blobs[1])]);
    let (status, answer) = whole("/mods", &plain).await;
    assert_eq!((status, &answer["error"]["code"]), (422, &json!("scan_rejected")), "{answer}");
    assert_eq!(answer["scan"]["violations"][0]["code"], E_SCAN_LIMIT);
    let tracked = package(&h, "tracked", "1.0.0", &[("a.bin", &blobs[0]), (TRACK, &track_file(&h.root, 100 * KIB, 3))]);
    assert_eq!(whole("/mods", &tracked).await.0, 201);

    let (status, answer) = whole("/mods/alice-first/versions", &package(&h, "harbour", "1.0.0", &[(TRACK, &track_file(&h.root, 100 * KIB, 4))])).await;
    assert_eq!((status, &answer["error"]["code"]), (422, &json!("mod_id_mismatch")));
    // The next version goes to the mod it says.
    let next = package(&h, "tracked", "1.1.0", &[(TRACK, &track_file(&h.root, 100 * KIB, 5))]);
    assert_eq!(whole("/mods/tracked/versions", &next).await.0, 201);
    // Bytes that are not those of the checksum.
    let sha = sha256_hex(b"other");
    assert_eq!(part(&h, "/mods", &alice, &next, 0, next.len(), Some(&sha)).await.0, 202);
    assert_eq!(outcome(&h, &alice, &sha).await.1["error"]["code"], "upload_damaged");
    assert_eq!(waiting(&h), 0);
}

#[tokio::test]
async fn an_upload_that_breaks_off_goes_on_even_after_a_restart() {
    let mut h = small("l-cut", |_| {}).await;
    let alice = known(&h, "alice", "100").await;
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &track_file(&h.root, 300 * KIB, 1))]);
    let sha = sha256_hex(&pkg);
    // The line goes dead in the middle of the first part.
    let cut = pkg.len() * 2 / 5;
    let mut stream = TcpStream::connect(h.base.strip_prefix("http://").unwrap()).unwrap();
    let head = format!(
        "POST /mods HTTP/1.1\r\nHost: x\r\nAuthorization: Bearer {alice}\r\nContent-Length: {0}\r\nx-upload-offset: 0\r\nx-upload-total: {0}\r\nx-upload-sha256: {sha}\r\n\r\n",
        pkg.len()
    );
    stream.write_all(head.as_bytes()).unwrap();
    stream.write_all(&pkg[..cut]).unwrap();
    let received = async |h: &Harness| far(h, &alice, &sha).await.json()["received"].as_u64().unwrap_or_default() as usize;
    while received(&h).await < cut {
        tokio::time::sleep(Duration::from_millis(20)).await;
    }
    drop(stream);
    while !h.state.uploading.lock().unwrap().is_empty() {
        tokio::time::sleep(Duration::from_millis(20)).await;
    }
    h.restart().await;
    assert_eq!(received(&h).await, cut);
    // From elsewhere it does not go on.
    let (status, answer) = part(&h, "/mods", &alice, &pkg, cut + 1, pkg.len(), Some(&sha)).await;
    assert_eq!((status, &answer["error"]["code"]), (409, &json!("upload_offset")));
    let end = pkg.len() - 10;
    assert_eq!(part(&h, "/mods", &alice, &pkg, cut, end, Some(&sha)).await.0, 202);

    // A server that stops between the last part and the end of the check does it after its next start.
    let left = fs::read_dir(&h.state.config.quarantine_dir).unwrap().next().unwrap().unwrap().path();
    fs::OpenOptions::new().append(true).open(left).unwrap().write_all(&pkg[end..]).unwrap();
    h.restart().await;
    let (status, answer) = outcome(&h, &alice, &sha).await;
    assert_eq!((status, &answer["mod_id"]), (201, &json!("harbour")), "{answer}");
    // Also what became of it is told after another start.
    h.restart().await;
    assert_eq!(outcome(&h, &alice, &sha).await, (201, answer));

    // What nobody adds to for a day goes, and so does what was said about the last one.
    let next = package(&h, "harbour", "1.1.0", &[(TRACK, &track_file(&h.root, 300 * KIB, 2))]);
    let sha = sha256_hex(&next);
    assert_eq!(part(&h, "/mods/harbour/versions", &alice, &next, 0, 1000, Some(&sha)).await.0, 202);
    h.state.sweep(h.state.now());
    assert_eq!(waiting(&h), 1);
    let left = fs::read_dir(&h.state.config.quarantine_dir).unwrap().next().unwrap().unwrap().path();
    File::options().append(true).open(left).unwrap().set_modified(SystemTime::now() - Duration::from_secs(25 * 3600)).unwrap();
    h.state.sweep(h.state.now());
    assert_eq!(waiting(&h), 0);
    assert_eq!(far(&h, &alice, &sha).await.status, 404);
}

#[tokio::test]
async fn an_upload_has_its_room_from_the_first_part() {
    let code = |(status, answer): (u16, Value)| (status, answer["error"]["code"].as_str().unwrap_or_default().to_string());
    let track = |h: &Harness, id: &str, len: usize| package(h, id, "1.0.0", &[(TRACK, &track_file(&h.root, len * KIB, 1))]);
    // Of the account.
    let h = small("l-own", |config| config.user_max_bytes = 500 * KIB as u64).await;
    let alice = known(&h, "alice", "100").await;
    let large = track(&h, "harbour", 470);
    let sha = sha256_hex(&large);
    assert_eq!(part(&h, "/mods", &alice, &large, 0, 1000, Some(&sha)).await.0, 202);
    let blob = noise(40 * KIB, 2);
    let other = make_package(&h.root, "other", "other", "1.0.0", "", &[("a.bin", &blob)]);
    let refused = http(&h.base, "POST", "/mods", Some(&alice), Some(other.clone()), None).await;
    assert_eq!((refused.status, refused.json()["error"]["code"].clone()), (409, json!("quota_bytes")));
    // It is not counted twice: the rest of it fits.
    assert_eq!(part(&h, "/mods", &alice, &large, 1000, large.len(), Some(&sha)).await.0, 202);
    assert_eq!(outcome(&h, &alice, &sha).await.0, 201);

    // Of all together.
    let h = small("l-all", |config| config.storage_max_bytes = 600 * KIB as u64).await;
    let (alice, bob) = (known(&h, "alice", "100").await, known(&h, "bob", "200").await);
    let large = track(&h, "harbour", 400);
    let sha = sha256_hex(&large);
    assert_eq!(part(&h, "/mods", &alice, &large, 0, 1000, Some(&sha)).await.0, 202);
    let second = track(&h, "seaside", 300);
    let second_sha = sha256_hex(&second);
    let (status, answer) = part(&h, "/mods", &bob, &second, 0, 1000, Some(&second_sha)).await;
    assert_eq!((status, &answer["error"]["code"]), (507, &json!("server_full")));
    assert!(answer["error"]["message"].as_str().unwrap().contains("The Workshop is full at the moment"), "{answer}");
    // A small one still fits, and is entered beside the one on its way.
    assert_eq!(http(&h.base, "POST", "/mods", Some(&bob), Some(other), None).await.status, 201);
    // Another upload of the same account takes the place of the first.
    assert_eq!(code(part(&h, "/mods", &alice, &second, 0, 1000, Some(&second_sha)).await).0, 202);
    assert_eq!((waiting(&h), far(&h, &alice, &sha).await.status), (1, 404));
}

#[tokio::test]
async fn the_disk_keeps_its_free_room_whatever_the_settings_say() {
    for (name, kept) in [("l-disk-full", u64::MAX / 2), ("l-disk", 0)] {
        let h = small(name, |config| {
            config.storage_max_bytes = u64::MAX;
            config.user_max_bytes = u64::MAX;
            config.keep_free_bytes = kept;
        })
        .await;
        let alice = h.login("alice-code", "100", "alice").await;
        let pkg = make_package(&h.root, "m", "some-mod", "1.0.0", "", &[]);
        let sent = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg.clone()), None).await;
        let (status, answer) = part(&h, "/mods", &alice, &pkg, 0, 100, Some(&sha256_hex(&pkg))).await;
        if kept == 0 {
            assert_eq!((sent.status, status), (201, 202), "{answer}");
            continue;
        }
        assert_eq!((sent.status, status), (507, 507));
        for answer in [sent.json(), answer] {
            assert!(answer["error"]["message"].as_str().unwrap().contains("The Workshop is full at the moment"), "{answer}");
        }
        assert_eq!((count_stored_packages(&h.root), waiting(&h)), (0, 0));
    }
    let default = repo_server::config::Config::for_mock(&std::env::temp_dir(), "http://127.0.0.1:1", "a", "b");
    assert!(default.keep_free_bytes >= 5_000_000_000);
    assert_eq!((default.storage_max_bytes, default.newcomers_max_bytes, default.user_max_bytes), (40 << 30, 20 << 30, 10 << 30));
}

#[tokio::test]
async fn the_owner_sees_how_much_room_is_left() {
    let h = small("l-status", |config| config.storage_max_bytes = 1000 * KIB as u64).await;
    let alice = known(&h, "alice", "100").await;
    let owner = h.login("status-owner", "42", "admin").await;
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &track_file(&h.root, 300 * KIB, 1))]);
    assert_eq!(part(&h, "/mods", &alice, &pkg, 0, 1000, Some(&sha256_hex(&pkg))).await.0, 202);
    assert_eq!(http(&h.base, "GET", "/admin/status", Some(&alice), None, None).await.status, 403);
    let base = h.base.clone();
    let told = tokio::task::spawn_blocking(move || Client::new(&base, &owner).unwrap().status().unwrap()).await.unwrap();
    let room = &told["room"];
    let stored = h.state.db.find_version("alice-first", "1.0.0").unwrap().unwrap().size;
    assert_eq!((&room["stored_bytes"], &room["arriving_bytes"]), (&json!(stored), &json!(pkg.len())), "{told}");
    assert_eq!((&room["stored_max_bytes"], &room["newcomers_bytes"]), (&json!(1000 * KIB), &json!(0)));
    assert_eq!(room["room_bytes"], json!(1000 * KIB - pkg.len() - stored as usize));
    assert!(room["disk_free_bytes"].as_u64().unwrap() > 0);
    assert!(told["summary"].as_str().unwrap().contains("free on the disk"), "{told}");
}

#[tokio::test(flavor = "multi_thread")]
async fn a_program_goes_on_by_itself_and_when_asked_again() {
    const MIB: u64 = 1 << 20;
    let h = start_harness("l-program").await;
    let alice = known(&h, "alice", "100").await;
    let dir = make_mod_dir(&h.root, "harbour", "harbour", "1.0.0", WITH_TRACK, &[(TRACK, &track_file(&h.root, 80 << 20, 1))]);
    let toml = fs::read_to_string(dir.join("mod.toml")).unwrap();
    fs::write(dir.join("mod.toml"), toml.replace("\"^1\"", "\"^1.8\"")).unwrap();
    // The connection breaks at 40 of 100.
    let Proxy { base, sent: passed, .. } = proxy(&h.base, Some(32 * MIB), None);
    tokio::task::spawn_blocking(move || {
        let session: Session = serde_json::from_value(json!({"token": alice, "login": "alice"})).unwrap();
        let steps = Mutex::new(Vec::new());
        let sent = send_in_steps(&base, &session, &dir, &Job::default(), &|step| steps.lock().unwrap().push(step)).unwrap();
        assert!(matches!(&sent, Sent::Taken(taken) if taken.review_state == "pending"), "{sent:?}");
        assert_eq!(*steps.lock().unwrap(), [Step::Packing, Step::Sending, Step::Checking]);
        let all = passed.swap(0, Ordering::Relaxed);
        assert!((80 * MIB..84 * MIB).contains(&all), "{} MiB went out", all / MIB);
        // Nothing of the package stays with the mod.
        assert_eq!(fs::read_dir(dir.join("build")).unwrap().count(), 1);

        // The author stops the next version, and sends it again later.
        fs::write(dir.join("mod.toml"), fs::read_to_string(dir.join("mod.toml")).unwrap().replace("1.0.0", "1.1.0")).unwrap();
        sample::write_large(&dir.join(TRACK), 80 << 20, u64::MAX, 2);
        let cancel = Arc::new(std::sync::atomic::AtomicBool::new(false));
        let stop = Arc::clone(&cancel);
        let job = Job::with_cancel(cancel, move |sent, _| stop.store(sent > 32 * MIB, Ordering::Relaxed));
        assert_eq!(send(&base, &session, &dir, &job).unwrap_err().code, E_CANCELLED);
        // The server hears a moment later that nothing more comes.
        std::thread::sleep(Duration::from_millis(500));
        let sent = send(&base, &session, &dir, &Job::default()).unwrap();
        assert!(matches!(&sent, Sent::Taken(taken) if taken.version == "1.1.0"), "{sent:?}");
        let all = passed.load(Ordering::Relaxed);
        assert!((80 * MIB..84 * MIB).contains(&all), "{} MiB went out", all / MIB);
    })
    .await
    .unwrap();
}

fn left_alone(h: &Harness, hours: u64) {
    for entry in fs::read_dir(&h.state.config.quarantine_dir).unwrap() {
        let file = File::options().append(true).open(entry.unwrap().path()).unwrap();
        file.set_modified(SystemTime::now() - Duration::from_secs(hours * 3600)).unwrap();
    }
}

#[tokio::test]
async fn what_new_authors_are_sending_counts_against_their_room() {
    let h = small("l-new", |c| {
        c.storage_max_bytes = 400 * KIB as u64;
        c.newcomers_max_bytes = 100 * KIB as u64;
    })
    .await;
    let alice = known(&h, "alice", "100").await;
    let junk = vec![7u8; 64 * KIB];
    let mut taken = Vec::new();
    for n in 0..5u8 {
        let token = h.login(&format!("n{n}-code"), &format!("50{n}"), &format!("new{n}")).await;
        let (status, answer) = part(&h, "/mods", &token, &junk, 0, 1, Some(&sha256_hex(&[n]))).await;
        taken.push(status);
        assert!(status == 202 || answer["error"]["code"] == "newcomers_full", "{answer}");
    }
    assert_eq!(taken, [202, 507, 507, 507, 507], "64 KiB of the 100 are on their way");
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &noise(200 * KIB, 1))]);
    assert_eq!(part(&h, "/mods", &alice, &pkg, 0, 1000, Some(&sha256_hex(&pkg))).await.0, 202, "and a known author still has room");
}

#[tokio::test]
async fn an_upload_left_alone_for_an_hour_keeps_only_the_room_of_what_is_here() {
    let h = small("l-idle", |c| c.storage_max_bytes = 1100 * KIB as u64).await;
    let (alice, bob) = (known(&h, "alice", "100").await, known(&h, "bob", "200").await);
    let (big, other) = (vec![0; 1000 * KIB], vec![1; 500 * KIB]);
    let sha = sha256_hex(b"alice's");
    assert_eq!(part(&h, "/mods", &alice, &big, 0, 1, Some(&sha)).await.0, 202);
    let (status, answer) = part(&h, "/mods", &bob, &other, 0, 1, Some(&sha256_hex(b"bob's"))).await;
    assert_eq!((status, &answer["error"]["code"]), (507, &json!("server_full")));
    left_alone(&h, 2);
    assert_eq!(part(&h, "/mods", &bob, &other, 0, 1, Some(&sha256_hex(b"bob's"))).await.0, 202);
    // Whoever goes on asks for the room again.
    let (status, answer) = part(&h, "/mods", &alice, &big, 1, 2, Some(&sha)).await;
    assert_eq!((status, &answer["error"]["code"]), (507, &json!("server_full")));
}

#[tokio::test]
async fn later_parts_have_a_count_by_the_hour_of_their_own() {
    let h = small("l-parts", |c| c.upload_rate_limit = 2).await;
    let token = h.login("new-code", "300", "newcomer").await;
    let junk = vec![7u8; 64 * KIB];
    let sha = sha256_hex(b"x");
    let mut taken = 0;
    // Thirty for each upload of the hour: an honest one of 5 GiB takes some eighty, and a few more on a poor line.
    let last = loop {
        let answer = part(&h, "/mods", &token, &junk, taken, taken + 1, Some(&sha)).await;
        if answer.0 != 202 || taken > 100 {
            break answer;
        }
        taken += 1;
    };
    assert_eq!((taken, last.0, &last.1["error"]["code"]), (61, 429, &json!("rate_limited")), "the first part and 60 later ones");
}

#[tokio::test]
async fn a_ban_frees_the_upload_the_account_began() {
    let h = small("l-ban", |c| c.storage_max_bytes = 1100 * KIB as u64).await;
    let (mallory, bob) = (known(&h, "mallory", "100").await, known(&h, "bob", "200").await);
    assert_eq!(part(&h, "/mods", &mallory, &vec![0; 1000 * KIB], 0, 1, Some(&sha256_hex(b"x"))).await.0, 202);
    let owner = h.login("own-code", "42", "admin").await;
    let id = h.state.storage.parts()[0].user_id;
    let ban = Some(br#"{"banned":true,"reason":"flood"}"#.to_vec());
    let banned = http(&h.base, "POST", &format!("/admin/users/{id}/ban"), Some(&owner), ban, Some("application/json")).await;
    assert_eq!((banned.status, waiting(&h)), (200, 0));
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &noise(200 * KIB, 1))]);
    assert_eq!(part(&h, "/mods", &bob, &pkg, 0, 1000, Some(&sha256_hex(&pkg))).await.0, 202);
}

#[tokio::test]
async fn a_new_upload_is_not_answered_with_what_became_of_the_last() {
    let h = small("l-again", |_| {}).await;
    let alice = known(&h, "alice", "100").await;
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &noise(200 * KIB, 1))]);
    let sha = sha256_hex(&pkg);
    let mut bad = pkg.clone();
    bad[5000] ^= 1;
    part(&h, "/mods", &alice, &bad, 0, bad.len(), Some(&sha)).await;
    assert_eq!(outcome(&h, &alice, &sha).await.1["error"]["code"], "upload_damaged");
    let half = pkg.len() / 2;
    assert_eq!(part(&h, "/mods", &alice, &pkg, 0, half, Some(&sha)).await.0, 202);
    let told = far(&h, &alice, &sha).await.json();
    assert_eq!(told, json!({"state": "receiving", "received": half, "total": pkg.len()}));
}

#[tokio::test]
async fn an_author_whose_only_mod_was_taken_down_may_not_send_a_large_one() {
    let h = small("l-down", |_| {}).await;
    let mallory = known(&h, "mallory", "100").await;
    let owner = h.login("own-code", "42", "admin").await;
    let down = Some(br#"{"down":true,"reason":"stolen"}"#.to_vec());
    let taken = http(&h.base, "POST", "/admin/takedown/mallory-first", Some(&owner), down, Some("application/json")).await;
    assert_eq!(taken.status, 200);
    let (status, answer) = part(&h, "/mods", &mallory, &vec![0; 1000 * KIB], 0, 1, Some(&sha256_hex(b"x"))).await;
    assert_eq!((status, &answer["error"]["code"]), (403, &json!("large_needs_approved_mod")));
}

#[tokio::test(flavor = "multi_thread")]
async fn an_upload_that_ends_at_the_same_moment_is_not_counted_twice() {
    const OTHER: usize = 500 * KIB;
    // Room for both uploads and the small mods, but not for one of them twice.
    let h = small("l-two", |c| c.storage_max_bytes = 800 * KIB as u64).await;
    let (alice, bob) = (known(&h, "alice", "100").await, known(&h, "bob", "200").await);
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &track_file(&h.root, 200 * KIB, 1))]);
    let sha = sha256_hex(&pkg);
    assert_eq!(part(&h, "/mods", &alice, &vec![0; OTHER], 0, 1, Some(&sha256_hex(b"a"))).await.0, 202);
    let turn = Arc::clone(&h.state.package_semaphore);
    let held = turn.clone().acquire_many_owned(turn.available_permits() as u32).await.unwrap();
    let large = Arc::clone(&h.state.large_semaphore);
    let held_large = large.clone().acquire_many_owned(large.available_permits() as u32).await.unwrap();
    assert_eq!(part(&h, "/mods", &bob, &pkg, 0, pkg.len(), Some(&sha)).await.0, 202);
    tokio::time::sleep(Duration::from_millis(200)).await;
    let (state, sha_of_bob) = (Arc::clone(&h.state), sha.clone());
    tokio::task::spawn_blocking(move || {
        let conn = state.db.conn();
        drop((held, held_large));
        // Bob's check runs up to the database and waits.
        std::thread::sleep(Duration::from_secs(2));
        conn.execute("UPDATE mod_versions SET size = size + ?1 WHERE mod_id = 'alice-first'", [OTHER as i64]).unwrap();
        let alice = state.storage.parts().into_iter().find(|p| p.sha256.as_ref() != Some(&sha_of_bob)).unwrap();
        state.storage.drop_part(alice.user_id);
    })
    .await
    .unwrap();
    let (status, answer) = outcome(&h, &bob, &sha).await;
    assert_eq!(status, 201, "{answer}");
}

#[tokio::test]
async fn only_an_account_with_an_approved_mod_may_send_what_unpacks_to_more() {
    let h = small("l-unpack", |_| {}).await;
    // 40 KiB of files may stand 64 KiB in a mod of a new author; a track of zeros is small to send.
    let zeros = vec![0; 200 * KIB];
    let path = h.root.join("sample/zeros.gttrack");
    sample::write_large(&path, 200 * KIB as u64, 0, 1);
    let track = fs::read(path).unwrap();
    let pkg = package(&h, "harbour", "1.0.0", &[(TRACK, &track)]);
    assert!(pkg.len() < 64 * KIB);
    let newcomer = h.login("new-code", "300", "newcomer").await;
    let sent = http(&h.base, "POST", "/mods", Some(&newcomer), Some(pkg.clone()), None).await;
    // The reason and the way out, not the name of the entry that was one too many.
    let told = sent.json();
    assert_eq!((sent.status, &told["error"]["code"]), (403, &json!("large_needs_approved_mod")), "{told}");
    let why = told["error"]["message"].as_str().unwrap();
    assert!(why.contains("unpacked") && why.contains("approved mod"), "{why}");
    // One without a track is told what the scan found: an approved mod would not change that.
    let plain = package(&h, "plain", "1.0.0", &[("a.bin", &zeros[..40 * KIB]), ("b.bin", &zeros[..40 * KIB])]);
    let sent = http(&h.base, "POST", "/mods", Some(&newcomer), Some(plain), None).await;
    assert_eq!((sent.status, &sent.json()["scan"]["violations"][0]["code"]), (422, &json!(E_SCAN_LIMIT)));
    let alice = known(&h, "alice", "100").await;
    let sent = http(&h.base, "POST", "/mods", Some(&alice), Some(pkg), None).await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
}

/// Between the request and its first bytes another upload may ask for room.
#[tokio::test]
async fn an_upload_that_goes_on_after_an_idle_hour_keeps_its_room_from_the_start() {
    let h = small("l-touch", |_| {}).await;
    let alice = known(&h, "alice", "100").await;
    let sha = sha256_hex(b"x");
    assert_eq!(part(&h, "/mods", &alice, &vec![0; 500 * KIB], 0, 1, Some(&sha)).await.0, 202);
    left_alone(&h, 2);
    let user_id = h.state.storage.parts()[0].user_id;
    assert!(h.state.storage.parts()[0].idle);
    let opened = h.state.storage.open_part(user_id, 500 * KIB as u64, Some(&sha), 1).unwrap();
    assert!(opened.is_ok() && !h.state.storage.parts()[0].idle);
}
