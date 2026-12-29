//! Downloads, creator points, and the lists of the best and the picked mods.

mod common;

use common::*;
use repo_server::points;
use rusqlite::params;
use serde_json::{Value, json};

const DAY: i64 = 24 * 3600;

/// An account made `days` ago; returns its number.
fn account(h: &Harness, github: &str, days: i64) -> i64 {
    let user = h.state.db.upsert_user(github, &format!("user-{github}"), false, h.state.now()).unwrap();
    let made = h.state.now() - days * DAY;
    h.state.db.conn().execute("UPDATE users SET created_at = ?2 WHERE id = ?1", params![user.id, made]).unwrap();
    user.id
}

fn rate(h: &Harness, id: &str, version: &str, user: i64, rating: i64) {
    h.state.db.upsert_rating(id, version, user, rating, h.state.now()).unwrap();
}

fn owner_of(h: &Harness, id: &str) -> i64 {
    h.state.db.find_mod(id).unwrap().unwrap().owner_id
}

fn points_of(h: &Harness, id: &str) -> i64 {
    points::of(&h.state.db, owner_of(h, id)).unwrap()
}

/// A public mod with these versions.
async fn publish(h: &Harness, token: &str, id: &str, versions: &[&str]) {
    for (n, version) in versions.iter().enumerate() {
        let package = make_package(&h.root, &format!("{id}-{version}"), id, version, "", &[]);
        let path = if n == 0 { "/mods".to_string() } else { format!("/mods/{id}/versions") };
        let sent = http(&h.base, "POST", &path, Some(token), Some(package), Some("application/octet-stream")).await;
        assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
        h.state.db.conn().execute("UPDATE mod_versions SET review_state = 'approved' WHERE mod_id = ?1", [id]).unwrap();
    }
}

/// The list as it is a minute later, when nothing kept is shown any more.
async fn list(h: &Harness, query: &str) -> (Vec<String>, Value) {
    *h.state.db.best.lock().unwrap() = None;
    listed(h, query).await
}

async fn listed(h: &Harness, query: &str) -> (Vec<String>, Value) {
    let answer = http(&h.base, "GET", &format!("/mods?{query}"), None, None, None).await.json();
    let ids = answer["mods"].as_array().unwrap_or_else(|| panic!("{answer}")).iter();
    (ids.map(|m| m["id"].as_str().unwrap().to_string()).collect(), answer)
}

async fn pick(h: &Harness, token: &str, id: &str, picked: bool) -> HttpResponse {
    call(&h.base, "POST", &format!("/admin/mods/{id}/pick"), Some(token), Some(json!({"picked": picked})), &[]).await
}

#[tokio::test]
async fn one_person_counts_once_a_day() {
    let secret = "s".repeat(32);
    let h = start_harness_with("p-downloads", |config| config.site_secret = Some("s".repeat(32))).await;
    let alice = h.login("d-1", "100", "alice").await;
    publish(&h, &alice, "d-mod", &["1.0.0", "1.1.0"]).await;
    let get = async |path: &str, range: Option<&str>, address: &str| {
        let mut headers = vec![("x-gtb-site", secret.as_str()), ("x-gtb-visitor", address)];
        headers.extend(range.map(|range| ("range", range)));
        call(&h.base, "GET", path, None, None, &headers).await.status
    };
    let counted = || h.state.db.find_mod_with_rating("d-mod").unwrap().unwrap().downloads;
    let (first, second) = ("/mods/d-mod/1.0.0/download", "/mods/d-mod/1.1.0/download");
    // A continuation alone is no download, and neither is a look at the head.
    assert_eq!(get(first, Some("bytes=5-"), "203.0.113.1").await, 206);
    assert_eq!(call(&h.base, "HEAD", first, None, None, &[]).await.status, 200);
    assert_eq!(counted(), 0);
    for _ in 0..2 {
        assert_eq!(get(first, None, "203.0.113.1").await, 200);
        assert_eq!(get(first, Some("bytes=5-"), "203.0.113.1").await, 206);
        assert_eq!(get(second, None, "203.0.113.1").await, 200);
    }
    assert_eq!(counted(), 1);
    assert_eq!(get(second, None, "203.0.113.2").await, 200);
    assert_eq!(get("/mods/d-mod/9.9.9/download", None, "203.0.113.3").await, 404);
    assert_eq!(counted(), 2);
    let shown = http(&h.base, "GET", "/mods/d-mod", None, None, None).await.json();
    assert_eq!(shown["mod_data"]["downloads"], 2);

    // The next day counts anew, and forgets the one before.
    let downloads = points::Downloads::default();
    assert!(downloads.is_new("m", "a", 0) && !downloads.is_new("m", "a", DAY - 1));
    assert!(downloads.is_new("n", "a", DAY - 1) && downloads.is_new("m", "b", DAY - 1));
    assert!(downloads.is_new("m", "a", DAY) && !downloads.is_new("m", "a", DAY));
}

#[test]
fn many_addresses_of_one_line_count_once() {
    let downloads = points::Downloads::default();
    assert!(downloads.is_new("m", "2001:db8:1::", 0));
    assert!(!downloads.is_new("m", "2001:db8:1:2::", 0) && !downloads.is_new("m", "2001:db8:1:ffff::", 0));
    assert!(downloads.is_new("m", "2001:db8:2::", 0) && downloads.is_new("n", "2001:db8:1::", 0));
    // Three are remembered; at the last number nobody new counts, until tomorrow.
    let new = (0..points::MOST_SEEN + 5).filter(|n| downloads.is_new("m", &n.to_string(), 0)).count();
    assert_eq!(new, points::MOST_SEEN - 3);
    assert!(downloads.is_new("m", "one more", DAY));
}

#[tokio::test]
async fn a_download_goes_out_though_it_cannot_be_counted() {
    let h = start_harness("p-uncounted").await;
    let alice = h.login("u-1", "100", "alice").await;
    publish(&h, &alice, "u-mod", &["1.0.0"]).await;
    let full = "CREATE TRIGGER full BEFORE UPDATE OF downloads ON mods BEGIN SELECT RAISE(ABORT, 'disk full'); END";
    h.state.db.conn().execute_batch(full).unwrap();
    assert_eq!(http(&h.base, "GET", "/mods/u-mod/1.0.0/download", None, None, None).await.status, 200);
}

#[tokio::test]
async fn new_and_banned_accounts_lift_nothing() {
    let h = start_harness("p-made-up").await;
    let alice = h.login("m-1", "100", "alice").await;
    publish(&h, &alice, "m-mod", &["1.0.0"]).await;
    let people: Vec<i64> = (0..5).map(|n| account(&h, &format!("20{n}"), if n == 0 { 6 } else { 8 })).collect();
    people.iter().for_each(|person| rate(&h, "m-mod", "1.0.0", *person, 5));
    assert_eq!((list(&h, "sort=best").await.0.len(), points_of(&h, "m-mod")), (0, 40));
    rate(&h, "m-mod", "1.0.0", account(&h, "209", 8), 5);
    assert_eq!((list(&h, "sort=best").await.0.len(), points_of(&h, "m-mod")), (1, 50));
    h.state.db.set_banned(people[4], true, people[0], "made up", h.state.now()).unwrap();
    assert_eq!((list(&h, "sort=best").await.0.len(), points_of(&h, "m-mod")), (0, 40));
}

#[tokio::test]
async fn a_ban_takes_the_ratings_out_of_the_average() {
    let h = start_harness("p-average").await;
    let alice = h.login("v-1", "100", "alice").await;
    publish(&h, &alice, "v-mod", &["1.0.0"]).await;
    let (honest, made_up) = (account(&h, "201", 1), account(&h, "202", 1));
    rate(&h, "v-mod", "1.0.0", honest, 2);
    rate(&h, "v-mod", "1.0.0", made_up, 5);
    let shown = async || {
        let page = http(&h.base, "GET", "/mods/v-mod", None, None, None).await.json();
        let version = http(&h.base, "GET", "/mods/v-mod/1.0.0/ratings", None, None, None).await.json();
        let row = listed(&h, "").await.1["mods"][0]["ratings"].clone();
        let whole = h.state.db.rating_summary("v-mod", None).unwrap();
        [row, page["mod_data"]["ratings"].clone(), page["versions"][0]["ratings"].clone(), json!({"average": version["average"], "count": version["count"]}), json!(whole)]
    };
    let both = json!({"average": 3.5, "count": 2});
    assert_eq!(shown().await, [(); 5].map(|()| both.clone()));
    h.state.db.set_banned(made_up, true, honest, "made up", h.state.now()).unwrap();
    assert_eq!(shown().await, [(); 5].map(|()| json!({"average": 2.0, "count": 1})));
    h.state.db.set_banned(made_up, false, honest, "a mistake", h.state.now()).unwrap();
    assert_eq!(shown().await, [(); 5].map(|()| both.clone()));
}

#[tokio::test]
async fn the_best_are_worked_out_once_a_minute() {
    let h = start_harness("p-kept").await;
    let alice = h.login("c-1", "100", "alice").await;
    for id in ["c-one", "c-two"] {
        publish(&h, &alice, id, &["1.0.0"]).await;
    }
    for n in 0..5 {
        let person = account(&h, &format!("20{n}"), 8);
        rate(&h, "c-one", "1.0.0", person, 4);
        rate(&h, "c-two", "1.0.0", person, 3);
    }
    assert_eq!(listed(&h, "sort=best").await.0, ["c-one", "c-two"]);
    h.state.db.conn().execute("UPDATE ratings SET rating = 5 WHERE mod_id = 'c-two'", []).unwrap();
    assert_eq!(listed(&h, "sort=best").await.0, ["c-one", "c-two"]);
    assert_eq!(listed(&h, "sort=best&q=two").await.0, ["c-two"], "a search goes through the same list");
    h.state.db.best.lock().unwrap().as_mut().unwrap().0 -= 60;
    assert_eq!(listed(&h, "sort=best").await.0, ["c-two", "c-one"]);
    // What is taken down is gone at once.
    h.state.db.conn().execute("UPDATE mods SET takedown = 'stolen' WHERE id = 'c-two'", []).unwrap();
    let (ids, answer) = listed(&h, "sort=best").await;
    assert_eq!((ids, &answer["total"]), (vec!["c-one".to_string()], &json!(1)));
}

#[tokio::test]
async fn own_and_week_old_ratings() {
    let h = start_harness("p-week").await;
    let alice = h.login("w-1", "100", "alice").await;
    publish(&h, &alice, "w-mod", &["1.0.0"]).await;
    let author = account(&h, "100", 100);
    rate(&h, "w-mod", "1.0.0", author, 5);
    rate(&h, "w-mod", "1.0.0", account(&h, "201", 6), 5);
    assert_eq!(points_of(&h, "w-mod"), 0);
    rate(&h, "w-mod", "1.0.0", account(&h, "202", 8), 3);
    assert_eq!(points_of(&h, "w-mod"), 0);
    rate(&h, "w-mod", "1.0.0", account(&h, "203", 8), 4);
    assert_eq!(points_of(&h, "w-mod"), 10);

    // Downloads of all his mods together, whole tens of them, and the owner's pick.
    publish(&h, &alice, "w-two", &["1.0.0"]).await;
    h.state.db.conn().execute("UPDATE mods SET downloads = 15", []).unwrap();
    assert_eq!(points_of(&h, "w-mod"), 13);
    let owner = h.login("w-2", "42", "admin").await;
    assert_eq!(pick(&h, &owner, "w-two", true).await.status, 200);
    assert_eq!(points_of(&h, "w-mod"), 113);
    // What is taken down earns nothing.
    let down = json!({"down": true, "reason": "stolen"});
    assert_eq!(call(&h.base, "POST", "/admin/takedown/w-two", Some(&owner), Some(down), &[]).await.status, 200);
    assert_eq!(points_of(&h, "w-mod"), 11);
}

#[tokio::test]
async fn a_withdrawn_rating_takes_its_points() {
    let h = start_harness("p-withdrawn").await;
    let alice = h.login("x-1", "100", "alice").await;
    publish(&h, &alice, "x-mod", &["1.0.0", "1.1.0"]).await;
    let (one, two) = (account(&h, "201", 8), account(&h, "202", 8));
    rate(&h, "x-mod", "1.0.0", one, 5);
    rate(&h, "x-mod", "1.0.0", two, 5);
    assert_eq!(points_of(&h, "x-mod"), 20);
    // The newest one of each person counts, whatever the version.
    rate(&h, "x-mod", "1.1.0", one, 2);
    assert_eq!(points_of(&h, "x-mod"), 10);
    h.state.db.conn().execute("DELETE FROM ratings WHERE user_id = ?1", [two]).unwrap();
    assert_eq!(points_of(&h, "x-mod"), 0);
}

#[tokio::test]
async fn best_needs_five_people() {
    let h = start_harness("p-best").await;
    let alice = h.login("b-1", "100", "alice").await;
    let versions = ["1.0.0", "1.1.0", "1.2.0", "1.3.0", "1.4.0"];
    publish(&h, &alice, "b-one", &versions).await;
    publish(&h, &alice, "b-good", &["1.0.0"]).await;
    publish(&h, &alice, "b-fair", &["1.0.0"]).await;
    let people: Vec<i64> = (0..6).map(|n| account(&h, &format!("20{n}"), 8)).collect();
    for version in versions {
        rate(&h, "b-one", version, people[0], 5);
    }
    assert_eq!(points_of(&h, "b-one"), 10);
    assert_eq!(list(&h, "sort=best").await.0, Vec::<String>::new());

    // His own word does not make the fifth.
    let author = owner_of(&h, "b-good");
    rate(&h, "b-good", "1.0.0", author, 5);
    for person in &people[..4] {
        rate(&h, "b-good", "1.0.0", *person, 4);
    }
    assert_eq!(list(&h, "sort=best").await.0, Vec::<String>::new());
    rate(&h, "b-good", "1.0.0", people[4], 4);
    for person in &people {
        rate(&h, "b-fair", "1.0.0", *person, 3);
    }
    let (ids, answer) = list(&h, "sort=best").await;
    assert_eq!((ids, &answer["total"]), (vec!["b-good".to_string(), "b-fair".to_string()], &json!(2)));
    // Pages, and a search in it.
    let (ids, answer) = list(&h, "sort=best&per_page=1&page=2").await;
    assert_eq!((ids, &answer["total"]), (vec!["b-fair".to_string()], &json!(2)));
    assert_eq!(list(&h, "sort=best&q=good").await.0, ["b-good"]);
    assert_eq!(http(&h.base, "GET", "/mods?sort=worst", None, None, None).await.json()["error"]["code"], "invalid_sort");
}

#[tokio::test]
async fn a_higher_rank_wins_a_tie() {
    let h = start_harness("p-tie").await;
    let people: Vec<i64> = (0..5).map(|n| account(&h, &format!("20{n}"), 8)).collect();
    // Of three alike the second author is an Amateur, and the third nearly.
    for (n, downloads) in [(1, 0), (2, 500), (3, 499)] {
        let token = h.login(&format!("t-{n}"), &format!("10{n}"), &format!("author-{n}")).await;
        let id = format!("t-{n}");
        publish(&h, &token, &id, &["1.0.0"]).await;
        people.iter().for_each(|person| rate(&h, &id, "1.0.0", *person, 3));
        h.state.db.conn().execute("UPDATE mods SET downloads = ?2 WHERE id = ?1", params![id, downloads]).unwrap();
    }
    let (ids, answer) = list(&h, "sort=best").await;
    assert_eq!(ids[0], "t-2");
    assert_eq!((&answer["mods"][0]["author_rank"], &answer["mods"][1]["author_rank"]), (&json!("amateur"), &json!("novice")));
    // A tenth of a star, no more: one better rating of five weighs as much, two win.
    rate(&h, "t-1", "1.0.0", people[0], 4);
    rate(&h, "t-1", "1.0.0", people[1], 4);
    assert_eq!(list(&h, "sort=best").await.0[0], "t-1");
}

#[test]
fn ranks_begin_at_their_values() {
    let ranks = [0, 49, 50, 249, 250, 999, 1000, 3999, 4000, 1_000_000].map(points::rank);
    let (n, a, p, e, m) = ("novice", "amateur", "professional", "expert", "master");
    assert_eq!(ranks, [n, n, a, a, p, p, e, e, m, m]);
}

#[tokio::test]
async fn the_owner_picks_mods() {
    let h = start_harness("p-pick").await;
    let alice = h.login("k-1", "100", "alice").await;
    let owner = h.login("k-2", "42", "admin").await;
    for id in ["k-one", "k-two", "k-three"] {
        publish(&h, &alice, id, &["1.0.0"]).await;
    }
    assert_eq!(pick(&h, &alice, "k-one", true).await.status, 403);
    assert_eq!(pick(&h, &owner, "k-none", true).await.status, 404);
    for id in ["k-one", "k-three"] {
        assert_eq!(pick(&h, &owner, id, true).await.json(), json!({"mod_id": id, "picked": true}));
    }
    // The last pick first.
    h.state.db.conn().execute("UPDATE mods SET picked = picked - 5 WHERE id = 'k-one'", []).unwrap();
    let (ids, answer) = list(&h, "sort=picked").await;
    assert_eq!((ids, &answer["total"]), (vec!["k-three".to_string(), "k-one".to_string()], &json!(2)));
    assert_eq!((&answer["mods"][0]["picked"], &answer["mods"][0]["downloads"]), (&json!(true), &json!(0)));
    assert_eq!(pick(&h, &owner, "k-three", false).await.status, 200);
    assert_eq!(list(&h, "sort=picked").await.0, ["k-one"]);
    let log = http(&h.base, "GET", "/admin/audit?mod_id=k-three", Some(&owner), None, None).await.json();
    let words: Vec<_> = log["audit"].as_array().unwrap().iter().map(|row| row["action"].as_str().unwrap()).collect();
    assert_eq!(words, ["unpick", "pick"]);

    // The newest: by when they came, not by when they changed.
    let when = "UPDATE mods SET created_at = CASE id WHEN 'k-one' THEN 3 WHEN 'k-two' THEN 2 ELSE 1 END, updated_at = CASE id WHEN 'k-three' THEN 9 ELSE 1 END";
    h.state.db.conn().execute(when, []).unwrap();
    assert_eq!(list(&h, "sort=new").await.0, ["k-one", "k-two", "k-three"]);
    assert_eq!(list(&h, "").await.0[0], "k-three", "as before without the word");

    // By the owner's program, and seen by the author in his account.
    let base = h.base.clone();
    let client = gtmod::admin::Client::new(&base, &owner).unwrap();
    let said = tokio::task::spawn_blocking(move || client.pick("k-two", true).unwrap()).await.unwrap();
    assert_eq!(said["picked"], true);
    assert_eq!(points_of(&h, "k-one"), 200);
}
