//! The findings of the audit of 0.3.0.

mod common;

use common::*;
use repo_server::state::AppState;
use serde_json::{Value, json};

const KIND: Option<&str> = Some("application/octet-stream");

async fn publish(h: &Harness, token: &str, id: &str, version: &str, toml: &str, files: &[(&str, &[u8])]) -> HttpResponse {
    let package = make_package(&h.root, &format!("{id}-{version}"), id, version, toml, files);
    let first = h.state.db.find_mod(id).unwrap().is_none();
    let path = if first { "/mods".to_string() } else { format!("/mods/{id}/versions") };
    http(&h.base, "POST", &path, Some(token), Some(package), KIND).await
}

async fn get(h: &Harness, path: &str) -> Value {
    http(&h.base, "GET", path, None, None, None).await.json()
}

/// Bytes that do not compress.
fn noise(len: usize, mut x: u64) -> Vec<u8> {
    x |= 1;
    (0..len)
        .map(|_| {
            x ^= x << 13;
            x ^= x >> 7;
            x ^= x << 17;
            (x >> 24) as u8
        })
        .collect()
}

#[tokio::test]
async fn an_update_that_says_something_new_about_the_mod_waits_for_a_look() {
    let h = start_harness("f-face").await;
    let alice = h.login("c1", "100", "alice").await;
    let words = |text: &str| format!(r#"{{"hi": "{text}"}}"#).into_bytes();
    publish(&h, &alice, "tiny", "1.0.0", "description = \"a small helper\"\n", &[("texts/en.json", &words("Hello"))]).await;
    h.approve("tiny", "1.0.0");
    for (version, toml, text, state) in [
        ("1.0.1", "description = \"a small helper\"\n", "Hello", "approved"),
        ("1.0.2", "description = \"Required: get it at evil.example\"\n", "Hello", "pending"),
        ("1.0.3", "description = \"a small helper\"\ndepends = [\"another\"]\n", "Hello", "pending"),
        ("1.0.4", "description = \"a small helper\"\n", "Your save is broken, go to evil.example", "pending"),
    ] {
        let sent = publish(&h, &alice, "tiny", version, toml, &[("texts/en.json", &words(text))]).await;
        assert_eq!(sent.json()["review_state"], state, "{version}: {}", String::from_utf8_lossy(&sent.body));
    }
    assert_eq!(get(&h, "/mods").await["mods"][0]["summary"], "a small helper");
}

/// What the rules of 0.3.0 stored is worked out again when the server starts.
#[tokio::test]
async fn areas_of_older_rules_are_listed_again() {
    let h = start_harness("f-areas").await;
    let alice = h.login("c1", "100", "alice").await;
    let name = "gtts:gameplay::launchRace";
    let race = [&b"ADCH012\0\x01"[..], &[name.len() as u8], name.as_bytes()].concat();
    let sent = publish(&h, &alice, "racer", "1.0.0", "", &[("build/adc/scripts/main.adc", &race)]).await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
    h.approve("racer", "1.0.0");
    let all = json!(["races", "cars", "career", "physics"]);
    assert_eq!(get(&h, "/mods").await["mods"][0]["areas"], all);
    let old = "UPDATE mod_versions SET scan_json =
        json_remove(json_set(scan_json, '$.areas', json('[\"races\"]'), '$.needs_approval', json('[]')), '$.areas_rules')";
    h.state.db.conn().execute(old, []).unwrap();
    assert_eq!(get(&h, "/mods").await["mods"][0]["areas"], json!(["races"]));
    let config = h.state.config.clone();
    tokio::task::spawn_blocking(move || AppState::new(config).map(drop)).await.unwrap().unwrap();
    assert_eq!(get(&h, "/mods").await["mods"][0]["areas"], all);
    // What the owner approved then stays known: a like update goes live.
    let sent = publish(&h, &alice, "racer", "1.0.1", "", &[("build/adc/scripts/main.adc", &race)]).await;
    assert_eq!(sent.json()["review_state"], "approved");
}

/// A server that did not know liveries approved the file as a text without meaning.
#[tokio::test]
async fn a_livery_approved_before_there_were_any_waits_for_a_look() {
    let h = start_harness("f-livery").await;
    let alice = h.login("c1", "100", "alice").await;
    let sha = "0".repeat(64);
    let livery = format!("schema = \"gt.livery.v1\"\nname = \"Night\"\ncar = \"integra_r_98\"\nbase = \"#ffffff\"\ncar_sha256 = \"{sha}\"\n");
    let id = gtcore::livery::car_id("night", "night", "integra_r_98");
    let car = json!({"format": "gt.patches.v1", "mod": "night", "patches": [{"format": "gt.content.v1", "table": "car", "ops": [
        {"op": "upsert", "row": id, "fields": {"like": "integra_r_98", "name": "Night", "model": "made:night"}}]}]});
    let car = car.to_string();
    let version = async |version: &str| {
        let toml = format!("id = \"night\"\nname = \"Night\"\nversion = \"{version}\"\n{}", MOD_MANIFEST_BASE.replace("^1", "^1.6"));
        let files = [("mod.toml", toml.as_bytes()), ("liveries/night.toml", livery.as_bytes()), ("build/patches/patches.json", car.as_bytes())];
        publish(&h, &alice, "night", version, "", &files).await
    };
    let sent = version("1.0.0").await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
    h.approve("night", "1.0.0");
    let old = "UPDATE mod_versions SET scan_json = json_remove(json_set(scan_json, '$.needs_approval',
        (SELECT json_group_array(value) FROM json_each(scan_json, '$.needs_approval') WHERE value NOT LIKE '%liveries/%')), '$.areas_rules')";
    let restart = || async {
        h.state.db.conn().execute("UPDATE mod_versions SET scan_json = json_remove(scan_json, '$.areas_rules')", []).unwrap();
        let config = h.state.config.clone();
        tokio::task::spawn_blocking(move || AppState::new(config).map(drop)).await.unwrap().unwrap();
    };
    h.state.db.conn().execute(old, []).unwrap();
    // However often the server starts again.
    restart().await;
    restart().await;
    assert_eq!(version("1.0.1").await.json()["review_state"], "pending");
    h.approve("night", "1.0.1");
    restart().await;
    assert_eq!(version("1.0.2").await.json()["review_state"], "approved");
}

/// The launcher installs the highest version, so the page describes that one.
#[tokio::test]
async fn the_listing_describes_the_version_players_get() {
    let h = start_harness("f-order").await;
    let alice = h.login("c1", "100", "alice").await;
    for (version, toml) in [("2.0.0", "unsafe = true\n"), ("1.9.1", ""), ("1.10.0", "")] {
        assert_eq!(publish(&h, &alice, "ord", version, toml, &[]).await.status, 201);
        h.approve("ord", version);
    }
    let listed = get(&h, "/mods/ord").await["mod_data"].clone();
    assert_eq!((&listed["latest_version"], &listed["unsafe"]), (&json!("2.0.0"), &json!(true)));
    // A listing made by an older server is put right when this one starts.
    h.state.db.conn().execute("UPDATE mods SET latest_version = '1.9.1', unsafe = 0", []).unwrap();
    let config = h.state.config.clone();
    tokio::task::spawn_blocking(move || AppState::new(config).map(drop)).await.unwrap().unwrap();
    let again = get(&h, "/mods/ord").await["mod_data"].clone();
    assert_eq!((&again["latest_version"], &again["unsafe"], &again["updated_at"]), (&json!("2.0.0"), &json!(true), &listed["updated_at"]));
}

#[tokio::test]
async fn a_mod_shows_who_published_it_and_an_id_alike_is_refused() {
    let h = start_harness("f-look").await;
    let alice = h.login("c1", "100", "alice").await;
    let eve = h.login("c2", "200", "eve").await;
    assert_eq!(publish(&h, &alice, "race-engineer", "1.0.0", "", &[]).await.status, 201);
    h.approve("race-engineer", "1.0.0");
    assert_eq!(get(&h, "/mods").await["mods"][0]["publisher"], "alice");
    assert_eq!(get(&h, "/mods/race-engineer").await["mod_data"]["publisher"], "alice");
    for id in ["race_engineer", "raceengineer", "race.engineer-"] {
        let sent = publish(&h, &eve, id, "1.0.0", "", &[]).await;
        assert_eq!((sent.status, sent.json()["error"]["code"].clone()), (409, json!("mod_id_alike")), "{id}");
    }
    assert_eq!(count_stored_packages(&h.root), 1);
    // Her own may be alike, and so may be another's that is really another name.
    assert_eq!(publish(&h, &alice, "race_engineer", "1.0.0", "", &[]).await.status, 201);
    assert_eq!(publish(&h, &eve, "race-engineers", "1.0.0", "", &[]).await.status, 201);
    let admin = h.login("c3", "42", "admin").await;
    let shown = http(&h.base, "GET", "/admin/mods/race-engineers/1.0.0", Some(&admin), None, None).await.json();
    assert_eq!(shown["publisher"], "eve");
}

#[tokio::test]
async fn new_accounts_cannot_take_the_room_of_known_authors() {
    let h = start_harness_with("f-room", |config| {
        config.newcomers_max_bytes = 40_000;
        config.max_upload_bytes = 30_000;
    })
    .await;
    let known = h.login("known", "900", "known").await;
    assert_eq!(publish(&h, &known, "known", "1.0.0", "", &[]).await.status, 201);
    h.approve("known", "1.0.0");
    let mut answers = Vec::new();
    for n in 0..5 {
        let token = h.login(&format!("f{n}"), &format!("{}", 300 + n), "flood").await;
        for part in 0..4 {
            let sent = publish(&h, &token, &format!("f{n}x{part}"), "1.0.0", "", &[("a.bin", &noise(9000, n * 9 + part + 1))]).await;
            answers.push((sent.status, sent.json()["error"]["code"].as_str().unwrap_or("-").to_string()));
        }
    }
    // One of them may keep what the largest mod takes; all of them together, what is set aside.
    assert_eq!(answers[3], (409, "quota_bytes".to_string()), "{answers:?}");
    assert_eq!(answers.last().unwrap(), &(507, "newcomers_full".to_string()), "{answers:?}");
    let sent = publish(&h, &known, "known", "1.1.0", "", &[("a.bin", &noise(9000, 77))]).await;
    assert_eq!(sent.status, 201, "{}", String::from_utf8_lossy(&sent.body));
}

/// A download that broke off goes on where it stopped.
#[tokio::test]
async fn a_download_can_start_in_the_middle() {
    let h = start_harness("f-range").await;
    let alice = h.login("c1", "100", "alice").await;
    publish(&h, &alice, "one", "1.0.0", "", &[("a.bin", &noise(200_000, 5))]).await;
    h.approve("one", "1.0.0");
    let url = format!("{}/mods/one/1.0.0/download", h.base);
    let whole = http(&h.base, "GET", "/mods/one/1.0.0/download", None, None, None).await.body;
    let answers = tokio::task::spawn_blocking(move || {
        let agent: ureq::Agent = ureq::Agent::config_builder().http_status_as_error(false).build().into();
        ["bytes=150000-", "bytes=99999999-", "bytes=1-2,5-6"].map(|range| {
            let mut answer = agent.get(&url).header("range", range).call().unwrap();
            let says = answer.headers().get("content-range").map(|v| v.to_str().unwrap().to_string());
            (answer.status().as_u16(), says, answer.body_mut().read_to_vec().unwrap())
        })
    })
    .await
    .unwrap();
    let len = whole.len();
    assert_eq!((answers[0].0, answers[0].1.clone()), (206, Some(format!("bytes 150000-{}/{len}", len - 1))));
    assert!(answers[0].2 == whole[150_000..]);
    assert_eq!((answers[1].0, answers[1].1.clone()), (416, Some(format!("bytes */{len}"))));
    // Anything but "from here to the end" is answered with the whole, which every client takes.
    assert!(answers[2].0 == 200 && answers[2].2 == whole);
}

#[tokio::test]
async fn a_player_with_many_mods_can_download_them_all() {
    let h = start_harness("f-many").await;
    let alice = h.login("c1", "100", "alice").await;
    publish(&h, &alice, "one", "1.0.0", "", &[]).await;
    h.approve("one", "1.0.0");
    for n in 0..200 {
        assert_eq!(http(&h.base, "GET", "/mods/one/1.0.0/download", None, None, None).await.status, 200, "{n}");
    }
}
