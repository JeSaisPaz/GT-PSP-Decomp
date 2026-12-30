//! The posts of players in the showcase: who sees them when, and what is left of a stranger's picture.

mod common;

use std::alloc::{GlobalAlloc, Layout, System};
use std::cell::Cell;
use std::io::Cursor;

use common::*;
use image::{DynamicImage, ImageFormat, Rgb, RgbImage, Rgba, RgbaImage};
use repo_server::posts;
use serde_json::{Value, json};

/// What this thread holds, and the most it held.
struct Counting;

thread_local! {
    static HELD: Cell<isize> = const { Cell::new(0) };
    static MOST: Cell<isize> = const { Cell::new(0) };
}

fn held(change: isize) {
    let _ = HELD.try_with(|held| {
        held.set(held.get() + change);
        MOST.with(|most| most.set(most.get().max(held.get())));
    });
}

// SAFETY: the system's allocator does the work; only sizes are noted.
unsafe impl GlobalAlloc for Counting {
    unsafe fn alloc(&self, layout: Layout) -> *mut u8 {
        held(layout.size() as isize);
        unsafe { System.alloc(layout) }
    }
    unsafe fn dealloc(&self, at: *mut u8, layout: Layout) {
        held(-(layout.size() as isize));
        unsafe { System.dealloc(at, layout) }
    }
}

#[global_allocator]
static COUNTING: Counting = Counting;

fn encoded(picture: impl Into<DynamicImage>, format: ImageFormat) -> Vec<u8> {
    let mut out = Cursor::new(Vec::new());
    picture.into().write_to(&mut out, format).unwrap();
    out.into_inner()
}

fn jpeg(width: u32, height: u32) -> Vec<u8> {
    encoded(RgbImage::from_fn(width, height, |x, _| Rgb([(x % 256) as u8, 90, 30])), ImageFormat::Jpeg)
}

/// A JPEG with an Exif part that says where it was taken and that it lies on its side, a comment,
/// and something behind its end.
fn jpeg_with_secrets(width: u32, height: u32) -> Vec<u8> {
    let mut exif = b"Exif\0\0MM\0\x2a\0\0\0\x08\0\x01".to_vec();
    exif.extend(b"\x01\x12\0\x03\0\0\0\x01\0\x06\0\0"); // Orientation: turn right
    exif.extend(b"\0\0\0\0GPS-48.8584N-2.2945E");
    let part = |kind: u8, data: &[u8]| {
        let mut part = vec![0xff, kind];
        part.extend((data.len() as u16 + 2).to_be_bytes());
        part.extend(data);
        part
    };
    let plain = jpeg(width, height);
    [&plain[..2], &part(0xe1, &exif), &part(0xfe, b"SECRET-COMMENT"), &plain[2..], b"SECRET-TAIL"].concat()
}

/// The size in its head changed; the rest stays that of a small picture.
fn jpeg_said_to_be(width: u16, height: u16) -> Vec<u8> {
    let mut bytes = jpeg(16, 16);
    let at = bytes.windows(2).position(|w| w == [0xff, 0xc0]).unwrap();
    bytes[at + 5..at + 7].copy_from_slice(&height.to_be_bytes());
    bytes[at + 7..at + 9].copy_from_slice(&width.to_be_bytes());
    bytes
}

fn png_said_to_be(width: u32, height: u32) -> Vec<u8> {
    let mut bytes = encoded(RgbImage::new(16, 16), ImageFormat::Png);
    bytes[16..20].copy_from_slice(&width.to_be_bytes());
    bytes[20..24].copy_from_slice(&height.to_be_bytes());
    let crc = bytes[12..29].iter().fold(!0u32, |crc, byte| {
        (0..8).fold(crc ^ u32::from(*byte), |crc, _| (crc >> 1) ^ (0xedb8_8320 & (crc & 1).wrapping_neg()))
    });
    bytes[29..33].copy_from_slice(&(!crc).to_be_bytes());
    bytes
}

async fn post_picture(h: &Harness, token: &str, title: &str, picture: Vec<u8>, kind: &str) -> HttpResponse {
    let (url, token, title, kind) = (format!("{}/posts", h.base), token.to_string(), title.to_string(), kind.to_string());
    tokio::task::spawn_blocking(move || {
        let agent: ureq::Agent = ureq::Agent::config_builder().http_status_as_error(false).build().into();
        let sent = agent
            .post(&url)
            .header("Authorization", &format!("Bearer {token}"))
            .header("Content-Type", &kind)
            .header("x-title", &percent_encode(&title))
            .send(picture.as_slice());
        let mut answer = sent.unwrap();
        let body = answer.body_mut().read_to_vec().unwrap();
        HttpResponse { status: answer.status().as_u16(), headers: Default::default(), body }
    })
    .await
    .unwrap()
}

async fn post_video(h: &Harness, token: &str, title: &str) -> HttpResponse {
    let body = json!({"title": title, "video": "https://www.youtube.com/watch?v=dQw4w9WgXcQ&t=5"});
    call(&h.base, "POST", "/posts", Some(token), Some(body), &[]).await
}

/// The number of a post that was taken, and its state.
fn made(answer: &HttpResponse) -> (i64, String) {
    assert_eq!(answer.status, 201, "{}", String::from_utf8_lossy(&answer.body));
    (answer.json()["id"].as_i64().unwrap(), answer.json()["state"].as_str().unwrap().to_string())
}

fn told(answer: &HttpResponse) -> (u16, String) {
    (answer.status, answer.json()["error"]["code"].as_str().unwrap_or_default().to_string())
}

async fn get(h: &Harness, token: Option<&str>, path: &str) -> HttpResponse {
    http(&h.base, "GET", path, token, None, None).await
}

async fn listed(h: &Harness) -> Vec<i64> {
    let list = get(h, None, "/posts").await.json();
    list["posts"].as_array().unwrap().iter().map(|post| post["id"].as_i64().unwrap()).collect()
}

/// The owner decides about what waits, or about what he names.
async fn review(h: &Harness, owner: &str, id: i64, decision: &str) -> HttpResponse {
    let waiting = get(h, Some(owner), "/admin/posts").await.json();
    let item = waiting["posts"].as_array().into_iter().flatten().find(|post| post["id"] == id).cloned().unwrap_or_default();
    let body = json!({"decision": decision, "reason": "because", "sha256": item["sha256"]});
    call(&h.base, "POST", &format!("/admin/posts/{id}/review"), Some(owner), Some(body), &[]).await
}

/// A harness with a player, and the owner.
async fn start(name: &str) -> (Harness, String, String) {
    let h = start_harness(name).await;
    let player = h.login(&format!("{name}-1"), "100", "kaz").await;
    let owner = h.login(&format!("{name}-2"), "42", "admin").await;
    (h, player, owner)
}

#[tokio::test]
async fn the_first_post_waits_the_second_is_live() {
    let (h, player, owner) = start("po-first").await;
    let (first, state) = made(&post_picture(&h, &player, " Côte d'Azur, 夜 ", jpeg(40, 30), "image/jpeg").await);
    assert_eq!(state, "pending");
    let picture = format!("/posts/{first}/picture");
    assert_eq!(listed(&h).await, Vec::<i64>::new());
    // Only its author and the owner see it.
    assert_eq!(told(&get(&h, None, &picture).await), (404, "post_not_found".into()));
    let other = h.login("po-other", "101", "other").await;
    assert_eq!(get(&h, Some(&other), &picture).await.status, 404);
    for token in [&player, &owner] {
        let shown = get(&h, Some(token), &picture).await;
        assert_eq!((shown.status, shown.header("content-type"), shown.header("x-content-type-options")), (200, Some("image/jpeg"), Some("nosniff")));
    }
    // A second one before the first is judged waits as well.
    assert_eq!(made(&post_video(&h, &player, "one more").await).1, "pending");
    assert_eq!(review(&h, &player, first, "approve").await.status, 403);

    // An approval names what was looked at.
    let decide = async |sha256: Value| {
        let body = json!({"decision": "approve", "sha256": sha256});
        call(&h.base, "POST", &format!("/admin/posts/{first}/review"), Some(&owner), Some(body), &[]).await
    };
    assert_eq!(told(&decide(Value::Null).await), (400, "sha256_required".into()));
    assert_eq!(told(&decide(json!("0".repeat(64))).await), (409, "post_changed".into()));
    let done = review(&h, &owner, first, "approve").await;
    assert_eq!((done.status, &done.json()["state"], &done.json()["publisher"]), (200, &json!("live"), &json!("kaz")));

    let (third, state) = made(&post_video(&h, &player, "live at once").await);
    assert_eq!(state, "live");
    let list = get(&h, None, "/posts").await.json();
    assert_eq!((&list["page"], &list["per_page"], &list["total"]), (&json!(1), &json!(24), &json!(2)));
    let mut shown = list["posts"].as_array().unwrap().clone();
    for post in &mut shown {
        assert!(post.as_object_mut().unwrap().remove("created_at").unwrap().as_i64().unwrap() > 1_700_000_000);
    }
    let video = json!({"id": third, "author": "kaz", "author_rank": "novice", "title": "live at once", "video": "dQw4w9WgXcQ", "width": 0, "height": 0});
    let still = json!({"id": first, "author": "kaz", "author_rank": "novice", "title": "Côte d'Azur, 夜", "video": null, "width": 40, "height": 30});
    assert_eq!(shown, [video, still]);
    assert_eq!(get(&h, None, &picture).await.status, 200);
    assert_eq!(get(&h, None, &format!("/posts/{third}/picture")).await.status, 404, "a video has none");
}

#[tokio::test]
async fn a_hidden_post_is_gone_and_its_author_reads_why() {
    let (h, player, owner) = start("po-hide").await;
    let (first, _) = made(&post_video(&h, &player, "first").await);
    review(&h, &owner, first, "approve").await;
    let (second, _) = made(&post_picture(&h, &player, "second", jpeg(8, 8), "image/jpeg").await);
    assert_eq!(listed(&h).await, [second, first]);
    assert_eq!(review(&h, &owner, second, "hide").await.json()["state"], "hidden");
    assert_eq!(listed(&h).await, [first]);
    assert_eq!(get(&h, None, &format!("/posts/{second}/picture")).await.status, 404);
    // Trust is over: the next one waits, until one is approved again.
    let (third, state) = made(&post_video(&h, &player, "third").await);
    assert_eq!(state, "pending");

    let mine = get(&h, Some(&player), "/me/posts").await.json();
    let said: Vec<_> = mine["posts"].as_array().unwrap().iter().map(|p| (p["id"].clone(), p["state"].clone(), p["reason"].clone())).collect();
    assert_eq!(said, [(json!(third), json!("pending"), Value::Null), (json!(second), json!("hidden"), json!("because")), (json!(first), json!("live"), Value::Null)]);
    assert_eq!((&mine["total"], &mine["per_page"]), (&json!(3), &json!(24)));
    assert_eq!(get(&h, None, "/me/posts").await.status, 401);
    // The words for it stand in the log, and none of them is one about a mod.
    let log = get(&h, Some(&owner), &format!("/admin/audit?mod_id=post:{second}")).await.json();
    assert_eq!(log["audit"][0]["action"], "post_hide");
    // An approval gives a hidden one back.
    let body = json!({"decision": "approve", "sha256": posts::item(&h.state.db, second).unwrap().sha256});
    let back = call(&h.base, "POST", &format!("/admin/posts/{second}/review"), Some(&owner), Some(body.clone()), &[]).await;
    assert_eq!(back.status, 200);
    assert_eq!(listed(&h).await, [second, first]);
    let again = call(&h.base, "POST", &format!("/admin/posts/{second}/review"), Some(&owner), Some(body), &[]).await;
    assert_eq!(told(&again), (409, "nothing_waits".into()));
}

#[tokio::test]
async fn a_picture_loses_its_hidden_data() {
    let (h, player, owner) = start("po-exif").await;
    let sent = jpeg_with_secrets(40, 30);
    assert!(String::from_utf8_lossy(&sent).contains("GPS-48"));
    let (id, _) = made(&post_picture(&h, &player, "from my phone", sent, "image/jpeg").await);
    let stored = get(&h, Some(&owner), &format!("/posts/{id}/picture")).await.body;
    for secret in ["GPS-48", "Exif", "SECRET"] {
        assert!(!stored.windows(secret.len()).any(|w| w == secret.as_bytes()), "{secret}");
    }
    // Turned as the camera meant it, since nothing says so any more.
    let shown = image::load_from_memory_with_format(&stored, ImageFormat::Jpeg).unwrap();
    assert_eq!((shown.width(), shown.height()), (30, 40));

    // What a transparent pixel hides does not come to light.
    let clear = RgbaImage::from_pixel(8, 8, Rgba([255, 255, 255, 0]));
    let (jpeg, ..) = posts::remade(&encoded(clear, ImageFormat::Png)).unwrap();
    assert!(image::load_from_memory(&jpeg).unwrap().to_rgb8().pixels().all(|p| p.0.iter().all(|c| *c < 8)));
}

#[test]
fn a_picture_marked_from_a_disc_is_refused() {
    let png = encoded(RgbImage::from_pixel(8, 8, Rgb([1, 2, 3])), ImageFormat::Png);
    let marked = gtcore::stamp::png(&png).unwrap();
    assert!(gtcore::stamp::marked(&marked));
    assert!(posts::remade(&marked).is_err());
}

#[test]
fn a_large_picture_is_made_smaller() {
    let size = |width, height| {
        let (jpeg, w, h) = posts::remade(&jpeg(width, height)).unwrap();
        let shown = image::load_from_memory(&jpeg).unwrap();
        assert_eq!((shown.width(), shown.height()), (w, h));
        (w, h)
    };
    assert_eq!(size(1920, 1080), (1920, 1080));
    assert_eq!(size(3840, 2160), (1920, 1080));
    assert_eq!(size(1000, 4000), (480, 1920));
    // The widest strip keeps a row.
    assert_eq!(size(8000, 2), (1920, 1));
}

#[tokio::test]
async fn a_small_file_of_huge_size_is_refused() {
    for huge in [jpeg_said_to_be(20_000, 20_000), png_said_to_be(20_000, 20_000), png_said_to_be(1, 40_000), png_said_to_be(5000, 4000)] {
        assert!(huge.len() < 4096);
        let before = HELD.get();
        MOST.set(before);
        assert!(posts::remade(&huge).is_err());
        let most = MOST.get() - before;
        assert!(most < 64 << 20, "{most} bytes");
    }
    let (h, player, _) = start("po-huge").await;
    let mut cut = jpeg(64, 64);
    cut.truncate(cut.len() / 8);
    for bad in [jpeg_said_to_be(20_000, 20_000), png_said_to_be(20_000, 20_000), cut, b"<svg onload=alert(1)>".to_vec(), Vec::new()] {
        assert_eq!(told(&post_picture(&h, &player, "huge", bad, "image/png").await), (422, "invalid_picture".into()));
    }
    let too_long = post_picture(&h, &player, "long", vec![0; (4 << 20) + 1], "image/jpeg").await;
    assert_eq!(told(&too_long), (413, "payload_too_large".into()));
    let gif = post_picture(&h, &player, "a gif", b"GIF89a".to_vec(), "image/gif").await;
    assert_eq!(told(&gif), (415, "wrong_type".into()));
    // Nothing is left of them.
    assert_eq!(std::fs::read_dir(h.root.join("storage/.quarantine")).unwrap().count(), 0);
    assert!(!h.root.join("storage/posts").exists());
}

#[tokio::test]
async fn titles_and_videos_are_checked() {
    let (h, player, _) = start("po-words").await;
    let long = "é".repeat(101);
    for title in ["", "   ", &long, "a\u{0}b", "a\nb", "a\u{202e}b"] {
        assert_eq!(told(&post_picture(&h, &player, title, jpeg(8, 8), "image/jpeg").await), (422, "invalid_title".into()), "{title:?}");
        assert_eq!(told(&post_video(&h, &player, title).await), (422, "invalid_title".into()), "{title:?}");
    }
    let send = async |body: Value| call(&h.base, "POST", "/posts", Some(&player), Some(body), &[]).await;
    for video in ["https://evil.example/watch?v=dQw4w9WgXcQ", "javascript:alert(1)", ""] {
        assert_eq!(told(&send(json!({"title": "t", "video": video})).await), (422, "invalid_video".into()), "{video}");
    }
    assert_eq!(told(&send(json!(["t"])).await), (400, "invalid_json".into()));
    assert_eq!(told(&send(json!({"title": "x".repeat(20_000), "video": "v"})).await), (413, "payload_too_large".into()));
    made(&post_video(&h, &player, &"é".repeat(100)).await);
}

#[tokio::test]
async fn ten_posts_a_day() {
    let (h, player, owner) = start("po-ten").await;
    let (first, _) = made(&post_video(&h, &player, "first").await);
    review(&h, &owner, first, "approve").await;
    for n in 0..9 {
        // What is refused is not counted.
        assert_eq!(post_video(&h, &player, "").await.status, 422);
        made(&post_video(&h, &player, &format!("post {n}")).await);
    }
    assert_eq!(told(&post_video(&h, &player, "one too many").await), (429, "rate_limited".into()));
    // Deleting one makes no room for another.
    let (all, other) = (get(&h, Some(&player), "/me/posts").await.json(), h.login("po-ten-2", "101", "other").await);
    let path = format!("/posts/{}", all["posts"][0]["id"]);
    assert_eq!(call(&h.base, "DELETE", &path, Some(&player), None, &[]).await.status, 204);
    assert_eq!(post_video(&h, &player, "still").await.status, 429);
    made(&post_video(&h, &other, "somebody else").await);
}

#[tokio::test]
async fn refused_attempts_are_counted_too() {
    let (h, player, _) = start("po-tries").await;
    for _ in 0..30 {
        assert_eq!(post_video(&h, &player, "").await.status, 422);
    }
    assert_eq!(told(&post_video(&h, &player, "").await), (429, "rate_limited".into()));
    assert_eq!(told(&post_video(&h, &player, "a good one").await), (429, "rate_limited".into()));
    let other = h.login("po-tries-3", "101", "other").await;
    made(&post_video(&h, &other, "somebody else").await);
}

#[tokio::test]
async fn three_posts_of_an_unknown_author_wait() {
    let (h, player, owner) = start("po-three").await;
    let (first, _) = made(&post_video(&h, &player, "one").await);
    for title in ["two", "three"] {
        made(&post_video(&h, &player, title).await);
    }
    assert_eq!(told(&post_video(&h, &player, "four").await), (409, "quota_pending".into()));
    review(&h, &owner, first, "approve").await;
    assert_eq!(made(&post_video(&h, &player, "four").await).1, "live");

    // Whoever has an approved mod is known.
    let modder = h.login("po-three-3", "101", "modder").await;
    let package = make_package(&h.root, "known", "known", "1.0.0", "", &[]);
    assert_eq!(http(&h.base, "POST", "/mods", Some(&modder), Some(package), Some("application/octet-stream")).await.status, 201);
    h.state.db.conn().execute("UPDATE mod_versions SET review_state = 'approved'", []).unwrap();
    for n in 0..4 {
        assert_eq!(made(&post_video(&h, &modder, &format!("film {n}")).await).1, "pending");
    }
}

#[tokio::test]
async fn pictures_of_unknown_authors_have_a_room_of_their_own() {
    let h = start_harness_with("po-own-room", |config| config.newcomers_max_bytes = 100 << 20).await;
    let (player, owner) = (h.login("po-own-1", "100", "kaz").await, h.login("po-own-2", "42", "admin").await);
    let other = h.login("po-own-3", "101", "other").await;
    let known = h.login("po-own-4", "102", "known").await;
    let (id, _) = made(&post_video(&h, &known, "a film").await);
    review(&h, &owner, id, "approve").await;
    made(&post_picture(&h, &player, "one", jpeg(8, 8), "image/jpeg").await);
    h.state.db.conn().execute("UPDATE pictures SET size = 512 * 1024 * 1024", []).unwrap();
    assert_eq!(told(&post_picture(&h, &other, "two", jpeg(8, 8), "image/jpeg").await), (507, "newcomers_full".into()));
    made(&post_picture(&h, &known, "by somebody known", jpeg(8, 8), "image/jpeg").await);
    // The first mod of a new author has its room still.
    let number: i64 = h.state.db.conn().query_row("SELECT id FROM users WHERE github_id = '101'", [], |r| r.get(0)).unwrap();
    h.state.db.check_quota(number, 1, h.state.quota()).unwrap();
}

#[tokio::test]
async fn pictures_nobody_sees_go_after_a_week() {
    let (h, player, owner) = start("po-week").await;
    let banned = h.login("po-week-3", "101", "banned").await;
    let waits = h.login("po-week-4", "102", "waits").await;
    let picture = async |token: &str| made(&post_picture(&h, token, "a picture", jpeg(8, 8), "image/jpeg").await).0;
    let live = picture(&player).await;
    review(&h, &owner, live, "approve").await;
    let hidden = picture(&player).await;
    review(&h, &owner, hidden, "hide").await;
    let of_banned = picture(&banned).await;
    review(&h, &owner, of_banned, "approve").await;
    let number: i64 = h.state.db.conn().query_row("SELECT id FROM users WHERE github_id = '101'", [], |r| r.get(0)).unwrap();
    h.state.db.set_banned(number, true, number, "r", h.state.now()).unwrap();
    let waiting = picture(&waits).await;
    let there = || [live, hidden, of_banned, waiting].map(|id| h.root.join(format!("storage/posts/{id}/picture.jpg")).exists());

    let day = 24 * 3600;
    h.state.sweep(h.state.now() + 6 * day);
    assert_eq!(there(), [true; 4]);
    h.state.sweep(h.state.now() + 8 * day);
    assert_eq!(there(), [true, false, false, true]);
    assert_eq!(h.state.db.conn().query_row("SELECT COUNT(*) FROM pictures", [], |r| r.get::<_, i64>(0)).unwrap(), 2);
    // No post without its picture comes back.
    h.state.db.set_banned(number, false, number, "r", h.state.now()).unwrap();
    assert_eq!(listed(&h).await, [live]);
    let mine = get(&h, Some(&banned), "/me/posts").await.json();
    assert_eq!(mine["posts"][0]["state"], "hidden");
    assert!(mine["posts"][0]["reason"].as_str().unwrap().contains("deleted"));
    let mine = get(&h, Some(&player), "/me/posts").await.json();
    assert_eq!(mine["posts"][0]["reason"], "because");
    let body = json!({"decision": "approve", "sha256": posts::item(&h.state.db, hidden).unwrap().sha256});
    let back = call(&h.base, "POST", &format!("/admin/posts/{hidden}/review"), Some(&owner), Some(body), &[]).await;
    assert_eq!(told(&back), (409, "picture_gone".into()));
}

#[tokio::test]
async fn a_file_left_behind_blocks_no_picture() {
    let (h, player, _) = start("po-left").await;
    let left = h.root.join("storage/posts/1/picture.jpg");
    std::fs::create_dir_all(left.parent().unwrap()).unwrap();
    std::fs::write(&left, "x").unwrap();
    assert_eq!(made(&post_picture(&h, &player, "one", jpeg(8, 8), "image/jpeg").await).0, 1);
    assert!(image::open(&left).is_ok());
}

#[tokio::test]
async fn a_banned_account_cannot_post_and_its_posts_are_gone() {
    let (h, player, owner) = start("po-ban").await;
    let (id, _) = made(&post_picture(&h, &player, "mine", jpeg(8, 8), "image/jpeg").await);
    review(&h, &owner, id, "approve").await;
    let (waits, _) = {
        h.state.db.conn().execute("UPDATE users SET posts_trusted = 0", []).unwrap();
        made(&post_video(&h, &player, "waits").await)
    };
    let number: i64 = h.state.db.conn().query_row("SELECT id FROM users WHERE github_id = '100'", [], |r| r.get(0)).unwrap();
    let ban = async |banned: bool| {
        let body = json!({"banned": banned, "reason": "r"});
        assert_eq!(call(&h.base, "POST", &format!("/admin/users/{number}/ban"), Some(&owner), Some(body), &[]).await.status, 200);
    };
    ban(true).await;
    assert_eq!(told(&post_video(&h, &player, "again").await), (403, "banned".into()));
    assert_eq!(listed(&h).await, Vec::<i64>::new());
    assert_eq!(get(&h, None, &format!("/posts/{id}/picture")).await.status, 404);
    let waiting = get(&h, Some(&owner), "/admin/posts").await.json();
    assert_eq!(waiting["posts"], json!([]), "{waits} waits for nobody");
    ban(false).await;
    assert_eq!(listed(&h).await, [id]);
}

#[tokio::test]
async fn a_post_is_deleted_by_its_author_or_the_owner() {
    let (h, player, owner) = start("po-delete").await;
    let other = h.login("po-delete-3", "101", "other").await;
    let (id, _) = made(&post_picture(&h, &player, "mine", jpeg(8, 8), "image/jpeg").await);
    let delete = async |id: i64, token: Option<&str>| call(&h.base, "DELETE", &format!("/posts/{id}"), token, None, &[]).await;
    let file = h.root.join(format!("storage/posts/{id}/picture.jpg"));
    assert!(file.is_file());
    // Nobody else learns that it waits.
    assert_eq!(delete(id, None).await.status, 401);
    assert_eq!(told(&delete(id, Some(&other)).await), (404, "post_not_found".into()));
    review(&h, &owner, id, "approve").await;
    assert_eq!(told(&delete(id, Some(&other)).await), (403, "not_your_post".into()));
    assert!(file.is_file());
    let gone = delete(id, Some(&player)).await;
    assert_eq!((gone.status, gone.body.len(), file.exists()), (204, 0, false));
    assert_eq!(told(&delete(id, Some(&player)).await), (404, "post_not_found".into()));
    assert_eq!(h.state.db.conn().query_row("SELECT COUNT(*) FROM pictures", [], |r| r.get::<_, i64>(0)).unwrap(), 0);
    // One that waits, by the owner; that is written down.
    let (id, _) = made(&post_video(&h, &other, "waits").await);
    assert_eq!(delete(id, Some(&owner)).await.status, 204);
    let log = get(&h, Some(&owner), &format!("/admin/audit?mod_id=post:{id}")).await.json();
    assert_eq!(log["audit"][0]["action"], "post_delete");
    // The number of a post is not given again.
    assert!(made(&post_video(&h, &other, "next").await).0 > id);
}

#[tokio::test]
async fn posts_are_reported_like_pages() {
    let (h, player, owner) = start("po-report").await;
    let (id, _) = made(&post_video(&h, &player, "mine").await);
    let report = async |body: Value| call(&h.base, "POST", &format!("/posts/{id}/report"), None, Some(body), &[]).await;
    let good = json!({"reason": "stolen", "details": "this is my film"});
    assert_eq!(told(&report(good.clone()).await), (404, "post_not_found".into()));
    review(&h, &owner, id, "approve").await;
    assert_eq!(told(&report(json!({"reason": "dull", "details": ""})).await), (400, "invalid_reason".into()));
    assert_eq!(report(good.clone()).await.status, 204);
    assert_eq!(told(&report(good).await), (409, "duplicate_report".into()));
    let reports = get(&h, Some(&owner), "/admin/reports").await.json();
    assert_eq!((&reports["reports"][0]["mod_id"], &reports["reports"][0]["reason"]), (&json!(format!("post:{id}")), &json!("stolen")));
}

#[tokio::test]
async fn posts_go_with_their_account() {
    let h = start_harness("po-account").await;
    let post = async |path: &str, token: Option<&str>, body: Value| call(&h.base, "POST", path, token, Some(body), &[]).await;
    let mut tokens = Vec::new();
    for name in ["louis", "marie"] {
        let made_account = post("/account", None, json!({"name": name, "password": "correct horse battery"})).await.json();
        let token = made_account["token"].as_str().unwrap().to_string();
        made(&post_picture(&h, &token, &format!("by {name}"), jpeg(8, 8), "image/jpeg").await);
        made(&post_video(&h, &token, &format!("film of {name}")).await);
        tokens.push(token);
    }
    let export = get(&h, Some(&tokens[0]), "/account/export").await.json();
    let titles: Vec<_> = export["posts"].as_array().unwrap().iter().map(|post| post["title"].clone()).collect();
    assert_eq!(titles, [json!("by louis"), json!("film of louis")]);
    assert_eq!(export["pictures"].as_array().unwrap().len(), 1);

    let gone = call(&h.base, "DELETE", "/account", Some(&tokens[0]), Some(json!({"password": "correct horse battery"})), &[]).await;
    assert_eq!(gone.status, 200);
    let left: Vec<String> = h.state.db.conn().prepare("SELECT title FROM posts ORDER BY id").unwrap().query_map([], |r| r.get(0)).unwrap().map(Result::unwrap).collect();
    assert_eq!(left, ["by marie", "film of marie"]);
    let files: Vec<_> = std::fs::read_dir(h.root.join("storage/posts")).unwrap().flatten().filter(|dir| dir.path().join("picture.jpg").exists()).collect();
    assert_eq!(files.len(), 1);
}

#[tokio::test]
async fn pictures_of_posts_share_the_room_of_pages() {
    let (h, player, _) = start("po-room").await;
    let (id, _) = made(&post_picture(&h, &player, "one", jpeg(8, 8), "image/jpeg").await);
    h.state.db.conn().execute("UPDATE pictures SET size = 64 * 1024 * 1024 WHERE path = ?1", [format!("posts/{id}/picture.jpg")]).unwrap();
    assert_eq!(told(&post_picture(&h, &player, "two", jpeg(8, 8), "image/jpeg").await), (409, "quota_pictures".into()));
    made(&post_video(&h, &player, "a film needs no room").await);

    // A file whose row never came goes at the next start, the others stay.
    let lost = h.root.join("storage/posts/999/picture.jpg");
    std::fs::create_dir_all(lost.parent().unwrap()).unwrap();
    std::fs::write(&lost, "x").unwrap();
    let again = repo_server::state::AppState::new(h.state.config.clone()).unwrap();
    assert!(!lost.exists() && h.root.join(format!("storage/posts/{id}/picture.jpg")).exists());
    // A day later too: the sweep of the pages' pictures is not about these.
    again.sweep(again.now() + 2 * 24 * 3600);
    assert!(h.root.join(format!("storage/posts/{id}/picture.jpg")).exists());
}

#[tokio::test]
async fn the_owners_program_shows_and_decides() {
    let (h, player, owner) = start("po-admin").await;
    let (id, _) = made(&post_picture(&h, &player, "look", jpeg(8, 8), "image/jpeg").await);
    let (unwanted, _) = made(&post_video(&h, &player, "unwanted").await);
    let (base, folder) = (h.base.clone(), h.root.join("look"));
    let shown = tokio::task::spawn_blocking(move || {
        let client = gtmod::admin::Client::new(&base, &owner).unwrap();
        let shown = client.waiting_posts(Some(&folder)).unwrap();
        let sha256 = shown["posts"][0]["sha256"].as_str().unwrap().to_string();
        assert!(client.decide_post(&id.to_string(), "approve", "", Some("0")).is_err());
        client.decide_post(&id.to_string(), "approve", "", Some(&sha256)).unwrap();
        assert_eq!(client.delete_post(&unwanted.to_string()).unwrap()["deleted"], true);
        assert!(client.delete_post(&unwanted.to_string()).is_err());
        shown
    })
    .await
    .unwrap();
    assert_eq!(shown["posts"][0]["untrusted_mod_data"]["title"], "look");
    let file = shown["posts"][0]["picture_file"].as_str().unwrap();
    assert!(image::open(file).is_ok());
    assert_eq!(listed(&h).await, [id]);
    assert!(posts::item(&h.state.db, unwanted).is_err());
}
