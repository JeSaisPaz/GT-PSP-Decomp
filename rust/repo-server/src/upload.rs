use std::collections::hash_map::Entry;
use std::fs::File;
use std::sync::Arc;
use std::sync::atomic::{AtomicU64, Ordering};
use std::time::Duration;

use axum::body::Body;
use axum::extract::{FromRequestParts, Path, State};
use axum::http::{header, HeaderMap, HeaderValue, StatusCode};
use axum::response::{IntoResponse, Response};
use axum::Json;
use gtcore::archive::{Archive, Limits as ArchiveLimits};
use gtcore::job::Job;
use gtcore::manifest::{compare_versions, is_release_version, is_valid_mod_id};
use gtcore::scan::{E_SCAN_LIMIT, ScanReport};
use futures_util::StreamExt;
use serde::Serialize;
use sha2::{Digest, Sha256};
use tokio::io::AsyncWriteExt;
use tokio::sync::OwnedSemaphorePermit;
use tokio::time::Instant;

use crate::api::{no_store, package_icon};
use crate::auth::{AuthUser, require_user};
use crate::db::{ModRow, Quota};
use crate::error::ApiError;
use crate::state::AppState;
use crate::storage::{Part, Staged, StoredPackage};

#[derive(Debug, Serialize)]
pub struct UploadResponse {
    pub mod_id: String,
    pub version: String,
    pub sha256: String,
    pub size: u64,
    pub status: String,
    pub unsafe_flag: bool,
    pub enhancement: bool,
    pub permissions: Vec<String>,
    pub scan_ok: bool,
    pub review_state: String,
    pub review_reason: Option<String>,
}

/// `known`: an account with an approved mod, the only kind whose tracks may take more room than other files.
fn scan_limits(state: &AppState, known: bool) -> ArchiveLimits {
    ArchiveLimits {
        max_entries: state.config.scan_max_entries,
        max_entry_size: state.config.scan_max_entry_bytes,
        max_total_size: state.config.scan_max_total_bytes,
        max_track_total: if known { state.config.max_large_upload_bytes } else { 0 },
        ..ArchiveLimits::default()
    }
}

/// A package larger than one request may be (Cloudflare passes 100 MB) comes in parts, one request each and in
/// order, each saying where it starts and how long the whole is. Without these headers the body is the package.
///
/// With the checksum of the whole besides, the upload goes on where it stopped, for a day, and is checked after its
/// last part is answered: [`upload_state`] tells how far it is and what came of it. A program that does not send it
/// is one from before that, and gets the answer to the whole with the last part.
pub const OFFSET_HEADER: &str = "x-upload-offset";
pub const TOTAL_HEADER: &str = "x-upload-total";
pub const SHA256_HEADER: &str = "x-upload-sha256";

#[derive(Debug, Clone)]
struct PartHead {
    offset: u64,
    total: u64,
    sha256: Option<String>,
}

fn part_of(headers: &HeaderMap) -> Result<Option<PartHead>, ApiError> {
    let number = |name| headers.get(name).map(|v| v.to_str().ok().and_then(|v| v.parse::<u64>().ok()));
    let sha256 = match headers.get(SHA256_HEADER).map(|v| v.to_str().unwrap_or_default()) {
        Some(sha256) if !is_sha256(sha256) => {
            return Err(ApiError::bad_request("invalid_part", "x-upload-sha256 must be 64 hex digits in small letters"));
        }
        sha256 => sha256.map(str::to_string),
    };
    match (number(OFFSET_HEADER), number(TOTAL_HEADER)) {
        (None, None) => Ok(None),
        (Some(Some(offset)), Some(Some(total))) if offset < total => Ok(Some(PartHead { offset, total, sha256 })),
        _ => Err(ApiError::bad_request("invalid_part", "x-upload-offset must be a number below x-upload-total")),
    }
}

fn is_sha256(text: &str) -> bool {
    text.len() == 64 && text.bytes().all(|b| matches!(b, b'0'..=b'9' | b'a'..=b'f'))
}

/// The right to upload, taken before a byte of the body is read: a signed-in account that is not
/// banned, within its rate and quota, with nothing else uploading, and a free receiving slot.
pub struct UploadSlot {
    state: Arc<AppState>,
    user_id: i64,
    /// The file the part goes behind, and how long the whole is with it.
    part: Option<(Part, File)>,
    open: OpenUpload,
    receiving: OwnedSemaphorePermit,
}

/// One upload at a time for each account, until the request ends.
pub(crate) struct OpenUpload {
    state: Arc<AppState>,
    user_id: i64,
}

impl Drop for OpenUpload {
    fn drop(&mut self) {
        self.state.uploading.lock().expect("uploading mutex").remove(&self.user_id);
    }
}

const LATER_PARTS_PER_UPLOAD: usize = 30;

/// One more upload of the account in this hour.
pub(crate) fn count_upload(state: &AppState, user_id: i64) -> Result<(), ApiError> {
    let config = &state.config;
    let key = format!("upload:{user_id}");
    if !state.limiter.check(&key, state.now(), config.rate_window_secs, config.upload_rate_limit) {
        return Err(ApiError::rate_limited("too many uploads"));
    }
    Ok(())
}

/// What whoever sends a file holds: a free receiving slot, and the account's one upload.
pub(crate) fn take_turn(state: &Arc<AppState>, user_id: i64) -> Result<(OpenUpload, OwnedSemaphorePermit), ApiError> {
    take_turn_for(state, user_id, 0)
}

/// [`take_turn`], if there is room for a package of `size` bytes, which is kept for it.
pub(crate) fn take_turn_and_room(
    state: &Arc<AppState>,
    user_id: i64,
    size: u64,
) -> Result<(OpenUpload, OwnedSemaphorePermit), ApiError> {
    let _admission = state.admission.lock().expect("admission mutex");
    state.db.check_quota(user_id, size, state.quota_beside(user_id))?;
    take_turn_for(state, user_id, size)
}

fn take_turn_for(state: &Arc<AppState>, user_id: i64, size: u64) -> Result<(OpenUpload, OwnedSemaphorePermit), ApiError> {
    let busy = |message| ApiError::new(StatusCode::SERVICE_UNAVAILABLE, "scan_busy", message);
    let receiving = state
        .upload_semaphore
        .clone()
        .try_acquire_owned()
        .map_err(|_| busy("too many concurrent uploads"))?;
    match state.uploading.lock().expect("uploading mutex").entry(user_id) {
        Entry::Occupied(_) => return Err(busy("one upload at a time")),
        Entry::Vacant(free) => free.insert(size),
    };
    Ok((OpenUpload { state: Arc::clone(state), user_id }, receiving))
}

impl FromRequestParts<Arc<AppState>> for UploadSlot {
    type Rejection = ApiError;

    fn from_request_parts(
        parts: &mut axum::http::request::Parts,
        state: &Arc<AppState>,
    ) -> impl std::future::Future<Output = Result<Self, Self::Rejection>> + Send {
        let slot = UploadSlot::take(&parts.headers, state);
        async move { slot }
    }
}

impl UploadSlot {
    fn take(headers: &HeaderMap, state: &Arc<AppState>) -> Result<Self, ApiError> {
        let user = require_user(state, headers)?;
        if state.db.is_banned(user.id)? {
            return Err(ApiError::forbidden("banned", "this account may not publish"));
        }
        if user.github.is_none() {
            return Err(ApiError::forbidden("github_needed", "link your GitHub account on the site to publish"));
        }
        let config = &state.config;
        let part = part_of(headers)?;
        // An upload counts once, with its first part. The others, which only go behind it, have a count of their own:
        // an honest one of 5 GiB takes some eighty, and more where the line breaks.
        if part.as_ref().is_none_or(|part| part.offset == 0) {
            count_upload(state, user.id)?;
        } else {
            let most = config.upload_rate_limit.saturating_mul(LATER_PARTS_PER_UPLOAD);
            if !state.limiter.check(&format!("part:{}", user.id), state.now(), config.rate_window_secs, most) {
                return Err(ApiError::rate_limited("too many parts of uploads"));
            }
        }
        let declared = headers
            .get(header::CONTENT_LENGTH)
            .and_then(|v| v.to_str().ok())
            .and_then(|v| v.parse::<u64>().ok());
        let whole = part.as_ref().map(|part| part.total).or(declared);
        if let Some(len) = whole.max(declared).filter(|len| *len > config.max_upload_bytes as u64) {
            // Its check takes longer than a request may, so the program has to know how to ask for its outcome.
            if len > config.max_large_upload_bytes || part.as_ref().is_none_or(|part| part.sha256.is_none()) {
                return Err(ApiError::too_large("upload exceeds the configured size limit"));
            }
            if !state.db.has_approved_mod(user.id)? {
                let most = config.max_upload_bytes >> 20;
                let message = format!("more than {most} MiB takes an account with an approved mod: publish a smaller one first");
                return Err(ApiError::forbidden("large_needs_approved_mod", message));
            }
        }
        let Some(PartHead { offset, total, sha256 }) = part else {
            // Without a length it may be as long as any.
            let size = declared.unwrap_or(config.max_upload_bytes as u64);
            let (open, receiving) = take_turn_and_room(state, user.id, size)?;
            return Ok(Self { state: Arc::clone(state), user_id: user.id, part: None, open, receiving });
        };
        let _admission = state.admission.lock().expect("admission mutex");
        // What the account sent before is replaced or gone on with.
        state.db.check_quota(user.id, total, Quota { written: offset, ..state.quota_of(user.id) })?;
        let (open, receiving) = take_turn_for(state, user.id, 0)?;
        let part = state.storage.open_part(user.id, total, sha256.as_deref(), offset).map_err(unstaged)?;
        let part = part.map_err(|there| {
            ApiError::conflict("upload_offset", format!("{there} bytes of the upload are here; send it from there or from the start"))
        })?;
        // What became of an earlier try is not what becomes of this one. None is being checked: that holds the account's turn.
        state.checks.lock().expect("checks mutex").remove(&user.id);
        Ok(Self { state: Arc::clone(state), user_id: user.id, part: Some(part), open, receiving })
    }
}

fn unstaged<E>(_: E) -> ApiError {
    ApiError::internal("could not stage upload for scanning")
}

/// The body, written behind `file` as it arrives: only a piece of it is ever in memory. It must
/// keep arriving at the minimum rate: each byte buys time. Returns its length, at most `most`.
pub(crate) async fn read_body(state: &AppState, body: Body, file: File, most: u64, seen: impl FnMut(&[u8])) -> Result<u64, ApiError> {
    read_steadily(state, body, file, most, Duration::MAX, seen).await
}

/// [`read_body`], given up once nothing at all has come for `idle`.
async fn read_steadily(
    state: &AppState,
    body: Body,
    file: File,
    most: u64,
    idle: Duration,
    seen: impl FnMut(&[u8]),
) -> Result<u64, ApiError> {
    let mut file = tokio::fs::File::from_std(file);
    let read = read_into(state, body, &mut file, most, idle, seen).await;
    // Whatever became of it: a write still under way could end behind what the next request sends.
    let flushed = file.flush().await;
    let len = read?;
    flushed.map_err(unstaged)?;
    file.sync_all().await.map_err(unstaged)?;
    Ok(len)
}

async fn read_into(
    state: &AppState,
    body: Body,
    file: &mut tokio::fs::File,
    most: u64,
    idle: Duration,
    mut seen: impl FnMut(&[u8]),
) -> Result<u64, ApiError> {
    let config = &state.config;
    let too_large = || ApiError::too_large("request body is missing or exceeds the upload size limit");
    let start = Instant::now() + Duration::from_secs(config.upload_grace_secs);
    let mut chunks = body.into_data_stream();
    let mut len = 0u64;
    loop {
        let deadline = start + Duration::from_secs_f64(len as f64 / config.upload_min_rate as f64);
        let deadline = Instant::now().checked_add(idle).map_or(deadline, |idle| deadline.min(idle));
        // A deadline in the past still lets a chunk that is already here through, so check too.
        let next = tokio::time::timeout_at(deadline, chunks.next()).await.ok().filter(|_| Instant::now() <= deadline);
        let Some(next) = next else {
            return Err(ApiError::new(StatusCode::REQUEST_TIMEOUT, "upload_too_slow", "upload arrives too slowly"));
        };
        let Some(chunk) = next else { break };
        let chunk = chunk.map_err(|_| too_large())?;
        len += chunk.len() as u64;
        if len > most {
            return Err(too_large());
        }
        seen(&chunk);
        file.write_all(&chunk).await.map_err(unstaged)?;
    }
    if len == 0 {
        return Err(ApiError::bad_request("empty_upload", "uploaded package is empty"));
    }
    Ok(len)
}

impl UploadSlot {
    /// Take in the body and wait for a turn at scanning it. The receiving slot is kept until then,
    /// so uploads that wait are as limited in number as those that arrive. For a part whose answer is not that to the
    /// whole package, the answer to it instead. The package goes to the mod `mod_id`, or is a new one.
    async fn receive(self, mod_id: Option<&str>, body: Body) -> Result<Result<Received, Response>, ApiError> {
        let Self { state, user_id, part, open, receiving } = self;
        let accepted = |received: u64| {
            Ok(Err((StatusCode::ACCEPTED, Json(serde_json::json!({ "received": received }))).into_response()))
        };
        let Some((mut part, file)) = part else {
            let (staged, file) = state.storage.stage().map_err(unstaged)?;
            let mut hash = Sha256::new();
            read_body(&state, body, file, state.config.max_upload_bytes as u64, |chunk| hash.update(chunk)).await?;
            let sha256 = hash.finalize().iter().map(|b| format!("{b:02x}")).collect();
            return queue(&state, user_id, staged, sha256, (open, receiving)).await.map(Ok);
        };
        let left = part.total - part.received;
        if part.sha256.is_some() {
            // Not ended with the connection: what has arrived is written whole before the account may go on.
            let mod_id = mod_id.map(str::to_string);
            let received = tokio::spawn(async move {
                let idle = Duration::from_secs(state.config.stall_secs);
                part.received += read_steadily(&state, body, file, left, idle, |_| {}).await?;
                let received = part.received;
                if received == part.total {
                    drop(receiving);
                    check_later(&state, part, mod_id, false, open);
                }
                Ok::<_, ApiError>(received)
            });
            return accepted(received.await.map_err(|_| ApiError::internal("upload task failed"))??);
        }
        match read_body(&state, body, file, left, |_| {}).await {
            Ok(len) => part.received += len,
            Err(e) => {
                state.storage.drop_part(user_id);
                return Err(e);
            }
        }
        if part.received < part.total {
            return accepted(part.received);
        }
        let staged = part.staged(&state.stopping);
        let path = staged.path().to_path_buf();
        let sha256 = blocking(move || gtcore::sha256_file(&path).map_err(unstaged)).await?;
        queue(&state, user_id, staged, sha256, (open, receiving)).await.map(Ok)
    }
}

/// The check of an upload in parts, after its last one was answered.
pub struct Check {
    sha256: String,
    /// Bytes looked at: each is read twice, for the checksum and by the scan.
    done: Arc<AtomicU64>,
    size: u64,
    /// The status and the body a small upload would have been answered with, and when.
    ended: Option<(u16, serde_json::Value, i64)>,
}

impl Check {
    /// Its author does not ask any more.
    pub(crate) fn is_old(&self, now: i64) -> bool {
        self.ended.as_ref().is_some_and(|(.., at)| now.saturating_sub(*at) > 24 * 3600)
    }
}

/// Start the check of an upload whose parts are all here. `again`: a stopped server left it, and whether it was to be
/// a new mod or a version of one is read from the package.
fn check_later(state: &Arc<AppState>, part: Part, mod_id: Option<String>, again: bool, open: OpenUpload) {
    let (user_id, size) = (part.user_id, part.total);
    let Some(sha256) = part.sha256.clone() else { return };
    let done = Arc::new(AtomicU64::new(0));
    let check = Check { sha256: sha256.clone(), done: Arc::clone(&done), size, ended: None };
    state.checks.lock().expect("checks mutex").insert(user_id, check);
    let state = Arc::clone(state);
    tokio::spawn(async move {
        let answer = check_whole(&state, part, sha256, mod_id, again, Arc::clone(&done), open).await;
        let mut checks = state.checks.lock().expect("checks mutex");
        match answer {
            // The next start does it again.
            _ if state.stopping.load(Ordering::Relaxed) => drop(checks.remove(&user_id)),
            answer => {
                // The account may have the next one here already.
                if let Some(check) = checks.get_mut(&user_id).filter(|check| Arc::ptr_eq(&check.done, &done)) {
                    check.ended = Some((answer.0, answer.1, state.now()));
                }
            }
        }
    });
}

async fn check_whole(
    state: &Arc<AppState>,
    part: Part,
    sha256: String,
    mod_id: Option<String>,
    again: bool,
    done: Arc<AtomicU64>,
    open: OpenUpload,
) -> (u16, serde_json::Value) {
    let (user_id, size) = (part.user_id, part.total);
    let staged = part.staged(&state.stopping);
    let checked = async {
        let known = state.db.has_approved_mod(user_id)?;
        // No request waits for this, so neither does it end by itself: what a package may hold bounds it.
        let turns = if size > state.config.max_upload_bytes as u64 { &state.large_semaphore } else { &state.package_semaphore };
        let permit = turns.clone().acquire_owned().await.map_err(|_| ApiError::internal("package slots closed"))?;
        let (path, job) = (staged.path().to_path_buf(), watching(state, &done, 0));
        let found = blocking(move || gtcore::sha256_file_with_job(&path, &job).map_err(unstaged)).await?;
        if found != sha256 {
            return Err(ApiError::unprocessable("upload_damaged", "the package arrived damaged; send it again"));
        }
        let watched = Some((done, size));
        let upload = Received { user_id, known, staged, sha256, permit: Arc::new(permit), watched, again, _open: open };
        accepted(state, accept(state, upload, mod_id, None).await?)
    };
    let response = checked.await.unwrap_or_else(IntoResponse::into_response);
    let status = response.status().as_u16();
    let body = axum::body::to_bytes(response.into_body(), usize::MAX).await.unwrap_or_default();
    (status, serde_json::from_slice(&body).unwrap_or_default())
}

/// Tells `done` how far a check is that has `before` bytes behind it, and ends it when the server stops.
fn watching(state: &AppState, done: &Arc<AtomicU64>, before: u64) -> Job {
    let done = Arc::clone(done);
    Job::with_cancel(Arc::clone(&state.stopping), move |read, _| done.store(before + read, Ordering::Relaxed))
}

/// `GET /me/uploads/{sha256}` — how far the signed-in account's upload of that package is: `receiving` with the bytes
/// that are here, `checking` with those looked at, or `ended` with the answer. 404 when nothing of it is here.
pub async fn upload_state(
    State(state): State<Arc<AppState>>,
    Path(sha256): Path<String>,
    user: AuthUser,
) -> Result<Response, ApiError> {
    let user_id = user.0.id;
    let ended = |status: u16, answer: &serde_json::Value| serde_json::json!({"state": "ended", "status": status, "answer": answer});
    let look = || {
        let checks = state.checks.lock().expect("checks mutex");
        checks.get(&user_id).filter(|check| check.sha256 == sha256).map(|check| match &check.ended {
            Some((status, answer, _)) => ended(*status, answer),
            None => serde_json::json!({
                "state": "checking", "checked": check.done.load(Ordering::Relaxed) / 2, "total": check.size,
            }),
        })
    };
    if let Some(found) = look() {
        return Ok(no_store(Json(found)));
    }
    if let Some(part) = state.storage.part_of(user_id).filter(|part| part.sha256.as_ref() == Some(&sha256)) {
        if part.received == part.total
            && let Ok((open, _)) = take_turn(&state, user_id)
        {
            check_later(&state, part.clone(), None, true, open);
        }
        let receiving = serde_json::json!({"state": "receiving", "received": part.received, "total": part.total});
        return Ok(no_store(Json(look().unwrap_or(receiving))));
    }
    // What was said about it is forgotten after a restart, but not the version it became.
    let Some((mod_id, version)) = state.db.version_of_package(user_id, &sha256)? else {
        return Err(ApiError::not_found("upload_not_found", "nothing of this upload is here"));
    };
    let answer = serde_json::to_value(upload_result(&state, &mod_id, &version)?);
    Ok(no_store(Json(ended(201, &answer.map_err(|_| ApiError::internal("upload result"))?))))
}

/// Wait for a turn at scanning a file that has arrived.
pub(crate) async fn queue(
    state: &AppState,
    user_id: i64,
    staged: Staged,
    sha256: String,
    (open, receiving): (OpenUpload, OwnedSemaphorePermit),
) -> Result<Received, ApiError> {
    let wait = Duration::from_secs(state.config.package_wait_secs);
    let permit = tokio::time::timeout(wait, state.package_semaphore.clone().acquire_owned())
        .await
        .map_err(|_| ApiError::new(StatusCode::SERVICE_UNAVAILABLE, "scan_busy", "too many concurrent scans"))?
        .map_err(|_| ApiError::internal("package slots closed"))?;
    drop(receiving);
    let known = state.db.has_approved_mod(user_id)?;
    Ok(Received { user_id, known, staged, sha256, permit: Arc::new(permit), watched: None, again: false, _open: open })
}

/// An upload that has arrived and holds its package slot. Whatever works on it owns it, so that a
/// client that goes away can neither leave the file behind nor free the slot too early.
pub(crate) struct Received {
    user_id: i64,
    /// The account has an approved mod.
    known: bool,
    staged: Staged,
    sha256: String,
    permit: Arc<OwnedSemaphorePermit>,
    /// For a check nobody's request waits for: who hears how far it is, and the length of the package.
    watched: Option<(Arc<AtomicU64>, u64)>,
    /// Whether it goes to a mod that is there, though nobody said so.
    again: bool,
    _open: OpenUpload,
}

fn scan_rejection_response(report: ScanReport) -> Response {
    let body = serde_json::json!({
        "error": {
            "code": "scan_rejected",
            "message": "package failed the upload security scan"
        },
        "scan": report,
    });
    let mut response = (StatusCode::UNPROCESSABLE_ENTITY, Json(body)).into_response();
    response.headers_mut().insert(header::CACHE_CONTROL, HeaderValue::from_static("no-store"));
    response
}

fn upload_result(state: &AppState, mod_id: &str, version: &str) -> Result<UploadResponse, ApiError> {
    let missing = || ApiError::internal("published version is missing");
    let row = state.db.find_mod(mod_id)?.ok_or_else(missing)?;
    let stored = state.db.find_version(mod_id, version)?.ok_or_else(missing)?;
    let scan = stored.scan().ok_or_else(missing)?;
    Ok(UploadResponse {
        mod_id: row.id,
        version: stored.version,
        sha256: stored.sha256,
        size: stored.size as u64,
        status: row.status,
        unsafe_flag: scan.unsafe_flag,
        enhancement: scan.enhancement,
        permissions: scan.permissions,
        scan_ok: true,
        review_state: stored.review_state,
        review_reason: stored.review_reason,
    })
}

/// Scan in a blocking worker bounded by the scan semaphore and a timeout.
async fn scan_upload(state: &AppState, upload: &Received) -> Result<ScanReport, ApiError> {
    // A scan that times out keeps running, and keeps the slot until it ends.
    let permit = Arc::clone(&upload.permit);
    let path = upload.staged.path().to_path_buf();
    let limits = scan_limits(state, upload.known);
    if let Some((done, size)) = &upload.watched {
        let job = watching(state, done, *size);
        return blocking(move || {
            let _permit = permit;
            gtcore::scan::scan_package_with_job(&path, &limits, &job).map_err(|e| ApiError::internal(e.message))
        })
        .await;
    }
    let join = tokio::task::spawn_blocking(move || {
        let _permit = permit;
        gtcore::scan::scan_package_with_limits(&path, &limits)
    });
    let timeout = Duration::from_secs(state.config.scan_timeout_secs);
    match tokio::time::timeout(timeout, join).await {
        Ok(Ok(Ok(report))) => Ok(report),
        Ok(Ok(Err(_))) => Err(ApiError::internal("upload scan failed to run")),
        Ok(Err(_)) => Err(ApiError::internal("upload scan task failed")),
        Err(_) => {
            Err(ApiError::new(StatusCode::REQUEST_TIMEOUT, "scan_timeout", "upload scan timed out"))
        }
    }
}

pub(crate) async fn blocking<T: Send + 'static>(
    work: impl FnOnce() -> Result<T, ApiError> + Send + 'static,
) -> Result<T, ApiError> {
    tokio::task::spawn_blocking(work).await.map_err(|_| ApiError::internal("upload task failed"))?
}

/// Move a scanned package into storage and enter it with `enter`; its icon is read first, once.
fn publish(
    state: &AppState,
    upload: &Received,
    mod_id: &str,
    version: &str,
    enter: impl FnOnce(&StoredPackage) -> Result<ModRow, ApiError>,
) -> Result<(), ApiError> {
    let icon = package_icon(upload.staged.path())?;
    let stored = state
        .storage
        .promote(upload.staged.path(), mod_id, version)
        .map_err(|_| ApiError::internal("could not store package"))?;
    if let Err(e) = enter(&stored) {
        state.storage.remove_relative(&stored.relative_path);
        return Err(e);
    }
    // It counts as stored from here, no longer as on its way.
    if let Some(reserved) = state.uploading.lock().expect("uploading mutex").get_mut(&upload.user_id) {
        *reserved = 0;
    }
    match icon {
        Some(png) => state
            .storage
            .write_icon(&stored.relative_path, &png)
            .map_err(|_| ApiError::internal("could not store the picture")),
        None => Ok(()),
    }
}

/// The scanned package's mod id and version, fit to name a file.
fn scanned_name(report: &ScanReport) -> Result<(String, String), ApiError> {
    match (&report.mod_id, &report.version) {
        (Some(id), Some(version)) if is_valid_mod_id(id) && is_release_version(version) => Ok((id.clone(), version.clone())),
        _ => Err(ApiError::unprocessable("scan_rejected", "invalid mod id or version")),
    }
}

pub(crate) struct Published {
    mod_id: String,
    version: String,
}

/// Whether the package is one of a mod that may have tracks, and has one.
fn has_a_track(package: &std::path::Path) -> bool {
    let limits = ArchiveLimits::default();
    Archive::open(package, &limits).is_ok_and(|archive| archive.total_limit() > limits.max_total_size)
}

/// Scan an upload in quarantine and enter it, as a new mod or as a version of `mod_id`; the report of a scan it did
/// not pass. One the server took `from` a repository, and nobody sent by hand, never goes live by itself, and has to be
/// higher than what is there.
pub(crate) async fn accept(
    state: &Arc<AppState>,
    upload: Received,
    mod_id: Option<String>,
    from: Option<String>,
) -> Result<Result<Published, ScanReport>, ApiError> {
    let now = state.now();
    // Only a passing package is ever promoted.
    let report = scan_upload(state, &upload).await?;
    if !report.ok {
        // What a new author may not unpack to reads as a file too large, which names no way out.
        let too_much = report.violations.iter().any(|v| v.code == E_SCAN_LIMIT);
        if !upload.known && too_much && has_a_track(upload.staged.path()) {
            let most = state.config.scan_max_total_bytes >> 20;
            let message = format!("more than {most} MiB unpacked takes an account with an approved mod: publish a smaller one first");
            return Err(ApiError::forbidden("large_needs_approved_mod", message));
        }
        return Ok(Err(report));
    }
    let (named, version) = scanned_name(&report)?;
    if mod_id.as_ref().is_some_and(|id| *id != named) {
        return Err(ApiError::unprocessable("mod_id_mismatch", "package manifest id does not match the mod"));
    }
    let st = Arc::clone(state);
    blocking(move || {
        // The package is on the disk already, and its own room is not another's.
        let quota = || Quota { written: u64::MAX, ..st.quota_of(upload.user_id) };
        let mod_id = match mod_id {
            None if upload.again && st.db.find_mod(&named)?.is_some() => Some(named.clone()),
            mod_id => mod_id,
        };
        let Some(mod_id) = mod_id else {
            if st.db.find_mod(&named)?.is_some() {
                return Err(ApiError::conflict(
                    "mod_exists",
                    "mod id already exists; publish new versions via POST /mods/{id}/versions",
                ));
            }
            publish(&st, &upload, &named, &version, |stored| {
                let (path, size) = (&stored.relative_path, stored.size);
                st.db.create_mod(upload.user_id, &report, &upload.sha256, path, size, now, quota)
            })?;
            return Ok(Ok(Published { mod_id: named, version }));
        };
        may_add_version(&st, &mod_id, upload.user_id)?;
        if from.is_some()
            && let Some(newest) = st.db.newest_known(&mod_id)?
            && compare_versions(&version, &newest).is_le()
        {
            let message = format!("version {version} is not higher than {newest}, which the Workshop has");
            return Err(ApiError::conflict("version_not_higher", message));
        }
        if st.db.find_version(&mod_id, &version)?.is_some() {
            return Err(ApiError::conflict("version_exists", "version already exists"));
        }
        publish(&st, &upload, &mod_id, &version, |stored| {
            let (path, size) = (&stored.relative_path, stored.size);
            st.db.add_version(&mod_id, upload.user_id, &report, &upload.sha256, path, size, now, quota, from.as_deref())
        })?;
        Ok(Ok(Published { mod_id, version }))
    })
    .await
}

fn accepted(state: &AppState, result: Result<Published, ScanReport>) -> Result<Response, ApiError> {
    match result {
        Ok(published) => {
            let result = upload_result(state, &published.mod_id, &published.version)?;
            Ok(no_store((StatusCode::CREATED, Json(result))))
        }
        Err(report) => Ok(scan_rejection_response(report)),
    }
}

/// `POST /mods` — authenticated owner publishes a new mod package.
pub async fn create_mod(
    State(state): State<Arc<AppState>>,
    slot: UploadSlot,
    body: Body,
) -> Result<Response, ApiError> {
    let upload = match slot.receive(None, body).await? {
        Ok(upload) => upload,
        Err(more) => return Ok(more),
    };
    accepted(&state, accept(&state, upload, None, None).await?)
}

/// `POST /mods/{id}/versions` — authenticated owner publishes an additional version.
pub async fn add_version(
    State(state): State<Arc<AppState>>,
    Path(mod_id): Path<String>,
    slot: UploadSlot,
    body: Body,
) -> Result<Response, ApiError> {
    if !is_valid_mod_id(&mod_id) {
        return Err(ApiError::bad_request("invalid_mod_id", "invalid mod id"));
    }
    let (st, id, user_id) = (Arc::clone(&state), mod_id.clone(), slot.user_id);
    blocking(move || may_add_version(&st, &id, user_id)).await?;
    let upload = match slot.receive(Some(&mod_id), body).await? {
        Ok(upload) => upload,
        Err(more) => return Ok(more),
    };
    accepted(&state, accept(&state, upload, Some(mod_id), None).await?)
}

fn may_add_version(state: &AppState, mod_id: &str, user_id: i64) -> Result<(), ApiError> {
    let row = state.db.find_mod(mod_id)?.ok_or_else(|| ApiError::not_found("mod_not_found", "mod not found"))?;
    if row.owner_id != user_id {
        return Err(ApiError::forbidden("not_owner", "only the mod owner may publish versions"));
    }
    if row.status == "removed" {
        return Err(ApiError::conflict("mod_removed", "mod is removed and cannot receive new versions"));
    }
    if let Some(reason) = &row.takedown {
        return Err(crate::db::taken_down(reason));
    }
    Ok(())
}
