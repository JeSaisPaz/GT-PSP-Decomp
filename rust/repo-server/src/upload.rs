use std::sync::Arc;
use std::time::Duration;

use axum::body::Body;
use axum::extract::{FromRequestParts, Path, State};
use axum::http::{header, HeaderMap, HeaderValue, StatusCode};
use axum::response::{IntoResponse, Response};
use axum::Json;
use gtcore::archive::Limits as ArchiveLimits;
use gtcore::manifest::{compare_versions, is_release_version, is_valid_mod_id};
use gtcore::scan::ScanReport;
use futures_util::StreamExt;
use serde::Serialize;
use sha2::{Digest, Sha256};
use tokio::io::AsyncWriteExt;
use tokio::sync::OwnedSemaphorePermit;
use tokio::time::Instant;

use crate::api::package_icon;
use crate::auth::require_user;
use crate::db::ModRow;
use crate::error::ApiError;
use crate::state::AppState;
use crate::storage::{Staged, StoredPackage};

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

fn scan_limits(state: &AppState) -> ArchiveLimits {
    ArchiveLimits {
        max_entries: state.config.scan_max_entries,
        max_entry_size: state.config.scan_max_entry_bytes,
        max_total_size: state.config.scan_max_total_bytes,
        ..ArchiveLimits::default()
    }
}

/// A package larger than one request may be (Cloudflare passes 100 MB) comes in parts, one request each and in
/// order, each saying where it starts and how long the whole is. Without these headers the body is the package.
pub const OFFSET_HEADER: &str = "x-upload-offset";
pub const TOTAL_HEADER: &str = "x-upload-total";

#[derive(Debug, Clone, Copy)]
struct Part {
    offset: u64,
    total: u64,
}

fn part_of(headers: &HeaderMap) -> Result<Option<Part>, ApiError> {
    let number = |name| headers.get(name).map(|v| v.to_str().ok().and_then(|v| v.parse::<u64>().ok()));
    match (number(OFFSET_HEADER), number(TOTAL_HEADER)) {
        (None, None) => Ok(None),
        (Some(Some(offset)), Some(Some(total))) if offset < total => Ok(Some(Part { offset, total })),
        _ => Err(ApiError::bad_request("invalid_part", "x-upload-offset must be a number below x-upload-total")),
    }
}

/// The right to upload, taken before a byte of the body is read: a signed-in account that is not
/// banned, within its rate and quota, with nothing else uploading, and a free receiving slot.
pub struct UploadSlot {
    state: Arc<AppState>,
    user_id: i64,
    part: Option<Part>,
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
    let busy = |message| ApiError::new(StatusCode::SERVICE_UNAVAILABLE, "scan_busy", message);
    let receiving = state
        .upload_semaphore
        .clone()
        .try_acquire_owned()
        .map_err(|_| busy("too many concurrent uploads"))?;
    if !state.uploading.lock().expect("uploading mutex").insert(user_id) {
        return Err(busy("one upload at a time"));
    }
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
        // An upload counts once, with its first part; the others only go behind it.
        if part.is_none_or(|part| part.offset == 0) {
            count_upload(state, user.id)?;
        }
        let declared = headers
            .get(header::CONTENT_LENGTH)
            .and_then(|v| v.to_str().ok())
            .and_then(|v| v.parse::<u64>().ok());
        let whole = part.map(|part| part.total).or(declared);
        if whole.max(declared).is_some_and(|len| len > config.max_upload_bytes as u64) {
            return Err(ApiError::too_large("upload exceeds the configured size limit"));
        }
        state.db.check_quota(user.id, whole.unwrap_or(0), state.quota())?;
        let (open, receiving) = take_turn(state, user.id)?;
        Ok(Self { state: Arc::clone(state), user_id: user.id, part, open, receiving })
    }
}

fn unstaged<E>(_: E) -> ApiError {
    ApiError::internal("could not stage upload for scanning")
}

/// The body, written behind `file` as it arrives: only a piece of it is ever in memory. It must
/// keep arriving at the minimum rate: each byte buys time. Returns its length, at most `most`.
pub(crate) async fn read_body(state: &AppState, body: Body, file: std::fs::File, most: u64, mut seen: impl FnMut(&[u8])) -> Result<u64, ApiError> {
    let config = &state.config;
    let too_large = || ApiError::too_large("request body is missing or exceeds the upload size limit");
    let start = Instant::now() + Duration::from_secs(config.upload_grace_secs);
    let mut chunks = body.into_data_stream();
    let mut file = tokio::fs::File::from_std(file);
    let mut len = 0u64;
    loop {
        let deadline = start + Duration::from_secs_f64(len as f64 / config.upload_min_rate as f64);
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
    file.flush().await.map_err(unstaged)?;
    file.sync_all().await.map_err(unstaged)?;
    Ok(len)
}

enum Arrived {
    /// The package in quarantine and its SHA-256.
    All(Staged, String),
    /// So many bytes of an upload in parts are there.
    Some(u64),
}

async fn read_upload(state: &AppState, body: Body, user_id: i64, part: Option<Part>) -> Result<Arrived, ApiError> {
    let limit = state.config.max_upload_bytes as u64;
    let Some(Part { offset, total }) = part else {
        let (staged, file) = state.storage.stage().map_err(unstaged)?;
        let mut hash = Sha256::new();
        read_body(state, body, file, limit, |chunk| hash.update(chunk)).await?;
        let sha256 = hash.finalize().iter().map(|b| format!("{b:02x}")).collect();
        return Ok(Arrived::All(staged, sha256));
    };
    let file = state.storage.part(user_id, offset).map_err(unstaged)?.map_err(|there| {
        ApiError::conflict("upload_offset", format!("{there} bytes of the upload are here; send it from the start"))
    })?;
    let len = match read_body(state, body, file, total - offset, |_| {}).await {
        Ok(len) => offset + len,
        Err(e) => {
            state.storage.drop_part(user_id);
            return Err(e);
        }
    };
    if len < total {
        return Ok(Arrived::Some(len));
    }
    let staged = state.storage.whole(user_id).map_err(unstaged)?;
    let path = staged.path().to_path_buf();
    let sha256 = blocking(move || gtcore::sha256_file(&path).map_err(unstaged)).await?;
    Ok(Arrived::All(staged, sha256))
}

impl UploadSlot {
    /// Take in the body and wait for a turn at scanning it. The receiving slot is kept until then,
    /// so uploads that wait are as limited in number as those that arrive. For a part that is not the last, the
    /// answer to it instead.
    async fn receive(self, body: Body) -> Result<Result<Received, Response>, ApiError> {
        let (staged, sha256) = match read_upload(&self.state, body, self.user_id, self.part).await? {
            Arrived::All(staged, sha256) => (staged, sha256),
            Arrived::Some(there) => {
                let body = Json(serde_json::json!({ "received": there }));
                return Ok(Err((StatusCode::ACCEPTED, body).into_response()));
            }
        };
        queue(&self.state, self.user_id, staged, sha256, (self.open, self.receiving)).await.map(Ok)
    }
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
    Ok(Received { user_id, staged, sha256, permit: Arc::new(permit), _open: open })
}

/// An upload that has arrived and holds its package slot. Whatever works on it owns it, so that a
/// client that goes away can neither leave the file behind nor free the slot too early.
pub(crate) struct Received {
    user_id: i64,
    staged: Staged,
    sha256: String,
    permit: Arc<OwnedSemaphorePermit>,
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

fn upload_result_response(state: &AppState, mod_id: &str, version: &str) -> Result<Response, ApiError> {
    let missing = || ApiError::internal("published version is missing");
    let row = state.db.find_mod(mod_id)?.ok_or_else(missing)?;
    let stored = state.db.find_version(mod_id, version)?.ok_or_else(missing)?;
    let scan = stored.scan().ok_or_else(missing)?;
    let body = UploadResponse {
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
    };
    let mut response = (StatusCode::CREATED, Json(body)).into_response();
    response.headers_mut().insert(header::CACHE_CONTROL, HeaderValue::from_static("no-store"));
    Ok(response)
}

/// Scan in a blocking worker bounded by the scan semaphore and a timeout.
async fn scan_upload(state: &AppState, upload: &Received) -> Result<ScanReport, ApiError> {
    // A scan that times out keeps running, and keeps the slot until it ends.
    let permit = Arc::clone(&upload.permit);
    let path = upload.staged.path().to_path_buf();
    let limits = scan_limits(state);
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
    let icon = package_icon(&state.config.quarantine_dir, upload.staged.path())?;
    let stored = state
        .storage
        .promote(upload.staged.path(), mod_id, version)
        .map_err(|_| ApiError::internal("could not store package"))?;
    if let Err(e) = enter(&stored) {
        state.storage.remove_relative(&stored.relative_path);
        return Err(e);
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
        return Ok(Err(report));
    }
    let (named, version) = scanned_name(&report)?;
    if mod_id.as_ref().is_some_and(|id| *id != named) {
        return Err(ApiError::unprocessable("mod_id_mismatch", "package manifest id does not match the mod"));
    }
    let st = Arc::clone(state);
    blocking(move || {
        let Some(mod_id) = mod_id else {
            if st.db.find_mod(&named)?.is_some() {
                return Err(ApiError::conflict(
                    "mod_exists",
                    "mod id already exists; publish new versions via POST /mods/{id}/versions",
                ));
            }
            publish(&st, &upload, &named, &version, |stored| {
                let (path, size) = (&stored.relative_path, stored.size);
                st.db.create_mod(upload.user_id, &report, &upload.sha256, path, size, now, st.quota())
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
            st.db.add_version(&mod_id, upload.user_id, &report, &upload.sha256, path, size, now, st.quota(), from.as_deref())
        })?;
        Ok(Ok(Published { mod_id, version }))
    })
    .await
}

fn accepted(state: &AppState, result: Result<Published, ScanReport>) -> Result<Response, ApiError> {
    match result {
        Ok(published) => upload_result_response(state, &published.mod_id, &published.version),
        Err(report) => Ok(scan_rejection_response(report)),
    }
}

/// `POST /mods` — authenticated owner publishes a new mod package.
pub async fn create_mod(
    State(state): State<Arc<AppState>>,
    slot: UploadSlot,
    body: Body,
) -> Result<Response, ApiError> {
    let upload = match slot.receive(body).await? {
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
    let upload = match slot.receive(body).await? {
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
