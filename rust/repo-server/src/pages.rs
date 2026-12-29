//! The pages of mods: what the author writes about his mod, and its pictures. The first version of a
//! page waits for the owner; later ones are live at once, unless he always wants to check this author.
//! Decisions about a page are never decisions about its mod.

use std::sync::Arc;

use axum::Json;
use axum::body::Body;
use axum::extract::rejection::{JsonRejection, QueryRejection};
use axum::extract::{Path, Query, State};
use axum::http::{HeaderMap, StatusCode, header};
use axum::response::{IntoResponse, Response};
use gtcore::manifest::steers_text;
use rusqlite::{Connection, OptionalExtension, params};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};

use crate::api::{file_body, limit_pictures, limit_reads, no_store, require_public_mod};
use crate::auth::{AdminUser, AuthUser, ClientIp, authenticate, is_admin, sha256_hex};
use crate::db::{Db, PublicUser, Quota, audit, check_quota_in, db_err, refuse_publisher_in, taken_down, takedown_in};
use crate::error::{ApiError, json_body};
use crate::github;
use crate::moderation::{Cursor, PAGE};
use crate::state::AppState;
use crate::storage::{Staged, Storage};
use crate::upload::{blocking, read_body, take_turn};

/// Characters, not bytes.
const MAX_BIO: usize = 4000;
const MAX_VIDEOS: usize = 4;
const MAX_SHOTS: usize = 8;
const MAX_SHOT_BYTES: u64 = 2 * 1024 * 1024;
const MAX_SHOT_WIDTH: u32 = 1920;
const MAX_SHOT_HEIGHT: u32 = 1080;
/// Of an account's storage, what its pictures of pages and posts may fill together.
const MAX_PICTURE_BYTES: u64 = 64 * 1024 * 1024;
/// A picture no page names is kept this long: it is sent before the page that names it.
const UNUSED_KEEP_SECS: i64 = 24 * 3600;
/// Room for the longest bio with every character escaped.
pub const PAGE_BODY_LIMIT: usize = 64 * 1024;

/// What the author says about his mod. Plain text from a stranger; whoever shows it escapes it.
#[derive(Debug, Clone, Default, Serialize, Deserialize)]
#[serde(default)]
pub struct Page {
    pub bio: String,
    /// `#rrggbb`
    pub accent: Option<String>,
    /// YouTube ids.
    pub videos: Vec<String>,
    /// SHA-256 of pictures sent before.
    pub shots: Vec<String>,
    /// `https://github.com/<owner>/<name>`
    pub repository: Option<String>,
}

impl Page {
    /// The page as it is kept: every value checked and in its one form.
    fn checked(self) -> Result<Page, ApiError> {
        let refused = |code: &str, message: &str| Err(ApiError::unprocessable(code, message));
        let odd = |c: char| steers_text(c) && !matches!(c, '\n' | '\r' | '\t');
        if self.bio.chars().count() > MAX_BIO || self.bio.contains(odd) {
            return refused("invalid_bio", "the text may have 4000 characters, and none that steers or turns the text around it");
        }
        if self.videos.len() > MAX_VIDEOS {
            return refused("too_many_videos", "a page may have 4 videos");
        }
        if self.shots.len() > MAX_SHOTS {
            return refused("too_many_shots", "a page may have 8 pictures");
        }
        let hex = |s: &str| s.len() == 7 && s.starts_with('#') && s[1..].bytes().all(|b| b.is_ascii_hexdigit());
        if self.accent.as_deref().is_some_and(|accent| !hex(accent)) {
            return refused("invalid_accent", "the colour must be #rrggbb");
        }
        if !self.shots.iter().all(|sha256| is_sha256(sha256)) {
            return refused("invalid_shot", "a picture is named by its SHA-256 in lower case");
        }
        let videos = self.videos.iter().map(|video| video_id(video)).collect::<Option<_>>();
        let Some(videos) = videos else {
            return refused("invalid_video", "a video must be a link to YouTube");
        };
        let repository = match self.repository.as_deref().map(repository_address) {
            Some(None) => return refused("invalid_repository", "the repository must be https://github.com/<owner>/<name>"),
            address => address.flatten(),
        };
        Ok(Page { accent: self.accent.map(|accent| accent.to_ascii_lowercase()), videos, repository, ..self })
    }
}

fn is_sha256(text: &str) -> bool {
    text.len() == 64 && text.bytes().all(|b| matches!(b, b'0'..=b'9' | b'a'..=b'f'))
}

fn without_scheme(text: &str) -> &str {
    let text = text.trim();
    text.strip_prefix("https://").or_else(|| text.strip_prefix("http://")).unwrap_or(text)
}

/// The id in a link to a YouTube video, or the id itself.
pub(crate) fn video_id(text: &str) -> Option<String> {
    let is_id = |id: &str| id.len() == 11 && id.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'-' | b'_'));
    if is_id(text.trim()) {
        return Some(text.trim().to_string());
    }
    let (host, rest) = without_scheme(text).split_once('/')?;
    let rest = rest.split('#').next()?;
    let (path, query) = rest.split_once('?').unwrap_or((rest, ""));
    let path = path.trim_end_matches('/');
    let host = host.to_ascii_lowercase();
    let host = ["www.", "m.", "music."].iter().find_map(|sub| host.strip_prefix(sub)).unwrap_or(&host);
    let id = match (host, path.split_once('/')) {
        ("youtu.be", None) => path,
        ("youtube.com", None) if path == "watch" => query.split('&').find_map(|pair| pair.strip_prefix("v="))?,
        ("youtube.com" | "youtube-nocookie.com", Some(("embed" | "shorts" | "live" | "v", id))) => id,
        _ => return None,
    };
    is_id(id).then(|| id.to_string())
}

fn repository_address(text: &str) -> Option<String> {
    let text = without_scheme(text);
    let text = text.strip_prefix("www.").unwrap_or(text);
    let text = text.strip_prefix("github.com/").unwrap_or(text).trim_end_matches('/');
    let (owner, name) = text.strip_suffix(".git").unwrap_or(text).split_once('/')?;
    let word = |text: &str, most: usize, marks: &[u8]| {
        !text.is_empty() && text.len() <= most && text.bytes().all(|b| b.is_ascii_alphanumeric() || marks.contains(&b))
    };
    let ok = word(owner, 39, b"-_") && word(name, 100, b"-_.") && !matches!(name, "." | "..");
    ok.then(|| format!("https://github.com/{owner}/{name}"))
}

/// The size in the head is looked at before anything is decoded.
fn check_shot(png: &[u8]) -> Result<(), String> {
    let number = |at: usize| png.get(at..at + 4)?.try_into().ok().map(u32::from_be_bytes);
    let head = png.starts_with(b"\x89PNG\r\n\x1a\n\0\0\0\rIHDR").then(|| Some((number(16)?, number(20)?)));
    let Some((width, height)) = head.flatten() else {
        return Err("it is no PNG picture".to_string());
    };
    if width > MAX_SHOT_WIDTH || height > MAX_SHOT_HEIGHT {
        return Err(format!("it is larger than {MAX_SHOT_WIDTH}x{MAX_SHOT_HEIGHT} pixels"));
    }
    gtcore::picture::check_only_pixels(png)?;
    gtcore::picture::check_file(png)
}

fn shot_path(mod_id: &str, sha256: &str) -> String {
    format!("pages/{mod_id}/{sha256}.png")
}

/// The tables of the pages, in a database of any age.
pub fn migrate(conn: &Connection) -> rusqlite::Result<()> {
    conn.execute_batch(include_str!("../migrations/0002_pages.sql"))?;
    let there: bool = conn.query_row(
        "SELECT EXISTS (SELECT 1 FROM pragma_table_info('users') WHERE name = 'always_check')",
        [],
        |r| r.get(0),
    )?;
    if !there {
        conn.execute_batch("ALTER TABLE users ADD COLUMN always_check INTEGER NOT NULL DEFAULT 0")?;
    }
    Ok(())
}

/// The mod is `user_id`'s, who may publish, and it is not taken down. A stranger learns nothing of it.
fn refuse_changes(conn: &Connection, mod_id: &str, user_id: i64) -> Result<(), ApiError> {
    let status: Option<String> = conn
        .query_row("SELECT status FROM mods WHERE id = ?1 AND owner_id = ?2", params![mod_id, user_id], |r| r.get(0))
        .optional()
        .map_err(db_err)?;
    let status = status.ok_or_else(|| ApiError::not_found("mod_not_found", "mod not found"))?;
    refuse_publisher_in(conn, user_id)?;
    if status == "removed" {
        return Err(ApiError::conflict("mod_removed", "the mod is removed"));
    }
    match takedown_in(conn, mod_id)? {
        Some(reason) => Err(taken_down(&reason)),
        None => Ok(()),
    }
}

/// Room for one more picture, in the share of pictures and in the account's storage.
pub(crate) fn check_room(conn: &Connection, user_id: i64, size: u64, quota: Quota) -> Result<(), ApiError> {
    let pictures: i64 = conn
        .query_row("SELECT COALESCE(SUM(size), 0) FROM pictures WHERE user_id = ?1", params![user_id], |r| r.get(0))
        .map_err(db_err)?;
    if (pictures as u64).saturating_add(size) > MAX_PICTURE_BYTES {
        let message = "your pictures would exceed 64 MB; those no page names any more go after a day";
        return Err(ApiError::conflict("quota_pictures", message));
    }
    // How many versions wait does not matter to a picture.
    check_quota_in(conn, user_id, size, Quota { user_pending: usize::MAX, ..quota })
}

/// Keep a checked page. Returns how it stands: `live`, `pending`, or `rejected` or `hidden` as before.
fn store(db: &Db, mod_id: &str, user_id: i64, page: &Page, now: i64) -> Result<&'static str, ApiError> {
    let json = serde_json::to_string(page).map_err(|_| ApiError::internal("page"))?;
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    refuse_changes(&tx, mod_id, user_id)?;
    for sha256 in &page.shots {
        let there: bool = tx
            .query_row("SELECT EXISTS (SELECT 1 FROM pictures WHERE path = ?1)", [shot_path(mod_id, sha256)], |r| r.get(0))
            .map_err(db_err)?;
        if !there {
            return Err(ApiError::unprocessable("shot_missing", format!("send the picture {sha256} first")));
        }
    }
    // The author's program sends the page with every version of the mod: what the owner refused or hid is not
    // asked about again, also not of an author he trusts.
    let hidden: Option<bool> = tx
        .query_row(
            "UPDATE mod_pages SET pending_json = NULL
             WHERE mod_id = ?1 AND (refused_json = ?2 OR (state = 'hidden' AND live_json = ?2)) RETURNING state = 'hidden'",
            params![mod_id, json],
            |r| r.get(0),
        )
        .optional()
        .map_err(db_err)?;
    if let Some(hidden) = hidden {
        tx.commit().map_err(db_err)?;
        return Ok(if hidden { "hidden" } else { "rejected" });
    }
    // Sending again what is live needs no second look, and takes back a change that waits.
    let live: bool = tx
        .query_row(
            "SELECT EXISTS (SELECT 1 FROM mod_pages p, users u WHERE p.mod_id = ?1 AND p.state = 'live'
                            AND u.id = ?2 AND (u.always_check = 0 OR p.live_json = ?3))",
            params![mod_id, user_id, json],
            |r| r.get(0),
        )
        .map_err(db_err)?;
    let sql = if live {
        "UPDATE mod_pages SET live_json = ?2, pending_json = NULL, refusal = NULL, refused_json = NULL, updated_at = ?3
         WHERE mod_id = ?1"
    } else {
        "INSERT INTO mod_pages (mod_id, pending_json, updated_at) VALUES (?1, ?2, ?3)
         ON CONFLICT(mod_id) DO UPDATE SET pending_json = excluded.pending_json, updated_at = excluded.updated_at,
                refusal = CASE WHEN state = 'hidden' THEN refusal END, refused_json = NULL"
    };
    tx.execute(sql, params![mod_id, json, now]).map_err(db_err)?;
    if live {
        github::forget_unnamed(&tx, mod_id)?;
    }
    tx.commit().map_err(db_err)?;
    Ok(if live { "live" } else { "pending" })
}

/// The page everybody may read, and when it last changed.
pub fn live_page(db: &Db, mod_id: &str) -> Result<(Page, i64), ApiError> {
    let found: Option<(Option<String>, i64)> = db
        .conn()
        .query_row("SELECT live_json, updated_at FROM mod_pages WHERE mod_id = ?1 AND state = 'live'", [mod_id], |r| {
            Ok((r.get(0)?, r.get(1)?))
        })
        .optional()
        .map_err(db_err)?;
    found
        .and_then(|(json, at)| Some((parsed(json)?, at)))
        .ok_or_else(|| ApiError::not_found("page_not_found", "the mod has no page"))
}

/// What the author is told of his page; players never see it.
#[derive(Debug, Serialize)]
pub struct Standing {
    /// `none`, `pending`, `live`, `rejected` (his last change, an older page may be live) or `hidden`.
    pub page_state: String,
    pub page_reason: Option<String>,
}

pub fn standing(db: &Db, mod_id: &str) -> Result<Standing, ApiError> {
    let found = db
        .conn()
        .query_row(
            "SELECT CASE WHEN pending_json IS NOT NULL THEN 'pending' WHEN state = 'hidden' THEN 'hidden'
                         WHEN refusal IS NOT NULL THEN 'rejected' WHEN state = 'live' THEN 'live' ELSE 'none' END,
                    NULLIF(refusal, '')
             FROM mod_pages WHERE mod_id = ?1",
            [mod_id],
            |r| Ok(Standing { page_state: r.get(0)?, page_reason: r.get(1)? }),
        )
        .optional()
        .map_err(db_err)?;
    Ok(found.unwrap_or_else(|| Standing { page_state: "none".to_string(), page_reason: None }))
}

fn parsed(json: Option<String>) -> Option<Page> {
    serde_json::from_str(&json?).ok()
}

/// Enter a checked picture. The database stays locked while the file moves, so that the sweep cannot
/// take it in between.
fn store_shot(
    state: &AppState,
    mod_id: &str,
    user_id: i64,
    sha256: &str,
    staged: &Staged,
    size: u64,
) -> Result<(), ApiError> {
    let path = shot_path(mod_id, sha256);
    let mut conn = state.db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    refuse_changes(&tx, mod_id, user_id)?;
    let known = tx
        .execute("UPDATE pictures SET used_at = ?2 WHERE path = ?1", params![path, state.now()])
        .map_err(db_err)?;
    if known == 0 {
        check_room(&tx, user_id, size, state.quota())?;
        tx.execute(
            "INSERT INTO pictures (path, user_id, size, used_at) VALUES (?1, ?2, ?3, ?4)",
            params![path, user_id, size as i64, state.now()],
        )
        .map_err(db_err)?;
    }
    if !state.storage.stored_file(&path).is_ok_and(|(_, len)| len == size) {
        state.storage.remove_relative(&path);
        state.storage.place(staged.path(), &path).map_err(|_| ApiError::internal("could not store the picture"))?;
    }
    tx.commit().map_err(db_err)
}

/// Delete the pictures of pages that no page has named for a day.
pub fn sweep(db: &Db, storage: &Storage, now: i64) -> Result<(), ApiError> {
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    tx.execute(
        "UPDATE pictures SET used_at = ?1 WHERE path IN (
             SELECT 'pages/' || p.mod_id || '/' || s.value || '.png' FROM mod_pages p, json_each(p.live_json, '$.shots') s
             UNION
             SELECT 'pages/' || p.mod_id || '/' || s.value || '.png' FROM mod_pages p, json_each(p.pending_json, '$.shots') s)",
        params![now],
    )
    .map_err(db_err)?;
    let unused: Vec<String> = tx
        .prepare("DELETE FROM pictures WHERE path LIKE 'pages/%' AND used_at <= ?1 RETURNING path")
        .and_then(|mut stmt| stmt.query_map([now.saturating_sub(UNUSED_KEEP_SECS)], |r| r.get(0))?.collect())
        .map_err(db_err)?;
    tx.commit().map_err(db_err)?;
    // The lock is still held: nobody sends one of them again meanwhile.
    unused.iter().for_each(|path| storage.remove_relative(path));
    Ok(())
}

/// Forget all pages of an account's mods, and all its pictures, those of posts too. Returns the stored
/// paths to delete.
pub fn forget(conn: &Connection, user_id: i64) -> Result<Vec<String>, ApiError> {
    for table in ["mod_pages", "repositories"] {
        let sql = format!("DELETE FROM {table} WHERE mod_id IN (SELECT id FROM mods WHERE owner_id = ?1)");
        conn.execute(&sql, [user_id]).map_err(db_err)?;
    }
    conn.prepare("DELETE FROM pictures WHERE user_id = ?1 RETURNING path")
        .and_then(|mut stmt| stmt.query_map([user_id], |r| r.get(0))?.collect())
        .map_err(db_err)
}

/// Delete the files whose row never came. Only safe before the server takes requests.
pub fn clean_start(db: &Db, storage: &Storage) -> Result<(), String> {
    let conn = db.conn();
    let mut known = conn
        .prepare("SELECT EXISTS (SELECT 1 FROM pictures WHERE path = ?1)")
        .map_err(|e| format!("pictures: {e}"))?;
    for path in storage.files("pages", ".png")? {
        if !known.query_row([&path], |r| r.get(0)).map_err(|e| format!("pictures: {e}"))? {
            storage.remove_relative(&path);
        }
    }
    Ok(())
}

/// A page as the owner of the Workshop sees it. `pending` and `live` are the author's words.
#[derive(Debug, Serialize)]
pub struct PageItem {
    pub mod_id: String,
    pub owner_id: i64,
    pub publisher: String,
    pub state: String,
    pub always_check: bool,
    pub updated_at: i64,
    /// Of what waits, pictures included: they stand in it by their own SHA-256.
    pub sha256: Option<String>,
    pub pending: Option<Page>,
    pub live: Option<Page>,
}

const ITEMS: &str = "SELECT p.rowid, p.mod_id, m.owner_id, p.state, u.always_check, p.updated_at, p.pending_json, p.live_json
     FROM mod_pages p JOIN mods m ON m.id = p.mod_id JOIN users u ON u.id = m.owner_id";

/// The item but for its publisher, and its cursor.
fn item_from_row(row: &rusqlite::Row<'_>) -> rusqlite::Result<(i64, PageItem)> {
    let pending: Option<String> = row.get(6)?;
    let item = PageItem {
        mod_id: row.get(1)?,
        owner_id: row.get(2)?,
        publisher: String::new(),
        state: row.get(3)?,
        always_check: row.get(4)?,
        updated_at: row.get(5)?,
        sha256: pending.as_ref().map(|json| sha256_hex(json.as_bytes())),
        pending: parsed(pending),
        live: parsed(row.get(7)?),
    };
    Ok((row.get(0)?, item))
}

fn with_publisher(db: &Db, item: PageItem) -> Result<PageItem, ApiError> {
    let owner = db.find_user_by_id(item.owner_id)?;
    Ok(PageItem { publisher: owner.map(|user| PublicUser::from(&user).login).unwrap_or_default(), ..item })
}

fn item_in(conn: &Connection, mod_id: &str) -> Result<PageItem, ApiError> {
    conn.query_row(&format!("{ITEMS} WHERE p.mod_id = ?1"), [mod_id], item_from_row)
        .optional()
        .map_err(db_err)?
        .map(|(_, item)| item)
        .ok_or_else(|| ApiError::not_found("page_not_found", "the mod has no page"))
}

/// The pages that wait, after cursor `after`, each with its cursor. Not those of banned authors and of
/// mods nobody can see again without the owner.
fn waiting(db: &Db, after: i64) -> Result<Vec<(i64, PageItem)>, ApiError> {
    db.conn()
        .prepare(&format!(
            "{ITEMS} WHERE p.pending_json IS NOT NULL AND p.rowid > ?1
             AND u.banned = 0 AND m.takedown IS NULL AND m.status != 'removed' ORDER BY p.rowid LIMIT ?2"
        ))
        .and_then(|mut stmt| stmt.query_map(params![after, PAGE as i64], item_from_row)?.collect())
        .map_err(db_err)
}

#[derive(Debug, Deserialize)]
pub struct PageReview {
    pub decision: String,
    #[serde(default)]
    pub reason: String,
    /// Of the waiting page he looked at: an approval or a rejection is of that one.
    pub sha256: Option<String>,
}

/// One decision of the owner. Its word in the audit log starts with `page_`, so that it never counts as
/// one about the mod.
fn decide(db: &Db, mod_id: &str, admin_id: i64, request: &PageReview, now: i64) -> Result<PageItem, ApiError> {
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    let old = item_in(&tx, mod_id)?;
    let nothing = || ApiError::conflict("nothing_waits", "nothing of this page waits");
    if matches!(request.decision.as_str(), "approve" | "reject") && request.sha256 != old.sha256 {
        return Err(match request.sha256 {
            None => ApiError::bad_request("sha256_required", "name the sha256 of the page you looked at"),
            Some(_) => ApiError::conflict("page_changed", "this is not the page that waits now: look at it again"),
        });
    }
    let sql = match request.decision.as_str() {
        // Also gives a hidden page back.
        "approve" => {
            if let Some(reason) = takedown_in(&tx, mod_id)? {
                return Err(taken_down(&reason));
            }
            if old.pending.is_none() && (old.live.is_none() || old.state == "live") {
                return Err(nothing());
            }
            "UPDATE mod_pages SET live_json = COALESCE(pending_json, live_json), pending_json = NULL, state = 'live',
                    refused_json = NULL, updated_at = ?2 WHERE mod_id = ?1"
        }
        "reject" if old.pending.is_none() => return Err(nothing()),
        "reject" => {
            "UPDATE mod_pages SET refused_json = pending_json, pending_json = NULL, updated_at = ?2 WHERE mod_id = ?1"
        }
        "hide" => "UPDATE mod_pages SET state = 'hidden', updated_at = ?2 WHERE mod_id = ?1",
        "always_check" => {
            "UPDATE users SET always_check = 1, updated_at = ?2 WHERE id = (SELECT owner_id FROM mods WHERE id = ?1)"
        }
        "trust" => {
            "UPDATE users SET always_check = 0, updated_at = ?2 WHERE id = (SELECT owner_id FROM mods WHERE id = ?1)"
        }
        _ => {
            let message = "decision must be approve, reject, hide, always_check or trust";
            return Err(ApiError::bad_request("invalid_decision", message));
        }
    };
    tx.execute(sql, params![mod_id, now]).map_err(db_err)?;
    match request.decision.as_str() {
        "approve" => github::forget_unnamed(&tx, mod_id)?,
        "always_check" => github::hold_texts(&tx, mod_id, true)?,
        "trust" => github::hold_texts(&tx, mod_id, false)?,
        _ => {}
    }
    let reason = request.reason.trim();
    let refusal = match request.decision.as_str() {
        "approve" => Some(None),
        "reject" | "hide" => Some(Some(reason)),
        _ => None,
    };
    if let Some(refusal) = refusal {
        tx.execute("UPDATE mod_pages SET refusal = ?2 WHERE mod_id = ?1", params![mod_id, refusal]).map_err(db_err)?;
    }
    let new = item_in(&tx, mod_id)?;
    let action = format!("page_{}", request.decision);
    audit(&tx, admin_id, mod_id, None, &action, Some(&old.state), &new.state, reason, now)?;
    tx.commit().map_err(db_err)?;
    Ok(new)
}

/// Pages and pictures count together: a page is sent with up to eight.
fn limit_changes(state: &AppState, user_id: i64) -> Result<(), ApiError> {
    let config = &state.config;
    let limit = config.upload_rate_limit.saturating_mul(10);
    if !state.limiter.check(&format!("page:{user_id}"), state.now(), config.rate_window_secs, limit) {
        return Err(ApiError::rate_limited("too many changes to pages"));
    }
    Ok(())
}

#[derive(Debug, Serialize)]
pub struct StoredPage {
    /// `live`; `pending` while it waits for the owner; `rejected` or `hidden` when it is the one he refused or hid.
    pub state: &'static str,
    /// As it is kept.
    pub page: Page,
}

/// `PUT /mods/{id}/page` — the mod's author sends its page; the pictures it names came before.
pub async fn put_page(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    user: AuthUser,
    body: Result<Json<Page>, JsonRejection>,
) -> Result<Response, ApiError> {
    limit_changes(&state, user.0.id)?;
    refuse_changes(&state.db.conn(), &id, user.0.id)?;
    let page = json_body(body)?.checked()?;
    let stands = store(&state.db, &id, user.0.id, &page, state.now())?;
    Ok(no_store(Json(StoredPage { state: stands, page })))
}

/// `PUT /mods/{id}/page/shots/{sha256}` — a picture for the page: PNG, 1920x1080, 2 MB.
pub async fn put_shot(
    State(state): State<Arc<AppState>>,
    Path((id, sha256)): Path<(String, String)>,
    user: AuthUser,
    body: Body,
) -> Result<Response, ApiError> {
    let user_id = user.0.id;
    limit_changes(&state, user_id)?;
    refuse_changes(&state.db.conn(), &id, user_id)?;
    let refused = |why: String| ApiError::unprocessable("invalid_shot", format!("the picture is refused: {why}"));
    let turn = take_turn(&state, user_id)?;
    let (staged, file) = state.storage.stage().map_err(|_| ApiError::internal("could not stage the picture"))?;
    let mut hash = Sha256::new();
    let size = read_body(&state, body, file, MAX_SHOT_BYTES, |chunk| hash.update(chunk)).await.map_err(|e| {
        match e.status {
            StatusCode::PAYLOAD_TOO_LARGE => refused("it is larger than 2 MB".to_string()),
            StatusCode::BAD_REQUEST => refused("it is empty".to_string()),
            _ => e,
        }
    })?;
    let found: String = hash.finalize().iter().map(|b| format!("{b:02x}")).collect();
    if found != sha256 {
        return Err(refused("it does not have the SHA-256 in the address".to_string()));
    }
    let st = Arc::clone(&state);
    blocking(move || {
        // Held to the end, though the client may be gone.
        let _turn = turn;
        let png = std::fs::read(staged.path()).map_err(|_| ApiError::internal("could not read the picture"))?;
        check_shot(&png).map_err(refused)?;
        store_shot(&st, &id, user_id, &sha256, &staged, size)
    })
    .await?;
    Ok(no_store(Json(serde_json::json!({"sha256": found, "size": size}))))
}

/// The page and what its repository says.
#[derive(Debug, Serialize)]
struct ShownPage {
    #[serde(flatten)]
    page: Page,
    #[serde(flatten)]
    texts: github::Texts,
    #[serde(flatten, skip_serializing_if = "Option::is_none")]
    standing: Option<Standing>,
}

impl ShownPage {
    fn new(db: &Db, mod_id: &str, page: Page, standing: Option<Standing>) -> Result<Self, ApiError> {
        let texts = github::texts(db, mod_id, page.repository.as_deref())?;
        Ok(Self { page, texts, standing })
    }
}

/// Whether the request is of the mod's author, and the mod not taken down. A wrong token is told no more
/// than none.
fn is_author(state: &AppState, headers: &HeaderMap, mod_id: &str) -> Result<bool, ApiError> {
    let Ok(Some(session)) = authenticate(state, headers) else { return Ok(false) };
    Ok(state.db.find_mod(mod_id)?.is_some_and(|row| row.owner_id == session.user.id && row.takedown.is_none()))
}

/// `GET /mods/{id}/page` — the live page of a public mod. Its author gets the same page, an empty one when
/// none is live, and how it stands.
pub async fn get_page(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    connect: ClientIp,
    headers: HeaderMap,
) -> Result<Response, ApiError> {
    limit_reads(&state, &connect)?;
    if is_author(&state, &headers, &id)? {
        let page = match live_page(&state.db, &id) {
            Ok((page, _)) => page,
            Err(e) if e.status == StatusCode::NOT_FOUND => Page::default(),
            Err(e) => return Err(e),
        };
        let standing = standing(&state.db, &id)?;
        return Ok(no_store(Json(ShownPage::new(&state.db, &id, page, Some(standing))?)));
    }
    require_public_mod(&state, &id)?;
    let (page, _) = live_page(&state.db, &id)?;
    Ok(no_store(Json(ShownPage::new(&state.db, &id, page, None)?)))
}

/// Everybody sees the pictures of a live page; the author also his others while the mod is not taken
/// down, and the owner all, to judge them.
fn may_see_shot(state: &AppState, headers: &HeaderMap, mod_id: &str, sha256: &str) -> Result<bool, ApiError> {
    if require_public_mod(state, mod_id).is_ok()
        && live_page(&state.db, mod_id).is_ok_and(|(page, _)| page.shots.iter().any(|shot| shot == sha256))
    {
        return Ok(true);
    }
    let admin = authenticate(state, headers).is_ok_and(|session| session.is_some_and(|session| is_admin(state, &session)));
    Ok(admin || is_author(state, headers, mod_id)?)
}

/// `GET /mods/{id}/page/shots/{sha256}`. Kept nowhere, so that a page taken down takes its pictures along.
pub async fn get_shot(
    State(state): State<Arc<AppState>>,
    Path((id, sha256)): Path<(String, String)>,
    connect: ClientIp,
    headers: HeaderMap,
) -> Result<Response, ApiError> {
    limit_pictures(&state, &connect)?;
    let missing = || ApiError::not_found("shot_not_found", "the page has no such picture");
    if !is_sha256(&sha256) || !may_see_shot(&state, &headers, &id, &sha256)? {
        return Err(missing());
    }
    let (body, len) = file_body(&state, &shot_path(&id, &sha256), 0).await.map_err(|_| missing())?;
    let head = [
        (header::CONTENT_TYPE, "image/png".to_string()),
        (header::X_CONTENT_TYPE_OPTIONS, "nosniff".to_string()),
        (header::CONTENT_LENGTH, len.to_string()),
    ];
    Ok(no_store((head, body).into_response()))
}

#[derive(Debug, Serialize)]
pub struct PagesResponse {
    pub pages: Vec<PageItem>,
    /// Ask again with `?after=` this for more.
    pub next: Option<i64>,
}

/// `GET /admin/pages?after=` — the pages that wait for the owner; owner only.
pub async fn pending(
    State(state): State<Arc<AppState>>,
    _admin: AdminUser,
    query: Result<Query<Cursor>, QueryRejection>,
) -> Result<Response, ApiError> {
    let Query(cursor) = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid cursor"))?;
    let rows = waiting(&state.db, cursor.after)?;
    let next = rows.last().filter(|_| rows.len() == PAGE).map(|(seq, _)| *seq);
    let pages = rows.into_iter().map(|(_, item)| with_publisher(&state.db, item)).collect::<Result<_, _>>()?;
    Ok(no_store(Json(PagesResponse { pages, next })))
}

/// `POST /admin/pages/{id}/review {decision, reason, sha256}` — owner only; see [`decide`].
pub async fn review(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    admin: AdminUser,
    body: Result<Json<PageReview>, JsonRejection>,
) -> Result<Response, ApiError> {
    let item = decide(&state.db, &id, admin.0.id, &json_body(body)?, state.now())?;
    Ok(no_store(Json(with_publisher(&state.db, item)?)))
}
