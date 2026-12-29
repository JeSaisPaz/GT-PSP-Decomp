//! README and releases from the author's repository, against a stand-in for GitHub.

mod common;

use std::collections::HashMap;
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};

use axum::Router;
use axum::extract::{Request, State};
use axum::http::{StatusCode, header};
use axum::response::{IntoResponse, Response};
use common::*;
use repo_server::github;
use repo_server::state::AppState;
use serde_json::{Value, json};

const TOKEN: &str = "a-read-only-token";

#[derive(Clone)]
enum Answer {
    Body(Vec<u8>),
    /// The same after half a second.
    Slowly(Vec<u8>),
    Status(u16),
    /// 403, with `retry-after`.
    Later,
    To(String),
    Never,
}

/// A request: path, authorization, and whether it was answered 304.
type Asked = (String, Option<String>, bool);

/// What stands at each path, and every request.
#[derive(Clone, Default)]
struct GitHub {
    base: String,
    at: Arc<Mutex<HashMap<String, Answer>>>,
    asked: Arc<Mutex<Vec<Asked>>>,
}

async fn answer(State(gh): State<GitHub>, request: Request) -> Response {
    let path = request.uri().path().to_string();
    if matches!(gh.at.lock().unwrap().get(&path), Some(Answer::Slowly(_))) {
        gh.asked.lock().unwrap().push((path.clone(), None, false));
        tokio::time::sleep(Duration::from_millis(500)).await;
    }
    match gh.answer(request) {
        Some(response) => response,
        None => std::future::pending().await,
    }
}

impl GitHub {
    fn answer(&self, request: Request) -> Option<Response> {
        let path = request.uri().path().to_string();
        let head = |name| request.headers().get(name).map(|v: &header::HeaderValue| v.to_str().unwrap().to_string());
        let answer = self.at.lock().unwrap().get(&path).cloned().unwrap_or(Answer::Status(404));
        let tag = match &answer {
            Answer::Body(body) | Answer::Slowly(body) => format!("\"{}\"", gtcore::sha256_hex(body)),
            _ => String::new(),
        };
        let known = !tag.is_empty() && head(header::IF_NONE_MATCH) == Some(tag.clone());
        self.asked.lock().unwrap().push((path, head(header::AUTHORIZATION), known));
        Some(match answer {
            _ if known => StatusCode::NOT_MODIFIED.into_response(),
            Answer::Body(body) | Answer::Slowly(body) => ([(header::ETAG, tag)], body).into_response(),
            Answer::Status(status) => StatusCode::from_u16(status).unwrap().into_response(),
            Answer::Later => (StatusCode::FORBIDDEN, [(header::RETRY_AFTER, "60")]).into_response(),
            Answer::To(url) => (StatusCode::FOUND, [(header::LOCATION, url)]).into_response(),
            Answer::Never => return None,
        })
    }

    async fn spawn() -> Self {
        let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await.unwrap();
        let gh = Self { base: format!("http://{}", listener.local_addr().unwrap()), ..Self::default() };
        let router = Router::new().fallback(answer).with_state(gh.clone());
        tokio::spawn(async move { axum::serve(listener, router).await.unwrap() });
        gh
    }

    fn set(&self, path: &str, answer: Answer) {
        self.at.lock().unwrap().insert(path.to_string(), answer);
    }

    /// `alice/<id>` is there, as GitHub's repository `number`.
    fn is(&self, id: &str, number: i64) {
        self.set(&format!("/api/repos/alice/{id}"), Answer::Body(json!({"id": number, "stars": 5}).to_string().into_bytes()));
    }

    /// `alice/<id>` is there and proves itself for the mod `id`.
    fn prove(&self, id: &str) {
        self.is(id, 77);
        self.set(&format!("/raw/alice/{id}/HEAD/gtbeyond.txt"), Answer::Body(format!("{id}\n").into_bytes()));
    }

    /// The releases of `alice/<id>`, as [`release`] makes them.
    fn releases(&self, id: &str, releases: &[Value]) {
        self.set(&format!("/api/repos/alice/{id}/releases"), Answer::Body(json!(releases).to_string().into_bytes()));
    }

    /// The file of release `number` of `alice/<id>`, behind GitHub's redirect.
    fn file(&self, id: &str, number: u64, package: Vec<u8>) {
        self.set(&format!("/api/repos/alice/{id}/releases/assets/{number}"), Answer::To(format!("{}/files/{number}", self.base)));
        self.set(&format!("/files/{number}"), Answer::Body(package));
    }

    fn times(&self, path: &str) -> usize {
        self.asked.lock().unwrap().iter().filter(|(asked, ..)| asked == path).count()
    }
}

fn release(number: u64, tag: &str) -> Value {
    json!({
        "id": number, "tag_name": tag, "name": format!("Release {tag}"), "body": "notes", "draft": false,
        "prerelease": false, "published_at": format!("2026-12-{number:02}T00:00:00Z"),
        "html_url": format!("https://github.com/alice/x/releases/tag/{tag}"),
        "assets": [{"id": 9000, "name": "notes.txt", "size": 5, "state": "uploaded"},
                   {"id": number, "name": "mod.gtmod", "size": 1000, "state": "uploaded"}],
    })
}

async fn start(name: &str) -> (Harness, GitHub, String) {
    start_with(name, |_| {}).await
}

async fn start_with(name: &str, more: impl FnOnce(&mut repo_server::config::Config)) -> (Harness, GitHub, String) {
    let gh = GitHub::spawn().await;
    let base = gh.base.clone();
    let h = start_harness_with(name, |config| {
        config.github_api_url = format!("{base}/api");
        config.github_raw_url = format!("{base}/raw");
        config.github_download_urls = vec![format!("{base}/files")];
        config.github_token = Some(TOKEN.to_string());
        more(config);
    })
    .await;
    let alice = h.login(&format!("{name}-alice"), "100", "alice").await;
    (h, gh, alice)
}

fn package(h: &Harness, id: &str, version: &str) -> Vec<u8> {
    make_package(&h.root, &format!("{id}-{version}"), id, version, "", &[("data.bin", b"\0data")])
}

/// A public mod of alice's, whose live page names `alice/<id>`.
async fn publish(h: &Harness, alice: &str, id: &str) {
    let body = Some(package(h, id, "1.0.0"));
    assert_eq!(http(&h.base, "POST", "/mods", Some(alice), body, Some("application/octet-stream")).await.status, 201);
    h.approve(id, "1.0.0");
    link(h, alice, id, &format!("alice/{id}")).await;
    h.state.db.conn().execute("UPDATE mod_pages SET state = 'live', live_json = pending_json, pending_json = NULL WHERE pending_json IS NOT NULL", []).unwrap();
}

async fn link(h: &Harness, alice: &str, id: &str, repository: &str) {
    let page = json!({"bio": "hi", "repository": repository}).to_string().into_bytes();
    assert_eq!(http(&h.base, "PUT", &format!("/mods/{id}/page"), Some(alice), Some(page), None).await.status, 200);
}

/// An hour later: one round of the server's loop.
async fn look(state: &Arc<AppState>) {
    state.db.conn().execute("UPDATE repositories SET checked_at = 0", []).unwrap();
    github::round(state).await;
}

async fn mine(h: &Harness, alice: &str, id: &str) -> Value {
    let mods = http(&h.base, "GET", "/me/mods", Some(alice), None, None).await.json();
    mods["mods"].as_array().unwrap().iter().find(|m| m["mod_data"]["id"] == id).unwrap().clone()
}

/// Versions and their states, newest first, and what the author is told.
async fn standing(h: &Harness, alice: &str, id: &str) -> (Vec<String>, Value) {
    let mine = mine(h, alice, id).await;
    let word = |v: &Value| format!("{} {}", v["version"].as_str().unwrap(), v["review_state"].as_str().unwrap());
    (mine["versions"].as_array().unwrap().iter().map(word).collect(), mine["github_error"].clone())
}

async fn page(h: &Harness, id: &str) -> Value {
    http(&h.base, "GET", &format!("/mods/{id}/page"), None, None, None).await.json()
}

#[tokio::test]
async fn a_repository_has_to_prove_that_it_belongs_to_the_mod() {
    let (h, gh, alice) = start("proof").await;
    publish(&h, &alice, "proof").await;
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "proof").await.1, "repository_not_proven", "there is no such repository");
    gh.is("proof", 77);
    gh.set("/api/repos/alice/proof/readme", Answer::Body(b"# Hello".to_vec()));
    gh.releases("proof", &[release(1, "v1.1.0")]);
    gh.file("proof", 1, package(&h, "proof", "1.1.0"));
    for text in [None, Some("another-mod"), Some("proof-too\nnot proof"), Some("")] {
        if let Some(text) = text {
            gh.set("/raw/alice/proof/HEAD/gtbeyond.txt", Answer::Body(text.as_bytes().to_vec()));
        }
        look(&h.state).await;
        assert_eq!(standing(&h, &alice, "proof").await, (vec!["1.0.0 approved".into()], json!("repository_not_proven")));
        assert_eq!(page(&h, "proof").await["readme"], Value::Null);
    }
    assert_eq!((gh.times("/files/1"), gh.times("/api/repos/alice/proof/readme")), (0, 0));
    gh.set("/raw/alice/proof/HEAD/gtbeyond.txt", Answer::Body(b"\r\n proof \r\n".to_vec()));
    look(&h.state).await;
    assert_eq!(page(&h, "proof").await["readme"], "# Hello");
    assert_eq!(standing(&h, &alice, "proof").await, (vec!["1.1.0 pending".into(), "1.0.0 approved".into()], Value::Null));
    // Only its author is told.
    for path in ["/mods/proof", "/mods/proof/page", "/mods"] {
        let seen = http(&h.base, "GET", path, None, None, None).await.body;
        assert!(!String::from_utf8(seen).unwrap().contains("github_error"), "{path}");
    }
}

#[tokio::test]
async fn a_release_never_approves_itself() {
    let (h, gh, alice) = start("waits").await;
    publish(&h, &alice, "waits").await;
    // By hand, the same content under a new version goes out by itself.
    let sent = http(&h.base, "POST", "/mods/waits/versions", Some(&alice), Some(package(&h, "waits", "1.1.0")), None).await;
    assert_eq!(sent.json()["review_state"], "approved");
    gh.prove("waits");
    gh.releases("waits", &[release(5, "v1.2.0")]);
    gh.file("waits", 5, package(&h, "waits", "1.2.0"));
    look(&h.state).await;
    let expected = vec!["1.2.0 pending".to_string(), "1.1.0 approved".into(), "1.0.0 approved".into()];
    assert_eq!(standing(&h, &alice, "waits").await, (expected, Value::Null));
    assert_eq!(http(&h.base, "GET", "/mods/waits", None, None, None).await.json()["mod_data"]["latest_version"], "1.1.0");
}

#[tokio::test]
async fn a_release_that_finds_no_room_is_tried_again() {
    let (h, gh, alice) = start_with("room", |config| config.user_max_pending = 1).await;
    publish(&h, &alice, "room").await;
    gh.prove("room");
    gh.releases("room", &[release(5, "v1.2.0")]);
    gh.file("room", 5, package(&h, "room", "1.2.0"));
    let changed = make_package(&h.root, "room-changed", "room", "1.1.0", "", &[("data.bin", b"\0other")]);
    let sent = http(&h.base, "POST", "/mods/room/versions", Some(&alice), Some(changed), None).await;
    assert_eq!(sent.json()["review_state"], "pending");
    look(&h.state).await;
    let (versions, told) = standing(&h, &alice, "room").await;
    assert_eq!(versions, ["1.1.0 pending", "1.0.0 approved"]);
    assert_eq!(told, "release_waits: v1.2.0: too many of your uploads are still waiting for review");
    h.approve("room", "1.1.0");

    let sql = |text: &str| h.state.db.conn().execute(text, []).unwrap();
    sql("INSERT INTO pictures (path, user_id, size, used_at) SELECT 'posts/1.jpg', owner_id, 1 << 40, 0 FROM mods");
    look(&h.state).await;
    let told = standing(&h, &alice, "room").await.1;
    assert!(told.as_str().unwrap().starts_with("release_waits: v1.2.0: ") && told.to_string().contains("quota"), "{told}");
    assert_eq!(gh.times("/files/5"), 0, "nothing is fetched that has no room");
    sql("DELETE FROM pictures");
    look(&h.state).await;
    let expected = vec!["1.2.0 pending".to_string(), "1.1.0 approved".into(), "1.0.0 approved".into()];
    assert_eq!(standing(&h, &alice, "room").await, (expected, Value::Null));
}

#[tokio::test]
async fn a_release_that_is_not_higher_is_not_sent_in() {
    let (h, gh, alice) = start("higher").await;
    publish(&h, &alice, "higher").await;
    gh.prove("higher");
    // The very package the Workshop has is nothing to tell of.
    gh.releases("higher", &[release(5, "v1.0.0")]);
    gh.file("higher", 5, package(&h, "higher", "1.0.0"));
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "higher").await, (vec!["1.0.0 approved".into()], Value::Null));

    let changed = |version: &str| make_package(&h.root, "higher-changed", "higher", version, "", &[("data.bin", b"\0other")]);
    let sent = http(&h.base, "POST", "/mods/higher/versions", Some(&alice), Some(changed("1.10.0")), None).await;
    assert_eq!(sent.json()["review_state"], "pending");
    for (number, version) in [(6, "1.9.0"), (7, "1.10.0"), (8, "0.9.0")] {
        gh.releases("higher", &[release(number, &format!("v{version}"))]);
        gh.file("higher", number, package(&h, "higher", version));
        look(&h.state).await;
        let (versions, told) = standing(&h, &alice, "higher").await;
        assert_eq!(versions, ["1.10.0 pending", "1.0.0 approved"], "{version}");
        let expected = format!("release_refused: v{version}: version {version} is not higher than 1.10.0, which the Workshop has");
        assert_eq!(told, expected);
        look(&h.state).await;
        assert_eq!(gh.times(&format!("/files/{number}")), 1);
    }
    // By hand an author may still send a lower one, and what the owner refused is no measure.
    let sent = http(&h.base, "POST", "/mods/higher/versions", Some(&alice), Some(changed("1.5.0")), None).await;
    assert_eq!(sent.status, 201);
    let owner = h.state.db.upsert_user("42", "admin", true, 0).unwrap();
    h.state.db.review("higher", "1.10.0", owner.id, true, "reject", "no", 0).unwrap();
    gh.releases("higher", &[release(9, "v1.6.0")]);
    gh.file("higher", 9, package(&h, "higher", "1.6.0"));
    look(&h.state).await;
    let (versions, told) = standing(&h, &alice, "higher").await;
    assert_eq!((versions[0].as_str(), told), ("1.6.0 pending", Value::Null));
}

#[tokio::test]
async fn a_release_needs_the_authors_github_account_like_an_upload() {
    let (h, gh, alice) = start("linked").await;
    publish(&h, &alice, "linked").await;
    gh.prove("linked");
    gh.releases("linked", &[release(5, "v1.1.0")]);
    gh.file("linked", 5, package(&h, "linked", "1.1.0"));
    h.state.db.conn().execute("UPDATE users SET github_id = 'local:x' WHERE github_id = '100'", []).unwrap();
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "linked").await, (vec!["1.0.0 approved".into()], json!("github_needed")));
    assert_eq!(gh.times("/files/5"), 0);
    // Linked again, the release is taken.
    h.state.db.conn().execute("UPDATE users SET github_id = '100' WHERE github_id = 'local:x'", []).unwrap();
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "linked").await, (vec!["1.1.0 pending".into(), "1.0.0 approved".into()], Value::Null));
}

#[tokio::test]
async fn a_release_is_sent_once_although_the_server_restarts() {
    let (h, gh, alice) = start("once").await;
    publish(&h, &alice, "once").await;
    gh.prove("once");
    gh.releases("once", &[release(5, "v1.1.0"), release(4, "v1.0.5")]);
    gh.file("once", 5, package(&h, "once", "1.1.0"));
    look(&h.state).await;
    look(&h.state).await;
    let again = AppState::new(h.state.config.clone()).unwrap();
    github::round(&again).await;
    let asked = gh.times("/raw/alice/once/HEAD/gtbeyond.txt");
    assert_eq!(asked, 2, "a restart is no reason to look again within the hour");
    look(&again).await;
    // The list was asked for with what was known of it, and the owner's no counts too.
    assert!(gh.asked.lock().unwrap().iter().any(|(path, _, known)| path.ends_with("/releases") && *known));
    let owner = h.state.db.upsert_user("42", "admin", true, 0).unwrap();
    h.state.db.review("once", "1.1.0", owner.id, true, "reject", "no", 0).unwrap();
    let mut renamed = release(5, "v1.1.0");
    renamed["name"] = json!("Another name");
    gh.releases("once", &[renamed, release(4, "v1.0.5")]);
    look(&again).await;
    assert_eq!(gh.times("/files/5"), 1);
    assert_eq!(standing(&h, &alice, "once").await, (vec!["1.1.0 rejected".into(), "1.0.0 approved".into()], Value::Null));

    // Entered, and then the server died before it noted the release: found again, and no error. Other content
    // under a version that is there is one.
    let mut other = package(&h, "once", "1.1.0");
    other.extend(package(&h, "once", "1.1.0"));
    for (file, told) in [(None, false), (Some(&other), true)] {
        if let Some(file) = file {
            gh.file("once", 5, file.clone());
        }
        h.state.db.conn().execute("UPDATE repositories SET dealt = '[]', etag = NULL", []).unwrap();
        look(&again).await;
        let said = standing(&h, &alice, "once").await.1;
        assert_eq!(said.as_str().is_some_and(|said| said.contains("version already exists")), told, "{said}");
    }
    assert_eq!(gh.times("/files/5"), 3);
}

#[tokio::test]
async fn drafts_and_pre_releases_are_left_out() {
    let (h, gh, alice) = start("drafts").await;
    publish(&h, &alice, "drafts").await;
    gh.prove("drafts");
    let mut draft = release(9, "v9.0.0");
    draft["draft"] = json!(true);
    let mut early = release(8, "v8.0.0");
    early["prerelease"] = json!(true);
    // Its file is still on the way: taken when it is there.
    let mut unfinished = release(7, "v1.2.0");
    unfinished["assets"][1]["state"] = json!("starter");
    gh.releases("drafts", &[draft.clone(), early.clone(), unfinished, release(6, "v1.1.0")]);
    for number in 6..10 {
        gh.file("drafts", number, package(&h, "drafts", if number == 6 { "1.1.0" } else { "1.2.0" }));
    }
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "drafts").await.0, ["1.1.0 pending", "1.0.0 approved"]);
    let shown = page(&h, "drafts").await["releases"].clone();
    let shown: Vec<(&str, bool)> = shown.as_array().unwrap().iter().map(|r| (r["tag_name"].as_str().unwrap(), r["prerelease"] == true)).collect();
    assert_eq!(shown, [("v8.0.0", true), ("v1.2.0", false), ("v1.1.0", false)]);

    gh.releases("drafts", &[draft, early, release(7, "v1.2.0"), release(6, "v1.1.0")]);
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "drafts").await.0, ["1.2.0 pending", "1.1.0 pending", "1.0.0 approved"]);
    assert_eq!((gh.times("/files/8"), gh.times("/files/9")), (0, 0));
}

#[tokio::test]
async fn a_refused_release_is_told_with_its_reason_and_not_tried_again() {
    let (h, gh, alice) = start("refused").await;
    publish(&h, &alice, "refused").await;
    gh.prove("refused");
    gh.releases("refused", &[release(5, "v1.1.0")]);
    gh.file("refused", 5, package(&h, "somebody-elses", "1.1.0"));
    look(&h.state).await;
    let (versions, told) = standing(&h, &alice, "refused").await;
    assert_eq!(versions, ["1.0.0 approved"]);
    let told = told.as_str().unwrap();
    assert!(told.starts_with("release_refused: v1.1.0: ") && told.contains("manifest id"), "{told}");
    assert!(h.state.db.find_mod("somebody-elses").unwrap().is_none());
    look(&h.state).await;
    assert_eq!(gh.times("/files/5"), 1);
    assert_eq!(standing(&h, &alice, "refused").await.1, told, "it stays told");

    // What the scan refuses says why.
    gh.releases("refused", &[release(6, "v1.2.0"), release(5, "v1.1.0")]);
    gh.file("refused", 6, b"no package at all".to_vec());
    look(&h.state).await;
    let told = standing(&h, &alice, "refused").await.1;
    assert!(told.as_str().unwrap().starts_with("release_refused: v1.2.0: "), "{told}");
    // The next good one clears it.
    gh.releases("refused", &[release(7, "v1.3.0")]);
    gh.file("refused", 7, package(&h, "refused", "1.3.0"));
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "refused").await, (vec!["1.3.0 pending".into(), "1.0.0 approved".into()], Value::Null));
    assert_eq!(std::fs::read_dir(&h.state.config.quarantine_dir).unwrap().count(), 0);
}

#[tokio::test]
async fn a_redirect_to_another_host_is_refused() {
    let (h, gh, alice) = start("redirect").await;
    publish(&h, &alice, "redirect").await;
    let other = GitHub::spawn().await;
    other.set("/files/5", Answer::Body(package(&h, "redirect", "1.1.0")));
    other.set("/readme", Answer::Body(b"evil".to_vec()));
    gh.prove("redirect");
    gh.releases("redirect", &[release(5, "v1.1.0")]);
    let host = gh.base.strip_prefix("http://").unwrap();
    for url in [
        format!("{}/files/5", other.base),
        format!("http://{host}@{}/files/5", other.base.strip_prefix("http://").unwrap()),
        format!("{}/filesystem/5", gh.base),
        format!("{}/files/../api/x", gh.base),
        "file:///etc/passwd".to_string(),
    ] {
        gh.set("/api/repos/alice/redirect/releases/assets/5", Answer::To(url.clone()));
        h.state.db.conn().execute("UPDATE repositories SET dealt = '[]', etag = NULL", []).unwrap();
        look(&h.state).await;
        let expected = (vec!["1.0.0 approved".to_string()], json!("github_download_refused"));
        assert_eq!(standing(&h, &alice, "redirect").await, expected, "{url}");
    }
    gh.set("/api/repos/alice/redirect/readme", Answer::To(format!("{}/readme", other.base)));
    look(&h.state).await;
    assert_eq!(page(&h, "redirect").await["readme"], Value::Null);
    assert_eq!(standing(&h, &alice, "redirect").await.1, "repository_moved");
    assert!(other.asked.lock().unwrap().is_empty());
    assert_eq!(gh.times("/filesystem/5") + gh.times("/api/x"), 0);
}

#[tokio::test]
async fn a_repository_that_never_answers_does_not_hold_up_the_next() {
    let (h, gh, alice) = start_with("slow", |config| (config.github_wait_secs, config.upload_grace_secs) = (1, 1)).await;
    // The two waits of a repository: for what it says, and for its file to begin.
    use repo_server::config::{DEFAULT_GITHUB_WAIT_SECS, DEFAULT_UPLOAD_GRACE_SECS};
    const { assert!(DEFAULT_GITHUB_WAIT_SECS + DEFAULT_UPLOAD_GRACE_SECS <= 20) };
    for id in ["slow", "slower", "quick"] {
        publish(&h, &alice, id).await;
        gh.prove(id);
        gh.releases(id, &[release(5, "v1.1.0")]);
    }
    gh.set("/raw/alice/slow/HEAD/gtbeyond.txt", Answer::Never);
    gh.set("/api/repos/alice/slower/releases/assets/5", Answer::To(format!("{}/files/never", gh.base)));
    gh.set("/files/never", Answer::Never);
    gh.set("/api/repos/alice/quick/releases/assets/5", Answer::Body(package(&h, "quick", "1.1.0")));
    let begun = Instant::now();
    look(&h.state).await;
    assert!(begun.elapsed() < Duration::from_secs(6), "{:?}", begun.elapsed());
    assert_eq!(standing(&h, &alice, "quick").await, (vec!["1.1.0 pending".into(), "1.0.0 approved".into()], Value::Null));
    for id in ["slow", "slower"] {
        assert_eq!(standing(&h, &alice, id).await, (vec!["1.0.0 approved".into()], json!("github_unavailable")), "{id}");
    }
    // Nothing was refused: it is tried again, although the list did not change.
    gh.file("slower", 5, package(&h, "slower", "1.1.0"));
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "slower").await, (vec!["1.1.0 pending".into(), "1.0.0 approved".into()], Value::Null));
}

#[tokio::test]
async fn a_download_over_the_limit_stops() {
    let (h, gh, alice) = start_with("large", |config| config.max_upload_bytes = 64 * 1024).await;
    publish(&h, &alice, "large").await;
    gh.prove("large");
    // It says 1000 bytes, and sends more than may be sent.
    gh.releases("large", &[release(5, "v1.1.0")]);
    gh.file("large", 5, vec![7; 64 * 1024 + 1]);
    look(&h.state).await;
    let told = standing(&h, &alice, "large").await.1;
    assert!(told.as_str().unwrap().contains("size limit"), "{told}");
    // One that says so is not even begun.
    let mut huge = release(6, "v1.2.0");
    huge["assets"][1]["size"] = json!(64 * 1024 + 1);
    gh.releases("large", &[huge]);
    gh.file("large", 6, vec![7; 10]);
    look(&h.state).await;
    let told = standing(&h, &alice, "large").await.1;
    assert!(told.as_str().unwrap().starts_with("release_refused: v1.2.0"), "{told}");
    assert_eq!(gh.times("/files/6"), 0);
    assert_eq!(std::fs::read_dir(&h.state.config.quarantine_dir).unwrap().count(), 0);
}

#[tokio::test]
async fn the_page_shows_the_readme_and_keeps_it_when_the_repository_is_gone() {
    let (h, gh, alice) = start("readme").await;
    publish(&h, &alice, "readme").await;
    assert_eq!((page(&h, "readme").await["readme"].clone(), page(&h, "readme").await["releases"].clone()), (Value::Null, json!([])));
    gh.prove("readme");
    let readme = "/api/repos/alice/readme/readme";
    gh.set(readme, Answer::Body("é".repeat(40 * 1024).into_bytes()));
    let many: Vec<Value> = (1..=12).rev().map(|n| {
        let mut r = release(n, &format!("v0.{n}.0"));
        r["body"] = json!("ü".repeat(5000));
        r["assets"] = json!([]);
        r
    }).collect();
    gh.releases("readme", &many);
    look(&h.state).await;
    let shown = page(&h, "readme").await;
    assert_eq!(shown["bio"], "hi");
    assert_eq!(shown["readme"], "é".repeat(32 * 1024), "64 KB, no letter cut in two");
    let releases = shown["releases"].as_array().unwrap();
    assert_eq!((releases.len(), &releases[0]["tag_name"]), (10, &json!("v0.12.0")));
    assert_eq!(releases[0]["body"], "ü".repeat(4096));
    let mut names: Vec<_> = releases[0].as_object().unwrap().keys().map(String::as_str).collect();
    names.sort();
    assert_eq!(names, ["body", "html_url", "name", "prerelease", "published_at", "tag_name"]);

    look(&h.state).await;
    assert_eq!(gh.asked.lock().unwrap().iter().filter(|(path, _, known)| path == readme && *known).count(), 1);
    assert_eq!(page(&h, "readme").await, shown);
    for gone in [Answer::Status(404), Answer::Status(500), Answer::To("https://github.com/bob/readme".into())] {
        gh.set("/raw/alice/readme/HEAD/gtbeyond.txt", gone);
        look(&h.state).await;
        assert_eq!(page(&h, "readme").await, shown);
        assert_ne!(standing(&h, &alice, "readme").await.1, Value::Null);
    }
    // The README itself deleted is no README; another repository, or none, takes all of it off at once.
    gh.prove("readme");
    gh.set(readme, Answer::Status(404));
    look(&h.state).await;
    assert_eq!(page(&h, "readme").await["readme"], Value::Null);
    assert_eq!(page(&h, "readme").await["releases"], shown["releases"]);
    link(&h, &alice, "readme", "alice/other").await;
    let other = page(&h, "readme").await;
    assert_eq!((&other["readme"], &other["releases"]), (&Value::Null, &json!([])));
    assert_eq!(mine(&h, &alice, "readme").await["github_error"], Value::Null);
}

/// The owner puts the author on "always check", or trusts him again.
async fn always_check(h: &Harness, id: &str, on: bool) {
    let owner = h.login(&format!("{id}-owner-{on}"), "42", "admin").await;
    let body = json!({"decision": if on { "always_check" } else { "trust" }}).to_string().into_bytes();
    assert_eq!(http(&h.base, "POST", &format!("/admin/pages/{id}/review"), Some(&owner), Some(body), None).await.status, 200);
}

#[tokio::test]
async fn an_author_on_always_check_has_no_texts() {
    let (h, gh, alice) = start("checked").await;
    publish(&h, &alice, "checked").await;
    gh.prove("checked");
    let readme = "/api/repos/alice/checked/readme";
    let notes = |number: u64, body: &str| {
        let mut r = release(number, &format!("v1.{number}.0"));
        r["body"] = json!(body);
        r
    };
    gh.set(readme, Answer::Body(b"seen".to_vec()));
    gh.releases("checked", &[notes(1, "seen too")]);
    gh.file("checked", 1, package(&h, "checked", "1.1.0"));
    look(&h.state).await;
    let shown = page(&h, "checked").await;
    assert_eq!((&shown["readme"], &shown["releases"][0]["body"]), (&json!("seen"), &json!("seen too")));

    // Gone at once, from all his pages, and nobody else's.
    publish(&h, &alice, "second").await;
    let bob = h.login("checked-bob", "101", "bob").await;
    publish(&h, &bob, "bobs").await;
    for id in ["second", "bobs"] {
        gh.prove(id);
        gh.set(&format!("/api/repos/alice/{id}/readme"), Answer::Body(b"text".to_vec()));
        gh.releases(id, &[]);
    }
    look(&h.state).await;
    always_check(&h, "checked", true).await;
    for (id, readme) in [("checked", Value::Null), ("second", Value::Null), ("bobs", json!("text"))] {
        assert_eq!(page(&h, id).await["readme"], readme, "{id}");
    }
    assert_eq!(page(&h, "checked").await["releases"], json!([]));
    gh.set(readme, Answer::Body(b"abuse".to_vec()));
    gh.releases("checked", &[notes(2, "abuse too"), notes(1, "seen too")]);
    gh.file("checked", 2, package(&h, "checked", "1.2.0"));
    look(&h.state).await;
    look(&h.state).await;
    let shown = page(&h, "checked").await;
    assert_eq!((&shown["readme"], &shown["releases"]), (&Value::Null, &json!([])));
    // The release itself waits for the owner anyway.
    assert_eq!(standing(&h, &alice, "checked").await.0, ["1.2.0 pending", "1.1.0 pending", "1.0.0 approved"]);
    // Trusted again, the texts come, although nothing changed meanwhile.
    always_check(&h, "checked", false).await;
    github::round(&h.state).await;
    assert_eq!(page(&h, "second").await["readme"], "text");
    let shown = page(&h, "checked").await;
    assert_eq!((&shown["readme"], &shown["releases"][0]["body"]), (&json!("abuse"), &json!("abuse too")));
    assert_eq!(gh.times("/files/2"), 1);
}

#[tokio::test]
async fn a_look_that_is_under_way_brings_no_text_back() {
    let (h, gh, alice) = start("under-way").await;
    publish(&h, &alice, "under-way").await;
    gh.prove("under-way");
    gh.set("/api/repos/alice/under-way/readme", Answer::Body(b"abuse".to_vec()));
    let list = "/api/repos/alice/under-way/releases";
    let mut notes = release(1, "v0.1.0");
    notes["assets"] = json!([]);
    gh.set(list, Answer::Slowly(json!([notes]).to_string().into_bytes()));
    let meanwhile = async {
        while gh.times(list) == 0 {
            tokio::time::sleep(Duration::from_millis(5)).await;
        }
        always_check(&h, "under-way", true).await;
    };
    tokio::join!(github::round(&h.state), meanwhile);
    let shown = page(&h, "under-way").await;
    assert_eq!((&shown["readme"], &shown["releases"]), (&Value::Null, &json!([])));
    always_check(&h, "under-way", false).await;
    github::round(&h.state).await;
    let shown = page(&h, "under-way").await;
    assert_eq!((&shown["readme"], &shown["releases"][0]["tag_name"]), (&json!("abuse"), &json!("v0.1.0")));
}

#[tokio::test]
async fn a_name_that_is_somebody_elses_now_is_not_the_authors() {
    let (h, gh, alice) = start("name").await;
    publish(&h, &alice, "name").await;
    gh.prove("name");
    gh.set("/api/repos/alice/name/readme", Answer::Body(b"alice's".to_vec()));
    gh.releases("name", &[]);
    look(&h.state).await;
    look(&h.state).await;
    assert_eq!(page(&h, "name").await["readme"], "alice's");
    assert!(gh.asked.lock().unwrap().iter().any(|(path, _, known)| path == "/api/repos/alice/name" && *known));

    // The same name, the same proof, another repository.
    gh.is("name", 78);
    gh.set("/api/repos/alice/name/readme", Answer::Body(b"mallory's".to_vec()));
    gh.releases("name", &[release(5, "v1.1.0")]);
    gh.file("name", 5, package(&h, "name", "1.1.0"));
    for _ in 0..2 {
        look(&h.state).await;
        assert_eq!(standing(&h, &alice, "name").await, (vec!["1.0.0 approved".into()], json!("repository_moved")));
        assert_eq!(page(&h, "name").await["readme"], "alice's");
    }
    assert_eq!(gh.times("/files/5"), 0);
    // The Studio sends the page with every version of the mod: that says nothing about whose repository it is.
    for bio in ["hi", "another bio"] {
        let sent = json!({"bio": bio, "repository": "alice/name"}).to_string().into_bytes();
        assert_eq!(http(&h.base, "PUT", "/mods/name/page", Some(&alice), Some(sent), None).await.json()["state"], "live");
        look(&h.state).await;
        assert_eq!(standing(&h, &alice, "name").await, (vec!["1.0.0 approved".into()], json!("repository_moved")));
        assert_eq!(page(&h, "name").await["readme"], "alice's");
    }
    // It is the author's own after all: he takes the address off and names it again.
    let off = json!({"bio": "hi"}).to_string().into_bytes();
    assert_eq!(http(&h.base, "PUT", "/mods/name/page", Some(&alice), Some(off), None).await.status, 200);
    link(&h, &alice, "name", "alice/name").await;
    github::round(&h.state).await;
    assert_eq!(page(&h, "name").await["readme"], "mallory's");
    assert_eq!(standing(&h, &alice, "name").await, (vec!["1.1.0 pending".into(), "1.0.0 approved".into()], Value::Null));

    // For an author on "always check" it counts when the owner has let it through.
    always_check(&h, "name", true).await;
    gh.is("name", 79);
    look(&h.state).await;
    let known = || -> i64 {
        h.state.db.conn().query_row("SELECT COUNT(*) FROM repositories WHERE repository_id = 78", [], |r| r.get(0)).unwrap()
    };
    let owner = h.login("name-owner-again", "42", "admin").await;
    let off = json!({"bio": "hi"}).to_string().into_bytes();
    http(&h.base, "PUT", "/mods/name/page", Some(&alice), Some(off), None).await;
    assert_eq!(known(), 1);
    let waiting = http(&h.base, "GET", "/admin/pages", Some(&owner), None, None).await.json()["pages"][0].clone();
    let body = json!({"decision": "approve", "sha256": waiting["sha256"]}).to_string().into_bytes();
    assert_eq!(http(&h.base, "POST", "/admin/pages/name/review", Some(&owner), Some(body), None).await.status, 200);
    assert_eq!(known(), 0);
}

#[tokio::test]
async fn only_the_owner_approves_what_came_from_github() {
    let (h, gh, alice) = start("source").await;
    publish(&h, &alice, "source").await;
    gh.prove("source");
    gh.releases("source", &[release(5, "v1.1.0")]);
    gh.file("source", 5, package(&h, "source", "1.1.0"));
    look(&h.state).await;
    let owner = h.login("source-owner", "42", "admin").await;
    let pending = http(&h.base, "GET", "/admin/pending", Some(&owner), None, None).await.json()["pending"][0].clone();
    assert_eq!((&pending["version"], &pending["unsafe"]), (&json!("1.1.0"), &json!(false)));
    assert_eq!((&pending["repository"], &pending["reviewer_may_approve"]), (&json!("https://github.com/alice/source"), &json!(false)));
    let by = h.state.db.upsert_user("42", "admin", true, 0).unwrap().id;
    let review = |owner: bool, decision: &str| h.state.db.review("source", "1.1.0", by, owner, decision, "x", 0);
    assert_eq!(review(false, "approve").unwrap_err().code, "owner_only");
    review(true, "approve").unwrap();

    // One he sent by hand is the reviewer's as before.
    let changed = make_package(&h.root, "source-changed", "source", "1.2.0", "", &[("data.bin", b"\0other")]);
    http(&h.base, "POST", "/mods/source/versions", Some(&alice), Some(changed), None).await;
    let pending = http(&h.base, "GET", "/admin/pending", Some(&owner), None, None).await.json()["pending"][0].clone();
    assert_eq!((&pending["repository"], &pending["reviewer_may_approve"]), (&Value::Null, &json!(true)));
    h.state.db.review("source", "1.2.0", by, false, "approve", "x", 0).unwrap();
}

#[tokio::test]
async fn several_mods_in_one_repository_do_not_block_each_other() {
    let (h, gh, alice) = start_with("several", |config| config.user_max_pending = 9).await;
    let named = |number: u64, tag: &str, files: &[(u64, &str)]| {
        let mut r = release(number, tag);
        r["assets"] = files.iter().map(|(id, name)| json!({"id": id, "name": name, "size": 1000, "state": "uploaded"})).collect();
        r
    };
    let list = [
        named(3, "pack-v2", &[(30, "car-pack-2.0.0.gtmod")]),
        named(2, "car-v2", &[(20, "car-2.0.0.gtmod")]),
        named(1, "v1.1", &[(10, "car-pack-1.1.0.gtmod"), (12, "car-2-1.1.0.gtmod"), (11, "car-1.1.0.gtmod")]),
    ];
    for id in ["car", "car-pack", "car-2"] {
        publish(&h, &alice, id).await;
        gh.set(&format!("/raw/alice/{id}/HEAD/gtbeyond.txt"), Answer::Body(b"car\ncar-pack\ncar-2\n".to_vec()));
        gh.is(id, 77);
        gh.releases(id, &list[2..]);
        for (number, name, version) in
            [(30, "car-pack", "2.0.0"), (20, "car", "2.0.0"), (10, "car-pack", "1.1.0"), (11, "car", "1.1.0"), (12, "car-2", "1.1.0")]
        {
            gh.file(id, number, package(&h, name, version));
        }
    }
    look(&h.state).await;
    for id in ["car", "car-pack", "car-2"] {
        assert_eq!(standing(&h, &alice, id).await, (vec!["1.1.0 pending".into(), "1.0.0 approved".into()], Value::Null), "{id}");
        gh.releases(id, &list);
    }
    look(&h.state).await;
    for (id, newest) in [("car", "2.0.0 pending"), ("car-pack", "2.0.0 pending"), ("car-2", "1.1.0 pending")] {
        let (versions, told) = standing(&h, &alice, id).await;
        assert_eq!((versions[0].as_str(), told), (newest, Value::Null), "{id}");
    }
    // A file that names none of them is nobody's; in a repository of one mod it is that mod's.
    gh.releases("car", &[named(4, "v3", &[(40, "mod.gtmod")])]);
    gh.file("car", 40, package(&h, "car", "3.0.0"));
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "car").await.0[0], "2.0.0 pending");
    gh.prove("car");
    gh.releases("car", &[named(4, "v3.0", &[(40, "mod.gtmod")])]);
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "car").await.0[0], "3.0.0 pending");
}

#[tokio::test]
async fn a_pre_release_made_a_full_one_is_found() {
    let (h, gh, alice) = start("promoted").await;
    publish(&h, &alice, "promoted").await;
    gh.prove("promoted");
    let mut early = release(10, "v2.0.0");
    early["prerelease"] = json!(true);
    gh.releases("promoted", &[release(12, "v1.1.0"), early, release(9, "v1.0.5")]);
    for (number, version) in [(9, "1.0.5"), (10, "2.0.0"), (12, "1.1.0")] {
        gh.file("promoted", number, package(&h, "promoted", version));
    }
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "promoted").await.0, ["1.1.0 pending", "1.0.0 approved"]);
    // It keeps the day it had as a pre-release.
    gh.releases("promoted", &[release(12, "v1.1.0"), release(10, "v2.0.0"), release(9, "v1.0.5")]);
    look(&h.state).await;
    let expected = vec!["2.0.0 pending".to_string(), "1.1.0 pending".into(), "1.0.0 approved".into()];
    assert_eq!(standing(&h, &alice, "promoted").await, (expected, Value::Null));
    assert_eq!((gh.times("/files/9"), gh.times("/files/12")), (0, 1));
}

#[tokio::test]
async fn of_two_releases_of_one_second_the_first_in_the_list_counts() {
    let (h, gh, alice) = start("second").await;
    publish(&h, &alice, "second").await;
    gh.prove("second");
    let mut older = release(4, "v1.1.0");
    older["published_at"] = release(5, "")["published_at"].clone();
    gh.releases("second", &[release(5, "v1.2.0"), older.clone()]);
    gh.file("second", 5, package(&h, "second", "1.2.0"));
    gh.file("second", 4, package(&h, "second", "1.1.0"));
    look(&h.state).await;
    older["body"] = json!("other notes");
    gh.releases("second", &[release(5, "v1.2.0"), older]);
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "second").await, (vec!["1.2.0 pending".into(), "1.0.0 approved".into()], Value::Null));
    assert_eq!(gh.times("/files/4"), 0);
}

#[tokio::test]
async fn words_beside_the_id_name_no_other_mod() {
    let (h, gh, alice) = start("words").await;
    publish(&h, &alice, "words").await;
    gh.prove("words");
    gh.set("/raw/alice/words/HEAD/gtbeyond.txt", Answer::Body(b"# GT Beyond Workshop\nwords\nwords\n".to_vec()));
    gh.releases("words", &[release(5, "v1.1.0")]);
    gh.file("words", 5, package(&h, "words", "1.1.0"));
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "words").await, (vec!["1.1.0 pending".into(), "1.0.0 approved".into()], Value::Null));
}

#[tokio::test]
async fn a_release_counts_from_the_day_it_is_published() {
    let (h, gh, alice) = start("drafted").await;
    publish(&h, &alice, "drafted").await;
    gh.prove("drafted");
    let mut drafted = release(5, "v2.0.0");
    drafted["draft"] = json!(true);
    drafted["published_at"] = Value::Null;
    gh.releases("drafted", &[release(6, "v1.1.0"), drafted.clone(), release(4, "v1.0.5")]);
    for (number, version) in [(4, "1.0.5"), (5, "2.0.0"), (6, "1.1.0")] {
        gh.file("drafted", number, package(&h, "drafted", version));
    }
    look(&h.state).await;
    assert_eq!(standing(&h, &alice, "drafted").await.0, ["1.1.0 pending", "1.0.0 approved"]);
    drafted["draft"] = json!(false);
    drafted["published_at"] = json!("2026-12-20T00:00:00Z");
    gh.releases("drafted", &[release(6, "v1.1.0"), drafted, release(4, "v1.0.5")]);
    look(&h.state).await;
    let expected = vec!["2.0.0 pending".to_string(), "1.1.0 pending".into(), "1.0.0 approved".into()];
    assert_eq!(standing(&h, &alice, "drafted").await, (expected.clone(), Value::Null));
    // What came before is over, whatever changes in the list.
    gh.releases("drafted", &[release(4, "v1.0.5")]);
    look(&h.state).await;
    assert_eq!((standing(&h, &alice, "drafted").await, gh.times("/files/4")), ((expected, Value::Null), 0));
}

#[tokio::test]
async fn releases_count_as_uploads_of_the_hour() {
    let (h, gh, alice) = start_with("hourly", |config| config.upload_rate_limit = 2).await;
    publish(&h, &alice, "hourly").await;
    gh.prove("hourly");
    for (number, version) in [(5, "1.1.0"), (6, "1.2.0")] {
        gh.releases("hourly", &[release(number, &format!("v{version}"))]);
        gh.file("hourly", number, package(&h, "hourly", version));
        look(&h.state).await;
    }
    let (versions, told) = standing(&h, &alice, "hourly").await;
    assert_eq!((versions, gh.times("/files/6")), (vec!["1.1.0 pending".to_string(), "1.0.0 approved".into()], 0));
    assert_eq!(told, "release_waits: v1.2.0: too many uploads");
    assert_eq!(http(&h.base, "POST", "/mods/hourly/versions", Some(&alice), Some(vec![1]), None).await.status, 429);
}

#[tokio::test]
async fn a_round_brings_nothing_back_of_a_page_that_went_meanwhile() {
    let (h, gh, alice) = start_with("gone", |config| config.github_wait_secs = 2).await;
    for id in ["gone-first", "gone-deleted", "gone-changed", "gone-hidden"] {
        publish(&h, &alice, id).await;
        gh.prove(id);
        gh.set(&format!("/api/repos/alice/{id}/readme"), Answer::Body(b"text".to_vec()));
    }
    gh.set("/api/repos/alice/gone-first", Answer::Never);
    let sql = |text: &str| h.state.db.conn().execute(text, []).unwrap();
    let meanwhile = async {
        while gh.times("/api/repos/alice/gone-first") == 0 {
            tokio::time::sleep(Duration::from_millis(20)).await;
        }
        sql("DELETE FROM mod_pages WHERE mod_id = 'gone-deleted'");
        sql("UPDATE mod_pages SET live_json = json_set(live_json, '$.repository', 'https://github.com/alice/x') WHERE mod_id = 'gone-changed'");
        sql("UPDATE mod_pages SET state = 'hidden' WHERE mod_id = 'gone-hidden'");
    };
    let both = async { tokio::join!(github::round(&h.state), meanwhile) };
    tokio::time::timeout(Duration::from_secs(20), both).await.expect("the first repository is asked for");
    let left: String =
        h.state.db.conn().query_row("SELECT group_concat(mod_id) FROM repositories", [], |r| r.get(0)).unwrap();
    assert_eq!(left, "gone-first");
    assert_eq!(gh.asked.lock().unwrap().len(), 1);
}

#[tokio::test]
async fn changed_texts_can_be_reported_anew() {
    let (h, gh, alice) = start("anew").await;
    publish(&h, &alice, "anew").await;
    gh.prove("anew");
    let old = |by: i64| h.state.db.conn().execute("UPDATE mod_pages SET updated_at = updated_at - ?1", [by]).unwrap();
    let report = async || {
        let body = json!({"reason": "spam"}).to_string().into_bytes();
        http(&h.base, "POST", "/mods/anew/page/report", None, Some(body), None).await.status
    };
    let readme = "/api/repos/alice/anew/readme";
    gh.set(readme, Answer::Body(b"one".to_vec()));
    gh.releases("anew", &[]);
    look(&h.state).await;
    old(100);
    assert_eq!((report().await, report().await), (204, 409));
    look(&h.state).await;
    assert_eq!(report().await, 409, "nothing changed");
    gh.set(readme, Answer::Body(b"two".to_vec()));
    look(&h.state).await;
    assert_eq!(report().await, 204);
    old(200);
    assert_eq!(report().await, 204, "the page as it was shown at yet another time");
    let mut notes = release(1, "v0.1.0");
    notes["assets"] = json!([]);
    gh.releases("anew", &[notes]);
    look(&h.state).await;
    let now: i64 = h.state.db.conn().query_row("SELECT updated_at FROM mod_pages", [], |r| r.get(0)).unwrap();
    assert!(now >= h.state.now() - 60, "the notes changed");
}

#[tokio::test]
async fn who_asks_is_told_to_the_api_only() {
    // The sign-in app's id and secret, or the token in their place.
    let app = "Basic bW9jay1jbGllbnQ6bW9jay1zZWNyZXQ=".to_string();
    for (name, token, expected) in [("app", None, app), ("token", Some(TOKEN), format!("Bearer {TOKEN}"))] {
        let (h, gh, alice) = start_with(name, |config| config.github_token = token.map(str::to_string)).await;
        publish(&h, &alice, name).await;
        gh.prove(name);
        gh.releases(name, &[release(5, "v1.1.0")]);
        gh.file(name, 5, package(&h, name, "1.1.0"));
        look(&h.state).await;
        let asked = gh.asked.lock().unwrap().clone();
        assert!(asked.iter().any(|(path, ..)| path == "/files/5"));
        for (path, authorization, _) in asked {
            assert_eq!(authorization, path.starts_with("/api/").then(|| expected.clone()), "{path}");
        }
        let config = format!("{:?}", h.state.config);
        for secret in [TOKEN, TEST_CLIENT_SECRET, "bW9jay1jbGllbnQ6"] {
            assert!(!config.contains(secret), "{secret}");
        }
    }
}

#[tokio::test]
async fn only_pages_that_are_seen_are_looked_after() {
    let (h, gh, alice) = start("seen").await;
    publish(&h, &alice, "seen").await;
    gh.prove("seen");
    let proof = "/raw/alice/seen/HEAD/gtbeyond.txt";
    let sql = |text: &str| h.state.db.conn().execute(text, []).unwrap();
    for (off, on) in [
        ("UPDATE mod_pages SET state = 'hidden'", "UPDATE mod_pages SET state = 'live'"),
        ("UPDATE mods SET takedown = 'x'", "UPDATE mods SET takedown = NULL"),
        ("UPDATE users SET banned = 1", "UPDATE users SET banned = 0"),
    ] {
        sql(off);
        look(&h.state).await;
        assert_eq!(gh.times(proof), 0, "{off}");
        sql(on);
    }
    look(&h.state).await;
    assert_eq!(gh.times(proof), 1);
    // When GitHub says that we ask too much, the others wait for the next round.
    publish(&h, &alice, "other").await;
    gh.is("other", 78);
    let asked = || gh.times(proof) + gh.times("/raw/alice/other/HEAD/gtbeyond.txt");
    for (round, too_much) in [Answer::Status(429), Answer::Later].into_iter().enumerate() {
        gh.set(proof, too_much.clone());
        gh.set("/raw/alice/other/HEAD/gtbeyond.txt", too_much);
        look(&h.state).await;
        assert_eq!(asked(), 2 + round);
    }
}
