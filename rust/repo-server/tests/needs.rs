//! What a mod needs stands on its page: the other mods, by name and author.

mod common;

use common::*;
use repo_server::state::AppState;
use serde_json::{Value, json};

const KIND: Option<&str> = Some("application/octet-stream");

async fn publish(h: &Harness, token: &str, id: &str, version: &str, toml: &str) {
    let package = make_package(&h.root, &format!("{id}-{version}"), id, version, toml, &[]);
    let first = h.state.db.find_mod(id).unwrap().is_none();
    let path = if first { "/mods".to_string() } else { format!("/mods/{id}/versions") };
    let sent = http(&h.base, "POST", &path, Some(token), Some(package), KIND).await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
}

async fn needs(h: &Harness, id: &str) -> Option<Value> {
    let page = http(&h.base, "GET", &format!("/mods/{id}"), None, None, None).await;
    assert_eq!(page.status, 200);
    page.json().get("needs").cloned()
}

#[tokio::test]
async fn a_mod_names_the_mods_it_needs() {
    let h = start_harness("needs").await;
    let alice = h.login("c1", "100", "alice").await;
    publish(&h, &alice, "fox-pack", "1.0.0", "").await;
    publish(&h, &alice, "night", "1.0.0", "depends = [\"fox-pack\", \"nowhere\"]\n").await;
    publish(&h, &alice, "alone", "1.0.0", "").await;
    h.approve("night", "1.0.0");
    h.approve("alone", "1.0.0");
    let nameless = |id: &str| json!({"id": id, "name": null, "author": null});
    let fox = json!({"id": "fox-pack", "name": "fox-pack mod", "author": "test author"});
    // One that waits for its review is no more there for players than one that was never sent.
    assert_eq!(needs(&h, "night").await, Some(json!([nameless("fox-pack"), nameless("nowhere")])));
    h.approve("fox-pack", "1.0.0");
    assert_eq!(needs(&h, "night").await, Some(json!([fox, nameless("nowhere")])));
    assert_eq!(needs(&h, "alone").await, Some(json!([])));

    // Of the version players get.
    publish(&h, &alice, "night", "1.1.0", "depends = [\"alone\"]\n").await;
    assert_eq!(needs(&h, "night").await, Some(json!([fox, nameless("nowhere")])));
    h.approve("night", "1.1.0");
    assert_eq!(needs(&h, "night").await, Some(json!([{"id": "alone", "name": "alone mod", "author": "test author"}])));

    // Taken down, or all of its versions pulled: no page to go to.
    let conn = rusqlite::Connection::open(&h.state.config.db_path).unwrap();
    for (gone, back) in [
        ("UPDATE mods SET takedown = 'x' WHERE id = 'alone'", "UPDATE mods SET takedown = NULL"),
        ("UPDATE mods SET status = 'unlisted' WHERE id = 'alone'", "UPDATE mods SET status = 'active'"),
        ("UPDATE mod_versions SET pulled = 1 WHERE mod_id = 'alone'", "UPDATE mod_versions SET pulled = 0"),
    ] {
        conn.execute(gone, []).unwrap();
        assert_eq!(h.state.db.needs("night").unwrap().map(|all| all[0].name.clone()), Some(None), "{gone}");
        conn.execute(back, []).unwrap();
    }
}

/// The list of a package from before is made when the server starts; until then nothing is said rather than "none".
#[tokio::test]
async fn packages_stored_before_get_their_list_at_the_start() {
    let h = start_harness("needs-old").await;
    let alice = h.login("c1", "100", "alice").await;
    publish(&h, &alice, "night", "1.0.0", "depends = [\"fox-pack\"]\n").await;
    h.approve("night", "1.0.0");
    let whole = needs(&h, "night").await;
    assert!(whole.is_some());
    let scan = || -> String { h.state.db.conn().query_row("SELECT scan_json FROM mod_versions", [], |row| row.get(0)).unwrap() };
    let before: Value = serde_json::from_str(&scan()).unwrap();
    h.state.db.conn().execute("UPDATE mod_versions SET scan_json = json_remove(scan_json, '$.depends')", []).unwrap();
    assert_eq!(needs(&h, "night").await, None);
    let config = h.state.config.clone();
    tokio::task::spawn_blocking(move || AppState::new(config).map(drop)).await.unwrap().unwrap();
    assert_eq!(needs(&h, "night").await, whole);
    assert_eq!(serde_json::from_str::<Value>(&scan()).unwrap(), before, "and nothing else changes");
    assert!(h.state.db.scanned_by_other_rules().unwrap().is_empty(), "once");
}
