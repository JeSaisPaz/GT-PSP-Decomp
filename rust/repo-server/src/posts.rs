//! Pictures and videos players post to the showcase. A player's first post waits for the owner; once he
//! has approved one, the next are live at once, until he hides one. Of a picture only what can be
//! seen is kept: it is decoded and written anew.

use std::io::{self, Write};
use std::sync::Arc;
use std::time::Duration;

use axum::Json;
use axum::body::Body;
use axum::extract::rejection::{JsonRejection, QueryRejection};
use axum::extract::{Path, Query, State};
use axum::http::{HeaderMap, StatusCode, header};
use axum::response::{IntoResponse, Response};
use gtcore::manifest::steers_text;
use image::codecs::jpeg::JpegEncoder;
use image::imageops::FilterType;
use image::metadata::Orientation;
use image::{DynamicImage, ImageDecoder, ImageFormat, ImageReader, Limits, Rgb, RgbImage};
use rusqlite::{Connection, OptionalExtension, params};
use serde::{Deserialize, Serialize};

use crate::api::{file_body, limit_pictures, limit_reads, no_store};
use crate::auth::{AdminUser, AuthUser, ClientIp, OptionalUser, authenticate, is_admin, sha256_hex};
use crate::db::{Db, Quota, audit, db_err, has_approved_mod, publisher, refuse_publisher_in};
use crate::error::{ApiError, json_body};
use crate::moderation::{Cursor, PAGE};
use crate::pages::{check_room, video_id};
use crate::points::{points, rank};
use crate::reports::{ReportRequest, enter, listed_reason};
use crate::state::AppState;
use crate::storage::Storage;
use crate::upload::{blocking, read_body, take_turn};

const MAX_TITLE: usize = 100;
const MAX_PICTURE_BYTES: u64 = 4 * 1024 * 1024;
const MAX_JSON_BYTES: u64 = 16 * 1024;
/// A picture of 16 million pixels, and what it may take while it is decoded.
const MAX_PIXELS: u64 = 16 * 1024 * 1024;
const MAX_DECODED_BYTES: u64 = 64 * 1024 * 1024;
const MAX_SIDE: u32 = 16 * 1024;
const SHOWN_SIDE: u32 = 1920;
const JPEG_QUALITY: u8 = 88;
const POSTS_A_DAY: usize = 10;
const DAY_SECS: i64 = 24 * 3600;
/// Refused ones too: each costs the work of looking at it.
const TRIES_AN_HOUR: usize = 30;
const PER_PAGE: i64 = 24;
/// Of an account with neither a live post nor an approved mod; and the pictures of all such together.
const UNKNOWN_MAX_WAITING: i64 = 3;
const UNKNOWN_MAX_BYTES: u64 = 512 * 1024 * 1024;
/// How long the picture of a hidden post, or of a banned account, is kept.
const UNSEEN_KEEP_SECS: i64 = 7 * DAY_SECS;

/// The table of the posts, in a database of any age.
pub fn migrate(conn: &Connection) -> rusqlite::Result<()> {
    conn.execute_batch(include_str!("../migrations/0004_posts.sql"))
}

fn picture_path(id: i64) -> String {
    format!("posts/{id}/picture.jpg")
}

/// The picture as it is kept: a JPEG of at most 1920 pixels a side with nothing in it but the picture,
/// and its sides. The size in the head is looked at before anything is decoded.
pub fn remade(bytes: &[u8]) -> Result<(Vec<u8>, u32, u32), String> {
    if gtcore::stamp::marked(bytes) {
        return Err("it was made from a disc image".to_string());
    }
    let unreadable = |e: image::ImageError| format!("it cannot be read: {e}");
    let format = image::guess_format(bytes).ok().filter(|f| matches!(f, ImageFormat::Png | ImageFormat::Jpeg));
    let mut reader = ImageReader::with_format(io::Cursor::new(bytes), format.ok_or("it is neither PNG nor JPEG")?);
    let mut limits = Limits::default();
    limits.max_image_width = Some(MAX_SIDE);
    limits.max_image_height = Some(MAX_SIDE);
    limits.max_alloc = Some(MAX_DECODED_BYTES);
    reader.limits(limits);
    let mut decoder = reader.into_decoder().map_err(unreadable)?;
    let (width, height) = decoder.dimensions();
    if u64::from(width) * u64::from(height) > MAX_PIXELS || decoder.total_bytes() > MAX_DECODED_BYTES {
        return Err("it has more than 16 million pixels".to_string());
    }
    let orientation = decoder.orientation().unwrap_or(Orientation::NoTransforms);
    let mut picture = DynamicImage::from_decoder(decoder).map_err(unreadable)?;
    if width > SHOWN_SIDE || height > SHOWN_SIDE {
        picture = picture.resize(SHOWN_SIDE, SHOWN_SIDE, FilterType::CatmullRom);
    }
    picture.apply_orientation(orientation);
    let seen = if picture.color().has_alpha() {
        // On black, so that no colour a transparent pixel hides is shown.
        let clear = picture.into_rgba8();
        RgbImage::from_fn(clear.width(), clear.height(), |x, y| {
            let [r, g, b, a] = clear.get_pixel(x, y).0;
            Rgb([r, g, b].map(|c| (u16::from(c) * u16::from(a) / 255) as u8))
        })
    } else {
        picture.into_rgb8()
    };
    let mut jpeg = Vec::new();
    JpegEncoder::new_with_quality(&mut jpeg, JPEG_QUALITY).encode_image(&seen).map_err(unreadable)?;
    Ok((jpeg, seen.width(), seen.height()))
}

/// What everybody sees of a post.
#[derive(Debug, Serialize)]
pub struct Post {
    pub id: i64,
    pub author: String,
    pub author_rank: &'static str,
    pub title: String,
    pub video: Option<String>,
    pub width: u32,
    pub height: u32,
    pub created_at: i64,
}

/// The same with what only its author and the owner are told.
#[derive(Debug, Serialize)]
pub struct OwnPost {
    #[serde(flatten)]
    pub post: Post,
    pub state: String,
    pub reason: Option<String>,
}

/// A post as the owner judges it. `title` and `video` are a stranger's words.
#[derive(Debug, Serialize)]
pub struct PostItem {
    pub id: i64,
    pub user_id: i64,
    pub publisher: String,
    pub state: String,
    pub title: String,
    pub video: Option<String>,
    /// SHA-256 of `/posts/{id}/picture`.
    pub picture: Option<String>,
    pub width: u32,
    pub height: u32,
    pub created_at: i64,
    /// Of title, video and picture: an approval names what was looked at.
    pub sha256: String,
}

const POST: &str = concat!("p.id, ", publisher!(), ", (SELECT ", points!("u.id"), "), p.title, p.video, p.width, p.height, p.created_at,
    p.state, p.reason, p.user_id, p.picture");

fn post_from_row(row: &rusqlite::Row<'_>) -> rusqlite::Result<OwnPost> {
    let post = Post {
        id: row.get(0)?,
        author: row.get(1)?,
        author_rank: rank(row.get(2)?),
        title: row.get(3)?,
        video: row.get(4)?,
        width: row.get(5)?,
        height: row.get(6)?,
        created_at: row.get(7)?,
    };
    Ok(OwnPost { post, state: row.get(8)?, reason: row.get(9)? })
}

fn item_from_row(row: &rusqlite::Row<'_>) -> rusqlite::Result<PostItem> {
    let OwnPost { post, state, .. } = post_from_row(row)?;
    let picture: Option<String> = row.get(11)?;
    let looked_at = serde_json::json!([post.title, post.video, picture]).to_string();
    Ok(PostItem {
        id: post.id,
        user_id: row.get(10)?,
        publisher: post.author,
        state,
        title: post.title,
        video: post.video,
        picture,
        width: post.width,
        height: post.height,
        created_at: post.created_at,
        sha256: sha256_hex(looked_at.as_bytes()),
    })
}

fn not_found() -> ApiError {
    ApiError::not_found("post_not_found", "there is no such post")
}

fn item_in(conn: &Connection, id: i64) -> Result<PostItem, ApiError> {
    conn.query_row(&format!("SELECT {POST} FROM posts p JOIN users u ON u.id = p.user_id WHERE p.id = ?1"), [id], item_from_row)
        .optional()
        .map_err(db_err)?
        .ok_or_else(not_found)
}

pub fn item(db: &Db, id: i64) -> Result<PostItem, ApiError> {
    item_in(&db.conn(), id)
}

/// A page of posts, the last one first, and how many there are.
fn list(db: &Db, which: &str, user_id: i64, page: u32) -> Result<(Vec<OwnPost>, i64), ApiError> {
    let conn = db.conn();
    let from = format!("FROM posts p JOIN users u ON u.id = p.user_id WHERE {which}");
    let total =
        conn.query_row(&format!("SELECT COUNT(*) {from}"), params![user_id], |r| r.get(0)).map_err(db_err)?;
    let posts = conn
        .prepare(&format!("SELECT {POST} {from} ORDER BY p.id DESC LIMIT ?2 OFFSET ?3"))
        .and_then(|mut stmt| {
            stmt.query_map(params![user_id, PER_PAGE, i64::from(page - 1) * PER_PAGE], post_from_row)?.collect()
        })
        .map_err(db_err)?;
    Ok((posts, total))
}

/// What everybody sees. `?1` stands in both lists.
const LIVE: &str = "p.state = 'live' AND u.banned = 0 AND ?1 = ?1";
const OWN: &str = "p.user_id = ?1";

fn is_live(conn: &Connection, id: i64) -> Result<bool, ApiError> {
    conn.query_row(
        "SELECT EXISTS (SELECT 1 FROM posts p JOIN users u ON u.id = p.user_id
                        WHERE p.id = ?1 AND p.state = 'live' AND u.banned = 0)",
        [id],
        |r| r.get(0),
    )
    .map_err(db_err)
}

/// What somebody posts, checked.
enum Content {
    Video(String),
    Picture { jpeg: Vec<u8>, width: u32, height: u32 },
}

/// SQL: the owner has approved something of the account `user`.
fn known(user: &str) -> String {
    let live = format!("EXISTS (SELECT 1 FROM posts l WHERE l.user_id = {user} AND l.state = 'live')");
    format!("({live} OR {})", has_approved_mod(user))
}

/// Refuses a post that waits, and a picture of `size` bytes, when an account nobody knows has no room
/// for them.
fn check_unknown(conn: &Connection, user_id: i64, waits: bool, size: u64) -> Result<(), ApiError> {
    if conn.query_row(&format!("SELECT {}", known("?1")), [user_id], |r| r.get(0)).map_err(db_err)? {
        return Ok(());
    }
    let waiting: i64 = conn
        .query_row("SELECT COUNT(*) FROM posts WHERE user_id = ?1 AND state = 'pending'", [user_id], |r| r.get(0))
        .map_err(db_err)?;
    if waits && waiting >= UNKNOWN_MAX_WAITING {
        let message = "three of your posts wait already: post more once one is approved";
        return Err(ApiError::conflict("quota_pending", message));
    }
    let pictures = format!(
        "SELECT COALESCE(SUM(p.size), 0) FROM pictures p WHERE p.path LIKE 'posts/%' AND NOT {}",
        known("p.user_id")
    );
    let held: i64 = conn.query_row(&pictures, [], |r| r.get(0)).map_err(db_err)?;
    if size > 0 && (held as u64).saturating_add(size) > UNKNOWN_MAX_BYTES {
        let message = "the room for pictures of new players is full until some are looked at; try again in a few days";
        return Err(ApiError::new(StatusCode::INSUFFICIENT_STORAGE, "newcomers_full", message));
    }
    Ok(())
}

/// Enter a post. Returns its number, and whether it is live.
fn store(state: &AppState, user_id: i64, title: &str, content: &Content) -> Result<(i64, bool), ApiError> {
    let now = state.now();
    let mut conn = state.db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    refuse_publisher_in(&tx, user_id)?;
    let live: bool = tx
        .query_row("SELECT posts_trusted != 0 AND always_check = 0 FROM users WHERE id = ?1", [user_id], |r| r.get(0))
        .map_err(db_err)?;
    let size = match content {
        Content::Video(_) => 0,
        Content::Picture { jpeg, .. } => jpeg.len() as u64,
    };
    check_unknown(&tx, user_id, !live, size)?;
    let (video, picture, width, height) = match content {
        Content::Video(id) => (Some(id), None, 0, 0),
        Content::Picture { jpeg, width, height } => (None, Some(sha256_hex(jpeg)), *width, *height),
    };
    tx.execute(
        "INSERT INTO posts (user_id, title, video, picture, width, height, state, created_at)
         VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8)",
        params![user_id, title, video, picture, width, height, if live { "live" } else { "pending" }, now],
    )
    .map_err(db_err)?;
    let id = tx.last_insert_rowid();
    if let Content::Picture { jpeg, .. } = content {
        check_room(&tx, user_id, size, Quota { newcomers_bytes: u64::MAX, ..state.quota() })?;
        let path = picture_path(id);
        tx.execute(
            "INSERT INTO pictures (path, user_id, size, used_at) VALUES (?1, ?2, ?3, ?4)",
            params![path, user_id, size as i64, now],
        )
        .map_err(db_err)?;
        let unstored = |_| ApiError::internal("could not store the picture");
        let (staged, mut file) = state.storage.stage().map_err(unstored)?;
        file.write_all(jpeg).and_then(|()| file.sync_all()).map_err(|e| unstored(e.to_string()))?;
        // Left by a post that was never entered: its number is given again.
        state.storage.remove_relative(&path);
        state.storage.place(staged.path(), &path).map_err(unstored)?;
    }
    tx.commit().map_err(db_err)?;
    Ok((id, live))
}

/// Deletes the files whose row never came. Only safe before the server takes requests.
pub fn clean_start(db: &Db, storage: &Storage) -> Result<(), String> {
    let conn = db.conn();
    let failed = |e: rusqlite::Error| format!("pictures: {e}");
    let mut known = conn.prepare("SELECT EXISTS (SELECT 1 FROM pictures WHERE path = ?1)").map_err(failed)?;
    for path in storage.files("posts", ".jpg")? {
        if !known.query_row([&path], |r| r.get(0)).map_err(failed)? {
            storage.remove_relative(&path);
        }
    }
    Ok(())
}

/// Deletes the pictures nobody was to see for a week: of hidden posts, and of banned accounts, whose
/// posts are hidden with it. `used_at` is when one was last to be seen, or waited.
pub fn sweep(db: &Db, storage: &Storage, now: i64) -> Result<(), ApiError> {
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    tx.execute(
        "UPDATE pictures SET used_at = ?1 WHERE path IN (
             SELECT 'posts/' || p.id || '/picture.jpg' FROM posts p JOIN users u ON u.id = p.user_id
             WHERE p.state != 'hidden' AND u.banned = 0)",
        [now],
    )
    .map_err(db_err)?;
    let unseen: Vec<String> = tx
        .prepare("DELETE FROM pictures WHERE path LIKE 'posts/%' AND used_at <= ?1 RETURNING path")
        .and_then(|mut stmt| stmt.query_map([now.saturating_sub(UNSEEN_KEEP_SECS)], |r| r.get(0))?.collect())
        .map_err(db_err)?;
    tx.execute(
        "UPDATE posts SET state = 'hidden', reason = 'its picture was deleted while the account was banned'
         WHERE state != 'hidden' AND picture IS NOT NULL
           AND NOT EXISTS (SELECT 1 FROM pictures WHERE path = 'posts/' || posts.id || '/picture.jpg')",
        [],
    )
    .map_err(db_err)?;
    tx.commit().map_err(db_err)?;
    unseen.iter().for_each(|path| storage.remove_relative(path));
    Ok(())
}

/// Percent-encoded UTF-8, as it stands in a header.
fn decoded(text: &str) -> Option<String> {
    let mut bytes = text.bytes();
    let mut out = Vec::with_capacity(text.len());
    while let Some(byte) = bytes.next() {
        out.push(match byte {
            b'%' => {
                let mut digit = || char::from(bytes.next()?).to_digit(16);
                (digit()? * 16 + digit()?) as u8
            }
            _ => byte,
        });
    }
    String::from_utf8(out).ok()
}

fn checked_title(title: Option<String>) -> Result<String, ApiError> {
    title
        .map(|title| title.trim().to_string())
        .filter(|title| !title.is_empty() && title.chars().count() <= MAX_TITLE && !title.contains(steers_text))
        .ok_or_else(|| ApiError::unprocessable("invalid_title", "a title has 1 to 100 letters"))
}

#[derive(Deserialize)]
struct VideoPost {
    title: String,
    video: String,
}

/// `POST /posts`: a picture (PNG or JPEG, title in `x-title`), or `{title, video}` -> 201 `{id, state}`
pub async fn create(
    State(state): State<Arc<AppState>>,
    user: AuthUser,
    headers: HeaderMap,
    body: Body,
) -> Result<Response, ApiError> {
    let user_id = user.0.id;
    if state.db.is_banned(user_id)? {
        return Err(ApiError::forbidden("banned", "this account may not post"));
    }
    if !state.limiter.check(&format!("post_try:{user_id}"), state.now(), 3600, TRIES_AN_HOUR) {
        return Err(ApiError::rate_limited("too many attempts: try again in an hour"));
    }
    let key = format!("post:{user_id}");
    if !state.limiter.check(&key, state.now(), DAY_SECS, POSTS_A_DAY) {
        return Err(ApiError::rate_limited("ten posts a day: come back tomorrow"));
    }
    let made = take(&state, user_id, &headers, body).await;
    if made.is_err() {
        state.limiter.give_back(&key);
    }
    let (id, live) = made?;
    let state = if live { "live" } else { "pending" };
    Ok(no_store((StatusCode::CREATED, Json(serde_json::json!({"id": id, "state": state})))))
}

async fn take(state: &Arc<AppState>, user_id: i64, headers: &HeaderMap, body: Body) -> Result<(i64, bool), ApiError> {
    let kind = headers.get(header::CONTENT_TYPE).and_then(|v| v.to_str().ok()).unwrap_or_default();
    let is_video = match kind.split(';').next().unwrap_or_default().trim().to_ascii_lowercase().as_str() {
        "application/json" => true,
        "image/png" | "image/jpeg" => false,
        _ => {
            let message = "send a PNG or JPEG picture, or a video as JSON";
            return Err(ApiError::new(StatusCode::UNSUPPORTED_MEDIA_TYPE, "wrong_type", message));
        }
    };
    let title = headers.get("x-title").and_then(|v| v.to_str().ok()).and_then(decoded);
    let title = if is_video { None } else { Some(checked_title(title)?) };
    let bad_picture = |why: String| ApiError::unprocessable("invalid_picture", format!("the picture is refused: {why}"));

    let busy = |message: &str| ApiError::new(StatusCode::SERVICE_UNAVAILABLE, "busy", message);
    let (turn, receiving) = take_turn(state, user_id).map_err(|e| busy(&e.message))?;
    let (staged, file) = state.storage.stage().map_err(|_| ApiError::internal("could not stage the post"))?;
    let most = if is_video { MAX_JSON_BYTES } else { MAX_PICTURE_BYTES };
    let read = read_body(state, body, file, most, |_| {}).await;
    match read {
        Err(e) if e.code == "empty_upload" && !is_video => return Err(bad_picture("it is empty".to_string())),
        Err(e) if e.code == "empty_upload" => return Err(ApiError::bad_request("invalid_json", "the body is empty")),
        other => other?,
    };
    // Decoding takes memory: as few at once as packages are scanned.
    let wait = Duration::from_secs(state.config.package_wait_secs);
    let permit = tokio::time::timeout(wait, Arc::clone(&state.package_semaphore).acquire_owned())
        .await
        .map_err(|_| busy("too many pictures and packages at once"))?
        .map_err(|_| ApiError::internal("package slots closed"))?;
    drop(receiving);
    let state = Arc::clone(state);
    blocking(move || {
        // Held to the end, though the client may be gone.
        let _held = (turn, permit);
        let bytes = std::fs::read(staged.path()).map_err(|_| ApiError::internal("could not read the post"))?;
        drop(staged);
        let (title, content) = match title {
            Some(title) => {
                let (jpeg, width, height) = remade(&bytes).map_err(bad_picture)?;
                (title, Content::Picture { jpeg, width, height })
            }
            None => {
                let post: VideoPost = serde_json::from_slice(&bytes)
                    .map_err(|_| ApiError::bad_request("invalid_json", "the body must be {title, video}"))?;
                let video = video_id(&post.video);
                let title = checked_title(Some(post.title))?;
                let refused = || ApiError::unprocessable("invalid_video", "a video must be a link to YouTube");
                (title, Content::Video(video.ok_or_else(refused)?))
            }
        };
        store(&state, user_id, &title, &content)
    })
    .await
}

#[derive(Debug, Deserialize)]
pub struct PageQuery {
    page: Option<u32>,
}

fn page_of(query: Result<Query<PageQuery>, QueryRejection>) -> Result<u32, ApiError> {
    let page = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid page"))?.0.page.unwrap_or(1);
    if page == 0 {
        return Err(ApiError::bad_request("invalid_page", "page must be >= 1"));
    }
    Ok(page)
}

/// `GET /posts?page=` — the live posts, the last one first.
pub async fn index(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    query: Result<Query<PageQuery>, QueryRejection>,
) -> Result<Response, ApiError> {
    limit_reads(&state, &connect)?;
    let page = page_of(query)?;
    let (posts, total) = list(&state.db, LIVE, 0, page)?;
    let posts: Vec<Post> = posts.into_iter().map(|own| own.post).collect();
    Ok(no_store(Json(serde_json::json!({"posts": posts, "page": page, "per_page": PER_PAGE, "total": total}))))
}

/// `GET /me/posts?page=` — all of one's own, with their state and the owner's words.
pub async fn mine(
    State(state): State<Arc<AppState>>,
    user: AuthUser,
    query: Result<Query<PageQuery>, QueryRejection>,
) -> Result<Response, ApiError> {
    let page = page_of(query)?;
    let (posts, total) = list(&state.db, OWN, user.0.id, page)?;
    Ok(no_store(Json(serde_json::json!({"posts": posts, "page": page, "per_page": PER_PAGE, "total": total}))))
}

/// `GET /posts/{id}/picture`. Of a post that is not live only its author and the owner get it. Kept
/// nowhere, so that a hidden post takes its picture along.
pub async fn picture(
    State(state): State<Arc<AppState>>,
    Path(id): Path<i64>,
    connect: ClientIp,
    headers: HeaderMap,
) -> Result<Response, ApiError> {
    limit_pictures(&state, &connect)?;
    let item = item(&state.db, id)?;
    if !is_live(&state.db.conn(), id)? {
        // A wrong token is told no more than none.
        let session = authenticate(&state, &headers).ok().flatten().ok_or_else(not_found)?;
        if session.user.id != item.user_id && !is_admin(&state, &session) {
            return Err(not_found());
        }
    }
    if item.picture.is_none() {
        return Err(not_found());
    }
    let (body, len) = file_body(&state, &picture_path(id), 0).await.map_err(|_| not_found())?;
    let head = [
        (header::CONTENT_TYPE, "image/jpeg".to_string()),
        (header::X_CONTENT_TYPE_OPTIONS, "nosniff".to_string()),
        (header::CONTENT_LENGTH, len.to_string()),
    ];
    Ok(no_store((head, body).into_response()))
}

/// `DELETE /posts/{id}` — by its author, or the owner.
pub async fn delete(
    State(state): State<Arc<AppState>>,
    Path(id): Path<i64>,
    user: AuthUser,
    headers: HeaderMap,
) -> Result<Response, ApiError> {
    let admin = authenticate(&state, &headers)?.is_some_and(|session| is_admin(&state, &session));
    let path = picture_path(id);
    {
        let mut conn = state.db.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let item = item_in(&tx, id)?;
        if item.user_id != user.0.id && !admin {
            return Err(match is_live(&tx, id)? {
                true => ApiError::forbidden("not_your_post", "this post is somebody else's"),
                false => not_found(),
            });
        }
        tx.execute("DELETE FROM pictures WHERE path = ?1", [&path]).map_err(db_err)?;
        tx.execute("DELETE FROM posts WHERE id = ?1", [id]).map_err(db_err)?;
        if item.user_id != user.0.id {
            let name = format!("post:{id}");
            audit(&tx, user.0.id, &name, None, "post_delete", Some(&item.state), "deleted", "", state.now())?;
        }
        tx.commit().map_err(db_err)?;
    }
    state.storage.remove_relative(&path);
    Ok(no_store(StatusCode::NO_CONTENT))
}

/// `POST /posts/{id}/report {reason, details}` — as for a mod's page.
pub async fn report(
    State(state): State<Arc<AppState>>,
    Path(id): Path<i64>,
    connect: ClientIp,
    user: OptionalUser,
    body: Result<Json<ReportRequest>, JsonRejection>,
) -> Result<Response, ApiError> {
    let request = listed_reason(json_body(body)?)?;
    enter(&state, &format!("post:{id}"), &connect, user, request, || match is_live(&state.db.conn(), id)? {
        true => Ok("post".to_string()),
        false => Err(not_found()),
    })?;
    Ok(no_store(StatusCode::NO_CONTENT))
}

/// `GET /admin/posts?after=` — the posts that wait for the owner, oldest first; owner only.
pub async fn pending(
    State(state): State<Arc<AppState>>,
    _admin: AdminUser,
    query: Result<Query<Cursor>, QueryRejection>,
) -> Result<Response, ApiError> {
    let Query(cursor) = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid cursor"))?;
    let posts: Vec<PostItem> = state
        .db
        .conn()
        .prepare(&format!(
            "SELECT {POST} FROM posts p JOIN users u ON u.id = p.user_id
             WHERE p.state = 'pending' AND u.banned = 0 AND p.id > ?1 ORDER BY p.id LIMIT ?2"
        ))
        .and_then(|mut stmt| stmt.query_map(params![cursor.after, PAGE as i64], item_from_row)?.collect())
        .map_err(db_err)?;
    let next = posts.last().filter(|_| posts.len() == PAGE).map(|post| post.id);
    Ok(no_store(Json(serde_json::json!({"posts": posts, "next": next}))))
}

#[derive(Debug, Deserialize)]
pub struct PostReview {
    decision: String,
    #[serde(default)]
    reason: String,
    /// Of the post he looked at; an approval needs it.
    sha256: Option<String>,
}

/// `POST /admin/posts/{id}/review {decision, reason, sha256}` — `approve`, also of a hidden one, trusts
/// the author from then on; `hide` ends that. Owner only. The words in the log are no decisions about a mod.
pub async fn review(
    State(state): State<Arc<AppState>>,
    Path(id): Path<i64>,
    admin: AdminUser,
    body: Result<Json<PostReview>, JsonRejection>,
) -> Result<Response, ApiError> {
    let request = json_body(body)?;
    let mut conn = state.db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    let old = item_in(&tx, id)?;
    let (new, trusted) = match request.decision.as_str() {
        "approve" => {
            match request.sha256 {
                None => return Err(ApiError::bad_request("sha256_required", "name the sha256 of the post you looked at")),
                Some(sha256) if sha256 != old.sha256 => {
                    return Err(ApiError::conflict("post_changed", "this is not the post you looked at"));
                }
                Some(_) => ("live", true),
            }
        }
        "hide" => ("hidden", false),
        _ => return Err(ApiError::bad_request("invalid_decision", "decision must be approve or hide")),
    };
    if new == old.state {
        return Err(ApiError::conflict("nothing_waits", format!("the post is {new} already")));
    }
    let gone = "SELECT NOT EXISTS (SELECT 1 FROM pictures WHERE path = ?1)";
    if trusted
        && old.picture.is_some()
        && tx.query_row(gone, [picture_path(id)], |r| r.get(0)).map_err(db_err)?
    {
        return Err(ApiError::conflict("picture_gone", "its picture was deleted after a week"));
    }
    let reason = request.reason.trim();
    let told = Some(reason).filter(|reason| !trusted && !reason.is_empty());
    tx.execute("UPDATE posts SET state = ?2, reason = ?3 WHERE id = ?1", params![id, new, told]).map_err(db_err)?;
    tx.execute("UPDATE users SET posts_trusted = ?2 WHERE id = ?1", params![old.user_id, trusted]).map_err(db_err)?;
    let action = format!("post_{}", request.decision);
    audit(&tx, admin.0.id, &format!("post:{id}"), None, &action, Some(&old.state), new, reason, state.now())?;
    let item = item_in(&tx, id)?;
    tx.commit().map_err(db_err)?;
    Ok(no_store(Json(item)))
}
