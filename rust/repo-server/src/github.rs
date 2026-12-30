//! README and releases from the GitHub repository a mod's page names. The repository proves that it
//! belongs to the mod with a file `gtbeyond.txt` that holds the mod's id, and has to stay the one that did so
//! first: a name on GitHub may be somebody else's one day. A new release with a `.gtmod`
//! file is sent in as if its author had uploaded it, but it always waits for the owner.
//!
//! Only GitHub's own addresses are asked, one repository at a time.

use std::io::Read;
use std::sync::{Arc, OnceLock};
use std::time::{Duration, Instant};

use axum::body::{Body, Bytes};
use axum::http::{StatusCode, header};
use base64::prelude::{BASE64_STANDARD, Engine};
use gtcore::manifest::is_valid_mod_id;
use rusqlite::{Connection, OptionalExtension, params};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use tokio::sync::mpsc;

use crate::db::{Db, db_err};
use crate::error::ApiError;
use crate::state::AppState;
use crate::upload::{accept, count_upload, queue, read_body, take_turn_and_room};

/// How often a repository is looked at, and how often the loop looks for one whose time has come.
const EVERY_SECS: i64 = 3600;
const ROUND: Duration = Duration::from_secs(300);
/// Shown on the page.
const MAX_README: usize = 64 * 1024;
const MAX_NOTES: usize = 8 * 1024;
const MAX_RELEASES: usize = 10;
/// Asked for: some of them may be drafts.
const ASKED_RELEASES: usize = 20;
const MAX_PROOF: u64 = 4 * 1024;
const MAX_LIST: u64 = 8 * 1024 * 1024;
/// The longest a download may take however steadily it comes.
const MAX_DOWNLOAD: Duration = Duration::from_secs(900);

pub fn migrate(conn: &Connection) -> rusqlite::Result<()> {
    conn.execute_batch(include_str!("../migrations/0003_repositories.sql"))
}

/// Looks after the repositories for as long as the server runs.
pub async fn watch(state: Arc<AppState>) {
    let mut rounds = tokio::time::interval(ROUND);
    rounds.set_missed_tick_behavior(tokio::time::MissedTickBehavior::Delay);
    loop {
        rounds.tick().await;
        round(&state).await;
    }
}

/// Looks at every repository whose hour is over, one after the other.
pub async fn round(state: &Arc<AppState>) {
    let due = match due(&state.db, state.now()) {
        Ok(due) => due,
        Err(e) => return eprintln!("repo-server: cannot list the repositories: {e}"),
    };
    for (mod_id, repository) in due {
        let looked = match Watched::begin(&state.db, &mod_id, &repository, state.now()) {
            // The page was taken off or changed since the round began.
            Ok(None) => Ok(()),
            Ok(Some(watched)) => match look(state, &watched).await {
                Ok(()) => Ok(()),
                Err(trouble) => {
                    let noted = watched.note(&state.db, "last_error = ?3", trouble.told());
                    // GitHub answers nobody of us for a while: the others keep their turn.
                    if matches!(trouble, Trouble::Limited) {
                        eprintln!("repo-server: GitHub limits our requests; the other repositories wait");
                        return;
                    }
                    noted
                }
            },
            Err(e) => Err(e),
        };
        if let Err(e) = looked {
            eprintln!("repo-server: the repository of {mod_id}: {e}");
        }
    }
}

/// Why a look ended early. Nothing is lost by it: the page keeps its texts, and the next look tries again.
#[derive(Debug, Clone)]
enum Trouble {
    NotProven,
    /// The author has no linked GitHub account any more: nothing of his is taken until he has.
    NotLinked,
    Moved,
    Limited,
    Elsewhere,
    Unavailable,
    /// A release finds no room at the moment, as told.
    Waits(String),
}

impl Trouble {
    /// For the author.
    fn told(&self) -> &str {
        match self {
            Trouble::Waits(why) => why,
            Trouble::NotProven => "repository_not_proven",
            Trouble::NotLinked => "github_needed",
            Trouble::Moved => "repository_moved",
            Trouble::Elsewhere => "github_download_refused",
            Trouble::Limited | Trouble::Unavailable => "github_unavailable",
        }
    }
}

/// The server's own faults are tried again like GitHub's.
impl From<ApiError> for Trouble {
    fn from(e: ApiError) -> Self {
        eprintln!("repo-server: looking at a repository: {e}");
        Trouble::Unavailable
    }
}

/// The mods whose live page names a repository that was not looked at for an hour, or never: (mod, repository).
fn due(db: &Db, now: i64) -> Result<Vec<(String, String)>, ApiError> {
    db.conn()
        .prepare(
            "SELECT p.mod_id, json_extract(p.live_json, '$.repository') AS named
             FROM mod_pages p JOIN mods m ON m.id = p.mod_id JOIN users u ON u.id = m.owner_id
                  LEFT JOIN repositories r ON r.mod_id = p.mod_id
             WHERE p.state = 'live' AND m.status = 'active' AND m.takedown IS NULL AND u.banned = 0
               AND named IS NOT NULL AND (r.mod_id IS NULL OR r.repository != named OR r.checked_at <= ?1)
             ORDER BY r.checked_at, p.rowid",
        )
        .and_then(|mut stmt| {
            stmt.query_map([now.saturating_sub(EVERY_SECS)], |r| Ok((r.get(0)?, r.get(1)?)))?.collect()
        })
        .map_err(db_err)
}

/// A repository, and what the last look left.
#[derive(Clone)]
struct Watched {
    mod_id: String,
    owner_id: i64,
    /// `https://github.com/<owner>/<name>`, as the page keeps it.
    repository: String,
    repository_id: Option<i64>,
    repository_etag: Option<String>,
    etag: Option<String>,
    readme_etag: Option<String>,
    dealt: Vec<i64>,
    /// The owner wants to see every change of this author first: no texts of his are shown ([`hold_texts`]).
    always_check: bool,
}

impl Watched {
    /// Noted as looked at before anything is: a repository that brings the server down does not do so at
    /// each start. `None`: no live page names it any more, and nothing is written.
    fn begin(db: &Db, mod_id: &str, repository: &str, now: i64) -> Result<Option<Self>, ApiError> {
        let mut conn = db.conn();
        let tx = conn.transaction().map_err(db_err)?;
        let owner: Option<(i64, bool)> = tx
            .query_row(
                "SELECT u.id, u.always_check FROM mod_pages p JOIN mods m ON m.id = p.mod_id JOIN users u ON u.id = m.owner_id
                 WHERE p.mod_id = ?1 AND p.state = 'live' AND json_extract(p.live_json, '$.repository') = ?2",
                params![mod_id, repository],
                |r| Ok((r.get(0)?, r.get(1)?)),
            )
            .optional()
            .map_err(db_err)?;
        let Some((owner_id, always_check)) = owner else { return Ok(None) };
        let watched = tx
            .query_row(
                "INSERT INTO repositories (mod_id, repository, checked_at) VALUES (?1, ?2, ?3)
                 ON CONFLICT(mod_id) DO UPDATE SET checked_at = excluded.checked_at
                 RETURNING repository_id, repository_etag, etag, readme_etag, dealt",
                params![mod_id, repository, now],
                |r| {
                    Ok(Self {
                        mod_id: mod_id.to_string(),
                        owner_id,
                        repository: repository.to_string(),
                        repository_id: r.get(0)?,
                        repository_etag: r.get(1)?,
                        etag: r.get(2)?,
                        readme_etag: r.get(3)?,
                        dealt: serde_json::from_str(&r.get::<_, String>(4)?).unwrap_or_default(),
                        always_check,
                    })
                },
            )
            .map_err(db_err)?;
        tx.commit().map_err(db_err)?;
        Ok(Some(watched))
    }

    /// Writes `set` with `value` as ?3.
    fn note(&self, db: &Db, set: &str, value: impl rusqlite::ToSql) -> Result<(), ApiError> {
        let sql = format!("UPDATE repositories SET {set} WHERE mod_id = ?1 AND repository = ?2");
        db.conn().execute(&sql, params![self.mod_id, self.repository, value]).map_err(db_err)?;
        Ok(())
    }

    /// Writes a text the page shows, unless the owner has put the author on "always check" since the look began.
    /// One that differs makes it another page, which can be reported anew.
    fn show(&self, db: &Db, column: &str, text: Option<String>, now: i64) -> Result<(), ApiError> {
        let sql = format!(
            "UPDATE repositories SET {column} = ?3 WHERE mod_id = ?1 AND repository = ?2 AND {column} IS NOT ?3
               AND EXISTS (SELECT 1 FROM mods m JOIN users u ON u.id = m.owner_id WHERE m.id = ?1 AND u.always_check = 0)"
        );
        let conn = db.conn();
        if conn.execute(&sql, params![self.mod_id, self.repository, text]).map_err(db_err)? > 0 {
            conn.execute("UPDATE mod_pages SET updated_at = ?2 WHERE mod_id = ?1", params![self.mod_id, now])
                .map_err(db_err)?;
        }
        Ok(())
    }

    /// `<owner>/<name>`
    fn path(&self) -> &str {
        self.repository.strip_prefix("https://github.com/").unwrap_or_default()
    }
}

/// A release as the page shows it, with GitHub's names.
#[derive(Debug, Serialize, Deserialize)]
pub struct Release {
    tag_name: String,
    name: String,
    body: String,
    published_at: Option<String>,
    html_url: String,
    prerelease: bool,
}

#[derive(Deserialize)]
struct GitHubRelease {
    id: i64,
    tag_name: String,
    name: Option<String>,
    body: Option<String>,
    published_at: Option<String>,
    html_url: String,
    draft: bool,
    prerelease: bool,
    #[serde(default)]
    assets: Vec<Asset>,
}

#[derive(Deserialize)]
struct Asset {
    id: i64,
    name: String,
    size: u64,
    state: String,
}

impl GitHubRelease {
    fn is_full(&self) -> bool {
        !self.draft && !self.prerelease
    }

    fn shown(&self) -> Release {
        let name = self.name.as_deref().filter(|name| !name.trim().is_empty()).unwrap_or(&self.tag_name);
        Release {
            tag_name: self.tag_name.clone(),
            name: name.to_string(),
            body: cut(self.body.as_deref().unwrap_or_default(), MAX_NOTES),
            published_at: self.published_at.clone(),
            html_url: self.html_url.clone(),
            prerelease: self.prerelease,
        }
    }

    /// The mod's package, once it is all there: the file named after it. Any other counts only in a repository
    /// of one mod; `ids` are all it names.
    fn package(&self, mod_id: &str, ids: &[String]) -> Option<&Asset> {
        let mut packages = self.assets.iter().filter(|a| a.state == "uploaded" && a.name.ends_with(".gtmod"));
        let first = packages.clone().next().filter(|_| ids.len() == 1);
        // `car-2-1.0.0.gtmod` is the mod `car-2`'s, where there is one.
        let others = |file: &str| ids.iter().any(|id| id.len() > mod_id.len() && is_named(file, id));
        packages.find(|a| is_named(&a.name, mod_id) && !others(&a.name)).or(first)
    }
}

/// `<id>.gtmod` or `<id>-<version>.gtmod`
fn is_named(file: &str, mod_id: &str) -> bool {
    file.strip_prefix(mod_id).is_some_and(|rest| {
        rest == ".gtmod" || rest.strip_prefix('-').is_some_and(|rest| rest.starts_with(|c: char| c.is_ascii_digit()))
    })
}

/// At most `most` bytes of `text`, no letter cut in two.
fn cut(text: &str, most: usize) -> String {
    let end = (0..=most.min(text.len())).rev().find(|at| text.is_char_boundary(*at)).unwrap_or(0);
    text[..end].to_string()
}

#[derive(Deserialize)]
struct Repository {
    id: i64,
}

/// The text and its ETag; no text when there is no README.
type Readme = (Option<String>, Option<String>);

/// What a repository says now. `None`: as before.
struct Found {
    repository_id: i64,
    repository_etag: Option<String>,
    /// The mods the repository says it holds.
    ids: Vec<String>,
    readme: Option<Readme>,
    releases: Option<(Vec<GitHubRelease>, Option<String>)>,
}

/// One look: the proof, the texts, and the newest release that is not dealt with yet.
async fn look(state: &Arc<AppState>, watched: &Watched) -> Result<(), Trouble> {
    let (st, w) = (Arc::clone(state), watched.clone());
    let found = tokio::task::spawn_blocking(move || read_repository(&st, &w)).await.map_err(|_| Trouble::Unavailable)??;
    watched.note(&state.db, "repository_id = ?3", found.repository_id)?;
    watched.note(&state.db, "repository_etag = ?3", found.repository_etag)?;
    if let Some((readme, etag)) = found.readme {
        watched.show(&state.db, "readme", readme, state.now())?;
        watched.note(&state.db, "readme_etag = ?3", etag)?;
    }
    if let Some((releases, etag)) = found.releases {
        if !watched.always_check {
            let shown: Vec<Release> =
                releases.iter().filter(|r| !r.draft).take(MAX_RELEASES).map(GitHubRelease::shown).collect();
            let json = serde_json::to_string(&shown).map_err(|_| Trouble::Unavailable)?;
            watched.show(&state.db, "releases_json", Some(json), state.now())?;
        }
        // Of those not dealt with the newest, and of one second the first: `max_by_key` gives the last.
        let new = releases
            .iter()
            .rev()
            .filter(|r| r.is_full() && !watched.dealt.contains(&r.id))
            .filter_map(|r| Some((r, r.package(&watched.mod_id, &found.ids)?)))
            .max_by_key(|(r, _)| &r.published_at);
        if let Some((release, asset)) = new {
            let refused = match take(state, watched, asset).await {
                Ok(()) => None,
                Err(NotTaken::Refused(why)) => Some(about("release_refused", release, &why)),
                Err(NotTaken::Waits(why)) => return Err(Trouble::Waits(about("release_waits", release, &why))),
                Err(NotTaken::Trouble(trouble)) => return Err(trouble),
            };
            watched.note(&state.db, "refused = ?3", refused)?;
            // Older ones are over. A draft or pre-release is not: made a full one, it may keep its day.
            let over = |r: &&GitHubRelease| r.is_full() && r.published_at <= release.published_at;
            let dealt: Vec<i64> =
                releases.iter().filter(|r| over(r) || watched.dealt.contains(&r.id)).map(|r| r.id).collect();
            watched.note(&state.db, "dealt = ?3", serde_json::to_string(&dealt).map_err(|_| Trouble::Unavailable)?)?;
        }
        // Only now: a list that is as before is not read again. One whose notes were not shown is.
        watched.note(&state.db, "etag = ?3", etag.filter(|_| !watched.always_check))?;
    }
    watched.note(&state.db, "last_error = ?3", None::<String>)?;
    Ok(())
}

fn about(word: &str, release: &GitHubRelease, why: &str) -> String {
    gtcore::shortened(format!("{word}: {}: {why}", release.tag_name))
}

fn read_repository(state: &AppState, watched: &Watched) -> Result<Found, Trouble> {
    let config = &state.config;
    let until = Instant::now() + Duration::from_secs(config.github_wait_secs);
    let (api, raw, path) = (&config.github_api_url, &config.github_raw_url, watched.path());

    let known = watched.repository_etag.as_deref();
    let itself = get(state, &format!("{api}/repos/{path}"), "application/vnd.github+json", known, until)?;
    let (repository_id, repository_etag) = match (itself.status(), watched.repository_id) {
        (StatusCode::NOT_MODIFIED, Some(id)) => (id, watched.repository_etag.clone()),
        _ => {
            let (json, etag) = body_of(itself, MAX_LIST)?.ok_or(Trouble::NotProven)?;
            let repository: Repository = serde_json::from_slice(&json).map_err(|_| Trouble::Unavailable)?;
            (repository.id, etag)
        }
    };
    if watched.repository_id.is_some_and(|id| id != repository_id) {
        return Err(Trouble::Moved);
    }

    let proof = get(state, &format!("{raw}/{path}/HEAD/gtbeyond.txt"), "text/plain", None, until)?;
    let (text, _) = body_of(proof, MAX_PROOF)?.ok_or(Trouble::NotProven)?;
    let text = String::from_utf8_lossy(&text);
    let mut ids: Vec<String> =
        text.lines().map(str::trim).filter(|line| is_valid_mod_id(line)).map(str::to_string).collect();
    ids.sort_unstable();
    ids.dedup();
    if !ids.contains(&watched.mod_id) {
        return Err(Trouble::NotProven);
    }

    let readme = if watched.always_check { None } else { read_readme(state, watched, until)? };

    let list = format!("{api}/repos/{path}/releases?per_page={ASKED_RELEASES}");
    let releases = get(state, &list, "application/vnd.github+json", watched.etag.as_deref(), until)?;
    let releases = match releases.status() {
        StatusCode::NOT_MODIFIED => None,
        _ => {
            let (json, etag) = body_of(releases, MAX_LIST)?.ok_or(Trouble::Unavailable)?;
            Some((serde_json::from_slice(&json).map_err(|_| Trouble::Unavailable)?, etag))
        }
    };
    Ok(Found { repository_id, repository_etag, ids, readme, releases })
}

/// The README and its ETag; `None` when it is as before.
fn read_readme(state: &AppState, watched: &Watched, until: Instant) -> Result<Option<Readme>, Trouble> {
    let url = format!("{}/repos/{}/readme", state.config.github_api_url, watched.path());
    let answer = get(state, &url, "application/vnd.github.raw+json", watched.readme_etag.as_deref(), until)?;
    if answer.status() == StatusCode::NOT_MODIFIED {
        return Ok(None);
    }
    // A few bytes more, so that a letter cut off by reading stands behind the cut.
    Ok(Some(match body_of(answer, MAX_README as u64 + 4)? {
        Some((text, etag)) => (Some(cut(&String::from_utf8_lossy(&text), MAX_README)), etag),
        None => (None, None),
    }))
}

type Answer = ureq::http::Response<ureq::Body>;

/// Bytes and their ETag.
type Tagged = (Vec<u8>, Option<String>);

/// The first `most` bytes; `None` when there is no such thing.
fn body_of(answer: Answer, most: u64) -> Result<Option<Tagged>, Trouble> {
    if answer.status() == StatusCode::NOT_FOUND {
        return Ok(None);
    }
    let etag = answer.headers().get(header::ETAG).and_then(|v| v.to_str().ok()).map(str::to_string);
    let mut bytes = Vec::new();
    answer.into_body().into_reader().take(most).read_to_end(&mut bytes).map_err(|_| Trouble::Unavailable)?;
    Ok(Some((bytes, etag)))
}

/// An answer that is there, as before (304) or missing (404). A redirect means that the repository moved: its
/// old name may be somebody else's tomorrow.
fn get(state: &AppState, url: &str, accept: &str, etag: Option<&str>, until: Instant) -> Result<Answer, Trouble> {
    let left = until.saturating_duration_since(Instant::now());
    if left.is_zero() {
        return Err(Trouble::Unavailable);
    }
    let mut request = state.http.get(url).config().http_status_as_error(false).timeout_global(Some(left)).build();
    if let Some(etag) = etag {
        request = request.header(header::IF_NONE_MATCH, etag);
    }
    let answer = send(state, request, url, accept)?;
    if answer.status().is_redirection() && answer.status() != StatusCode::NOT_MODIFIED {
        return Err(Trouble::Moved);
    }
    Ok(answer)
}

type Request = ureq::RequestBuilder<ureq::typestate::WithoutBody>;

/// Who asks is told to the API and nowhere else: the token, or the app people sign in with. Either raises the
/// limit from 60 requests an hour to 5000.
fn send(state: &AppState, mut request: Request, url: &str, accept: &str) -> Result<Answer, Trouble> {
    let config = &state.config;
    let to_api = url.strip_prefix(&config.github_api_url).is_some_and(|rest| rest.starts_with('/'));
    if to_api {
        let who = match &config.github_token {
            Some(token) => format!("Bearer {token}"),
            None => {
                let app = format!("{}:{}", config.github_client_id, config.github_client_secret);
                format!("Basic {}", BASE64_STANDARD.encode(app))
            }
        };
        request = request.header(header::AUTHORIZATION, who);
    }
    let answer = request
        .header(header::USER_AGENT, "gt-repo-server")
        .header(header::ACCEPT, accept)
        .call()
        .map_err(|_| Trouble::Unavailable)?;
    let status = answer.status();
    // Two kinds of limits: requests an hour, and too many at once.
    let used_up = answer.headers().get("x-ratelimit-remaining").is_some_and(|left| left == "0")
        || answer.headers().contains_key(header::RETRY_AFTER);
    match status {
        StatusCode::OK | StatusCode::NOT_FOUND => Ok(answer),
        _ if status.is_redirection() => Ok(answer),
        StatusCode::TOO_MANY_REQUESTS => Err(Trouble::Limited),
        StatusCode::FORBIDDEN if used_up => Err(Trouble::Limited),
        _ => Err(Trouble::Unavailable),
    }
}

enum NotTaken {
    Trouble(Trouble),
    /// For want of room, which there may be at the next look.
    Waits(String),
    /// For what it is: this release is not tried again.
    Refused(String),
}

impl From<ApiError> for NotTaken {
    fn from(e: ApiError) -> Self {
        // A scan that takes too long would take as long the next time.
        let later = e.status.is_server_error()
            || e.status == StatusCode::TOO_MANY_REQUESTS
            || (e.status == StatusCode::REQUEST_TIMEOUT && e.code != "scan_timeout");
        match e.code.as_str() {
            "quota_pending" | "quota_bytes" | "newcomers_full" | "server_full" | "rate_limited" => {
                NotTaken::Waits(e.message)
            }
            _ if later => NotTaken::Trouble(e.into()),
            _ => NotTaken::Refused(e.message),
        }
    }
}

/// Send the package in for its author, by the rules of an upload; it waits for the owner whatever it holds.
async fn take(state: &Arc<AppState>, watched: &Watched, asset: &Asset) -> Result<(), NotTaken> {
    if state.db.find_user_by_id(watched.owner_id)?.is_none_or(|author| author.github.is_none()) {
        return Err(NotTaken::Trouble(Trouble::NotLinked));
    }
    let most = state.config.max_upload_bytes as u64;
    if asset.size > most {
        return Err(ApiError::too_large("the package exceeds the upload size limit").into());
    }
    state.db.check_quota(watched.owner_id, asset.size, state.quota_beside(watched.owner_id))?;
    count_upload(state, watched.owner_id)?;
    let turn = take_turn_and_room(state, watched.owner_id, asset.size)?;
    let (staged, file) = state.storage.stage().map_err(ApiError::internal)?;
    let trouble = Arc::new(OnceLock::new());
    let body = download(state, watched, asset, Arc::clone(&trouble));
    let mut hash = Sha256::new();
    // It has to come as steadily as an upload.
    if let Err(e) = read_body(state, body, file, most, |chunk| hash.update(chunk)).await {
        return Err(trouble.get().map_or_else(|| e.into(), |trouble| NotTaken::Trouble(trouble.clone())));
    }
    let sha256: String = hash.finalize().iter().map(|b| format!("{b:02x}")).collect();
    let upload = queue(state, watched.owner_id, staged, sha256.clone(), turn).await?;
    match accept(state, upload, Some(watched.mod_id.clone()), Some(watched.repository.clone())).await {
        Ok(Ok(_)) => Ok(()),
        Ok(Err(report)) => Err(NotTaken::Refused(match report.violations.first() {
            Some(first) => format!("{}: {}", first.path, first.message),
            None => "the package failed the scan".to_string(),
        })),
        // The author sent this very package by hand, or the server stopped before it noted the release.
        Err(e) if matches!(e.code.as_str(), "version_exists" | "version_not_higher")
            && has_package(&state.db, &watched.mod_id, &sha256)? => Ok(()),
        Err(e) => Err(e.into()),
    }
}

fn has_package(db: &Db, mod_id: &str, sha256: &str) -> Result<bool, ApiError> {
    db.conn()
        .query_row(
            "SELECT EXISTS (SELECT 1 FROM mod_versions WHERE mod_id = ?1 AND sha256 = ?2)",
            params![mod_id, sha256],
            |r| r.get(0),
        )
        .map_err(db_err)
}

/// The file as a body that is read while it arrives. What went wrong on GitHub's side is left in `trouble`.
fn download(state: &Arc<AppState>, watched: &Watched, asset: &Asset, trouble: Arc<OnceLock<Trouble>>) -> Body {
    let url = format!("{}/repos/{}/releases/assets/{}", state.config.github_api_url, watched.path(), asset.id);
    let (chunks, arriving) = mpsc::channel::<std::io::Result<Bytes>>(4);
    let state = Arc::clone(state);
    // Ends with the reader: a chunk nobody takes is its last.
    tokio::task::spawn_blocking(move || {
        if let Err(why) = send_file(&state, &url, &chunks) {
            let _ = trouble.set(why);
            let _ = chunks.blocking_send(Err(std::io::Error::other("GitHub")));
        }
    });
    Body::from_stream(futures_util::stream::unfold(arriving, |mut arriving| async {
        arriving.recv().await.map(|chunk| (chunk, arriving))
    }))
}

fn send_file(state: &AppState, url: &str, chunks: &mpsc::Sender<std::io::Result<Bytes>>) -> Result<(), Trouble> {
    let wait = Some(Duration::from_secs(state.config.github_wait_secs));
    let ask = |url: &str| {
        let request = state.http.get(url).config().http_status_as_error(false);
        let request = request.timeout_global(Some(MAX_DOWNLOAD)).timeout_connect(wait).timeout_recv_response(wait);
        send(state, request.timeout_per_read(wait).build(), url, "application/octet-stream")
    };
    let mut answer = ask(url)?;
    // GitHub sends on to where its files are, once, and nowhere else.
    if answer.status().is_redirection() {
        let to = answer.headers().get(header::LOCATION).and_then(|v| v.to_str().ok()).unwrap_or_default();
        if !is_download_address(&state.config.github_download_urls, to) {
            eprintln!("repo-server: GitHub sends a download to an address that is not on the list");
            return Err(Trouble::Elsewhere);
        }
        answer = ask(to)?;
    }
    if answer.status() != StatusCode::OK {
        return Err(Trouble::Unavailable);
    }
    let mut file = answer.into_body().into_reader();
    loop {
        let mut chunk = vec![0; 64 * 1024];
        let read = file.read(&mut chunk).map_err(|_| Trouble::Unavailable)?;
        chunk.truncate(read);
        if read == 0 || chunks.blocking_send(Ok(chunk.into())).is_err() {
            return Ok(());
        }
    }
}

fn is_download_address(bases: &[String], url: &str) -> bool {
    let path = url.split(['?', '#']).next().unwrap_or_default();
    !path.split('/').any(|part| part == "..")
        && bases.iter().any(|base| url.strip_prefix(base.as_str()).is_some_and(|rest| rest.starts_with('/')))
}

/// The author of `mod_id` is put on "always check": what his repositories say leaves all his pages. Or he is
/// trusted again: the next look, at once, reads all of it anew.
pub fn hold_texts(conn: &Connection, mod_id: &str, hold: bool) -> Result<(), ApiError> {
    let set = if hold { "readme = NULL, releases_json = NULL" } else { "checked_at = 0" };
    let sql = format!(
        "UPDATE repositories SET {set}, readme_etag = NULL, etag = NULL WHERE mod_id IN
             (SELECT id FROM mods WHERE owner_id = (SELECT owner_id FROM mods WHERE id = ?1))"
    );
    conn.execute(&sql, [mod_id]).map_err(db_err)?;
    Ok(())
}

/// Forgets a repository the live page does not name, its number too: named again, it starts from nothing. Only so
/// an author who made his repository anew gets it accepted; sending the page unchanged says nothing.
pub fn forget_unnamed(conn: &Connection, mod_id: &str) -> Result<(), ApiError> {
    conn.execute(
        "DELETE FROM repositories WHERE mod_id = ?1 AND NOT EXISTS
             (SELECT 1 FROM mod_pages p WHERE p.mod_id = ?1 AND json_extract(p.live_json, '$.repository') = repository)",
        [mod_id],
    )
    .map_err(db_err)?;
    Ok(())
}

/// What the page shows of its repository.
#[derive(Debug, Default, Serialize)]
pub struct Texts {
    /// Markdown.
    pub readme: Option<String>,
    pub releases: Vec<Release>,
}

/// The texts of `repository`; none of one the page named before.
pub fn texts(db: &Db, mod_id: &str, repository: Option<&str>) -> Result<Texts, ApiError> {
    let found: Option<(Option<String>, Option<String>)> = db
        .conn()
        .query_row(
            "SELECT readme, releases_json FROM repositories WHERE mod_id = ?1 AND repository = ?2",
            params![mod_id, repository],
            |r| Ok((r.get(0)?, r.get(1)?)),
        )
        .optional()
        .map_err(db_err)?;
    let Some((readme, releases)) = found else { return Ok(Texts::default()) };
    let releases = releases.and_then(|json| serde_json::from_str(&json).ok()).unwrap_or_default();
    Ok(Texts { readme, releases })
}

/// What is wrong with the repository of the mod's live page, for its author: a word, and for a release
/// `release_refused: <tag>: <why>` or `release_waits: <tag>: <why>`.
pub fn error(db: &Db, mod_id: &str) -> Result<Option<String>, ApiError> {
    db.conn()
        .query_row(
            "SELECT COALESCE(r.last_error, r.refused) FROM repositories r JOIN mod_pages p ON p.mod_id = r.mod_id
             WHERE r.mod_id = ?1 AND r.repository = json_extract(p.live_json, '$.repository')",
            [mod_id],
            |r| r.get(0),
        )
        .optional()
        .map(Option::flatten)
        .map_err(db_err)
}
