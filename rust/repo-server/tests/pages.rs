//! The pages of mods: who decides about them, what is taken, and what is left when a mod goes.

mod common;

use common::*;
use gtcore::sha256_hex;
use gtmod::admin::Client;
use serde_json::{Value, json};

const PNG: &str = "image/png";

/// `png` with an empty chunk behind its head.
fn with_chunk(mut png: Vec<u8>, name: &[u8; 4], sum: u32) -> Vec<u8> {
    png.splice(33..33, [&[0; 4], name.as_slice(), &sum.to_be_bytes()].concat());
    png
}

async fn put_page(h: &Harness, token: &str, id: &str, page: Value) -> HttpResponse {
    let body = page.to_string().into_bytes();
    http(&h.base, "PUT", &format!("/mods/{id}/page"), Some(token), Some(body), None).await
}

async fn put_shot_as(h: &Harness, token: &str, id: &str, sha256: &str, bytes: Vec<u8>) -> HttpResponse {
    http(&h.base, "PUT", &format!("/mods/{id}/page/shots/{sha256}"), Some(token), Some(bytes), Some(PNG)).await
}

/// Sends the picture under its own hash, which it returns.
async fn put_shot(h: &Harness, token: &str, id: &str, bytes: Vec<u8>) -> String {
    let sha256 = sha256_hex(&bytes);
    let reply = put_shot_as(h, token, id, &sha256, bytes).await;
    assert_eq!(reply.status, 200, "{}", String::from_utf8_lossy(&reply.body));
    sha256
}

async fn get(h: &Harness, token: Option<&str>, path: &str) -> HttpResponse {
    http(&h.base, "GET", path, token, None, None).await
}

async fn bio(h: &Harness, id: &str) -> Option<String> {
    let reply = get(h, None, &format!("/mods/{id}/page")).await;
    (reply.status == 200).then(|| reply.json()["bio"].as_str().unwrap().to_string())
}

/// What the list says of the waiting page.
async fn waiting_sha256(h: &Harness, token: &str, id: &str) -> Value {
    let list = get(h, Some(token), "/admin/pages").await.json();
    let page = list["pages"].as_array().into_iter().flatten().find(|page| page["mod_id"] == id);
    page.map_or(Value::Null, |page| page["sha256"].clone())
}

async fn review_of(h: &Harness, token: &str, id: &str, decision: &str, sha256: Value) -> HttpResponse {
    let body = json!({"decision": decision, "reason": "because", "sha256": sha256}).to_string().into_bytes();
    http(&h.base, "POST", &format!("/admin/pages/{id}/review"), Some(token), Some(body), None).await
}

/// Decides about what waits now.
async fn review(h: &Harness, token: &str, id: &str, decision: &str) -> HttpResponse {
    review_of(h, token, id, decision, waiting_sha256(h, token, id).await).await
}

async fn publish(h: &Harness, token: &str, id: &str, version: &str) -> Value {
    let package = make_package(&h.root, &format!("{id}-{version}"), id, version, "", &[]);
    let first = h.state.db.find_mod(id).unwrap().is_none();
    let path = if first { "/mods".to_string() } else { format!("/mods/{id}/versions") };
    let reply = http(&h.base, "POST", &path, Some(token), Some(package), Some("application/octet-stream")).await;
    assert_eq!(reply.status, 201, "{}", String::from_utf8_lossy(&reply.body));
    reply.json()
}

/// A harness with alice, the owner, and a public mod of alice's.
async fn start(id: &str) -> (Harness, String, String) {
    let h = start_harness(id).await;
    let alice = h.login(&format!("{id}-alice"), "100", "alice").await;
    let owner = h.login(&format!("{id}-owner"), "42", "admin").await;
    publish(&h, &alice, id, "1.0.0").await;
    h.approve(id, "1.0.0");
    (h, alice, owner)
}

fn code(reply: &HttpResponse) -> (u16, String) {
    (reply.status, reply.json()["error"]["code"].as_str().unwrap_or_default().to_string())
}

#[tokio::test]
async fn the_first_page_waits_and_later_ones_are_live() {
    let (h, alice, owner) = start("first").await;
    assert_eq!(code(&get(&h, None, "/mods/first/page").await), (404, "page_not_found".into()));
    let shot = put_shot(&h, &alice, "first", png(4, 4, 1)).await;
    let sent = put_page(
        &h,
        &alice,
        "first",
        json!({"bio": "<script>one</script>", "accent": "#FFee00", "shots": [shot], "repository": "alice/first.git"}),
    )
    .await;
    assert_eq!((sent.status, sent.json()["state"].clone()), (200, json!("pending")));
    assert_eq!(bio(&h, "first").await, None);
    let picture = format!("/mods/first/page/shots/{shot}");
    assert_eq!(get(&h, None, &picture).await.status, 404);

    // Only the owner decides, and he sees the picture before he does.
    for path in ["/admin/pages", &picture] {
        assert_eq!(get(&h, Some(&owner), path).await.status, 200, "{path}");
    }
    assert_eq!(get(&h, Some(&alice), "/admin/pages").await.status, 403);
    assert_eq!(review(&h, &alice, "first", "approve").await.status, 403);
    let waiting = get(&h, Some(&owner), "/admin/pages").await.json();
    assert_eq!(waiting["pages"][0]["publisher"], "alice");
    assert_eq!(waiting["pages"][0]["pending"]["bio"], "<script>one</script>");
    assert_eq!(review(&h, &owner, "first", "approve").await.status, 200);
    assert_eq!(code(&review(&h, &owner, "first", "approve").await), (409, "nothing_waits".into()));

    let page = get(&h, None, "/mods/first/page").await.json();
    let expected = json!({"bio": "<script>one</script>", "accent": "#ffee00", "videos": [], "shots": [shot],
                          "repository": "https://github.com/alice/first", "readme": null, "releases": []});
    assert_eq!(page, expected);
    let shown = get(&h, None, &picture).await;
    assert_eq!((shown.status, shown.header("content-type"), &shown.body), (200, Some(PNG), &png(4, 4, 1)));

    let sent = put_page(&h, &alice, "first", json!({"bio": "two"})).await;
    assert_eq!(sent.json()["state"], "live");
    assert_eq!(bio(&h, "first").await.unwrap(), "two");
    assert_eq!(get(&h, None, &picture).await.status, 404, "no live page names it");

    // Hidden: gone at once, a change does not bring it back, the owner does.
    assert_eq!(review(&h, &owner, "first", "hide").await.status, 200);
    assert_eq!(bio(&h, "first").await, None);
    assert_eq!(put_page(&h, &alice, "first", json!({"bio": "three"})).await.json()["state"], "pending");
    assert_eq!(bio(&h, "first").await, None);
    review(&h, &owner, "first", "approve").await;
    assert_eq!(bio(&h, "first").await.unwrap(), "three");
    assert_eq!(review(&h, &owner, "first", "delete").await.status, 400);
}

#[tokio::test]
async fn a_refused_first_page_is_not_shown_and_the_next_one_waits_too() {
    let (h, alice, owner) = start("refused").await;
    put_page(&h, &alice, "refused", json!({"bio": "bad"})).await;
    assert_eq!(review(&h, &owner, "refused", "reject").await.status, 200);
    assert_eq!(get(&h, Some(&owner), "/admin/pages").await.json()["pages"], json!([]));
    assert_eq!(put_page(&h, &alice, "refused", json!({"bio": "better"})).await.json()["state"], "pending");
    assert_eq!(bio(&h, "refused").await, None);
}

#[tokio::test]
async fn always_check_makes_the_next_change_wait_and_keeps_the_old_one_live() {
    let (h, alice, owner) = start("always").await;
    put_page(&h, &alice, "always", json!({"bio": "one"})).await;
    review(&h, &owner, "always", "approve").await;
    let item = review(&h, &owner, "always", "always_check").await.json();
    assert_eq!((&item["always_check"], &item["state"]), (&json!(true), &json!("live")));

    assert_eq!(put_page(&h, &alice, "always", json!({"bio": "two"})).await.json()["state"], "pending");
    assert_eq!(bio(&h, "always").await.unwrap(), "one");
    review(&h, &owner, "always", "reject").await;
    assert_eq!(bio(&h, "always").await.unwrap(), "one");
    put_page(&h, &alice, "always", json!({"bio": "three"})).await;
    review(&h, &owner, "always", "approve").await;
    assert_eq!(bio(&h, "always").await.unwrap(), "three");
    assert_eq!(put_page(&h, &alice, "always", json!({"bio": "four"})).await.json()["state"], "pending");
    // Taken back by sending what is live.
    assert_eq!(put_page(&h, &alice, "always", json!({"bio": "three"})).await.json()["state"], "live");
    assert_eq!(get(&h, Some(&owner), "/admin/pages").await.json()["pages"], json!([]));

    // Trusted again, his changes are live at once.
    let item = review(&h, &owner, "always", "trust").await.json();
    assert_eq!((&item["always_check"], &item["state"]), (&json!(false), &json!("live")));
    assert_eq!(put_page(&h, &alice, "always", json!({"bio": "five"})).await.json()["state"], "live");
    assert_eq!(bio(&h, "always").await.unwrap(), "five");

    // The log says page_..., never the word that approves a mod.
    let log = get(&h, Some(&owner), "/admin/audit?mod_id=always").await.json();
    let words: Vec<&str> = log["audit"].as_array().unwrap().iter().rev().map(|a| a["action"].as_str().unwrap()).collect();
    assert_eq!(words, ["approve", "page_approve", "page_always_check", "page_reject", "page_approve", "page_trust"]);
}

#[tokio::test]
async fn a_decision_names_the_page_that_was_looked_at() {
    let (h, alice, owner) = start("looked").await;
    put_page(&h, &alice, "looked", json!({"bio": "nice"})).await;
    let nice = waiting_sha256(&h, &owner, "looked").await;
    put_page(&h, &alice, "looked", json!({"bio": "nasty"})).await;
    for decision in ["approve", "reject"] {
        assert_eq!(code(&review_of(&h, &owner, "looked", decision, nice.clone()).await), (409, "page_changed".into()));
        let without = review_of(&h, &owner, "looked", decision, Value::Null).await;
        assert_eq!(code(&without), (400, "sha256_required".into()));
    }
    assert_eq!(bio(&h, "looked").await, None);
    // Another picture is another page.
    let shot = put_shot(&h, &alice, "looked", png(4, 4, 1)).await;
    let nasty = waiting_sha256(&h, &owner, "looked").await;
    put_page(&h, &alice, "looked", json!({"bio": "nasty", "shots": [shot]})).await;
    assert_eq!(code(&review_of(&h, &owner, "looked", "approve", nasty).await), (409, "page_changed".into()));
    put_page(&h, &alice, "looked", json!({"bio": "nice"})).await;
    assert_eq!(review_of(&h, &owner, "looked", "approve", nice.clone()).await.status, 200);
    assert_eq!(bio(&h, "looked").await.unwrap(), "nice");
    // What takes a page off or gives back the one he hid needs no look.
    assert_eq!(review_of(&h, &owner, "looked", "hide", Value::Null).await.status, 200);
    assert_eq!(review_of(&h, &owner, "looked", "approve", Value::Null).await.status, 200);
}

#[tokio::test]
async fn the_author_is_told_what_became_of_his_page() {
    let (h, alice, owner) = start("told").await;
    let bob = h.login("told-bob", "101", "bob").await;
    // Both places say the same to the author, and what players see stays beside it.
    let told = async || {
        let page = get(&h, Some(&alice), "/mods/told/page").await;
        assert_eq!(page.status, 200);
        let page = page.json();
        let mine = get(&h, Some(&alice), "/me/mods").await.json()["mods"][0].clone();
        assert_eq!((&mine["page_state"], &mine["page_reason"]), (&page["page_state"], &page["page_reason"]));
        assert_eq!(mine["mod_data"]["id"], "told");
        json!([page["page_state"], page["page_reason"], page["bio"]])
    };
    let say = async |decision: &str, reason: &str| {
        let sha256 = waiting_sha256(&h, &owner, "told").await;
        let body = json!({"decision": decision, "reason": reason, "sha256": sha256}).to_string().into_bytes();
        assert_eq!(http(&h.base, "POST", "/admin/pages/told/review", Some(&owner), Some(body), None).await.status, 200);
    };
    assert_eq!(told().await, json!(["none", null, ""]));
    put_page(&h, &alice, "told", json!({"bio": "one"})).await;
    assert_eq!(told().await, json!(["pending", null, ""]));
    say("reject", "no swearing").await;
    assert_eq!(told().await, json!(["rejected", "no swearing", ""]));
    put_page(&h, &alice, "told", json!({"bio": "two"})).await;
    assert_eq!(told().await, json!(["pending", null, ""]));
    say("approve", "good").await;
    assert_eq!(told().await, json!(["live", null, "two"]));

    say("always_check", "").await;
    put_page(&h, &alice, "told", json!({"bio": "three"})).await;
    assert_eq!(told().await, json!(["pending", null, "two"]));
    say("reject", "").await;
    assert_eq!(told().await, json!(["rejected", null, "two"]), "the old one is still there");
    say("hide", "a copy").await;
    assert_eq!(told().await, json!(["hidden", "a copy", ""]));
    put_page(&h, &alice, "told", json!({"bio": "four"})).await;
    assert_eq!(told().await, json!(["pending", "a copy", ""]));

    // Nobody else hears of it, not even that there is a page.
    for token in [None, Some(&bob), Some(&owner)] {
        assert_eq!(get(&h, token.map(String::as_str), "/mods/told/page").await.status, 404);
    }
    say("approve", "").await;
    for token in [None, Some(&bob), Some(&owner)] {
        for path in ["/mods/told/page", "/mods/told", "/mods"] {
            let seen = String::from_utf8(get(&h, token.map(String::as_str), path).await.body).unwrap();
            assert!(!seen.contains("page_state") && !seen.contains("page_reason"), "{path}: {seen}");
        }
    }
}

#[tokio::test]
async fn a_refused_page_sent_again_stays_refused() {
    let (h, alice, owner) = start("again").await;
    // Every version of the mod sends the page along.
    let send = async |bio: &str| put_page(&h, &alice, "again", json!({"bio": bio})).await.json()["state"].clone();
    let told = async || {
        let mine = get(&h, Some(&alice), "/me/mods").await.json()["mods"][0].clone();
        json!([mine["page_state"], mine["page_reason"]])
    };
    let waits = async || get(&h, Some(&owner), "/admin/pages").await.json()["pages"].as_array().unwrap().len();
    send("bad").await;
    review(&h, &owner, "again", "reject").await;
    for _ in 0..2 {
        assert_eq!(send("bad").await, "rejected");
        assert_eq!((told().await, waits().await), (json!(["rejected", "because"]), 0));
    }
    assert_eq!(send("good").await, "pending");
    assert_eq!((told().await, waits().await), (json!(["pending", null]), 1));
    review(&h, &owner, "again", "approve").await;

    review(&h, &owner, "again", "hide").await;
    assert_eq!(send("good").await, "hidden");
    assert_eq!((told().await, waits().await, bio(&h, "again").await), (json!(["hidden", "because"]), 0, None));
    // A change waits; taken back, nothing does, and a refused one leaves the page hidden.
    assert_eq!((send("better").await, send("good").await), (json!("pending"), json!("hidden")));
    assert_eq!((told().await, waits().await), (json!(["hidden", "because"]), 0));
    send("worse").await;
    review(&h, &owner, "again", "reject").await;
    assert_eq!((send("worse").await, send("good").await), (json!("hidden"), json!("hidden")));
    send("better").await;
    review(&h, &owner, "again", "approve").await;
    assert_eq!((send("better").await, told().await), (json!("live"), json!(["live", null])));

    // Refused while the owner checked him, it does not go live when he trusts him again.
    review(&h, &owner, "again", "always_check").await;
    send("bad").await;
    review(&h, &owner, "again", "reject").await;
    review(&h, &owner, "again", "trust").await;
    assert_eq!((send("bad").await, bio(&h, "again").await.unwrap()), (json!("rejected"), "better".to_string()));
    assert_eq!((send("best").await, bio(&h, "again").await.unwrap()), (json!("live"), "best".to_string()));
}

#[tokio::test]
async fn another_author_cannot_change_it() {
    let (h, alice, owner) = start("mine").await;
    let bob = h.login("mine-bob", "101", "bob").await;
    let bytes = png(2, 2, 3);
    let shot = put_shot(&h, &alice, "mine", bytes.clone()).await;
    // Not even the owner of the Workshop writes for an author.
    for token in [&bob, &owner] {
        assert_eq!(code(&put_page(&h, token, "mine", json!({"bio": "x"})).await), (404, "mod_not_found".into()));
        assert_eq!(put_shot_as(&h, token, "mine", &shot, bytes.clone()).await.status, 404);
    }
    assert_eq!(get(&h, Some(&bob), &format!("/mods/mine/page/shots/{shot}")).await.status, 404);
    assert_eq!(get(&h, Some(&alice), &format!("/mods/mine/page/shots/{shot}")).await.status, 200);
    let nobody = http(&h.base, "PUT", "/mods/mine/page", None, Some(b"{}".to_vec()), None).await;
    assert_eq!(nobody.status, 401);
    // A picture of one mod is none of another's.
    publish(&h, &bob, "his", "1.0.0").await;
    assert_eq!(code(&put_page(&h, &bob, "his", json!({"shots": [shot]})).await), (422, "shot_missing".into()));

    let alice_id = h.state.db.find_mod("mine").unwrap().unwrap().owner_id;
    h.state.db.set_banned(alice_id, true, alice_id, "", 0).unwrap();
    assert_eq!(code(&put_page(&h, &alice, "mine", json!({})).await), (403, "banned".into()));
}

#[tokio::test]
async fn a_shot_is_a_png_of_its_own_hash_and_size() {
    let (h, alice, _) = start("shot").await;
    let refused = async |bytes: Vec<u8>, why: &str| {
        let reply = put_shot_as(&h, &alice, "shot", &sha256_hex(&bytes), bytes).await;
        assert_eq!(code(&reply), (422, "invalid_shot".into()), "{why}");
        let message = reply.json()["error"]["message"].to_string();
        assert!(message.contains(why), "{why}: {message}");
    };
    refused(b"<html><script>alert(1)</script></html>".to_vec(), "no PNG").await;
    refused([b"\x89PNG\r\n\x1a\n".as_slice(), b"<html>and more than a head of it</html>"].concat(), "no PNG").await;
    refused(png(1921, 1, 0), "1920x1080").await;
    refused(png(1, 1081, 0), "1920x1080").await;
    // A small file that says it is huge is refused by its head.
    let mut huge = png(8, 8, 0);
    huge[16..24].copy_from_slice(&[0, 0, 0x4e, 0x20, 0, 0, 0x4e, 0x20]);
    refused(huge, "1920x1080").await;
    // The right head and nothing behind it.
    let whole = png(64, 64, 9);
    refused(whole[..whole.len() - 20].to_vec(), "damaged").await;
    refused(Vec::new(), "empty").await;
    // Nothing the owner would not see: animation, hidden data, words, or a file behind the picture.
    refused(with_chunk(png(8, 8, 0), b"acTL", 0x49f2_afe8), "acTL").await;
    refused(with_chunk(png(8, 8, 0), b"eXIf", 0xca79_9704), "eXIf").await;
    refused(marked_png(8, 8, 0), "tEXt").await;
    refused([png(8, 8, 0), b"<script>".to_vec()].concat(), "behind its end").await;
    refused(vec![0; 2 * 1024 * 1024 + 1], "2 MB").await;

    let other = sha256_hex(b"other");
    for name in [other.as_str(), "x", "..%2F..%2Fmods"] {
        assert_eq!(code(&put_shot_as(&h, &alice, "shot", name, whole.clone()).await), (422, "invalid_shot".into()));
    }
    assert!(!h.root.join("storage/pages").exists(), "nothing refused is kept");
    assert_eq!(std::fs::read_dir(h.root.join("storage/.quarantine")).unwrap().count(), 0);

    // A picture that hardly compresses, of almost all it may weigh.
    let mut seed = 1u32;
    let noise: Vec<u8> = (0..1000 * 600 * 4)
        .map(|at| {
            seed = seed.wrapping_mul(1_664_525).wrapping_add(1_013_904_223);
            if at % 4 == 3 { 255 } else { (seed >> 24) as u8 }
        })
        .collect();
    let mut large = gtcore::picture::encode(&noise, 1000, 600).unwrap();
    let text = large.windows(4).position(|name| name == b"tEXt").unwrap() - 4;
    large.drain(text..text + 12 + "Software\0gtmod build".len());
    assert!((1_750_000..2 * 1024 * 1024).contains(&large.len()), "{}", large.len());
    let shot = put_shot(&h, &alice, "shot", large).await;
    assert_eq!(put_shot(&h, &alice, "shot", png(1920, 1080, 8)).await.len(), 64);
    let nine = vec![shot; 9];
    assert_eq!(code(&put_page(&h, &alice, "shot", json!({"shots": nine})).await), (422, "too_many_shots".into()));
}

#[tokio::test]
async fn a_video_is_eleven_letters_of_youtube() {
    let (h, alice, _) = start("video").await;
    let id = "dQw4w9_gXc-";
    for link in [
        id.to_string(),
        format!("https://www.youtube.com/watch?v={id}"),
        format!("https://m.youtube.com/watch?app=desktop&v={id}&t=42s#x"),
        format!("http://youtube.com/watch/?v={id}"),
        format!("https://youtu.be/{id}?si=abc"),
        format!("youtu.be/{id}/"),
        format!("https://www.youtube.com/embed/{id}"),
        format!("https://www.youtube-nocookie.com/embed/{id}?rel=0"),
        format!("https://youtube.com/shorts/{id}"),
        format!("https://www.youtube.com/live/{id}?feature=share"),
    ] {
        let reply = put_page(&h, &alice, "video", json!({"videos": [link]})).await;
        assert_eq!((reply.status, &reply.json()["page"]["videos"]), (200, &json!([id])), "{link}");
    }
    for link in [
        "dQw4w9_gXc".to_string(),
        format!("{id}x"),
        "javascript:alert".to_string(),
        "dQw4w9\"gXc-".to_string(),
        format!("https://evil.example/watch?v={id}"),
        format!("https://youtube.com.evil.example/embed/{id}"),
        format!("https://evil.example/https://youtu.be/{id}"),
        format!("https://www.youtube.com/playlist?list={id}"),
        "https://www.youtube.com/watch".to_string(),
        String::new(),
    ] {
        let reply = put_page(&h, &alice, "video", json!({"videos": [link]})).await;
        assert_eq!(code(&reply), (422, "invalid_video".into()), "{link}");
    }
    let reply = put_page(&h, &alice, "video", json!({"videos": vec![id; 5]})).await;
    assert_eq!(code(&reply), (422, "too_many_videos".into()));
}

#[tokio::test]
async fn text_colour_and_repository_are_checked() {
    let (h, alice, _) = start("words").await;
    // 4000 characters, whatever they weigh, also with every one of them escaped.
    let escaped = format!("{{\"bio\":\"{}\"}}", "\\ud83c\\udfce".repeat(4000)).into_bytes();
    let reply = http(&h.base, "PUT", "/mods/words/page", Some(&alice), Some(escaped), None).await;
    assert_eq!(reply.status, 200, "{}", String::from_utf8_lossy(&reply.body));
    let lines = json!({"bio": "one\r\n\ttwo \u{1f468}\u{200d}\u{1f697}\n\n\u{645}\u{631}"});
    assert_eq!(put_page(&h, &alice, "words", lines).await.status, 200);
    for (page, what) in [
        (json!({"bio": "é".repeat(4001)}), "invalid_bio"),
        (json!({"bio": "a\u{1b}[2Jb"}), "invalid_bio"),
        (json!({"bio": "see gpj.\u{202e}exe"}), "invalid_bio"),
        (json!({"bio": "\u{2066}a\u{2069}"}), "invalid_bio"),
        (json!({"accent": "red"}), "invalid_accent"),
        (json!({"accent": "#12345é"}), "invalid_accent"),
        (json!({"accent": "#fff;}body{"}), "invalid_accent"),
        (json!({"repository": "https://gitlab.com/a/b"}), "invalid_repository"),
        (json!({"repository": "https://github.com/a"}), "invalid_repository"),
        (json!({"repository": "https://github.com/a/.."}), "invalid_repository"),
        (json!({"repository": "a/b/tree/main"}), "invalid_repository"),
        (json!({"repository": "javascript:alert(1)//a"}), "invalid_repository"),
    ] {
        assert_eq!(code(&put_page(&h, &alice, "words", page.clone()).await), (422, what.into()), "{page}");
    }
}

#[tokio::test]
async fn a_taken_down_mod_has_no_page_and_no_pictures() {
    let (h, alice, owner) = start("down").await;
    let shot = put_shot(&h, &alice, "down", png(4, 4, 1)).await;
    put_page(&h, &alice, "down", json!({"bio": "hello", "shots": [shot]})).await;
    review(&h, &owner, "down", "approve").await;
    let picture = format!("/mods/down/page/shots/{shot}");
    assert_eq!(get(&h, None, &picture).await.status, 200);
    assert_eq!(get(&h, None, &picture).await.header("cache-control"), Some("no-store"));

    let owner_id = h.state.db.upsert_user("42", "admin", true, 0).unwrap().id;
    h.state.db.set_takedown("down", owner_id, Some("stolen"), "stolen", 1).unwrap();
    for token in [None, Some(alice.as_str())] {
        assert_eq!(get(&h, token, "/mods/down/page").await.status, 404);
        assert_eq!(get(&h, token, &picture).await.status, 404);
    }
    assert_eq!(code(&put_page(&h, &alice, "down", json!({})).await), (409, "mod_taken_down".into()));
    let report = json!({"reason": "spam"}).to_string().into_bytes();
    assert_eq!(http(&h.base, "POST", "/mods/down/page/report", None, Some(report), None).await.status, 404);

    h.state.db.set_takedown("down", owner_id, None, "", 2).unwrap();
    assert_eq!(bio(&h, "down").await.unwrap(), "hello");
    // Hidden from the list is no page either.
    h.state.db.set_mod_status("down", owner_id, "unlisted", "", 3).unwrap();
    assert_eq!(get(&h, None, "/mods/down/page").await.status, 404);
    assert_eq!(get(&h, None, &picture).await.status, 404);
}

#[tokio::test]
async fn approving_a_page_does_not_approve_the_mod() {
    let (h, alice, owner) = start("apart").await;
    // While nothing happened, an update without new content goes out by itself.
    assert_eq!(publish(&h, &alice, "apart", "1.1.0").await["review_state"], "approved");
    let owner_id = h.state.db.upsert_user("42", "admin", true, 0).unwrap().id;
    h.state.db.set_pulled("apart", "1.1.0", owner_id, true, "no", 1).unwrap();
    put_page(&h, &alice, "apart", json!({"bio": "nice"})).await;
    assert_eq!(review(&h, &owner, "apart", "approve").await.status, 200);
    assert_eq!(publish(&h, &alice, "apart", "1.2.0").await["review_state"], "pending");
}

#[tokio::test]
async fn page_pictures_fill_only_their_share() {
    let (h, alice, _) = start("share").await;
    let bytes = png(4, 4, 1);
    let user_id = h.state.db.find_mod("share").unwrap().unwrap().owner_id;
    let fill = |size: usize| {
        let sql = "INSERT OR REPLACE INTO pictures (path, user_id, size, used_at) VALUES ('posts/1.jpg', ?1, ?2, 0)";
        h.state.db.conn().execute(sql, (user_id, size as i64)).unwrap();
    };
    // Room for one picture, to the byte; a post counts with it.
    fill(64 * 1024 * 1024 - bytes.len());
    let shot = put_shot(&h, &alice, "share", bytes.clone()).await;
    let more = png(4, 4, 2);
    let reply = put_shot_as(&h, &alice, "share", &sha256_hex(&more), more.clone()).await;
    assert_eq!(code(&reply), (409, "quota_pictures".into()));
    // One that is there costs nothing, and mods and other authors keep their room.
    assert_eq!(put_shot(&h, &alice, "share", bytes).await, shot);
    publish(&h, &alice, "share", "1.1.0").await;
    let bob = h.login("share-bob", "101", "bob").await;
    publish(&h, &bob, "bobs", "1.0.0").await;
    put_shot(&h, &bob, "bobs", more).await;

    // They do count towards the account's storage.
    let mut quota = h.state.quota();
    quota.user_bytes = 64 * 1024 * 1024;
    assert_eq!(h.state.db.check_quota(user_id, 1, quota.clone()).unwrap_err().code, "quota_bytes");
    fill(0);
    assert!(h.state.db.check_quota(user_id, 1, quota.clone()).is_ok());
}

#[tokio::test]
async fn pictures_no_page_names_go_after_a_day() {
    let (h, alice, owner) = start("sweep").await;
    let live = put_shot(&h, &alice, "sweep", png(4, 4, 1)).await;
    put_page(&h, &alice, "sweep", json!({"shots": [live]})).await;
    review(&h, &owner, "sweep", "approve").await;
    review(&h, &owner, "sweep", "always_check").await;
    let waiting = put_shot(&h, &alice, "sweep", png(4, 4, 2)).await;
    put_page(&h, &alice, "sweep", json!({"shots": [waiting]})).await;
    let unused = put_shot(&h, &alice, "sweep", png(4, 4, 3)).await;
    let there = |sha256: &str| h.root.join(format!("storage/pages/sweep/{sha256}.png")).exists();
    let day = 24 * 3600;
    let now = h.state.now();
    h.state.sweep(now + day - 60);
    assert!(there(&unused));
    h.state.sweep(now + day + 60);
    assert_eq!([&live, &waiting, &unused].map(|s| there(s)), [true, true, false]);
    // The day of a picture that leaves the page starts then, however old it is.
    review(&h, &owner, "sweep", "approve").await;
    h.state.sweep(now + 2 * day);
    assert!(there(&live));
    h.state.sweep(now + 3 * day);
    assert_eq!([&live, &waiting].map(|s| there(s)), [false, true]);
    let rows: i64 = h.state.db.conn().query_row("SELECT COUNT(*) FROM pictures", [], |r| r.get(0)).unwrap();
    assert_eq!(rows, 1);

    // A file whose row never came goes at the next start.
    let stray = h.root.join("storage/pages/sweep/stray.png");
    std::fs::write(&stray, "x").unwrap();
    let _again = repo_server::state::AppState::new(h.state.config.clone()).unwrap();
    assert!(!stray.exists() && there(&waiting));
}

#[tokio::test]
async fn a_forgotten_author_leaves_no_page_and_no_picture() {
    let (h, alice, _) = start("forget").await;
    let bob = h.login("forget-bob", "101", "bob").await;
    publish(&h, &bob, "stays", "1.0.0").await;
    let shot = put_shot(&h, &alice, "forget", png(4, 4, 1)).await;
    put_page(&h, &alice, "forget", json!({"bio": "me", "shots": [shot]})).await;
    let kept = put_shot(&h, &bob, "stays", png(4, 4, 2)).await;
    put_page(&h, &bob, "stays", json!({"bio": "him", "shots": [kept]})).await;
    let user_id = h.state.db.find_mod("forget").unwrap().unwrap().owner_id;
    let conn = h.state.db.conn();
    conn.execute("INSERT INTO pictures (path, user_id, size, used_at) VALUES ('posts/1.jpg', ?1, 1, 0)", [user_id]).unwrap();
    conn.execute("INSERT INTO repositories (mod_id, repository, checked_at) VALUES ('forget', 'x', 0)", []).unwrap();
    let mut paths = repo_server::pages::forget(&conn, user_id).unwrap();
    paths.sort();
    assert_eq!(paths, [format!("pages/forget/{shot}.png"), "posts/1.jpg".to_string()]);
    let left = |sql: &str| conn.query_row(sql, [], |r| r.get::<_, String>(0)).unwrap();
    assert_eq!(left("SELECT group_concat(mod_id) FROM mod_pages"), "stays");
    assert_eq!(left("SELECT CAST(COUNT(*) AS TEXT) FROM repositories"), "0");
    assert_eq!(left("SELECT group_concat(path) FROM pictures"), format!("pages/stays/{kept}.png"));
}

#[tokio::test]
async fn a_page_is_reported_anew_after_a_change() {
    let (h, alice, owner) = start("reported").await;
    put_page(&h, &alice, "reported", json!({"bio": "one"})).await;
    let report = async || {
        let body = json!({"reason": "spam", "details": "x"}).to_string().into_bytes();
        http(&h.base, "POST", "/mods/reported/page/report", None, Some(body), None).await
    };
    assert_eq!(report().await.status, 404, "nobody can see it yet");
    review(&h, &owner, "reported", "approve").await;
    assert_eq!(report().await.status, 204);
    for body in [json!({"reason": "boring"}), json!({"reason": "other", "details": "x".repeat(501)})] {
        let body = body.to_string().into_bytes();
        assert_eq!(http(&h.base, "POST", "/mods/reported/page/report", Some(&alice), Some(body), None).await.status, 400);
    }
    assert_eq!(code(&report().await), (409, "duplicate_report".into()));
    h.state.db.conn().execute("UPDATE mod_pages SET updated_at = updated_at + 1", []).unwrap();
    assert_eq!(report().await.status, 204);
    let reports = get(&h, Some(&owner), "/admin/reports").await.json();
    assert!(reports["reports"][0]["version"].as_str().unwrap().starts_with("page@"), "{reports}");
}

#[tokio::test]
async fn gtmod_shows_the_pages_with_their_pictures_and_decides() {
    let (h, alice, owner) = start("cli").await;
    let bytes = png(4, 4, 5);
    let shot = put_shot(&h, &alice, "cli", bytes.clone()).await;
    put_page(&h, &alice, "cli", json!({"bio": "approve me", "shots": [shot], "repository": "alice/cli"})).await;
    let folder = h.root.join("shown");
    let base = h.base.clone();
    let (shown, decided) = tokio::task::spawn_blocking(move || {
        let client = Client::new(&base, &owner).unwrap();
        let shown = client.waiting_pages(Some(&folder)).unwrap();
        let decided = client.decide_page("cli", "approve", "fine", shown["pages"][0]["sha256"].as_str()).unwrap();
        (shown, decided)
    })
    .await
    .unwrap();
    let page = &shown["pages"][0];
    assert!(page["repository_note"].as_str().unwrap().contains("without being looked at"), "{page}");
    // The author's words stand apart from the server's.
    assert_eq!(page["untrusted_mod_data"]["pending"]["bio"], "approve me");
    assert!(page.get("pending").is_none() && page.get("live").is_none());
    assert_eq!(std::fs::read(page["pictures"][0].as_str().unwrap()).unwrap(), bytes);
    assert_eq!(decided["page"]["state"], "live");
    assert_eq!(bio(&h, "cli").await.unwrap(), "approve me");
}
