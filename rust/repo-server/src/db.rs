use std::collections::HashSet;
use std::path::Path;
use std::sync::{Mutex, MutexGuard};

use gtcore::manifest::compare_versions;
use gtcore::scan::ScanReport;
use rusqlite::{params, Connection, OptionalExtension};
use serde::Serialize;

use gtcore::approval::Known;

use crate::error::ApiError;

#[derive(Debug, Clone)]
pub struct User {
    pub id: i64,
    pub github_id: String,
    pub login: String,
    pub is_admin: bool,
}

#[derive(Debug, Clone, Serialize)]
pub struct PublicUser {
    pub id: i64,
    pub login: String,
    pub is_admin: bool,
}

impl From<&User> for PublicUser {
    fn from(user: &User) -> Self {
        Self {
            id: user.id,
            login: user.login.clone(),
            is_admin: user.is_admin,
        }
    }
}

#[derive(Debug, Clone)]
pub struct OAuthState {
    pub code_challenge: String,
    pub client_state: String,
    pub redirect_uri: String,
}

#[derive(Debug, Clone)]
pub struct ExchangeCodeRecord {
    pub code_challenge: String,
    pub user_id: i64,
    pub redirect_uri: String,
    pub client_state: String,
}

#[derive(Debug, Clone)]
pub struct ModRow {
    pub id: String,
    pub owner_id: i64,
    pub name: String,
    pub summary: String,
    pub author: String,
    pub latest_version: String,
    pub status: String,
    pub is_unsafe: bool,
    pub enhancement: bool,
    pub permissions: Vec<String>,
    pub created_at: i64,
    pub updated_at: i64,
    /// Why the owner took the whole mod down; `None` while it is not.
    pub takedown: Option<String>,
}

#[derive(Debug, Clone, Serialize)]
pub struct RatingSummary {
    pub average: Option<f64>,
    pub count: i64,
}

#[derive(Debug, Clone)]
pub struct ModWithRating {
    pub row: ModRow,
    pub ratings: RatingSummary,
    /// The GitHub name of the account it belongs to; `author` is whatever the mod says.
    pub publisher: String,
    /// What the version the listing shows changes, as its scan found it.
    pub areas: Option<Vec<String>>,
    /// Where that version says its models and pictures come from.
    pub source: Option<String>,
}

/// The columns [`with_rating`] reads.
const RATED_COLUMNS: &str = "m.id, m.owner_id, m.name, m.summary, m.author, m.latest_version, m.status, m.unsafe, m.enhancement, m.permissions, m.created_at, m.updated_at, m.takedown,
    (SELECT AVG(r.rating) FROM ratings r WHERE r.mod_id = m.id),
    (SELECT COUNT(*) FROM ratings r WHERE r.mod_id = m.id),
    (SELECT json_extract(v.scan_json, '$.areas') FROM mod_versions v WHERE v.mod_id = m.id AND v.version = m.latest_version),
    (SELECT u.login FROM users u WHERE u.id = m.owner_id),
    (SELECT json_extract(v.scan_json, '$.source') FROM mod_versions v WHERE v.mod_id = m.id AND v.version = m.latest_version)";

fn with_rating(row: &rusqlite::Row<'_>) -> rusqlite::Result<ModWithRating> {
    Ok(ModWithRating {
        row: mod_from_row(row)?,
        ratings: RatingSummary { average: row.get(13)?, count: row.get(14)? },
        areas: parse_areas(row.get(15)?),
        publisher: row.get(16)?,
        source: row.get(17)?,
    })
}

fn parse_areas(json: Option<String>) -> Option<Vec<String>> {
    serde_json::from_str(&json?).ok()
}

#[derive(Debug, Clone)]
pub struct VersionRow {
    pub mod_id: String,
    pub version: String,
    pub sha256: String,
    pub package_path: String,
    pub size: i64,
    pub scan_json: String,
    pub created_at: i64,
    pub review_state: String,
    pub review_reason: Option<String>,
    pub pulled: bool,
    /// Approved without the owner: by itself or by the model.
    pub auto: bool,
    /// The owner's signature of this version.
    pub signature: Option<String>,
}

impl VersionRow {
    /// The scan stored at upload. `None` only for a damaged row; callers treat that as unsafe.
    pub fn scan(&self) -> Option<ScanReport> {
        serde_json::from_str(&self.scan_json).ok()
    }

    pub fn is_unsafe(&self) -> bool {
        self.scan().is_none_or(|scan| scan.unsafe_flag)
    }

    /// Players may download it.
    pub fn downloadable(&self) -> bool {
        self.review_state == "approved" && !self.pulled
    }
}

/// A version as the pages of its mod show it. The stored scan report stays in the database: a mod
/// has many versions, and a report may be large.
#[derive(Debug, Clone, Serialize)]
pub struct VersionInfo {
    pub version: String,
    pub sha256: String,
    pub size: i64,
    pub created_at: i64,
    pub ratings: RatingSummary,
    pub review_state: String,
    pub review_reason: Option<String>,
    pub pulled: bool,
    pub areas: Option<Vec<String>>,
    pub signature: Option<String>,
}

impl VersionInfo {
    /// Players see it listed: approved, or pulled so that their launcher learns of it.
    pub fn listed(&self) -> bool {
        self.review_state == "approved" || self.pulled
    }
}

/// The most versions one mod may ever have. Its page must stay small enough for the launcher
/// (`MAX_METADATA_BYTES` in `rust/launcher/src/source.rs`), or players would not learn of a pull.
const MAX_VERSIONS: i64 = 200;

/// Reports kept from people who are not signed in, so that nobody can fill the disk. A new one always
/// gets in; the oldest about the mod that has the most makes room, so that a flood of them does not
/// wash away those about other mods.
const MAX_ANONYMOUS_REPORTS: i64 = 2000;

#[derive(Debug, Clone, Serialize)]
pub struct AuditRow {
    pub id: i64,
    pub mod_id: String,
    pub admin_user_id: i64,
    pub admin_login: String,
    pub version: Option<String>,
    pub action: String,
    pub old_status: Option<String>,
    pub new_status: Option<String>,
    pub note: String,
    pub created_at: i64,
}

#[derive(Debug, Clone, Serialize)]
pub struct ReportRow {
    pub id: i64,
    pub mod_id: String,
    pub version: String,
    pub reason: String,
    pub details: String,
    pub status: String,
    pub created_at: i64,
}

/// What one account, and all of them together, may keep on the server.
#[derive(Debug, Clone, Copy)]
pub struct Quota {
    pub user_bytes: u64,
    pub user_pending: usize,
    /// For an account none of whose mods is approved: room for one mod.
    pub newcomer_bytes: u64,
    pub newcomers_bytes: u64,
    pub total_bytes: u64,
}

fn check_quota_in(conn: &Connection, owner_id: i64, size: u64, quota: Quota) -> Result<(), ApiError> {
    let (bytes, pending, total): (i64, i64, i64) = conn
        .query_row(
            "SELECT COALESCE(SUM(CASE WHEN m.owner_id = ?1 THEN v.size END), 0),
                    COUNT(CASE WHEN m.owner_id = ?1 AND v.review_state = 'pending' THEN 1 END),
                    COALESCE(SUM(v.size), 0)
             FROM mod_versions v JOIN mods m ON m.id = v.mod_id WHERE v.package_path != ''",
            params![owner_id],
            |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?)),
        )
        .map_err(db_err)?;
    if pending as u64 >= quota.user_pending as u64 {
        return Err(ApiError::conflict("quota_pending", "too many of your uploads are still waiting for review"));
    }
    let approved = "EXISTS (SELECT 1 FROM mod_versions v2 JOIN mods m2 ON m2.id = v2.mod_id
                 WHERE m2.owner_id = {} AND v2.review_state = 'approved' AND v2.pulled = 0)";
    let known: bool = conn
        .query_row(&format!("SELECT {}", approved.replace("{}", "?1")), params![owner_id], |r| r.get(0))
        .map_err(db_err)?;
    let user_bytes = if known { quota.user_bytes } else { quota.user_bytes.min(quota.newcomer_bytes) };
    if (bytes as u64).saturating_add(size) > user_bytes {
        return Err(ApiError::conflict("quota_bytes", "your uploads would exceed your storage quota"));
    }
    let full = |code, message| ApiError::new(axum::http::StatusCode::INSUFFICIENT_STORAGE, code, message);
    if !known {
        let newcomers: i64 = conn
            .query_row(
                &format!(
                    "SELECT COALESCE(SUM(v.size), 0) FROM mod_versions v JOIN mods m ON m.id = v.mod_id
                     WHERE v.package_path != '' AND NOT {}",
                    approved.replace("{}", "m.owner_id")
                ),
                [],
                |r| r.get(0),
            )
            .map_err(db_err)?;
        if (newcomers as u64).saturating_add(size) > quota.newcomers_bytes {
            let message = "the room for new authors is full until some of their mods are reviewed; try again in a few days";
            return Err(full("newcomers_full", message));
        }
    }
    if (total as u64).saturating_add(size) > quota.total_bytes {
        return Err(full("server_full", "the server has no room for more uploads"));
    }
    Ok(())
}

pub struct Db {
    conn: Mutex<Connection>,
}

fn db_err(e: impl std::fmt::Display) -> ApiError {
    let _ = e;
    ApiError::internal("database error")
}

fn row_to_user(row: &rusqlite::Row<'_>, offset: usize) -> rusqlite::Result<User> {
    Ok(User {
        id: row.get(offset)?,
        github_id: row.get(offset + 1)?,
        login: row.get(offset + 2)?,
        is_admin: row.get::<_, i64>(offset + 3)? != 0,
    })
}

fn parse_permissions(text: &str) -> Vec<String> {
    serde_json::from_str(text).unwrap_or_default()
}

fn mod_from_row(row: &rusqlite::Row<'_>) -> rusqlite::Result<ModRow> {
    let permissions: String = row.get(9)?;
    Ok(ModRow {
        id: row.get(0)?,
        owner_id: row.get(1)?,
        name: row.get(2)?,
        summary: row.get(3)?,
        author: row.get(4)?,
        latest_version: row.get(5)?,
        status: row.get(6)?,
        is_unsafe: row.get::<_, i64>(7)? != 0,
        enhancement: row.get::<_, i64>(8)? != 0,
        permissions: parse_permissions(&permissions),
        created_at: row.get(10)?,
        updated_at: row.get(11)?,
        takedown: row.get(12)?,
    })
}

fn version_from_row(row: &rusqlite::Row<'_>) -> rusqlite::Result<VersionRow> {
    Ok(VersionRow {
        mod_id: row.get(0)?,
        version: row.get(1)?,
        sha256: row.get(2)?,
        package_path: row.get(3)?,
        size: row.get(4)?,
        scan_json: row.get(5)?,
        created_at: row.get(6)?,
        review_state: row.get(7)?,
        review_reason: row.get(8)?,
        pulled: row.get::<_, i64>(9)? != 0,
        auto: row.get(10)?,
        signature: row.get(11)?,
    })
}

const VERSION_COLUMNS: &str =
    "mod_id, version, sha256, package_path, size, scan_json, created_at, review_state, review_reason, pulled, auto, signature";
/// The signed lists of approved contents a mod's page hands out, newest first.
const MAX_KNOWN_LISTS: i64 = 32;

fn takedown_in(conn: &Connection, mod_id: &str) -> Result<Option<String>, ApiError> {
    conn.query_row("SELECT takedown FROM mods WHERE id = ?1", params![mod_id], |r| r.get(0))
        .optional()
        .map(Option::flatten)
        .map_err(db_err)
}

/// The refusal of anything new for a mod that was taken down.
pub fn taken_down(reason: &str) -> ApiError {
    ApiError::conflict("mod_taken_down", format!("the Workshop's owner took this mod down: {reason}"))
}

fn version_in(conn: &Connection, mod_id: &str, version: &str) -> Result<Option<VersionRow>, ApiError> {
    conn.query_row(
        &format!("SELECT {VERSION_COLUMNS} FROM mod_versions WHERE mod_id = ?1 AND version = ?2"),
        params![mod_id, version],
        version_from_row,
    )
    .optional()
    .map_err(db_err)
}

/// The newest upload of `mod_id` that matches `filter`.
fn newest_in(conn: &Connection, mod_id: &str, filter: &str) -> Result<Option<VersionRow>, ApiError> {
    conn.query_row(
        &format!("SELECT {VERSION_COLUMNS} FROM mod_versions WHERE mod_id = ?1 AND {filter} ORDER BY rowid DESC LIMIT 1"),
        params![mod_id],
        version_from_row,
    )
    .optional()
    .map_err(db_err)
}

/// The listing's name, text and permissions come from one version's scan.
fn describe_mod(conn: &Connection, mod_id: &str, version: &str, scan: &ScanReport, now: i64) -> Result<(), ApiError> {
    let permissions = serde_json::to_string(&scan.permissions).unwrap_or_else(|_| "[]".to_string());
    conn.execute(
        "UPDATE mods SET name = ?2, author = ?3, summary = ?4, latest_version = ?5, unsafe = ?6,
                enhancement = ?7, permissions = ?8, updated_at = ?9 WHERE id = ?1",
        params![
            mod_id,
            scan.name.as_deref().unwrap_or(mod_id),
            scan.author.as_deref().unwrap_or_default(),
            scan.description.as_deref().unwrap_or_default(),
            version,
            scan.unsafe_flag as i64,
            scan.enhancement as i64,
            permissions,
            now
        ],
    )
    .map_err(db_err)?;
    Ok(())
}

/// The highest version players can download, which is the one the launcher takes.
fn highest_in(conn: &Connection, mod_id: &str) -> Result<Option<VersionRow>, ApiError> {
    let versions: Vec<String> = conn
        .prepare("SELECT version FROM mod_versions WHERE mod_id = ?1 AND review_state = 'approved' AND pulled = 0")
        .and_then(|mut stmt| stmt.query_map(params![mod_id], |r| r.get(0))?.collect())
        .map_err(db_err)?;
    match versions.iter().max_by(|a, b| compare_versions(a, b)) {
        Some(version) => version_in(conn, mod_id, version),
        None => Ok(None),
    }
}

/// After a decision: the listing shows the version players get.
fn refresh_mod(conn: &Connection, mod_id: &str, now: i64) -> Result<(), ApiError> {
    if let Some(row) = highest_in(conn, mod_id)? {
        let scan = row.scan().ok_or_else(|| ApiError::internal("stored scan is damaged"))?;
        describe_mod(conn, mod_id, &row.version, &scan, now)?;
    } else if newest_in(conn, mod_id, "(review_state = 'approved' OR pulled = 1)")?.is_some() {
        conn.execute("UPDATE mods SET latest_version = '', updated_at = ?2 WHERE id = ?1", params![mod_id, now])
            .map_err(db_err)?;
    }
    Ok(())
}

/// A new car's id belongs to the first author who brought it: refused while a live or waiting mod of another author
/// has it. A mod keeps the ids it had before. Brands are for everybody.
fn refuse_taken_ids(conn: &Connection, mod_id: &str, owner_id: i64, report: &ScanReport) -> Result<(), ApiError> {
    if report.cars.is_empty() {
        return Ok(());
    }
    let ids = serde_json::to_string(&report.cars).map_err(|_| ApiError::internal("scan"))?;
    let taken: Option<(String, String, String)> = conn
        .query_row(
            "SELECT j.value, m.name, m.id FROM mod_versions v JOIN mods m ON m.id = v.mod_id,
                    json_each(v.scan_json, '$.cars') j
             WHERE m.owner_id != ?1 AND m.status != 'removed'
               AND (v.review_state = 'pending' OR (v.review_state = 'approved' AND v.pulled = 0))
               AND j.value IN (SELECT value FROM json_each(?2))
               AND j.value NOT IN (SELECT k.value FROM mod_versions o, json_each(o.scan_json, '$.cars') k
                                   WHERE o.mod_id = ?3 AND o.review_state != 'rejected')
             ORDER BY v.rowid LIMIT 1",
            params![owner_id, ids, mod_id],
            |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?)),
        )
        .optional()
        .map_err(db_err)?;
    match taken {
        Some((id, name, other)) => {
            let message =
                format!("the car id '{id}' is in '{name}' ({other}), another author's mod; choose another id for your car");
            Err(ApiError::conflict("car_id_taken", message))
        }
        None => Ok(()),
    }
}

/// An update goes live without a person only if it is sandboxed, a version of the mod is live,
/// the owner (not only the model) has approved a version of it, nothing of the mod was pulled,
/// rejected or put back into review since he last did, and every file that is not plain text (compiled scripts included) or
/// that the game reads (patches, files for its volume) is one he approved at that place before.
fn needs_no_review(conn: &Connection, mod_id: &str, scan: &ScanReport) -> Result<bool, ApiError> {
    if scan.unsafe_flag || newest_in(conn, mod_id, "review_state = 'approved' AND pulled = 0")?.is_none() {
        return Ok(false);
    }
    let known: HashSet<String> = conn
        .prepare(
            "SELECT f.value FROM mod_versions v, json_each(v.scan_json, '$.needs_approval') f
             WHERE v.mod_id = ?1 AND v.review_state = 'approved' AND v.auto = 0 AND v.pulled = 0",
        )
        .and_then(|mut stmt| stmt.query_map(params![mod_id], |r| r.get(0))?.collect())
        .map_err(db_err)?;
    if !scan.needs_approval.iter().all(|file| known.contains(file)) {
        return Ok(false);
    }
    conn.query_row(
        "SELECT o.id IS NOT NULL AND NOT EXISTS (SELECT 1 FROM moderation_audit
                 WHERE mod_id = ?1 AND action IN ('pull', 'reject', 'reopen', 'takedown') AND id > o.id)
         FROM (SELECT MAX(a.id) AS id FROM moderation_audit a JOIN users u ON u.id = a.admin_user_id
               WHERE a.mod_id = ?1 AND a.action = 'approve' AND u.github_id != 'reviewer') o",
        params![mod_id],
        |r| r.get(0),
    )
    .map_err(db_err)
}

/// A recalled, rejected or reopened version takes the later ones the owner never approved with it:
/// back into review, and pulled, because players may already run them.
fn recall_successors(conn: &Connection, mod_id: &str, version: &str, user_id: i64, now: i64) -> Result<(), ApiError> {
    let later: Vec<String> = conn
        .prepare(
            "SELECT version FROM mod_versions WHERE mod_id = ?1 AND auto = 1 AND rowid >
                 (SELECT rowid FROM mod_versions WHERE mod_id = ?1 AND version = ?2)",
        )
        .and_then(|mut stmt| stmt.query_map(params![mod_id, version], |r| r.get(0))?.collect())
        .map_err(db_err)?;
    for later in later {
        conn.execute(
            "UPDATE mod_versions SET review_state = 'pending', review_reason = NULL, auto = 0, pulled = 1,
                    signature = NULL, known = NULL
             WHERE mod_id = ?1 AND version = ?2",
            params![mod_id, later],
        )
        .map_err(db_err)?;
        audit(conn, user_id, mod_id, Some(&later), "reopen", Some("approved"), "pending", "follows a recalled, rejected or reopened version", now)?;
    }
    Ok(())
}

/// Forget the packages of versions rejected at or before `before`, of one account or of all, and
/// free the id of a mod that never was public. Returns the stored paths.
fn purge_in(conn: &Connection, before: i64, owner_id: Option<i64>) -> Result<Vec<String>, ApiError> {
    let old: Vec<(String, String)> = conn
        .prepare(
            "SELECT v.mod_id, v.package_path FROM mod_versions v JOIN mods m ON m.id = v.mod_id
             WHERE v.review_state = 'rejected' AND v.package_path != '' AND v.decided_at <= ?1
               AND (?2 IS NULL OR m.owner_id = ?2)",
        )
        .and_then(|mut stmt| stmt.query_map(params![before, owner_id], |r| Ok((r.get(0)?, r.get(1)?)))?.collect())
        .map_err(db_err)?;
    for (mod_id, path) in &old {
        conn.execute("UPDATE mod_versions SET package_path = '' WHERE package_path = ?1", params![path])
            .map_err(db_err)?;
        conn.execute(
            "DELETE FROM mods WHERE id = ?1
             AND NOT EXISTS (SELECT 1 FROM mod_versions WHERE mod_id = ?1
                             AND (review_state != 'rejected' OR pulled = 1 OR package_path != ''))
             AND NOT EXISTS (SELECT 1 FROM moderation_audit
                             WHERE mod_id = ?1 AND action IN ('approve', 'auto_approve'))",
            params![mod_id],
        )
        .map_err(db_err)?;
    }
    Ok(old.into_iter().map(|(_, path)| path).collect())
}

/// Checked again where an upload is entered: the ban may have come while it arrived.
fn refuse_banned_in(conn: &Connection, user_id: i64) -> Result<(), ApiError> {
    let banned = conn
        .query_row("SELECT banned FROM users WHERE id = ?1", params![user_id], |r| r.get(0))
        .map_err(db_err)?;
    if banned {
        return Err(ApiError::forbidden("banned", "this account may not publish"));
    }
    Ok(())
}

fn audit(
    conn: &Connection,
    user_id: i64,
    mod_id: &str,
    version: Option<&str>,
    action: &str,
    old: Option<&str>,
    new: &str,
    note: &str,
    now: i64,
) -> Result<(), ApiError> {
    if note.len() > 2000 {
        return Err(ApiError::bad_request("note_too_long", "moderation note exceeds 2000 characters"));
    }
    conn.execute(
        "INSERT INTO moderation_audit (admin_user_id, mod_id, version, action, old_status, new_status, note, created_at)
         VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8)",
        params![user_id, mod_id, version, action, old, new, note, now],
    )
    .map_err(db_err)?;
    Ok(())
}

impl Db {
    pub fn open(path: &str) -> Result<Self, String> {
        let conn = if path == ":memory:" {
            Connection::open_in_memory().map_err(|e| format!("database open: {e}"))?
        } else {
            let p = Path::new(path);
            if let Some(parent) = p.parent() {
                if !parent.as_os_str().is_empty() {
                    std::fs::create_dir_all(parent).map_err(|e| format!("database dir: {e}"))?;
                }
            }
            Connection::open(p).map_err(|e| format!("database open: {e}"))?
        };
        let db = Self { conn: Mutex::new(conn) };
        db.migrate()?;
        Ok(db)
    }

    pub fn migrate(&self) -> Result<(), String> {
        let conn = self.conn.lock().expect("db mutex");
        conn.execute_batch("PRAGMA foreign_keys = ON; PRAGMA busy_timeout = 5000;")
            .map_err(|e| format!("database pragma: {e}"))?;
        conn.execute_batch(include_str!("../migrations/0001_init.sql"))
            .map_err(|e| format!("database migration: {e}"))?;
        // Added after 0.3.2; an older server does not mind them.
        for (table, column) in [("mod_versions", "signature"), ("mod_versions", "known"), ("mods", "takedown")] {
            let there: bool = conn
                .query_row(
                    "SELECT EXISTS (SELECT 1 FROM pragma_table_info(?1) WHERE name = ?2)",
                    params![table, column],
                    |r| r.get(0),
                )
                .map_err(|e| format!("database migration: {e}"))?;
            if !there {
                conn.execute_batch(&format!("ALTER TABLE {table} ADD COLUMN {column} TEXT"))
                    .map_err(|e| format!("database migration: {e}"))?;
            }
        }
        Ok(())
    }

    pub fn conn(&self) -> MutexGuard<'_, Connection> {
        self.conn.lock().expect("db mutex")
    }

    pub fn upsert_user(
        &self,
        github_id: &str,
        login: &str,
        is_admin: bool,
        now: i64,
    ) -> Result<User, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        let user = conn
            .query_row(
                "INSERT INTO users (github_id, login, is_admin, created_at, updated_at)
                 VALUES (?1, ?2, ?3, ?4, ?4)
                 ON CONFLICT(github_id) DO UPDATE SET
                    login = excluded.login,
                    is_admin = excluded.is_admin,
                    updated_at = excluded.updated_at
                 RETURNING id, github_id, login, is_admin",
                params![github_id, login, if is_admin { 1 } else { 0 }, now],
                |row| row_to_user(row, 0),
            )
            .map_err(db_err)?;
        Ok(user)
    }

    pub fn create_oauth_state(
        &self,
        state: &str,
        client_state: &str,
        redirect_uri: &str,
        code_challenge: &str,
        now: i64,
        expires_at: i64,
    ) -> Result<(), ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.execute("DELETE FROM oauth_states WHERE expires_at <= ?1", params![now])
            .map_err(db_err)?;
        conn.execute(
            "INSERT INTO oauth_states (state, client_state, redirect_uri, created_at, expires_at, code_challenge)
             VALUES (?1, ?2, ?3, ?4, ?5, ?6)",
            params![state, client_state, redirect_uri, now, expires_at, code_challenge],
        )
        .map_err(db_err)?;
        Ok(())
    }

    pub fn take_oauth_state(&self, state: &str, now: i64) -> Result<Option<OAuthState>, ApiError> {
        let mut conn = self.conn.lock().expect("db mutex");
        let tx = conn.transaction().map_err(db_err)?;
        let row: Option<(String, String, i64, String)> = tx
            .query_row(
                "SELECT client_state, redirect_uri, expires_at, code_challenge FROM oauth_states WHERE state = ?1",
                params![state],
                |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?, r.get(3)?)),
            )
            .optional()
            .map_err(db_err)?;
        tx.execute("DELETE FROM oauth_states WHERE state = ?1", params![state])
            .map_err(db_err)?;
        tx.commit().map_err(db_err)?;
        match row {
            Some((client_state, redirect_uri, expires_at, code_challenge)) if expires_at > now => Ok(Some(OAuthState {
                code_challenge,
                client_state,
                redirect_uri,
            })),
            _ => Ok(None),
        }
    }

    pub fn create_exchange_code(
        &self,
        id: &str,
        code_hash: &str,
        user_id: i64,
        redirect_uri: &str,
        client_state: &str,
        code_challenge: &str,
        now: i64,
        expires_at: i64,
    ) -> Result<(), ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.execute("DELETE FROM exchange_codes WHERE expires_at <= ?1 OR used_at IS NOT NULL", params![now])
            .map_err(db_err)?;
        conn.execute(
            "INSERT INTO exchange_codes
                (id, code_hash, user_id, redirect_uri, client_state, created_at, expires_at, code_challenge)
             VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8)",
            params![id, code_hash, user_id, redirect_uri, client_state, now, expires_at, code_challenge],
        )
        .map_err(db_err)?;
        Ok(())
    }

    /// Verify (constant-time via closure) and atomically consume a one-time code.
    pub fn consume_exchange_code<F>(
        &self,
        id: &str,
        now: i64,
        verify: F,
    ) -> Result<Option<ExchangeCodeRecord>, ApiError>
    where
        F: FnOnce(&str) -> bool,
    {
        let mut conn = self.conn.lock().expect("db mutex");
        let tx = conn.transaction().map_err(db_err)?;
        let row: Option<(String, i64, String, String, i64, Option<i64>, String)> = tx
            .query_row(
                "SELECT code_hash, user_id, redirect_uri, client_state, expires_at, used_at, code_challenge
                 FROM exchange_codes WHERE id = ?1",
                params![id],
                |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?, r.get(3)?, r.get(4)?, r.get(5)?, r.get(6)?)),
            )
            .optional()
            .map_err(db_err)?;
        let Some((code_hash, user_id, redirect_uri, client_state, expires_at, used_at, code_challenge)) = row else {
            return Ok(None);
        };
        if used_at.is_some() || expires_at <= now || !verify(&code_hash) {
            return Ok(None);
        }
        tx.execute("UPDATE exchange_codes SET used_at = ?2 WHERE id = ?1", params![id, now])
            .map_err(db_err)?;
        tx.commit().map_err(db_err)?;
        Ok(Some(ExchangeCodeRecord {
            code_challenge,
            user_id,
            redirect_uri,
            client_state,
        }))
    }

    pub fn create_session(
        &self,
        id: &str,
        token_hash: &str,
        user_id: i64,
        now: i64,
        expires_at: i64,
    ) -> Result<(), ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.execute("DELETE FROM sessions WHERE expires_at <= ?1 OR revoked_at IS NOT NULL", params![now])
            .map_err(db_err)?;
        conn.execute(
            "INSERT INTO sessions (id, token_hash, user_id, created_at, expires_at)
             VALUES (?1, ?2, ?3, ?4, ?5)",
            params![id, token_hash, user_id, now, expires_at],
        )
        .map_err(db_err)?;
        Ok(())
    }

    pub fn session_user<F>(
        &self,
        id: &str,
        now: i64,
        verify: F,
    ) -> Result<Option<User>, ApiError>
    where
        F: FnOnce(&str) -> bool,
    {
        let conn = self.conn.lock().expect("db mutex");
        let row: Option<(String, i64, Option<i64>, i64, String, String, i64)> = conn
            .query_row(
                "SELECT s.token_hash, s.expires_at, s.revoked_at, u.id, u.github_id, u.login, u.is_admin
                 FROM sessions s JOIN users u ON u.id = s.user_id WHERE s.id = ?1",
                params![id],
                |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?, r.get(3)?, r.get(4)?, r.get(5)?, r.get(6)?)),
            )
            .optional()
            .map_err(db_err)?;
        let Some((token_hash, expires_at, revoked_at, user_id, github_id, login, is_admin)) = row else {
            return Ok(None);
        };
        if revoked_at.is_some() || expires_at <= now || !verify(&token_hash) {
            return Ok(None);
        }
        Ok(Some(User {
            id: user_id,
            github_id,
            login,
            is_admin: is_admin != 0,
        }))
    }

    pub fn find_user_by_id(&self, id: i64) -> Result<Option<User>, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.query_row(
            "SELECT id, github_id, login, is_admin FROM users WHERE id = ?1",
            params![id],
            |row| row_to_user(row, 0),
        )
        .optional()
        .map_err(db_err)
    }

    pub fn set_session_expiry_for_test(&self, id: &str, expires_at: i64) -> Result<(), ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.execute("UPDATE sessions SET expires_at = ?2 WHERE id = ?1", params![id, expires_at])
            .map_err(db_err)?;
        Ok(())
    }

    pub fn create_mod(
        &self,
        owner_id: i64,
        report: &ScanReport,
        sha256: &str,
        package_path: &str,
        size: u64,
        now: i64,
        quota: Quota,
    ) -> Result<ModRow, ApiError> {
        let mod_id = report.mod_id.as_deref().ok_or_else(|| ApiError::internal("scan report missing mod id"))?;
        let version = report.version.as_deref().ok_or_else(|| ApiError::internal("scan report missing version"))?;
        let name = report.name.clone().unwrap_or_else(|| mod_id.to_string());
        let author = report.author.clone().unwrap_or_default();
        let permissions = serde_json::to_string(&report.permissions).unwrap_or_else(|_| "[]".to_string());
        let scan_json = report.to_json();
        let mut conn = self.conn.lock().expect("db mutex");
        let tx = conn.transaction().map_err(db_err)?;
        let exists: Option<String> = tx
            .query_row("SELECT id FROM mods WHERE id = ?1", params![mod_id], |r| r.get(0))
            .optional()
            .map_err(db_err)?;
        if exists.is_some() {
            return Err(ApiError::conflict("mod_exists", "mod id already exists"));
        }
        let alike: Option<String> = tx
            .query_row(
                "SELECT id FROM mods WHERE owner_id != ?2
                 AND replace(replace(replace(id, '.', ''), '_', ''), '-', '') = replace(replace(replace(?1, '.', ''), '_', ''), '-', '')",
                params![mod_id, owner_id],
                |r| r.get(0),
            )
            .optional()
            .map_err(db_err)?;
        if let Some(other) = alike {
            let message = format!("the id '{mod_id}' reads like '{other}', another author's mod; choose another id");
            return Err(ApiError::conflict("mod_id_alike", message));
        }
        refuse_taken_ids(&tx, mod_id, owner_id, report)?;
        refuse_banned_in(&tx, owner_id)?;
        check_quota_in(&tx, owner_id, size, quota)?;
        tx.execute(
            "INSERT INTO mods
                (id, owner_id, name, summary, author, latest_version, status, unsafe, enhancement, permissions, created_at, updated_at)
             VALUES (?1, ?2, ?3, ?10, ?4, ?5, 'active', ?6, ?7, ?8, ?9, ?9)",
            params![
                mod_id,
                owner_id,
                name,
                author,
                version,
                if report.unsafe_flag { 1 } else { 0 },
                if report.enhancement { 1 } else { 0 },
                permissions,
                now,
                report.description.as_deref().unwrap_or_default()
            ],
        )
        .map_err(db_err)?;
        tx.execute(
            "INSERT INTO mod_versions (mod_id, version, sha256, package_path, size, scan_json, created_at)
             VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7)",
            params![mod_id, version, sha256, package_path, size as i64, scan_json, now],
        )
        .map_err(db_err)?;
        tx.commit().map_err(db_err)?;
        drop(conn);
        self.find_mod(mod_id)?.ok_or_else(|| ApiError::internal("mod disappeared after insert"))
    }

    pub fn add_version(
        &self,
        mod_id: &str,
        owner_id: i64,
        report: &ScanReport,
        sha256: &str,
        package_path: &str,
        size: u64,
        now: i64,
        quota: Quota,
    ) -> Result<ModRow, ApiError> {
        let report_mod_id = report.mod_id.as_deref().ok_or_else(|| ApiError::internal("scan report missing mod id"))?;
        if report_mod_id != mod_id {
            return Err(ApiError::bad_request("mod_id_mismatch", "package manifest id does not match URL"));
        }
        let version = report.version.as_deref().ok_or_else(|| ApiError::internal("scan report missing version"))?;
        let scan_json = report.to_json();
        let mut conn = self.conn.lock().expect("db mutex");
        let tx = conn.transaction().map_err(db_err)?;
        let owner_status: Option<(i64, String)> = tx
            .query_row(
                "SELECT owner_id, status FROM mods WHERE id = ?1",
                params![mod_id],
                |r| Ok((r.get(0)?, r.get(1)?)),
            )
            .optional()
            .map_err(db_err)?;
        let Some((actual_owner, status)) = owner_status else {
            return Err(ApiError::not_found("mod_not_found", "mod not found"));
        };
        if actual_owner != owner_id {
            return Err(ApiError::forbidden("not_owner", "only the mod owner may publish versions"));
        }
        if status == "removed" {
            return Err(ApiError::conflict("mod_removed", "mod is removed and cannot receive new versions"));
        }
        if let Some(reason) = takedown_in(&tx, mod_id)? {
            return Err(taken_down(&reason));
        }
        let version_exists: Option<i64> = tx
            .query_row(
                "SELECT 1 FROM mod_versions WHERE mod_id = ?1 AND version = ?2",
                params![mod_id, version],
                |r| r.get(0),
            )
            .optional()
            .map_err(db_err)?;
        if version_exists.is_some() {
            return Err(ApiError::conflict("version_exists", "version already exists"));
        }
        let versions: i64 = tx
            .query_row("SELECT COUNT(*) FROM mod_versions WHERE mod_id = ?1", params![mod_id], |r| r.get(0))
            .map_err(db_err)?;
        if versions >= MAX_VERSIONS {
            let message = format!("a mod may have {MAX_VERSIONS} versions");
            return Err(ApiError::conflict("too_many_versions", message));
        }
        refuse_taken_ids(&tx, mod_id, owner_id, report)?;
        refuse_banned_in(&tx, owner_id)?;
        check_quota_in(&tx, owner_id, size, quota)?;
        tx.execute(
            "INSERT INTO mod_versions (mod_id, version, sha256, package_path, size, scan_json, created_at)
             VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7)",
            params![mod_id, version, sha256, package_path, size as i64, scan_json, now],
        )
        .map_err(db_err)?;
        if needs_no_review(&tx, mod_id, report)? {
            tx.execute(
                "UPDATE mod_versions SET review_state = 'approved', auto = 1 WHERE mod_id = ?1 AND version = ?2",
                params![mod_id, version],
            )
            .map_err(db_err)?;
            audit(&tx, owner_id, mod_id, Some(version), "auto_approve", Some("pending"), "approved", "sandboxed update of a trusted mod", now)?;
            refresh_mod(&tx, mod_id, now)?;
        } else if newest_in(&tx, mod_id, "(review_state = 'approved' OR pulled = 1)")?.is_none() {
            describe_mod(&tx, mod_id, version, report, now)?;
        }
        tx.commit().map_err(db_err)?;
        drop(conn);
        self.find_mod(mod_id)?.ok_or_else(|| ApiError::internal("mod disappeared after update"))
    }

    pub fn find_mod(&self, id: &str) -> Result<Option<ModRow>, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.query_row(
            "SELECT id, owner_id, name, summary, author, latest_version, status, unsafe, enhancement, permissions, created_at, updated_at, takedown
             FROM mods WHERE id = ?1",
            params![id],
            mod_from_row,
        )
        .optional()
        .map_err(db_err)
    }

    pub fn find_mod_with_rating(&self, id: &str) -> Result<Option<ModWithRating>, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.query_row(
            &format!("SELECT {RATED_COLUMNS} FROM mods m WHERE m.id = ?1"),
            params![id],
            with_rating,
        )
        .optional()
        .map_err(db_err)
    }

    pub fn search_mods(
        &self,
        query: &str,
        page: u32,
        per_page: u32,
    ) -> Result<(Vec<ModWithRating>, i64), ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        let q = query.trim();
        let escaped = q.replace('\\', "\\\\").replace('%', "\\%").replace('_', "\\_");
        let pattern = format!("%{escaped}%");
        let total: i64 = conn
            .query_row(
                "SELECT COUNT(*) FROM mods m WHERE m.status = 'active' AND m.takedown IS NULL
                 AND EXISTS (SELECT 1 FROM mod_versions v WHERE v.mod_id = m.id AND v.review_state = 'approved' AND v.pulled = 0)
                 AND (?1 = '' OR m.id LIKE ?2 ESCAPE '\\' COLLATE NOCASE
                     OR m.name LIKE ?2 ESCAPE '\\' COLLATE NOCASE
                     OR m.summary LIKE ?2 ESCAPE '\\' COLLATE NOCASE)",
                params![q, pattern],
                |r| r.get(0),
            )
            .map_err(db_err)?;
        let offset = ((page.max(1) - 1) as i64) * per_page as i64;
        let mut stmt = conn
            .prepare(&format!(
                "SELECT {RATED_COLUMNS}
                 FROM mods m
                 WHERE m.status = 'active' AND m.takedown IS NULL
                 AND EXISTS (SELECT 1 FROM mod_versions v WHERE v.mod_id = m.id AND v.review_state = 'approved' AND v.pulled = 0)
                   AND (?1 = '' OR m.id LIKE ?2 ESCAPE '\\' COLLATE NOCASE
                        OR m.name LIKE ?2 ESCAPE '\\' COLLATE NOCASE
                        OR m.summary LIKE ?2 ESCAPE '\\' COLLATE NOCASE)
                 ORDER BY m.updated_at DESC, m.id ASC LIMIT ?3 OFFSET ?4"
            ))
            .map_err(db_err)?;
        let rows = stmt
            .query_map(params![q, pattern, per_page as i64, offset], with_rating)
            .map_err(db_err)?;
        let mut out = Vec::new();
        for row in rows {
            out.push(row.map_err(db_err)?);
        }
        Ok((out, total))
    }

    pub fn list_versions(&self, mod_id: &str) -> Result<Vec<VersionInfo>, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        let mut stmt = conn
            .prepare(
                "SELECT v.version, v.sha256, v.size, v.created_at, v.review_state, v.review_reason, v.pulled,
                        (SELECT AVG(r.rating) FROM ratings r WHERE r.mod_id = v.mod_id AND r.version = v.version),
                        (SELECT COUNT(*) FROM ratings r WHERE r.mod_id = v.mod_id AND r.version = v.version),
                        json_extract(v.scan_json, '$.areas'), v.signature
                 FROM mod_versions v WHERE v.mod_id = ?1 ORDER BY v.created_at DESC, v.rowid DESC",
            )
            .map_err(db_err)?;
        let rows = stmt
            .query_map(params![mod_id], |row| {
                Ok(VersionInfo {
                    version: row.get(0)?,
                    sha256: row.get(1)?,
                    size: row.get(2)?,
                    created_at: row.get(3)?,
                    review_state: row.get(4)?,
                    review_reason: row.get(5)?,
                    pulled: row.get::<_, i64>(6)? != 0,
                    ratings: RatingSummary { average: row.get(7)?, count: row.get(8)? },
                    areas: parse_areas(row.get(9)?),
                    signature: row.get(10)?,
                })
            })
            .map_err(db_err)?;
        let mut out = Vec::new();
        for row in rows {
            out.push(row.map_err(db_err)?);
        }
        Ok(out)
    }

    pub fn find_version(&self, mod_id: &str, version: &str) -> Result<Option<VersionRow>, ApiError> {
        version_in(&self.conn(), mod_id, version)
    }

    /// Put listings right that show another version than players get: older servers took the last one approved.
    pub fn refresh_listings(&self) -> Result<(), ApiError> {
        let conn = self.conn();
        let mods: Vec<(String, String, i64)> = conn
            .prepare("SELECT id, latest_version, updated_at FROM mods")
            .and_then(|mut stmt| stmt.query_map([], |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?)))?.collect())
            .map_err(db_err)?;
        for (id, listed, updated_at) in mods {
            if highest_in(&conn, &id)?.is_some_and(|row| row.version != listed)
                && let Err(e) = refresh_mod(&conn, &id, updated_at)
            {
                eprintln!("repo-server: the listing of {id} stays as it is: {e}");
            }
        }
        Ok(())
    }

    /// Stored packages scanned by other rules than today's: (mod, version, package).
    pub fn scanned_by_other_rules(&self) -> Result<Vec<(String, String, String)>, ApiError> {
        let conn = self.conn();
        let mut stmt = conn
            .prepare(
                "SELECT mod_id, version, package_path FROM mod_versions
                 WHERE package_path != ''
                   AND (json_extract(scan_json, '$.areas_rules') IS NOT ?1 OR json_type(scan_json, '$.cars') IS NULL)",
            )
            .map_err(db_err)?;
        let rows = stmt.query_map([gtcore::areas::RULES], |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?))).map_err(db_err)?;
        rows.collect::<Result<_, _>>().map_err(db_err)
    }

    /// What the mod changes, and which of its files an approval stands for, from a new scan of the same package.
    pub fn set_scanned(&self, mod_id: &str, version: &str, scan: &ScanReport) -> Result<(), ApiError> {
        let json = |list: serde_json::Result<String>| list.map_err(|_| ApiError::internal("scan"));
        let areas = json(serde_json::to_string(&scan.areas))?;
        let needs_approval = json(serde_json::to_string(&scan.needs_approval))?;
        let cars = json(serde_json::to_string(&scan.cars))?;
        self.conn()
            .execute(
                "UPDATE mod_versions SET scan_json =
                     json_set(scan_json, '$.areas', json(?3), '$.areas_rules', ?4, '$.needs_approval', json(?5),
                              '$.cars', json(?6))
                 WHERE mod_id = ?1 AND version = ?2",
                params![mod_id, version, areas, scan.areas_rules, needs_approval, cars],
            )
            .map_err(db_err)?;
        Ok(())
    }

    /// Whether players may know this mod exists.
    pub fn has_listed_version(&self, mod_id: &str) -> Result<bool, ApiError> {
        self.conn()
            .query_row(
                "SELECT EXISTS (SELECT 1 FROM mod_versions WHERE mod_id = ?1 AND (review_state = 'approved' OR pulled = 1))",
                params![mod_id],
                |r| r.get(0),
            )
            .map_err(db_err)
    }

    pub fn mods_of(&self, owner_id: i64) -> Result<Vec<String>, ApiError> {
        let conn = self.conn();
        let mut stmt = conn.prepare("SELECT id FROM mods WHERE owner_id = ?1 ORDER BY id").map_err(db_err)?;
        let rows = stmt.query_map(params![owner_id], |r| r.get(0)).map_err(db_err)?;
        rows.collect::<Result<_, _>>().map_err(db_err)
    }

    /// Waiting versions after cursor `after`, oldest first, each with its cursor.
    pub fn pending_versions(&self, after: i64, limit: usize) -> Result<Vec<(i64, VersionRow)>, ApiError> {
        let conn = self.conn();
        let mut stmt = conn
            .prepare(&format!(
                "SELECT {VERSION_COLUMNS}, rowid FROM mod_versions
                 WHERE review_state = 'pending' AND rowid > ?1 ORDER BY rowid LIMIT ?2"
            ))
            .map_err(db_err)?;
        let rows = stmt
            .query_map(params![after, limit as i64], |r| Ok((r.get(12)?, version_from_row(r)?)))
            .map_err(db_err)?;
        rows.collect::<Result<_, _>>().map_err(db_err)
    }

    /// The versions players can download after cursor `after`, oldest first, each with its cursor; owner's signing.
    pub fn live_versions(&self, after: i64, limit: usize) -> Result<Vec<(i64, VersionRow)>, ApiError> {
        let conn = self.conn();
        let mut stmt = conn
            .prepare(&format!(
                "SELECT {VERSION_COLUMNS}, rowid FROM mod_versions
                 WHERE review_state = 'approved' AND pulled = 0 AND rowid > ?1
                   AND mod_id IN (SELECT id FROM mods WHERE takedown IS NULL)
                 ORDER BY rowid LIMIT ?2"
            ))
            .map_err(db_err)?;
        let rows = stmt
            .query_map(params![after, limit as i64], |r| Ok((r.get(12)?, version_from_row(r)?)))
            .map_err(db_err)?;
        rows.collect::<Result<_, _>>().map_err(db_err)
    }

    /// Keep the owner's signatures of an approved version; the caller has checked them.
    pub fn sign(
        &self,
        mod_id: &str,
        version: &str,
        user_id: i64,
        signature: &str,
        known: &Known,
        now: i64,
    ) -> Result<(), ApiError> {
        let known = serde_json::to_string(known).map_err(|_| ApiError::internal("signature"))?;
        let mut conn = self.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let changed = tx
            .execute(
                "UPDATE mod_versions SET signature = ?3, known = ?4
                 WHERE mod_id = ?1 AND version = ?2 AND review_state = 'approved'",
                params![mod_id, version, signature, known],
            )
            .map_err(db_err)?;
        if changed == 0 {
            return Err(ApiError::conflict("not_approved", "only an approved version is signed"));
        }
        audit(&tx, user_id, mod_id, Some(version), "sign", None, "signed", "", now)?;
        tx.commit().map_err(db_err)
    }

    /// The signed lists of approved contents of the versions players can download.
    pub fn known_lists(&self, mod_id: &str) -> Result<Vec<Known>, ApiError> {
        let lists: Vec<String> = self
            .conn()
            .prepare(
                "SELECT known FROM mod_versions
                 WHERE mod_id = ?1 AND review_state = 'approved' AND pulled = 0 AND known IS NOT NULL
                 ORDER BY rowid DESC LIMIT ?2",
            )
            .and_then(|mut stmt| stmt.query_map(params![mod_id, MAX_KNOWN_LISTS], |r| r.get(0))?.collect())
            .map_err(db_err)?;
        Ok(lists.iter().filter_map(|list| serde_json::from_str(list).ok()).collect())
    }

    /// Take a whole mod down (`Some(reason)`), or lift that. The versions keep their own state: lifting brings
    /// back what was there. Returns the versions players can see.
    pub fn set_takedown(
        &self,
        mod_id: &str,
        user_id: i64,
        reason: Option<&str>,
        note: &str,
        now: i64,
    ) -> Result<Vec<String>, ApiError> {
        let mut conn = self.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let changed = tx
            .execute("UPDATE mods SET takedown = ?2, updated_at = ?3 WHERE id = ?1", params![mod_id, reason, now])
            .map_err(db_err)?;
        if changed == 0 {
            return Err(ApiError::not_found("mod_not_found", "mod not found"));
        }
        let (action, new) = if reason.is_some() { ("takedown", "down") } else { ("lift", "up") };
        audit(&tx, user_id, mod_id, None, action, None, new, note, now)?;
        let versions = tx
            .prepare(
                "SELECT version FROM mod_versions
                 WHERE mod_id = ?1 AND (review_state = 'approved' OR pulled = 1) ORDER BY rowid",
            )
            .and_then(|mut stmt| stmt.query_map(params![mod_id], |r| r.get(0))?.collect())
            .map_err(db_err)?;
        tx.commit().map_err(db_err)?;
        Ok(versions)
    }

    /// Note that the model was asked about a version, so that it is asked only once; or take the
    /// note back when the question never reached it.
    pub fn set_model_seen(&self, mod_id: &str, version: &str, seen: bool) -> Result<(), ApiError> {
        let changed = self
            .conn()
            .execute(
                "UPDATE mod_versions SET model_seen = ?3 WHERE mod_id = ?1 AND version = ?2 AND review_state = 'pending'",
                params![mod_id, version, seen],
            )
            .map_err(db_err)?;
        if changed == 0 {
            return Err(ApiError::not_found("version_not_found", "no such version waiting for review"));
        }
        Ok(())
    }

    pub fn model_seen(&self, mod_id: &str, version: &str) -> Result<bool, ApiError> {
        self.conn()
            .query_row(
                "SELECT model_seen FROM mod_versions WHERE mod_id = ?1 AND version = ?2",
                params![mod_id, version],
                |r| r.get(0),
            )
            .map_err(db_err)
    }

    pub fn has_users(&self) -> Result<bool, ApiError> {
        self.conn()
            .query_row("SELECT EXISTS (SELECT 1 FROM users)", [], |r| r.get(0))
            .map_err(db_err)
    }

    pub fn check_quota(&self, owner_id: i64, size: u64, quota: Quota) -> Result<(), ApiError> {
        check_quota_in(&self.conn(), owner_id, size, quota)
    }

    pub fn is_banned(&self, user_id: i64) -> Result<bool, ApiError> {
        self.conn()
            .query_row("SELECT banned FROM users WHERE id = ?1", params![user_id], |r| r.get(0))
            .map_err(db_err)
    }

    /// Ban an account, or lift its ban. A ban rejects what the account has waiting, and forgets the
    /// packages of all its rejected versions at once; returns their stored paths to delete.
    pub fn set_banned(
        &self,
        user_id: i64,
        banned: bool,
        admin_id: i64,
        reason: &str,
        now: i64,
    ) -> Result<Vec<String>, ApiError> {
        let mut conn = self.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let changed = tx
            .execute("UPDATE users SET banned = ?2 WHERE id = ?1", params![user_id, banned])
            .map_err(db_err)?;
        if changed == 0 {
            return Err(ApiError::not_found("user_not_found", "user not found"));
        }
        let action = if banned { "ban" } else { "unban" };
        audit(&tx, admin_id, &format!("user:{user_id}"), None, action, None, action, reason, now)?;
        let mut packages = Vec::new();
        if banned {
            let waiting: Vec<(String, String)> = tx
                .prepare(
                    "UPDATE mod_versions SET review_state = 'rejected', review_reason = 'the account is banned', decided_at = ?2
                     WHERE review_state = 'pending' AND mod_id IN (SELECT id FROM mods WHERE owner_id = ?1)
                     RETURNING mod_id, version",
                )
                .and_then(|mut stmt| stmt.query_map(params![user_id, now], |r| Ok((r.get(0)?, r.get(1)?)))?.collect())
                .map_err(db_err)?;
            for (mod_id, version) in waiting {
                audit(&tx, admin_id, &mod_id, Some(&version), "reject", Some("pending"), "rejected", "the account is banned", now)?;
            }
            packages = purge_in(&tx, now, Some(user_id))?;
        }
        tx.commit().map_err(db_err)?;
        Ok(packages)
    }

    /// Forget the packages of versions rejected at or before `before`. Returns the stored paths to
    /// delete.
    pub fn purge_rejected(&self, before: i64) -> Result<Vec<String>, ApiError> {
        let mut conn = self.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let packages = purge_in(&tx, before, None)?;
        tx.commit().map_err(db_err)?;
        Ok(packages)
    }

    pub fn package_paths(&self) -> Result<HashSet<String>, ApiError> {
        let conn = self.conn();
        let mut stmt = conn
            .prepare("SELECT package_path FROM mod_versions WHERE package_path != ''")
            .map_err(db_err)?;
        let rows = stmt.query_map([], |r| r.get(0)).map_err(db_err)?;
        rows.collect::<Result<_, _>>().map_err(db_err)
    }

    /// One review decision. A reviewer decides only pending versions, and approves only sandboxed
    /// ones; everything else is the owner's. Rejecting a version puts the later ones nobody reviewed
    /// back into review. The owner taking his approval back, by rejecting a live version or putting it
    /// back into review, recalls it and them. Nothing the mod says is consulted: only the scan's
    /// `unsafe_flag`.
    pub fn review(
        &self,
        mod_id: &str,
        version: &str,
        user_id: i64,
        is_owner: bool,
        decision: &str,
        reason: &str,
        now: i64,
    ) -> Result<VersionRow, ApiError> {
        let (new_state, action) = match decision {
            "approve" => ("approved", "approve"),
            "reject" => ("rejected", "reject"),
            "pending" => ("pending", "reopen"),
            _ => return Err(ApiError::bad_request("invalid_decision", "decision must be approve, reject or pending")),
        };
        let mut conn = self.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let row = version_in(&tx, mod_id, version)?
            .ok_or_else(|| ApiError::not_found("version_not_found", "mod version not found"))?;
        let allowed = is_owner
            || (row.review_state == "pending"
                && !row.pulled
                && (new_state == "rejected" || (new_state == "approved" && !row.is_unsafe())));
        if !allowed {
            return Err(ApiError::forbidden("owner_only", "only the owner may decide this"));
        }
        if new_state == "approved" && row.package_path.is_empty() {
            return Err(ApiError::conflict("package_purged", "the rejected package was already deleted"));
        }
        if new_state == "approved"
            && let Some(reason) = takedown_in(&tx, mod_id)?
        {
            return Err(taken_down(&reason));
        }
        let shown = (!reason.is_empty()).then_some(reason);
        let was_live = row.review_state == "approved";
        // Approving also gives a pulled version back.
        let pulled = new_state != "approved" && (row.pulled || was_live);
        let recalls = match new_state {
            "rejected" => row.review_state != "rejected",
            "pending" => was_live,
            _ => false,
        };
        tx.execute(
            "UPDATE mod_versions SET review_state = ?3, review_reason = ?4, pulled = ?5, auto = ?7, model_seen = 0, decided_at = ?6,
                    signature = CASE WHEN ?3 = 'approved' THEN signature END, known = CASE WHEN ?3 = 'approved' THEN known END
             WHERE mod_id = ?1 AND version = ?2",
            params![mod_id, version, new_state, shown, pulled, now, new_state == "approved" && !is_owner],
        )
        .map_err(db_err)?;
        audit(&tx, user_id, mod_id, Some(version), action, Some(&row.review_state), new_state, reason, now)?;
        if recalls {
            recall_successors(&tx, mod_id, version, user_id, now)?;
        }
        refresh_mod(&tx, mod_id, now)?;
        let row = version_in(&tx, mod_id, version)?.ok_or_else(|| ApiError::internal("version disappeared"))?;
        tx.commit().map_err(db_err)?;
        Ok(row)
    }

    /// Pull a version (players lose it at their next start) or give it back. Only an approved one is
    /// given back: any other would leave the list while players may still run it.
    pub fn set_pulled(
        &self,
        mod_id: &str,
        version: &str,
        user_id: i64,
        pulled: bool,
        reason: &str,
        now: i64,
    ) -> Result<VersionRow, ApiError> {
        let mut conn = self.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let row = version_in(&tx, mod_id, version)?
            .ok_or_else(|| ApiError::not_found("version_not_found", "mod version not found"))?;
        if !pulled && row.review_state != "approved" {
            return Err(ApiError::conflict("not_approved", "approve the version to give it back"));
        }
        tx.execute(
            "UPDATE mod_versions SET pulled = ?3 WHERE mod_id = ?1 AND version = ?2",
            params![mod_id, version, pulled as i64],
        )
        .map_err(db_err)?;
        let name = |p: bool| if p { "pulled" } else { "available" };
        let action = if pulled { "pull" } else { "unpull" };
        audit(&tx, user_id, mod_id, Some(version), action, Some(name(row.pulled)), name(pulled), reason, now)?;
        if pulled {
            recall_successors(&tx, mod_id, version, user_id, now)?;
        }
        refresh_mod(&tx, mod_id, now)?;
        let row = version_in(&tx, mod_id, version)?.ok_or_else(|| ApiError::internal("version disappeared"))?;
        tx.commit().map_err(db_err)?;
        Ok(row)
    }

    pub fn rating_summary(&self, mod_id: &str, version: Option<&str>) -> Result<RatingSummary, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        let (average, count): (Option<f64>, i64) = match version {
            Some(v) => conn
                .query_row(
                    "SELECT AVG(rating), COUNT(*) FROM ratings WHERE mod_id = ?1 AND version = ?2",
                    params![mod_id, v],
                    |r| Ok((r.get(0)?, r.get(1)?)),
                )
                .map_err(db_err)?,
            None => conn
                .query_row(
                    "SELECT AVG(rating), COUNT(*) FROM ratings WHERE mod_id = ?1",
                    params![mod_id],
                    |r| Ok((r.get(0)?, r.get(1)?)),
                )
                .map_err(db_err)?,
        };
        Ok(RatingSummary { average, count })
    }

    pub fn upsert_rating(
        &self,
        mod_id: &str,
        version: &str,
        user_id: i64,
        rating: i64,
        now: i64,
    ) -> Result<RatingSummary, ApiError> {
        if !(1..=5).contains(&rating) {
            return Err(ApiError::bad_request("invalid_rating", "rating must be an integer from 1 to 5"));
        }
        {
            let conn = self.conn.lock().expect("db mutex");
            let exists: Option<i64> = conn
                .query_row(
                    "SELECT 1 FROM mod_versions WHERE mod_id = ?1 AND version = ?2",
                    params![mod_id, version],
                    |r| r.get(0),
                )
                .optional()
                .map_err(db_err)?;
            if exists.is_none() {
                return Err(ApiError::not_found("version_not_found", "mod version not found"));
            }
            conn.execute(
                "INSERT INTO ratings (mod_id, version, user_id, rating, created_at, updated_at)
                 VALUES (?1, ?2, ?3, ?4, ?5, ?5)
                 ON CONFLICT(mod_id, version, user_id) DO UPDATE SET
                    rating = excluded.rating,
                    updated_at = excluded.updated_at",
                params![mod_id, version, user_id, rating, now],
            )
            .map_err(db_err)?;
        }
        self.rating_summary(mod_id, Some(version))
    }

    pub fn rating_for_user(
        &self,
        mod_id: &str,
        version: &str,
        user_id: i64,
    ) -> Result<Option<i64>, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        conn.query_row(
            "SELECT rating FROM ratings WHERE mod_id = ?1 AND version = ?2 AND user_id = ?3",
            params![mod_id, version, user_id],
            |r| r.get(0),
        )
        .optional()
        .map_err(db_err)
    }

    pub fn set_mod_status(
        &self,
        mod_id: &str,
        admin_user_id: i64,
        new_status: &str,
        note: &str,
        now: i64,
    ) -> Result<ModRow, ApiError> {
        if !matches!(new_status, "active" | "unlisted" | "removed") {
            return Err(ApiError::bad_request("invalid_status", "status must be active, unlisted or removed"));
        }
        let mut conn = self.conn.lock().expect("db mutex");
        let tx = conn.transaction().map_err(db_err)?;
        let old_status: Option<String> = tx
            .query_row("SELECT status FROM mods WHERE id = ?1", params![mod_id], |r| r.get(0))
            .optional()
            .map_err(db_err)?;
        let Some(old_status) = old_status else {
            return Err(ApiError::not_found("mod_not_found", "mod not found"));
        };
        tx.execute(
            "UPDATE mods SET status = ?2, updated_at = ?3 WHERE id = ?1",
            params![mod_id, new_status, now],
        )
        .map_err(db_err)?;
        audit(&tx, admin_user_id, mod_id, None, "set_status", Some(&old_status), new_status, note, now)?;
        tx.commit().map_err(db_err)?;
        drop(conn);
        self.find_mod(mod_id)?.ok_or_else(|| ApiError::internal("mod disappeared after moderation"))
    }

    pub fn audit_rows(&self, mod_id: Option<&str>) -> Result<Vec<AuditRow>, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        let sql = "SELECT a.id, a.mod_id, a.admin_user_id, u.login, a.action, a.old_status, a.new_status, a.note, a.created_at, a.version
                   FROM moderation_audit a JOIN users u ON u.id = a.admin_user_id
                   WHERE (?1 IS NULL OR a.mod_id = ?1)
                   ORDER BY a.id DESC LIMIT 200";
        let mut stmt = conn.prepare(sql).map_err(db_err)?;
        let rows = stmt
            .query_map(params![mod_id], |r| {
                Ok(AuditRow {
                    id: r.get(0)?,
                    mod_id: r.get(1)?,
                    admin_user_id: r.get(2)?,
                    admin_login: r.get(3)?,
                    action: r.get(4)?,
                    old_status: r.get(5)?,
                    new_status: r.get(6)?,
                    note: r.get(7)?,
                    created_at: r.get(8)?,
                    version: r.get(9)?,
                })
            })
            .map_err(db_err)?;
        let mut out = Vec::new();
        for row in rows {
            out.push(row.map_err(db_err)?);
        }
        Ok(out)
    }

    pub fn report_exists(
        &self,
        mod_id: &str,
        version: &str,
        reporter_key: &str,
        reason: &str,
    ) -> Result<bool, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        let found: Option<i64> = conn
            .query_row(
                "SELECT id FROM reports WHERE mod_id = ?1 AND version = ?2 AND reporter_key = ?3 AND reason = ?4",
                params![mod_id, version, reporter_key, reason],
                |r| r.get(0),
            )
            .optional()
            .map_err(db_err)?;
        Ok(found.is_some())
    }

    pub fn insert_report(
        &self,
        mod_id: &str,
        version: &str,
        reporter_key: &str,
        reason: &str,
        details: &str,
        now: i64,
    ) -> Result<ReportRow, ApiError> {
        let mut conn = self.conn.lock().expect("db mutex");
        let tx = conn.transaction().map_err(db_err)?;
        let existing: Option<i64> = tx
            .query_row(
                "SELECT id FROM reports WHERE mod_id = ?1 AND version = ?2 AND reporter_key = ?3 AND reason = ?4",
                params![mod_id, version, reporter_key, reason],
                |r| r.get(0),
            )
            .optional()
            .map_err(db_err)?;
        if existing.is_some() {
            return Err(ApiError::conflict("duplicate_report", "report already submitted"));
        }
        tx.execute(
            "INSERT INTO reports (mod_id, version, reporter_key, reason, details, status, created_at)
             VALUES (?1, ?2, ?3, ?4, ?5, 'open', ?6)",
            params![mod_id, version, reporter_key, reason, details, now],
        )
        .map_err(|e| {
            if matches!(e, rusqlite::Error::SqliteFailure(err, _) if err.code == rusqlite::ErrorCode::ConstraintViolation) {
                ApiError::conflict("duplicate_report", "report already submitted")
            } else {
                db_err(e)
            }
        })?;
        let id = tx.last_insert_rowid();
        tx.execute(
            "DELETE FROM reports
             WHERE (SELECT COUNT(*) FROM reports WHERE reporter_key LIKE 'ip:%') > ?1
               AND id = (SELECT MIN(id) FROM reports WHERE reporter_key LIKE 'ip:%' AND mod_id =
                            (SELECT mod_id FROM reports WHERE reporter_key LIKE 'ip:%'
                             GROUP BY mod_id ORDER BY COUNT(*) DESC, mod_id LIMIT 1))",
            params![MAX_ANONYMOUS_REPORTS],
        )
        .map_err(db_err)?;
        tx.commit().map_err(db_err)?;
        Ok(ReportRow {
            id,
            mod_id: mod_id.to_string(),
            version: version.to_string(),
            reason: reason.to_string(),
            details: details.to_string(),
            status: "open".to_string(),
            created_at: now,
        })
    }

    /// Player reports older than cursor `before` (0: the newest), newest first.
    pub fn list_reports(&self, before: i64) -> Result<Vec<ReportRow>, ApiError> {
        let conn = self.conn.lock().expect("db mutex");
        let mut stmt = conn
            .prepare("SELECT id, mod_id, version, reason, details, status, created_at FROM reports
                      WHERE ?1 = 0 OR id < ?1 ORDER BY id DESC LIMIT 200")
            .map_err(db_err)?;
        let rows = stmt
            .query_map(params![before], |r| {
                Ok(ReportRow {
                    id: r.get(0)?,
                    mod_id: r.get(1)?,
                    version: r.get(2)?,
                    reason: r.get(3)?,
                    details: r.get(4)?,
                    status: r.get(5)?,
                    created_at: r.get(6)?,
                })
            })
            .map_err(db_err)?;
        let mut out = Vec::new();
        for row in rows {
            out.push(row.map_err(db_err)?);
        }
        Ok(out)
    }
}
