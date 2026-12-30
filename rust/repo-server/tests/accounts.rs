//! Accounts with a name, a password and recovery codes, and what they do to the names of today's authors.

mod common;

use std::collections::HashSet;
use std::sync::Arc;

use common::*;
use futures_util::FutureExt;
use repo_server::accounts;
use repo_server::auth::{is_admin, sha256_hex};
use repo_server::db::{Db, GithubReturn, NewSession};
use repo_server::error::ApiError;
use rusqlite::{Connection, params};
use serde_json::{Value, json};

const PASSWORD: &str = "correct horse battery";
const OTHER_PASSWORD: &str = "another long password";

fn memory() -> Db {
    Db::open(":memory:").unwrap()
}

fn refused<T>(result: Result<T, ApiError>) -> (u16, String) {
    let error = result.err().expect("must be refused");
    (error.status.as_u16(), error.code)
}

fn is(status: u16, code: &str) -> (u16, String) {
    (status, code.to_string())
}

fn count(db: &Db, sql: &str) -> i64 {
    db.conn().query_row(sql, [], |r| r.get(0)).unwrap()
}

/// A program's session by GitHub, whoever `user_id` is; returns its token.
fn session(db: &Db, user_id: i64, now: i64) -> String {
    let id = format!("{user_id:032x}");
    let token = format!("{id}.{}", "a".repeat(64));
    db.conn()
        .execute(
            "INSERT INTO sessions (id, token_hash, user_id, created_at, expires_at) VALUES (?1, ?2, ?3, ?4, ?5)",
            params![id, sha256_hex(token.as_bytes()), user_id, now, now + 1000],
        )
        .unwrap();
    token
}

fn new_session(id: &str, now: i64) -> NewSession {
    NewSession { id: id.to_string(), token_hash: "hash".to_string(), now, expires_at: 1000 }
}

#[tokio::test]
async fn names_are_compared_without_case() {
    let db = memory();
    let (louis, codes) = accounts::create(&db, "Louis", PASSWORD, 5).await.unwrap();
    assert_eq!((louis.name.as_deref(), louis.publisher.as_str()), (Some("Louis"), "Louis"));
    assert!(louis.github_id.starts_with("local:") && louis.github_id.len() == 38, "{}", louis.github_id);
    assert_eq!(codes.iter().collect::<HashSet<_>>().len(), 10);
    for code in &codes {
        let groups: Vec<&str> = code.split('-').collect();
        assert!(groups.len() == 4 && groups.iter().all(|g| g.len() == 4), "{code}");
        assert!(code.bytes().all(|b| matches!(b, b'A'..=b'Z' | b'2'..=b'7' | b'-')), "{code}");
    }
    assert_eq!(refused(accounts::create(&db, "louis", PASSWORD, 5).await), is(409, "name_taken"));

    let same = accounts::check(&db, "LOUIS", PASSWORD).await.unwrap().unwrap();
    assert_eq!(same.name(), "Louis");
    assert!(accounts::check(&db, "louis", OTHER_PASSWORD).await.unwrap().is_none());
    assert!(accounts::check(&db, "nobody", PASSWORD).await.unwrap().is_none());

    // The table itself holds to it, whoever writes.
    let twice = db.conn().execute(
        "INSERT INTO users (github_id, login, name, created_at, updated_at) VALUES ('9', 'x', 'LOUIS', 0, 0)",
        [],
    );
    assert!(twice.is_err());
}

#[tokio::test]
async fn reserved_and_malformed_names_are_refused() {
    let db = memory();
    let long = "a".repeat(21);
    for name in [
        "admin", "Owner", "gt-beyond", "GT_Beyond", "ai-reviewer", "deleted-account", "deleted_account", "ab", "a b", "",
        &long, "lóuis", "a.b.c", "abc\n",
    ] {
        let (status, _) = refused(accounts::create(&db, name, PASSWORD, 0).await);
        assert_eq!(status, 422, "{name:?}");
    }
    // Characters are counted, not bytes.
    for password in ["123456789", "ééééééééé", &"x".repeat(201)] {
        assert_eq!(refused(accounts::create(&db, "louis", password, 0).await), is(422, "invalid_password"));
    }
    assert_eq!(count(&db, "SELECT COUNT(*) FROM users"), 0);
    accounts::create(&db, &"a".repeat(20), &"é".repeat(200), 0).await.unwrap();
    accounts::create(&db, "a_-", "1234567890", 0).await.unwrap();
}

#[tokio::test]
async fn nothing_secret_is_stored_in_the_clear() {
    let db = memory();
    let (user, codes) = accounts::create(&db, "louis", PASSWORD, 0).await.unwrap();
    let stored: String =
        db.conn().query_row("SELECT password FROM users WHERE id = ?1", [user.id], |r| r.get(0)).unwrap();
    assert!(stored.starts_with("$argon2id$v=19$m=19456,t=2,p=1$"), "{stored}");
    let hashes: HashSet<String> = db
        .conn()
        .prepare("SELECT code_hash FROM recovery_codes WHERE user_id = ?1")
        .unwrap()
        .query_map([user.id], |r| r.get(0))
        .unwrap()
        .collect::<Result<_, _>>()
        .unwrap();
    let expected: HashSet<String> = codes.iter().map(|c| sha256_hex(c.replace('-', "").as_bytes())).collect();
    assert_eq!(hashes, expected);
}

#[tokio::test(flavor = "multi_thread", worker_threads = 2)]
async fn a_code_works_once() {
    let db = Arc::new(memory());
    let (_, codes) = accounts::create(&db, "louis", PASSWORD, 0).await.unwrap();
    // A refused password does not cost the code.
    assert_eq!(refused(accounts::recover(&db, "louis", &codes[0], "short", 1).await), is(422, "invalid_password"));

    let recover = |password: &'static str| {
        let (db, code) = (db.clone(), codes[0].clone());
        tokio::spawn(async move { accounts::recover(&db, "louis", &code, password, 1).await })
    };
    let (one, two) = tokio::join!(recover(OTHER_PASSWORD), recover("a third long password"));
    let (one, two) = (one.unwrap(), two.unwrap());
    assert!(one.is_ok() != two.is_ok(), "{one:?} {two:?}");
    let (password, fresh, late) =
        if one.is_ok() { (OTHER_PASSWORD, one, two) } else { ("a third long password", two, one) };
    assert_eq!(refused(late), is(401, "invalid_code"));
    assert!(accounts::check(&db, "louis", password).await.unwrap().is_some());
    assert!(accounts::check(&db, "louis", PASSWORD).await.unwrap().is_none());

    // The answer's codes replace the old ones, and are read however they are typed.
    let fresh = fresh.unwrap();
    for spent in [&codes[0], &codes[1]] {
        assert_eq!(refused(accounts::recover(&db, "louis", spent, PASSWORD, 2).await), is(401, "invalid_code"));
    }
    let typed = format!(" {} ", fresh[3].to_lowercase().replace('-', " "));
    let last = accounts::recover(&db, "LOUIS", &typed, PASSWORD, 3).await.unwrap();
    assert_eq!(last.len(), 10);
    assert_eq!(count(&db, "SELECT COUNT(*) FROM recovery_codes WHERE used_at IS NULL"), 10);
}

#[tokio::test]
async fn codes_belong_to_one_account_and_new_ones_replace_them() {
    let db = memory();
    let (_, codes) = accounts::create(&db, "louis", PASSWORD, 0).await.unwrap();
    accounts::create(&db, "marie", PASSWORD, 0).await.unwrap();
    // Somebody else's code and an unknown name are answered alike.
    let other = accounts::recover(&db, "marie", &codes[0], OTHER_PASSWORD, 1).await;
    let nobody = accounts::recover(&db, "nobody", &codes[0], OTHER_PASSWORD, 1).await;
    assert_eq!(other.as_ref().unwrap_err().message, nobody.as_ref().unwrap_err().message);
    assert_eq!(refused(other), refused(nobody));

    let proven = accounts::check(&db, "louis", PASSWORD).await.unwrap().unwrap();
    let fresh = accounts::new_codes(&db, &proven, 1).unwrap();
    assert_eq!(fresh.len(), 10);
    assert_eq!(refused(accounts::recover(&db, "louis", &codes[0], OTHER_PASSWORD, 2).await), is(401, "invalid_code"));
    accounts::recover(&db, "louis", &fresh[0], OTHER_PASSWORD, 2).await.unwrap();
}

#[tokio::test]
async fn a_password_checked_before_a_recovery_opens_nothing_after_it() {
    let db = memory();
    let (louis, codes) = accounts::create(&db, "louis", PASSWORD, 0).await.unwrap();
    let thief = accounts::check(&db, "louis", PASSWORD).await.unwrap().unwrap();
    // The same password again: it is the check that is old, not the word.
    let fresh = accounts::recover(&db, "louis", &codes[0], PASSWORD, 1).await.unwrap();
    assert_eq!(refused(accounts::begin_session(&db, &thief, &new_session("s", 1))), is(401, "wrong_login"));
    assert_eq!(refused(accounts::new_codes(&db, &thief, 1)), is(401, "wrong_login"));
    assert_eq!(count(&db, "SELECT COUNT(*) FROM sessions"), 0);

    let owner = accounts::check(&db, "louis", PASSWORD).await.unwrap().unwrap();
    accounts::begin_session(&db, &owner, &new_session("s", 1)).unwrap();
    let opened = db.session_user("s", 1, |_| true).unwrap().unwrap();
    assert_eq!((opened.user.id, opened.site, opened.by_github), (louis.id, true, false));
    // The refused attempt did not replace the codes either.
    accounts::recover(&db, "louis", &fresh[0], OTHER_PASSWORD, 2).await.unwrap();
}

#[tokio::test]
async fn recovering_ends_every_session() {
    let db = memory();
    let (louis, codes) = accounts::create(&db, "louis", PASSWORD, 0).await.unwrap();
    let (marie, _) = accounts::create(&db, "marie", PASSWORD, 0).await.unwrap();
    session(&db, louis.id, 0);
    session(&db, marie.id, 0);
    // A sign-in that was begun before must not end in a session either.
    for user in [&louis, &marie] {
        db.create_exchange_code(&user.id.to_string(), "hash", user.id, None, "uri", "state", "challenge", 0, 1000).unwrap();
    }
    accounts::recover(&db, "louis", &codes[0], OTHER_PASSWORD, 1).await.unwrap();
    let alive = |id: i64| db.session_user(&format!("{id:032x}"), 1, |_| true).unwrap().is_some();
    assert!(!alive(louis.id));
    assert!(alive(marie.id));
    let trade = |id: i64| db.exchange_code(&id.to_string(), |_| true, Some("challenge"), &new_session("new", 1)).unwrap();
    assert!(trade(louis.id).is_none());
    assert_eq!(trade(marie.id).unwrap().id, marie.id);
}

/// The database of the server before accounts, with a GitHub user, a session of his and his mod.
fn old_database(path: &str) {
    std::fs::create_dir_all(std::path::Path::new(path).parent().unwrap()).unwrap();
    let conn = Connection::open(path).unwrap();
    conn.execute_batch(include_str!("../migrations/0001_init.sql")).unwrap();
    conn.execute_batch(
        "DROP TABLE recovery_codes;
         DROP TABLE github_returns;
         INSERT INTO users (github_id, login, created_at, updated_at) VALUES ('1', 'a', 0, 0);
         INSERT INTO mods (id, owner_id, name, author, latest_version, created_at, updated_at)
             VALUES ('m', 1, 'M', 'somebody', '1.0.0', 0, 0);
         INSERT INTO mod_versions (mod_id, version, sha256, package_path, size, scan_json, created_at, review_state)
             VALUES ('m', '1.0.0', 'x', '', 1, '{}', 0, 'approved');",
    )
    .unwrap();
    let token = format!("{}.{}", "1".repeat(32), "a".repeat(64));
    conn.execute(
        "INSERT INTO sessions (id, token_hash, user_id, created_at, expires_at) VALUES (?1, ?2, 1, 0, ?3)",
        params!["1".repeat(32), sha256_hex(token.as_bytes()), i64::MAX],
    )
    .unwrap();
}

#[tokio::test]
async fn an_old_database_keeps_its_users() {
    let h = start_harness_with("accounts-old", |config| old_database(&config.db_path)).await;
    // Opened a second time, as at the next start.
    h.state.db.migrate().unwrap();

    let signed = h.login("old-a", "1", "a").await;
    let before = format!("{}.{}", "1".repeat(32), "a".repeat(64));
    for token in [&signed, &before] {
        let mine = http(&h.base, "GET", "/me/mods", Some(token), None, None).await;
        assert_eq!(mine.status, 200);
        assert_eq!(mine.json()["mods"][0]["mod_data"]["id"], "m");
    }
    let shown = http(&h.base, "GET", "/mods/m", None, None, None).await.json();
    assert_eq!(shown["mod_data"]["publisher"], "a");
    let old_kind = "SELECT COUNT(*) FROM sessions WHERE kind = 'program' AND by_github = 1";
    assert_eq!(count(&h.state.db, old_kind), 2);

    // An older server opens the new database: its own tables, its sign-in, its session.
    let conn = Connection::open(&h.state.config.db_path).unwrap();
    conn.execute_batch(include_str!("../migrations/0001_init.sql")).unwrap();
    conn.execute_batch(
        "INSERT INTO users (github_id, login, is_admin, created_at, updated_at) VALUES ('2', 'b', 0, 0, 0)
             ON CONFLICT(github_id) DO UPDATE SET login = excluded.login;
         INSERT INTO sessions (id, token_hash, user_id, created_at, expires_at)
             SELECT 's', 'h', id, 0, 1 FROM users WHERE login = 'b';
         INSERT INTO ratings (mod_id, version, user_id, rating, created_at, updated_at)
             SELECT 'm', '1.0.0', id, 4, 0, 0 FROM users WHERE login = 'b';",
    )
    .unwrap();
    assert_eq!(count(&h.state.db, old_kind), 3);
    // It adds the columns it misses, which reads the views as well.
    conn.execute_batch("ALTER TABLE mods DROP COLUMN takedown; ALTER TABLE mods ADD COLUMN takedown TEXT").unwrap();
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM counted_ratings"), 1);
}

#[tokio::test]
async fn a_local_account_is_never_admin() {
    let h = start_harness("accounts-admin").await;
    let (user, _) = accounts::create(&h.state.db, "louis", PASSWORD, 0).await.unwrap();
    h.state.db.conn().execute("UPDATE users SET is_admin = 1", []).unwrap();
    let user = h.state.db.find_user_by_id(user.id).unwrap().unwrap();
    let token = session(&h.state.db, user.id, h.state.now());
    let opened = h.state.db.session_user(&format!("{:032x}", user.id), h.state.now(), |_| true).unwrap().unwrap();
    assert!(opened.by_github && !is_admin(&h.state, &opened));
    assert_eq!(http(&h.base, "GET", "/me/mods", Some(&token), None, None).await.status, 200);
    assert_eq!(http(&h.base, "GET", "/admin/pending", Some(&token), None, None).await.status, 403);
    // Nor can the configuration name one.
    let mut config = h.state.config.clone();
    config.admin_ids.insert(user.github_id);
    assert!(config.validate().is_err());
}

#[tokio::test]
async fn the_github_name_of_an_author_cannot_be_registered_by_another() {
    let db = memory();
    let alice = db.upsert_user("100", "Alice", false, 0).unwrap();
    let bob = db.upsert_user("101", "bob", false, 0).unwrap();
    assert_eq!(refused(accounts::create(&db, "alice", PASSWORD, 1).await), is(409, "name_taken"));
    assert_eq!(refused(accounts::claim(&db, bob.id, "alice", PASSWORD, 1).await), is(409, "name_taken"));

    // Renamed on GitHub: the login she is known by stays, and stays hers when somebody else takes it there.
    assert_eq!(db.upsert_user("100", "alice-new", false, 1).unwrap().login, "Alice");
    db.upsert_user("102", "alice", false, 1).unwrap();
    let (named, codes) = accounts::claim(&db, alice.id, "alice", PASSWORD, 2).await.unwrap();
    assert_eq!((named.id, named.github_id.as_str(), named.publisher.as_str()), (alice.id, "100", "alice"));
    assert_eq!(codes.len(), 10);
    assert_eq!(accounts::check(&db, "alice", PASSWORD).await.unwrap().unwrap().name(), "alice");

    // A name is chosen once, and the login stays reserved whatever the name is.
    assert_eq!(refused(accounts::claim(&db, alice.id, "alice2", PASSWORD, 3).await), is(409, "name_set"));
    accounts::claim(&db, bob.id, "racer", PASSWORD, 3).await.unwrap();
    assert_eq!(refused(accounts::create(&db, "BOB", PASSWORD, 3).await), is(409, "name_taken"));
}

#[tokio::test]
async fn a_login_given_to_somebody_else_later_is_marked() {
    let db = memory();
    let shown = |id: i64| db.find_user_by_id(id).unwrap().unwrap().publisher;
    let author = db.upsert_user("100", "Alice", false, 0).unwrap();
    db.upsert_user("100", "alice-new", false, 1).unwrap();
    let newcomer = db.upsert_user("101", "alice", false, 1).unwrap();
    assert_eq!((shown(author.id), newcomer.publisher), ("Alice".into(), "alice (GitHub)".into()));
    // Once the author is shown as something else, nobody can be taken for him; the name stays his.
    accounts::claim(&db, author.id, "racer", PASSWORD, 2).await.unwrap();
    assert_eq!((shown(author.id), shown(newcomer.id)), ("racer".into(), "alice".into()));
    assert_eq!(refused(accounts::claim(&db, newcomer.id, "alice", PASSWORD, 2).await), is(409, "name_taken"));
}

async fn publishers(h: &Harness, owner: &str) -> Vec<String> {
    let list = http(&h.base, "GET", "/mods", None, None, None).await.json();
    let page = http(&h.base, "GET", "/mods/l-mod", None, None, None).await.json();
    let item = http(&h.base, "GET", "/admin/mods/l-mod/1.0.0", Some(owner), None, None).await.json();
    [&list["mods"][0]["publisher"], &page["mod_data"]["publisher"], &item["publisher"]]
        .map(|p| p.as_str().unwrap().to_string())
        .to_vec()
}

#[tokio::test]
async fn a_github_login_that_is_another_accounts_name_is_marked() {
    let h = start_harness("accounts-marked").await;
    let owner = h.login("m-admin", "42", "admin").await;
    let token = h.login("m-louis", "100", "Louis").await;
    let package = make_package(&h.root, "l", "l-mod", "1.0.0", "", &[]);
    let sent = http(&h.base, "POST", "/mods", Some(&token), Some(package), Some("application/octet-stream")).await;
    assert_eq!(sent.status, 201);
    h.approve("l-mod", "1.0.0");
    assert_eq!(publishers(&h, &owner).await, ["Louis"; 3]);

    // A name taken before its GitHub namesake came.
    let db = &h.state.db;
    db.conn().execute("UPDATE users SET login = 'x' WHERE github_id = '100'", []).unwrap();
    accounts::create(db, "louis", PASSWORD, 0).await.unwrap();
    db.conn().execute("UPDATE users SET login = 'Louis' WHERE github_id = '100'", []).unwrap();
    assert_eq!(publishers(&h, &owner).await, ["Louis (GitHub)"; 3]);
    let louis = db.upsert_user("100", "Louis", false, 1).unwrap();
    assert_eq!((louis.login.as_str(), louis.publisher.as_str()), ("Louis", "Louis (GitHub)"));

    // His programs are told the same name as the listing shows.
    db.set_mod_status("l-mod", louis.id, "active", "", 1).unwrap();
    assert_eq!(db.audit_rows(Some("l-mod")).unwrap()[0].admin_login, "Louis (GitHub)");
    assert_eq!(repo_server::db::PublicUser::from(&louis).login, "Louis (GitHub)");

    accounts::claim(db, louis.id, "louis-r", PASSWORD, 2).await.unwrap();
    assert_eq!(publishers(&h, &owner).await, ["louis-r"; 3]);
}

// ---- The routes ----

const SITE_SECRET: &str = "the secret of the site, at least 32 characters";

async fn start_site(name: &str) -> Harness {
    start_harness_with(name, |config| config.site_secret = Some(SITE_SECRET.to_string())).await
}

async fn start_site_with(name: &str, sign_ins: usize) -> Harness {
    start_harness_with(name, |config| {
        config.site_secret = Some(SITE_SECRET.to_string());
        config.signin_rate_limit = sign_ins;
    })
    .await
}

/// What the site sends for a visitor.
async fn site(h: &Harness, method: &str, path: &str, token: Option<&str>, body: Value, visitor: &str) -> HttpResponse {
    let body = (method != "GET").then_some(body);
    call(&h.base, method, path, token, body, &[("x-gtb-site", SITE_SECRET), ("x-gtb-visitor", visitor)]).await
}

async fn post(h: &Harness, path: &str, token: Option<&str>, body: Value) -> HttpResponse {
    call(&h.base, "POST", path, token, Some(body), &[]).await
}

fn told(answer: &HttpResponse) -> (u16, String) {
    (answer.status, answer.json()["error"]["code"].as_str().unwrap_or_default().to_string())
}

fn text(value: &Value) -> String {
    value.as_str().unwrap_or_else(|| panic!("no text: {value}")).to_string()
}

/// Signs up; returns the token and the codes.
async fn sign_up(h: &Harness, name: &str) -> (String, Vec<String>) {
    let made = post(h, "/account", None, json!({"name": name, "password": PASSWORD})).await;
    assert_eq!(made.status, 200, "{}", String::from_utf8_lossy(&made.body));
    let made = made.json();
    assert_eq!(made["name"], name);
    (text(&made["token"]), made["codes"].as_array().unwrap().iter().map(text).collect())
}

async fn sign_in(h: &Harness, name: &str, password: &str) -> HttpResponse {
    post(h, "/account/session", None, json!({"name": name, "password": password})).await
}

async fn account(h: &Harness, token: &str) -> HttpResponse {
    call(&h.base, "GET", "/account", Some(token), None, &[]).await
}

/// Begins at the site and goes to GitHub, where `github_id` allows it; returns where the browser is sent then.
async fn go_to_github(h: &Harness, address: &str, github_id: &str, login: &str) -> HttpResponse {
    let state = query_params(address)["state"].clone();
    let code = format!("code-{state}");
    h.mock.add_code(&code, github_id, login);
    http(&h.base, "GET", &format!("/auth/github/callback?code={code}&state={state}"), None, None, None).await
}

fn returned_code(back: &HttpResponse, purpose: &str) -> String {
    let location = back.header("location").expect("a redirect").to_string();
    assert!(location.starts_with("https://gtbeyond.android-dev-network.win/signin/github?"), "{location}");
    let query = query_params(&location);
    assert_eq!(query["purpose"], purpose);
    query["code"].clone()
}

/// The site gets to say so, and nothing else about it.
fn state_is_lost(back: &HttpResponse) -> bool {
    let site = "https://gtbeyond.android-dev-network.win/signin/github?error=oauth_bad_state";
    back.status == 302 && back.header("location") == Some(site)
}

/// All of the way: start, GitHub, finish.
async fn by_github(h: &Harness, purpose: &str, token: Option<&str>, password: &str, id: &str, login: &str) -> HttpResponse {
    let begun = post(h, "/account/github/start", token, json!({"purpose": purpose, "password": password})).await;
    assert_eq!(begun.status, 200, "{}", String::from_utf8_lossy(&begun.body));
    let begun = begun.json();
    let code = returned_code(&go_to_github(h, &text(&begun["address"]), id, login).await, purpose);
    let body = json!({"code": code, "browser": begun["browser"], "password": password});
    post(h, "/account/github/finish", token, body).await
}

#[tokio::test]
async fn wrong_name_and_wrong_password_answer_alike() {
    let h = start_harness("r-alike").await;
    sign_up(&h, "louis").await;
    let wrong_password = sign_in(&h, "louis", OTHER_PASSWORD).await;
    let malformed = sign_in(&h, &"no such name ".repeat(50), PASSWORD).await;
    let wrong_name = sign_in(&h, "nobody", PASSWORD).await;
    assert_eq!(told(&wrong_name), is(401, "wrong_login"));
    for other in [&wrong_password, &malformed] {
        assert_eq!((other.status, &other.body), (wrong_name.status, &wrong_name.body));
    }
    let right = sign_in(&h, "LOUIS", PASSWORD).await;
    assert_eq!((right.status, right.header("cache-control")), (200, Some("no-store")));
    assert_eq!(right.json()["name"], "louis");
    assert_eq!(account(&h, &text(&right.json()["token"])).await.json(), json!({"name": "louis", "github": null, "rank": "novice", "points": 0}));
}

#[tokio::test]
async fn ten_wrong_passwords_stop_that_address_for_that_name() {
    let h = start_site("r-ten").await;
    sign_up(&h, "louis").await;
    sign_up(&h, "marie").await;
    let try_it = async |name: &str, password: &str, visitor: &str| {
        site(&h, "POST", "/account/session", None, json!({"name": name, "password": password}), visitor).await.status
    };
    // Right ones are not counted.
    for _ in 0..3 {
        assert_eq!(try_it("louis", PASSWORD, "203.0.113.1").await, 200);
    }
    for turn in 0..10 {
        let name = if turn % 2 == 0 { "louis" } else { "LOUIS" };
        assert_eq!(try_it(name, OTHER_PASSWORD, "203.0.113.1").await, 401);
    }
    assert_eq!(try_it("louis", PASSWORD, "203.0.113.1").await, 429);
    assert_eq!(try_it("marie", PASSWORD, "203.0.113.1").await, 200);
    assert_eq!(try_it("louis", PASSWORD, "203.0.113.2").await, 200);
    // A recovery code still helps whoever has run out of guesses.
    let body = json!({"name": "louis", "code": "AAAA", "password": OTHER_PASSWORD});
    assert_eq!(told(&site(&h, "POST", "/account/recover", None, body, "203.0.113.1").await), is(401, "invalid_code"));
}

#[tokio::test]
async fn a_visitor_address_without_the_secret_is_ignored() {
    let h = start_harness_with("r-visitor", |config| {
        config.site_secret = Some(SITE_SECRET.to_string());
        config.signup_rate_limit = 1;
    })
    .await;
    let make = async |name: &str, headers: &[(&str, &str)]| {
        let body = json!({"name": name, "password": PASSWORD});
        call(&h.base, "POST", "/account", None, Some(body), headers).await.status
    };
    assert_eq!(make("louis", &[("x-gtb-visitor", "203.0.113.1")]).await, 200);
    assert_eq!(make("marie", &[("x-gtb-visitor", "203.0.113.2")]).await, 429);
    assert_eq!(make("marie", &[("x-gtb-visitor", "203.0.113.2"), ("x-gtb-site", "a guess")]).await, 429);
    // The site itself counts like anybody else here.
    assert_eq!(make("marie", &[("x-gtb-site", SITE_SECRET)]).await, 429);
    let shown = [("x-gtb-visitor", "203.0.113.2"), ("x-gtb-site", SITE_SECRET)];
    // A name that is taken is no new account and costs none.
    assert_eq!(make("louis", &shown).await, 409);
    assert_eq!(make("marie", &shown).await, 200);
    assert_eq!(make("third", &shown).await, 429);
}

#[tokio::test]
async fn the_site_reads_for_its_cache_without_a_limit() {
    let h = start_harness_with("r-reads", |config| {
        config.site_secret = Some(SITE_SECRET.to_string());
        config.read_rate_limit = 1;
        config.download_rate_limit = 1;
    })
    .await;
    let read = async |headers: &[(&str, &str)]| call(&h.base, "GET", "/mods", None, None, headers).await.status;
    for _ in 0..3 {
        assert_eq!(read(&[("x-gtb-site", SITE_SECRET)]).await, 200);
    }
    assert_eq!([read(&[]).await, read(&[]).await], [200, 429]);
    assert_eq!(read(&[("x-gtb-site", "a guess")]).await, 429);
    let visitor = [("x-gtb-site", SITE_SECRET), ("x-gtb-visitor", "203.0.113.1")];
    assert_eq!([read(&visitor).await, read(&visitor).await], [200, 429]);
    // Pictures have a count of their own: ten for each download allowed.
    h.state.limiter.check("icon:127.0.0.1", h.state.now(), h.state.config.rate_window_secs, 1);
    let picture = async |headers: &[(&str, &str)]| call(&h.base, "GET", "/mods/m/1.0.0/icon", None, None, headers).await.status;
    for _ in 0..9 {
        assert_eq!(picture(&[]).await, 404);
    }
    assert_eq!(picture(&[]).await, 429);
    assert_eq!(picture(&[("x-gtb-site", SITE_SECRET)]).await, 404);
    // No address at all is not the same as one that cannot be read.
    assert_eq!(read(&[("x-gtb-site", SITE_SECRET), ("x-gtb-visitor", "?")]).await, 429);
}

#[tokio::test]
async fn a_program_token_cannot_change_the_account() {
    let h = start_harness("r-program").await;
    let program = h.login("p-1", "100", "alice").await;
    let given = json!({"password": PASSWORD, "name": "alice", "old": PASSWORD, "new": OTHER_PASSWORD, "purpose": "link",
        "redirect_uri": "http://127.0.0.1:1/cb", "state": "client-state-1", "code_challenge": "a".repeat(64)});
    for (method, path) in [
        ("GET", "/account"),
        ("GET", "/account/export"),
        ("DELETE", "/account"),
        ("DELETE", "/account/session"),
        ("POST", "/account/codes"),
        ("POST", "/account/password"),
        ("POST", "/account/name"),
        ("POST", "/account/github/start"),
        ("POST", "/account/github/unlink"),
        ("POST", "/auth/grant"),
    ] {
        let body = (method != "GET").then(|| given.clone());
        let answer = call(&h.base, method, path, Some(&program), body.clone(), &[]).await;
        assert_eq!(told(&answer), is(403, "site_only"), "{method} {path}");
        assert_eq!(call(&h.base, method, path, None, body, &[]).await.status, 401, "{method} {path}");
    }
}

#[tokio::test]
async fn the_password_is_asked_again_and_a_new_one_ends_other_sessions() {
    let h = start_harness("r-password").await;
    let (token, codes) = sign_up(&h, "louis").await;
    let other = text(&sign_in(&h, "louis", PASSWORD).await.json()["token"]);
    let wrong = json!({"password": OTHER_PASSWORD, "old": OTHER_PASSWORD, "new": PASSWORD});
    for path in ["/account/codes", "/account/password"] {
        assert_eq!(told(&post(&h, path, Some(&token), wrong.clone()).await), is(403, "wrong_password"), "{path}");
    }
    let gone = call(&h.base, "DELETE", "/account", Some(&token), Some(wrong), &[]).await;
    assert_eq!(told(&gone), is(403, "wrong_password"));

    let fresh = post(&h, "/account/codes", Some(&token), json!({"password": PASSWORD})).await.json();
    assert!(fresh["codes"].as_array().unwrap().len() == 10 && !fresh.to_string().contains(&codes[0]));
    let short = post(&h, "/account/password", Some(&token), json!({"old": PASSWORD, "new": "short"})).await;
    assert_eq!(told(&short), is(422, "invalid_password"));
    let changed = post(&h, "/account/password", Some(&token), json!({"old": PASSWORD, "new": OTHER_PASSWORD})).await;
    assert_eq!((changed.status, changed.json()["codes"].as_array().unwrap().len()), (200, 10));
    let fresh = changed.json();
    assert_eq!(account(&h, &token).await.status, 200);
    assert_eq!(told(&account(&h, &other).await), is(401, "invalid_token"));
    assert_eq!(sign_in(&h, "louis", PASSWORD).await.status, 401);

    let body = json!({"name": "louis", "code": fresh["codes"][0], "password": PASSWORD});
    assert_eq!(post(&h, "/account/recover", None, body).await.json()["codes"].as_array().unwrap().len(), 10);
    assert_eq!(account(&h, &token).await.status, 401);
    let token = text(&sign_in(&h, "louis", PASSWORD).await.json()["token"]);
    assert_eq!(call(&h.base, "DELETE", "/account/session", Some(&token), None, &[]).await.status, 200);
    assert_eq!(account(&h, &token).await.status, 401);
}

#[tokio::test]
async fn linking_asks_for_the_password() {
    let h = start_harness("r-link").await;
    let (token, _) = sign_up(&h, "louis").await;
    for body in [json!({"purpose": "link"}), json!({"purpose": "link", "password": OTHER_PASSWORD})] {
        assert_eq!(told(&post(&h, "/account/github/start", Some(&token), body).await), is(403, "wrong_password"));
    }
    for purpose in ["program", "admin"] {
        let answer = post(&h, "/account/github/start", Some(&token), json!({"purpose": purpose})).await;
        assert_eq!(told(&answer), is(400, "invalid_purpose"));
    }
    let linked = by_github(&h, "link", Some(&token), PASSWORD, "100", "Louis-GH").await;
    assert_eq!((linked.status, linked.json()), (200, json!({"name": "louis", "github": "Louis-GH"})));
    assert_eq!(account(&h, &token).await.json()["github"], "Louis-GH");
    // GitHub opens the same account now, and a second one cannot be linked.
    let opened = by_github(&h, "sign_in", None, "", "100", "Louis-new").await.json();
    assert_eq!(opened["name"], "louis");
    assert_eq!(account(&h, &text(&opened["token"])).await.json()["github"], "Louis-new");
    let again = post(&h, "/account/github/start", Some(&token), json!({"purpose": "link", "password": PASSWORD})).await;
    assert_eq!(told(&again), is(409, "github_linked"));
}

#[tokio::test]
async fn a_github_address_begun_in_another_browser_is_refused() {
    let h = start_harness("r-browser").await;
    let (thief, _) = sign_up(&h, "thief").await;
    for (purpose, token) in [("sign_in", None), ("link", Some(thief.as_str()))] {
        let start = json!({"purpose": purpose, "password": PASSWORD});
        let begun = post(&h, "/account/github/start", token, start.clone()).await.json();
        let victims = post(&h, "/account/github/start", token, start).await.json();
        let code = returned_code(&go_to_github(&h, &text(&begun["address"]), "100", "alice").await, purpose);
        // The browser it came back to has the secret of its own sign-in, or none.
        for browser in [&victims["browser"], &begun["browser"]] {
            let answer = post(&h, "/account/github/finish", token, json!({"code": code, "browser": browser})).await;
            assert_eq!(told(&answer), is(401, "invalid_github_code"), "{purpose}: used up by the first try");
        }
    }
    // Neither made an account, and the code is none a program could trade.
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM users"), 1);
    let begun = post(&h, "/account/github/start", None, json!({"purpose": "sign_in"})).await.json();
    let code = returned_code(&go_to_github(&h, &text(&begun["address"]), "100", "alice").await, "sign_in");
    assert_eq!(post(&h, "/auth/exchange", None, json!({"code": code, "code_verifier": VERIFIER})).await.status, 401);

    // A link begun by one account is not finished by the session of another.
    let begun = post(&h, "/account/github/start", Some(&thief), json!({"purpose": "link", "password": PASSWORD})).await.json();
    let code = returned_code(&go_to_github(&h, &text(&begun["address"]), "100", "alice").await, "link");
    let (other, _) = sign_up(&h, "marie").await;
    let body = json!({"code": code, "browser": begun["browser"]});
    assert_eq!(post(&h, "/account/github/finish", None, body.clone()).await.status, 401);
    assert_eq!(told(&post(&h, "/account/github/finish", Some(&other), body).await), is(401, "invalid_github_code"));
}

#[tokio::test]
async fn cancelling_at_github_goes_back_to_the_site() {
    let h = start_harness("r-cancel").await;
    let begun = post(&h, "/account/github/start", None, json!({"purpose": "sign_in"})).await.json();
    let state = query_params(&text(&begun["address"]))["state"].clone();
    for (query, error) in [("error=access_denied", "github_denied"), ("code=unknown", "oauth_failed")] {
        let back = http(&h.base, "GET", &format!("/auth/github/callback?{query}&state={state}"), None, None, None).await;
        let query = query_params(back.header("location").unwrap());
        assert_eq!((back.status, query["error"].as_str(), query["purpose"].as_str()), (302, error, "sign_in"));
    }
    // Used up now, whether with a code or cancelled; and one that is too old.
    let callback = async |query: String| http(&h.base, "GET", &format!("/auth/github/callback?{query}"), None, None, None).await;
    assert!(state_is_lost(&callback(format!("code=x&state={state}")).await));
    assert!(state_is_lost(&callback(format!("error=access_denied&state={state}")).await));
    let begun = post(&h, "/account/github/start", None, json!({"purpose": "sign_in"})).await.json();
    h.state.db.conn().execute("UPDATE oauth_states SET expires_at = 1", []).unwrap();
    assert!(state_is_lost(&go_to_github(&h, &text(&begun["address"]), "100", "alice").await));
    // A program's sign-in, or none that is known, keeps its answer.
    assert_eq!(told(&callback("code=x&state=unknown".to_string()).await), is(400, "oauth_bad_state"));
}

#[tokio::test]
async fn github_resets_a_lost_password() {
    let h = start_harness("r-reset").await;
    let (token, _) = sign_up(&h, "louis").await;
    let unknown = by_github(&h, "reset", None, OTHER_PASSWORD, "100", "louis-gh").await;
    assert_eq!(told(&unknown), is(404, "no_account"));
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "100", "louis-gh").await.status, 200);

    let begun = post(&h, "/account/github/start", None, json!({"purpose": "reset"})).await.json();
    let code = returned_code(&go_to_github(&h, &text(&begun["address"]), "100", "louis-gh").await, "reset");
    let finish = async |password: Value| {
        post(&h, "/account/github/finish", None, json!({"code": code, "browser": begun["browser"], "password": password})).await
    };
    // A password that will not do does not use the code up.
    for bad in [Value::Null, json!("short")] {
        assert_eq!(told(&finish(bad).await), is(422, "invalid_password"));
    }
    let done = finish(json!(OTHER_PASSWORD)).await.json();
    assert_eq!(done["name"], "louis");
    assert_eq!(account(&h, &text(&done["token"])).await.status, 200);
    assert_eq!(account(&h, &token).await.status, 401, "every session of before is over");
    assert_eq!(sign_in(&h, "louis", PASSWORD).await.status, 401);
    assert_eq!(sign_in(&h, "louis", OTHER_PASSWORD).await.status, 200);
    assert_eq!(told(&finish(json!(PASSWORD)).await), is(401, "invalid_github_code"));

    // An author of today has no password to reset yet.
    h.login("r-alice", "101", "alice").await;
    assert_eq!(told(&by_github(&h, "reset", None, PASSWORD, "101", "alice").await), is(409, "name_needed"));
}

#[tokio::test]
async fn an_author_of_today_chooses_a_name() {
    let h = start_harness("r-author").await;
    h.login("a-1", "100", "alice").await;
    let opened = by_github(&h, "sign_in", None, "", "100", "alice").await.json();
    assert_eq!(opened["name"], Value::Null);
    let token = text(&opened["token"]);
    assert_eq!(account(&h, &token).await.json(), json!({"name": null, "github": "alice", "rank": "novice", "points": 0}));
    // Nothing can be proven with a password that is not there.
    assert_eq!(told(&post(&h, "/account/codes", Some(&token), json!({"password": ""})).await), is(403, "wrong_password"));
    let body = json!({"name": "alice", "password": PASSWORD});
    let named = post(&h, "/account/name", Some(&token), body.clone()).await.json();
    assert_eq!((&named["name"], named["codes"].as_array().unwrap().len()), (&json!("alice"), 10));
    assert_eq!(told(&post(&h, "/account/name", Some(&token), body).await), is(409, "name_set"));
    assert_eq!(sign_in(&h, "alice", PASSWORD).await.status, 200);
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM users"), 1);
}

/// The Studio's way: start, the site's sign-in, grant, and back with a code; returns the token.
async fn grant(h: &Harness, session: &str) -> String {
    text(&granted(h, session).await["token"])
}

/// [`grant`], with all that the program is told.
async fn granted(h: &Harness, session: &str) -> Value {
    let (back, state) = ("http://127.0.0.1:45678/cb", "client-state-1");
    let challenge = sha256_hex(VERIFIER.as_bytes());
    let query = format!("redirect_uri={}&state={state}&code_challenge={challenge}", percent_encode(back));
    let start = http(&h.base, "GET", &format!("/auth/start?{query}"), None, None, None).await;
    assert_eq!(start.header("location").unwrap(), format!("https://gtbeyond.android-dev-network.win/signin?{query}"));
    let body = json!({"redirect_uri": back, "state": state, "code_challenge": challenge});
    let granted = post(h, "/auth/grant", Some(session), body).await;
    assert_eq!(granted.status, 200, "{}", String::from_utf8_lossy(&granted.body));
    let code = text(&granted.json()["code"]);
    let done = post(h, "/auth/exchange", None, json!({"code": code, "code_verifier": VERIFIER})).await;
    assert_eq!(done.status, 200);
    assert_eq!(done.json()["token_type"], "bearer");
    done.json()
}

#[tokio::test]
async fn the_studio_signs_in_by_the_site() {
    let h = start_harness("r-studio").await;
    let (session, _) = sign_up(&h, "louis").await;
    let program = grant(&h, &session).await;
    assert_eq!(http(&h.base, "GET", "/me/mods", Some(&program), None, None).await.status, 200);
    assert_eq!(told(&account(&h, &program).await), is(403, "site_only"));

    let challenge = sha256_hex(VERIFIER.as_bytes());
    let given = |uri: &str| json!({"redirect_uri": uri, "state": "client-state-1", "code_challenge": challenge});
    let elsewhere = post(&h, "/auth/grant", Some(&session), given("https://evil.example/cb")).await;
    assert_eq!(told(&elsewhere), is(400, "invalid_redirect_uri"));
    let path = "/auth/start?redirect_uri=https%3A%2F%2Fevil.example%2Fcb&state=client-state-1&code_challenge=x";
    assert_eq!(told(&http(&h.base, "GET", path, None, None, None).await), is(400, "invalid_redirect_uri"));
    // Without the verifier the code is worth nothing, and is used up.
    let code = post(&h, "/auth/grant", Some(&session), given("http://127.0.0.1:1/cb")).await.json()["code"].clone();
    for verifier in ["another", VERIFIER] {
        let answer = post(&h, "/auth/exchange", None, json!({"code": code, "code_verifier": verifier})).await;
        assert_eq!(told(&answer), is(401, "invalid_exchange_code"));
    }
}

#[tokio::test]
async fn a_password_session_of_the_owner_is_no_admin() {
    let h = start_harness("r-owner").await;
    let admin = async |token: &str| http(&h.base, "GET", "/admin/pending", Some(token), None, None).await.status;
    let by_hub = text(&by_github(&h, "sign_in", None, "", "42", "admin-gh").await.json()["token"]);
    assert_eq!(post(&h, "/account/name", Some(&by_hub), json!({"name": "speedwell", "password": PASSWORD})).await.status, 200);
    let by_password = text(&sign_in(&h, "speedwell", PASSWORD).await.json()["token"]);
    assert_eq!((admin(&by_hub).await, admin(&by_password).await), (200, 403));
    // A program's session has what the one that allowed it had.
    assert_eq!((admin(&grant(&h, &by_hub).await).await, admin(&grant(&h, &by_password).await).await), (200, 403));
    let told_admin = [&granted(&h, &by_hub).await, &granted(&h, &by_password).await].map(|told| told["user"]["is_admin"].clone());
    assert_eq!(told_admin, [json!(true), json!(false)]);
    // GitHub's own way for programs, as `gtmod admin login` takes it.
    assert_eq!(admin(&h.login("o-1", "42", "admin-gh").await).await, 200);

    // Linking makes the account the owner's, not the session that did it.
    let h = start_harness("r-owner-links").await;
    let (token, _) = sign_up(&h, "speedwell").await;
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "42", "admin-gh").await.status, 200);
    assert_eq!(http(&h.base, "GET", "/admin/pending", Some(&token), None, None).await.status, 403);
}

async fn upload(h: &Harness, token: &str, id: &str) -> HttpResponse {
    let package = make_package(&h.root, id, id, "1.0.0", "", &[]);
    http(&h.base, "POST", "/mods", Some(token), Some(package), Some("application/octet-stream")).await
}

#[tokio::test]
async fn no_upload_without_github() {
    let h = start_harness("r-upload").await;
    let (token, _) = sign_up(&h, "louis").await;
    assert_eq!(told(&upload(&h, &token, "u-mod").await), is(403, "github_needed"));
    let package = make_package(&h.root, "v", "u-mod", "1.0.1", "", &[]);
    let version =
        http(&h.base, "POST", "/mods/u-mod/versions", Some(&token), Some(package), Some("application/octet-stream")).await;
    assert_eq!(told(&version), is(403, "github_needed"));
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "100", "louis-gh").await.status, 200);
    assert_eq!(upload(&h, &token, "u-mod").await.status, 201);
}

#[tokio::test]
async fn a_github_account_in_use_cannot_be_linked_again() {
    let h = start_harness("r-in-use").await;
    h.login("i-1", "100", "alice").await;
    let (token, _) = sign_up(&h, "louis").await;
    let taken = by_github(&h, "link", Some(&token), PASSWORD, "100", "alice").await;
    assert_eq!(told(&taken), is(409, "github_in_use"));
    assert_eq!(account(&h, &token).await.json()["github"], Value::Null);
}

#[tokio::test]
async fn a_link_begun_before_a_recovery_cannot_be_finished_after_it() {
    let h = start_harness("r-link-late").await;
    let (thief, codes) = sign_up(&h, "louis").await;
    let begin = async |token: &str, password: &str| {
        post(&h, "/account/github/start", Some(token), json!({"purpose": "link", "password": password})).await.json()
    };
    // One still waits for GitHub, of the other the answer is in.
    let waiting = begin(&thief, PASSWORD).await;
    let answered = begin(&thief, PASSWORD).await;
    let code = returned_code(&go_to_github(&h, &text(&answered["address"]), "666", "thief").await, "link");
    let body = json!({"name": "louis", "code": codes[0], "password": OTHER_PASSWORD});
    let codes = post(&h, "/account/recover", None, body).await.json()["codes"].clone();
    assert_eq!(codes.as_array().unwrap().len(), 10);

    let late = go_to_github(&h, &text(&waiting["address"]), "666", "thief").await;
    assert!(state_is_lost(&late));
    let owner = text(&sign_in(&h, "louis", OTHER_PASSWORD).await.json()["token"]);
    for token in [&thief, &owner] {
        let body = json!({"code": code, "browser": answered["browser"]});
        assert_eq!(told(&post(&h, "/account/github/finish", Some(token), body).await), is(401, "invalid_github_code"));
    }

    // New codes and a changed password end links too, although this session goes on. The last one
    // was being asked about at GitHub just then: neither state nor answer was stored.
    for (path, change) in [
        ("/account/codes", json!({"password": OTHER_PASSWORD})),
        ("/account/password", json!({"old": OTHER_PASSWORD, "new": OTHER_PASSWORD})),
    ] {
        let begun = begin(&owner, OTHER_PASSWORD).await;
        assert_eq!(post(&h, path, Some(&owner), change).await.status, 200);
        assert!(state_is_lost(&go_to_github(&h, &text(&begun["address"]), "666", "thief").await));
    }
    let begun = begin(&owner, OTHER_PASSWORD).await;
    let (db, now) = (&h.state.db, h.state.now());
    let state = db.take_oauth_state(&sha256_hex(query_params(&text(&begun["address"]))["state"].as_bytes()), now).unwrap().unwrap();
    let change = json!({"old": OTHER_PASSWORD, "new": PASSWORD});
    assert_eq!(post(&h, "/account/password", Some(&owner), change).await.status, 200);
    let code = format!("{}.{}", "b".repeat(32), "c".repeat(64));
    let back = GithubReturn {
        id: "b".repeat(32),
        code_hash: sha256_hex(code.as_bytes()),
        browser_hash: state.browser_hash,
        purpose: state.purpose,
        user_id: state.user_id,
        proof: state.proof,
        github_id: "666".to_string(),
        github_login: "thief".to_string(),
        expires_at: now + 100,
    };
    db.create_github_return(&back, now).unwrap();
    let body = json!({"code": code, "browser": begun["browser"]});
    assert_eq!(told(&post(&h, "/account/github/finish", Some(&owner), body).await), is(401, "invalid_github_code"));
    assert_eq!(account(&h, &owner).await.json()["github"], Value::Null);
}

#[tokio::test]
async fn deleting_keeps_approved_mods_without_a_name() {
    let h = start_harness("r-delete").await;
    let owner = h.login("d-owner", "42", "admin").await;
    let mut tokens = Vec::new();
    for (name, github) in [("louis", "100"), ("marie", "101")] {
        let (token, _) = sign_up(&h, name).await;
        assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, github, &format!("{name}-gh")).await.status, 200);
        assert_eq!(upload(&h, &token, &format!("{name}-live")).await.status, 201);
        h.approve(&format!("{name}-live"), "1.0.0");
        assert_eq!(upload(&h, &token, &format!("{name}-waits")).await.status, 201);
        tokens.push(token);
    }
    for token in &tokens {
        let rate = post(&h, "/mods/louis-live/1.0.0/rating", Some(token), json!({"rating": 5})).await;
        assert_eq!(rate.status, 200);
    }
    // Both say the same of the same mod.
    for token in &tokens {
        let report = json!({"reason": "broken", "details": "my car, my words"});
        assert_eq!(post(&h, "/mods/louis-live/1.0.0/report", Some(token), report).await.status, 201);
    }
    let program = grant(&h, &tokens[0]).await;
    assert_eq!(count_stored_packages(&h.root), 4);
    for token in &tokens {
        let gone = call(&h.base, "DELETE", "/account", Some(token), Some(json!({"password": PASSWORD})), &[]).await;
        assert_eq!((gone.status, gone.json()), (200, json!({})));
    }
    for token in tokens.iter().chain([&program]) {
        assert_eq!(http(&h.base, "GET", "/me/mods", Some(token), None, None).await.status, 401);
    }
    let list = http(&h.base, "GET", "/mods", None, None, None).await.json();
    assert_eq!(list["total"], 2);
    for shown in list["mods"].as_array().unwrap() {
        assert_eq!(shown["publisher"], "deleted account", "both the same, and neither marked");
        assert_eq!(shown["ratings"]["count"], 0);
    }
    assert_eq!(http(&h.base, "GET", "/mods/louis-live/1.0.0/download", None, None, None).await.status, 200);
    assert_eq!(count_stored_packages(&h.root), 2, "what waited is gone");
    let waiting = http(&h.base, "GET", "/admin/pending", Some(&owner), None, None).await.json();
    assert!(!waiting.to_string().contains("waits"), "{waiting}");
    // Of `github_id` only the beginning: random digits may hold any number.
    let kept: String = h
        .state
        .db
        .conn()
        .query_row("SELECT group_concat(quote(login) || quote(name) || quote(password) || quote(github) || substr(github_id, 1, 8)) FROM users WHERE id != 1", [], |r| r.get(0))
        .unwrap();
    assert!(!["louis", "marie", "argon2", "100", "101"].iter().any(|word| kept.contains(word)), "{kept}");

    let reports = "SELECT COUNT(*) FROM reports WHERE reason = 'broken' AND ";
    assert_eq!(count(&h.state.db, &format!("{reports} details = '' AND reporter_key LIKE 'deleted:%'")), 2);

    // Name and GitHub account are free again, and what comes with them is a new account.
    let (token, _) = sign_up(&h, "louis").await;
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "100", "louis-gh").await.status, 200);
    assert_eq!(http(&h.base, "GET", "/me/mods", Some(&token), None, None).await.json(), json!({"mods": []}));
}

#[tokio::test]
async fn deleting_an_account_does_not_lift_its_ban() {
    let h = start_harness("r-delete-banned").await;
    let (token, _) = sign_up(&h, "louis").await;
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "100", "louis-gh").await.status, 200);
    let owner = h.state.db.upsert_user("42", "admin", true, 0).unwrap().id;
    let banned = h.state.db.conn().query_row("SELECT id FROM users WHERE name = 'louis'", [], |r| r.get(0)).unwrap();
    h.state.db.set_banned(banned, true, owner, "", 0).unwrap();
    // An upload it had begun goes with it.
    let id: i64 = banned;
    let begun = h.state.config.quarantine_dir.join(format!("part-{id}-1000-{}", "0".repeat(64)));
    std::fs::write(&begun, b"a").unwrap();
    let gone = call(&h.base, "DELETE", "/account", Some(&token), Some(json!({"password": PASSWORD})), &[]).await;
    assert_eq!(gone.status, 200);
    assert!(!begun.exists());
    let again = h.login("b-1", "100", "louis-gh").await;
    assert_eq!(told(&upload(&h, &again, "b-mod").await), is(403, "banned"));
}

#[tokio::test]
async fn export_holds_no_hash() {
    let h = start_harness("r-export").await;
    let (token, codes) = sign_up(&h, "louis").await;
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "100", "louis-gh").await.status, 200);
    assert_eq!(upload(&h, &token, "e-mod").await.status, 201);
    h.approve("e-mod", "1.0.0");
    assert_eq!(post(&h, "/mods/e-mod/1.0.0/rating", Some(&token), json!({"rating": 4})).await.status, 200);
    let report = json!({"reason": "broken", "details": "it \"stops\""});
    assert_eq!(post(&h, "/mods/e-mod/1.0.0/report", Some(&token), report).await.status, 201);

    let owner = h.login("e-owner", "42", "the-admin").await;
    let id: i64 = h.state.db.conn().query_row("SELECT id FROM users WHERE name = 'louis'", [], |r| r.get(0)).unwrap();
    let ban = json!({"banned": true, "reason": "stolen cars"});
    assert_eq!(post(&h, &format!("/admin/users/{id}/ban"), Some(&owner), ban).await.status, 200);

    let answer = call(&h.base, "GET", "/account/export", Some(&token), None, &[]).await;
    let export = answer.json();
    assert_eq!((&export["name"], &export["github"]), (&json!("louis"), &json!({"id": "100", "login": "louis-gh"})));
    assert_eq!(export["mods"][0]["versions"][0]["version"], "1.0.0");
    assert_eq!((&export["ratings"][0]["rating"], &export["reports"][0]["details"]), (&json!(4), &json!("it \"stops\"")));
    assert_eq!((&export["recovery_codes"]["left"], &export["banned"]), (&json!(10), &json!(true)));
    assert_eq!((&export["bans"][0]["action"], &export["bans"][0]["reason"]), (&json!("ban"), &json!("stolen cars")));
    assert!(!export.to_string().contains("the-admin"), "{export}");
    assert_eq!((&export["sessions"][0]["kind"], &export["sessions"][0]["by_github"]), (&json!("site"), &json!(false)));

    let said = String::from_utf8(answer.body).unwrap();
    let stored: Vec<String> = h
        .state
        .db
        .conn()
        .prepare("SELECT password FROM users WHERE password IS NOT NULL UNION SELECT code_hash FROM recovery_codes UNION SELECT token_hash FROM sessions UNION SELECT id FROM sessions")
        .unwrap()
        .query_map([], |r| r.get(0))
        .unwrap()
        .collect::<Result<_, _>>()
        .unwrap();
    assert!(stored.len() >= 13, "{stored:?}");
    for secret in stored.iter().chain(&codes).chain([&token]) {
        assert!(!said.contains(secret), "{secret} in {said}");
    }
}

#[tokio::test]
async fn too_many_sign_ins_at_once_are_told_to_wait() {
    let h = start_harness_with("r-busy", |config| config.signin_rate_limit = 1000).await;
    sign_up(&h, "louis").await;
    // Two are worked on and sixteen wait.
    let all = futures_util::future::join_all((0..60).map(|n| {
        let body = json!({"name": format!("nobody-{n}"), "password": PASSWORD});
        call(&h.base, "POST", "/account/session", None, Some(body), &[]).boxed()
    }))
    .await;
    let (busy, answered): (Vec<_>, Vec<_>) = all.iter().partition(|answer| answer.status == 503);
    assert!(answered.len() >= 18 && answered.iter().all(|answer| answer.status == 401), "{}", answered.len());
    assert!(!busy.is_empty());
    for answer in busy {
        assert_eq!((told(answer), answer.header("retry-after")), (is(503, "busy"), Some("5")));
    }
    // Everybody left the queue again.
    assert_eq!(sign_in(&h, "louis", PASSWORD).await.status, 200);
}

#[tokio::test]
async fn unlinking_shuts_out_who_came_by_github() {
    let h = start_harness("r-unlink").await;
    // The thief knew the password and linked his GitHub; the owner recovers and sees it.
    let (_, codes) = sign_up(&h, "louis").await;
    let first = text(&sign_in(&h, "louis", PASSWORD).await.json()["token"]);
    assert_eq!(by_github(&h, "link", Some(&first), PASSWORD, "666", "thief").await.status, 200);
    let body = json!({"name": "louis", "code": codes[0], "password": OTHER_PASSWORD});
    assert_eq!(post(&h, "/account/recover", None, body).await.json()["github"], "thief");
    let owner = text(&sign_in(&h, "louis", OTHER_PASSWORD).await.json()["token"]);
    let thief = text(&by_github(&h, "sign_in", None, "", "666", "thief").await.json()["token"]);
    let thiefs_program = grant(&h, &thief).await;
    assert_eq!(upload(&h, &owner, "k-mod").await.status, 201);
    // A code he has not traded yet.
    let challenge = sha256_hex(VERIFIER.as_bytes());
    let given = json!({"redirect_uri": "http://127.0.0.1:1/cb", "state": "client-state-1", "code_challenge": challenge});
    let code = post(&h, "/auth/grant", Some(&thief), given).await.json()["code"].clone();

    let unlink = async |token: &str, password: &str| {
        call(&h.base, "POST", "/account/github/unlink", Some(token), Some(json!({"password": password})), &[]).await
    };
    assert_eq!(told(&unlink(&owner, PASSWORD).await), is(403, "wrong_password"));
    assert_eq!(told(&unlink(&thiefs_program, OTHER_PASSWORD).await), is(403, "site_only"));
    assert_eq!(unlink(&owner, OTHER_PASSWORD).await.status, 200);
    assert_eq!(account(&h, &owner).await.json()["github"], Value::Null);
    for token in [&thief, &thiefs_program] {
        assert_eq!(http(&h.base, "GET", "/me/mods", Some(token), None, None).await.status, 401);
    }
    assert_eq!(post(&h, "/auth/exchange", None, json!({"code": code, "code_verifier": VERIFIER})).await.status, 401);
    assert_eq!(told(&by_github(&h, "reset", None, PASSWORD, "666", "thief").await), is(404, "no_account"));
    assert_eq!(told(&unlink(&owner, OTHER_PASSWORD).await), is(409, "github_not_linked"));

    // The mods stay his, new ones need a link; the other GitHub account is free.
    let mine = http(&h.base, "GET", "/me/mods", Some(&owner), None, None).await.json();
    assert_eq!(mine["mods"][0]["mod_data"]["publisher"], "louis");
    assert_eq!(told(&upload(&h, &owner, "k-mod2").await), is(403, "github_needed"));
    assert_eq!(by_github(&h, "link", Some(&owner), OTHER_PASSWORD, "100", "louis-gh").await.status, 200);
    assert_eq!(upload(&h, &owner, "k-mod2").await.status, 201);
    let (marie, _) = sign_up(&h, "marie").await;
    assert_eq!(by_github(&h, "link", Some(&marie), PASSWORD, "666", "thief").await.status, 200);

    // Without a password nothing would open the account any more.
    let author = text(&by_github(&h, "sign_in", None, "", "101", "alice").await.json()["token"]);
    assert_eq!(told(&unlink(&author, "").await), is(409, "name_needed"));
    // And a ban is not shaken off by a new account of the same GitHub user.
    h.state.db.conn().execute("UPDATE users SET banned = 1 WHERE name = 'marie'", []).unwrap();
    assert_eq!(told(&unlink(&marie, PASSWORD).await), is(403, "banned"));
}

#[tokio::test]
async fn unlinking_the_owners_github_takes_the_admin_rights() {
    let h = start_harness("r-unlink-admin").await;
    let admin = async |token: &str| http(&h.base, "GET", "/admin/pending", Some(token), None, None).await.status;
    let site = text(&by_github(&h, "sign_in", None, "", "42", "admin-gh").await.json()["token"]);
    assert_eq!(post(&h, "/account/name", Some(&site), json!({"name": "speedwell", "password": PASSWORD})).await.status, 200);
    let program = h.login("u-1", "42", "admin-gh").await;
    assert_eq!((admin(&site).await, admin(&program).await), (200, 200));
    let done = post(&h, "/account/github/unlink", Some(&site), json!({"password": PASSWORD})).await;
    assert_eq!(done.status, 200);
    // This session goes on, but no longer as one by GitHub.
    assert_eq!((admin(&site).await, admin(&program).await), (403, 401));
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM sessions WHERE by_github = 1"), 0);
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM users WHERE is_admin = 1"), 0);
    // Linked again, it is still a session by password.
    assert_eq!(by_github(&h, "link", Some(&site), PASSWORD, "42", "admin-gh").await.status, 200);
    assert_eq!(admin(&site).await, 403);
}

#[tokio::test]
async fn a_password_checked_before_a_recovery_does_not_unlink() {
    let db = memory();
    let (louis, codes) = accounts::create(&db, "louis", PASSWORD, 0).await.unwrap();
    db.conn().execute("UPDATE users SET github_id = '100', github = 'louis-gh'", []).unwrap();
    let old = accounts::check(&db, "louis", PASSWORD).await.unwrap().unwrap();
    accounts::recover(&db, "louis", &codes[0], PASSWORD, 1).await.unwrap();
    session(&db, louis.id, 1);
    let open = db.session_user(&format!("{:032x}", louis.id), 1, |_| true).unwrap().unwrap();
    assert_eq!(refused(accounts::unlink_github(&db, &open, &old, 1)), is(401, "wrong_login"));
    assert_eq!(db.find_user_by_id(louis.id).unwrap().unwrap().github.as_deref(), Some("louis-gh"));
}

#[tokio::test]
async fn old_codes_end_when_the_owner_takes_his_account_back() {
    let h = start_harness("r-old-codes").await;
    let (token, _) = sign_up(&h, "louis").await;
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "100", "louis-gh").await.status, 200);
    for way in ["password", "reset", "unlink"] {
        // What a thief who knows the password made for later.
        let token = text(&sign_in(&h, "louis", PASSWORD).await.json()["token"]);
        let old = post(&h, "/account/codes", Some(&token), json!({"password": PASSWORD})).await.json()["codes"][0].clone();
        let answer = match way {
            "password" => post(&h, "/account/password", Some(&token), json!({"old": PASSWORD, "new": PASSWORD})).await,
            "reset" => by_github(&h, "reset", None, PASSWORD, "100", "louis-gh").await,
            _ => post(&h, "/account/github/unlink", Some(&token), json!({"password": PASSWORD})).await,
        };
        assert_eq!(answer.status, 200, "{way}");
        let with = |code: &Value| json!({"name": "louis", "code": code, "password": PASSWORD});
        assert_eq!(told(&post(&h, "/account/recover", None, with(&old)).await), is(401, "invalid_code"), "{way}");
        assert_eq!(answer.json()["codes"].as_array().unwrap().len(), 10, "{way}");
        assert_eq!(post(&h, "/account/recover", None, with(&answer.json()["codes"][0])).await.status, 200, "{way}");
    }
}

#[tokio::test]
async fn the_password_asked_again_is_counted_for_session_and_address() {
    let h = start_site_with("r-confirm", 5).await;
    let made = site(&h, "POST", "/account", None, json!({"name": "louis", "password": PASSWORD}), "203.0.113.1").await;
    let codes = async |token: &str, visitor: &str| {
        site(&h, "POST", "/account/codes", Some(token), json!({"password": PASSWORD}), visitor).await.status
    };
    let token = text(&made.json()["token"]);
    // Right ones count too, from another address each time.
    for (n, status) in [200, 200, 200, 200, 200, 429].into_iter().enumerate() {
        assert_eq!(codes(&token, &format!("203.0.113.{n}")).await, status, "{n}");
    }
    // One address has no more for having many sessions.
    let body = json!({"name": "louis", "password": PASSWORD});
    for status in [200, 200, 200, 200, 200] {
        let session = site(&h, "POST", "/account/session", None, body.clone(), "203.0.113.50").await.json();
        assert_eq!(codes(&text(&session["token"]), "203.0.113.50").await, status);
    }
    let session = site(&h, "POST", "/account/session", None, body, "203.0.113.51").await.json();
    assert_eq!(codes(&text(&session["token"]), "203.0.113.50").await, 429);
    assert_eq!(codes(&text(&session["token"]), "203.0.113.51").await, 200);
}

#[tokio::test]
async fn a_thiefs_wrong_passwords_do_not_keep_the_owner_from_unlinking() {
    let h = start_site("r-thief-limit").await;
    let (owner, _) = sign_up(&h, "louis").await;
    assert_eq!(by_github(&h, "link", Some(&owner), PASSWORD, "666", "thief").await.status, 200);
    let thief = text(&by_github(&h, "sign_in", None, "", "666", "thief").await.json()["token"]);
    let unlink = async |token: &str, password: &str, visitor: &str| {
        site(&h, "POST", "/account/github/unlink", Some(token), json!({"password": password}), visitor).await.status
    };
    for _ in 0..10 {
        assert_eq!(unlink(&thief, OTHER_PASSWORD, "203.0.113.66").await, 403);
    }
    while unlink(&thief, OTHER_PASSWORD, "203.0.113.66").await != 429 {}
    for _ in 0..30 {
        assert_eq!(unlink(&thief, OTHER_PASSWORD, "203.0.113.66").await, 429);
    }
    assert_eq!(unlink(&owner, PASSWORD, "203.0.113.1").await, 200);
}

#[tokio::test]
async fn who_was_told_to_wait_has_not_had_his_try() {
    let h = start_site_with("r-busy-count", 40).await;
    sign_up(&h, "louis").await;
    let all = futures_util::future::join_all((0..40).map(|n| {
        let body = json!({"name": format!("nobody-{n}"), "password": PASSWORD});
        call(&h.base, "POST", "/account/session", None, Some(body), &[]).boxed()
    }))
    .await;
    let busy = all.iter().filter(|answer| answer.status == 503).count();
    assert!(busy > 0 && all.iter().all(|answer| answer.status != 429));
    for _ in 0..busy {
        assert_eq!(sign_in(&h, "louis", PASSWORD).await.status, 200);
    }
    assert_eq!(sign_in(&h, "louis", PASSWORD).await.status, 429);
}

/// The notes on restoring a backup say how to delete an account once more. The public repository has no notes.
#[tokio::test]
async fn the_notes_delete_an_account_again() {
    let Ok(notes) = std::fs::read_to_string(concat!(env!("CARGO_MANIFEST_DIR"), "/deploy/README.md")) else { return };
    let h = start_harness("r-notes").await;
    let (token, _) = sign_up(&h, "louis").await;
    assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, "100", "louis-gh").await.status, 200);
    assert_eq!(upload(&h, &token, "n-live").await.status, 201);
    h.approve("n-live", "1.0.0");
    assert_eq!(upload(&h, &token, "n-waits").await.status, 201);
    let report = json!({"reason": "broken", "details": "my words"});
    assert_eq!(post(&h, "/mods/n-live/1.0.0/report", Some(&token), report).await.status, 201);

    page_with_picture(&h, &token, "n-live", 7).await;

    let sql = notes.split_once("For each `delete` of").unwrap().1.split_once("repo.sqlite3 \"").unwrap().1;
    let id: i64 = h.state.db.conn().query_row("SELECT id FROM users WHERE name = 'louis'", [], |r| r.get(0)).unwrap();
    let seen = "INSERT INTO repositories (mod_id, repository, readme, checked_at) SELECT id, 'x', 'my words', 0 FROM mods";
    h.state.db.conn().execute(seen, []).unwrap();
    h.state.db.conn().execute_batch(&sql.split_once('"').unwrap().0.replace("<id>", &id.to_string())).unwrap();

    assert_eq!(account(&h, &token).await.status, 401);
    assert_eq!(h.state.db.find_user_by_id(id).unwrap().unwrap().publisher, "deleted account");
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM mod_versions WHERE review_state = 'pending'"), 0);
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM mod_versions WHERE review_state = 'approved'"), 1);
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM reports WHERE details = 'my words'"), 0);
    assert_eq!(count(&h.state.db, "SELECT (SELECT COUNT(*) FROM mod_pages) + (SELECT COUNT(*) FROM pictures)"), 0);
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM repositories"), 0);
}

/// A live page with one picture; returns the picture's path in the storage.
async fn page_with_picture(h: &Harness, token: &str, id: &str, shade: u8) -> std::path::PathBuf {
    let picture = png(4, 4, shade);
    let sha256 = sha256_hex(&picture);
    let path = format!("/mods/{id}/page/shots/{sha256}");
    assert_eq!(http(&h.base, "PUT", &path, Some(token), Some(picture), Some("image/png")).await.status, 200);
    let page = json!({"bio": format!("the words of {id}"), "shots": [sha256]});
    assert_eq!(call(&h.base, "PUT", &format!("/mods/{id}/page"), Some(token), Some(page), &[]).await.status, 200);
    h.state
        .db
        .conn()
        .execute("UPDATE mod_pages SET live_json = pending_json, pending_json = NULL, state = 'live' WHERE mod_id = ?1", [id])
        .unwrap();
    let stored = h.root.join(format!("storage/pages/{id}/{sha256}.png"));
    assert!(stored.is_file());
    stored
}

#[tokio::test]
async fn deleting_takes_pages_and_pictures_along() {
    let h = start_harness("r-delete-pages").await;
    let mut made = Vec::new();
    for (name, github) in [("louis", "100"), ("marie", "101")] {
        let (token, _) = sign_up(&h, name).await;
        assert_eq!(by_github(&h, "link", Some(&token), PASSWORD, github, &format!("{name}-gh")).await.status, 200);
        let id = format!("{name}-mod");
        assert_eq!(upload(&h, &token, &id).await.status, 201);
        h.approve(&id, "1.0.0");
        let picture = page_with_picture(&h, &token, &id, 7).await;
        made.push((token, picture));
    }
    let export = call(&h.base, "GET", "/account/export", Some(&made[0].0), None, &[]).await.json();
    assert_eq!(export["mods"][0]["page"]["live"]["bio"], "the words of louis-mod");
    assert_eq!(export["pictures"].as_array().unwrap().len(), 1);

    let gone = call(&h.base, "DELETE", "/account", Some(&made[0].0), Some(json!({"password": PASSWORD})), &[]).await;
    assert_eq!(gone.status, 200);
    let page = async |id: &str| http(&h.base, "GET", &format!("/mods/{id}/page"), None, None, None).await.status;
    assert_eq!((page("louis-mod").await, page("marie-mod").await), (404, 200));
    assert_eq!((made[0].1.exists(), made[1].1.exists()), (false, true));
    assert_eq!(count(&h.state.db, "SELECT COUNT(*) FROM pictures"), 1);
    let shown = http(&h.base, "GET", "/mods/louis-mod", None, None, None).await.json();
    assert_eq!((&shown["mod_data"]["publisher"], &shown["mod_data"]["author_rank"]), (&json!("deleted account"), &Value::Null));
}
