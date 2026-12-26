use std::sync::Arc;
use std::time::Duration;

use axum::body::Body;
use axum::extract::{FromRequestParts, Path, State};
use axum::http::{header, HeaderMap, HeaderValue, StatusCode};
use axum::response::{IntoResponse, Response};
use axum::Json;
use gtcore::archive::Limits as ArchiveLimits;
use gtcore::manifest::is_valid_mod_id;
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

fn valid_version(version: &str) -> bool {
    !version.is_empty()
        && version.len() <= 64
        && version.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'.' | b'-' | b'+'))
        && !version.contains("..")
}

fn scan_limits(state: &AppState) -> ArchiveLimits {
    ArchiveLimits {
        max_entries: state.config.scan_max_entries,
        max_entry_size: state.config.scan_max_entry_bytes,
        max_total_size: state.config.scan_max_total_bytes,
        ..ArchiveLimits::default()
    }
}

/// The right to upload, taken before a byte of the body is read: a signed-in account that is not
/// banned, within its rate and quota, with nothing else uploading, and a free receiving slot.
pub struct UploadSlot {
    state: Arc<AppState>,
    user_id: i64,
    open: OpenUpload,
    receiving: OwnedSemaphorePermit,
}

/// One upload at a time for each account, until the request ends.
struct OpenUpload {
    state: Arc<AppState>,
    user_id: i64,
}

impl Drop for OpenUpload {
    fn drop(&mut self) {
        self.state.uploading.lock().expect("uploading mutex").remove(&self.user_id);
    }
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
        let config = &state.config;
        let key = format!("upload:{}", user.id);
        if !state.limiter.check(&key, state.now(), config.rate_window_secs, config.upload_rate_limit) {
            return Err(ApiError::rate_limited("too many uploads"));
        }
        let declared = headers
            .get(header::CONTENT_LENGTH)
            .and_then(|v| v.to_str().ok())
            .and_then(|v| v.parse::<u64>().ok());
        if declared.is_some_and(|len| len > config.max_upload_bytes as u64) {
            return Err(ApiError::too_large("upload exceeds the configured size limit"));
        }
        state.db.check_quota(user.id, declared.unwrap_or(0), state.quota())?;
        let busy = |message| ApiError::new(StatusCode::SERVICE_UNAVAILABLE, "scan_busy", message);
        let receiving = state
            .upload_semaphore
            .clone()
            .try_acquire_owned()
            .map_err(|_| busy("too many concurrent uploads"))?;
        if !state.uploading.lock().expect("uploading mutex").insert(user.id) {
            return Err(busy("one upload at a time"));
        }
        let open = OpenUpload { state: Arc::clone(state), user_id: user.id };
        Ok(Self { state: Arc::clone(state), user_id: user.id, open, receiving })
    }
}

/// The body, written to quarantine as it arrives: only a piece of it is ever in memory. It must
/// keep arriving at the minimum rate: each byte buys time. Returns the file and its SHA-256.
async fn read_upload(state: &AppState, body: Body) -> Result<(Staged, String), ApiError> {
    let config = &state.config;
    let too_large = || ApiError::too_large("request body is missing or exceeds the upload size limit");
    let unwritten = |_| ApiError::internal("could not stage upload for scanning");
    let start = Instant::now() + Duration::from_secs(config.upload_grace_secs);
    let mut chunks = body.into_data_stream();
    let (staged, file) = state.storage.stage().map_err(|_| ApiError::internal("could not stage upload for scanning"))?;
    let mut file = tokio::fs::File::from_std(file);
    let (mut len, mut hash) = (0, Sha256::new());
    loop {
        let deadline = start + Duration::from_secs_f64(len as f64 / config.upload_min_rate as f64);
        // A deadline in the past still lets a chunk that is already here through, so check too.
        let next = tokio::time::timeout_at(deadline, chunks.next()).await.ok().filter(|_| Instant::now() <= deadline);
        let Some(next) = next else {
            return Err(ApiError::new(StatusCode::REQUEST_TIMEOUT, "upload_too_slow", "upload arrives too slowly"));
        };
        let Some(chunk) = next else { break };
        let chunk = chunk.map_err(|_| too_large())?;
        len += chunk.len();
        if len > config.max_upload_bytes {
            return Err(too_large());
        }
        hash.update(&chunk);
        file.write_all(&chunk).await.map_err(unwritten)?;
    }
    if len == 0 {
        return Err(ApiError::bad_request("empty_upload", "uploaded package is empty"));
    }
    file.flush().await.map_err(unwritten)?;
    file.sync_all().await.map_err(unwritten)?;
    let sha256 = hash.finalize().iter().map(|b| format!("{b:02x}")).collect();
    Ok((staged, sha256))
}

impl UploadSlot {
    /// Take in the body and wait for a turn at scanning it. The receiving slot is kept until then,
    /// so uploads that wait are as limited in number as those that arrive.
    async fn receive(self, body: Body) -> Result<Received, ApiError> {
        let (staged, sha256) = read_upload(&self.state, body).await?;
        let UploadSlot { state, user_id, receiving, open } = self;
        let wait = Duration::from_secs(state.config.package_wait_secs);
        let permit = tokio::time::timeout(wait, state.package_semaphore.clone().acquire_owned())
            .await
            .map_err(|_| ApiError::new(StatusCode::SERVICE_UNAVAILABLE, "scan_busy", "too many concurrent scans"))?
            .map_err(|_| ApiError::internal("package slots closed"))?;
        drop(receiving);
        Ok(Received { user_id, staged, sha256, permit: Arc::new(permit), _open: open })
    }
}

/// An upload that has arrived and holds its package slot. Whatever works on it owns it, so that a
/// client that goes away can neither leave the file behind nor free the slot too early.
struct Received {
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
    let known = state.known_hashes.clone();
    let limits = scan_limits(state);
    let join = tokio::task::spawn_blocking(move || {
        let _permit = permit;
        gtcore::scan::scan_package_with_limits(&path, &known, &limits)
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

async fn blocking<T: Send + 'static>(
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
        (Some(id), Some(version)) if is_valid_mod_id(id) && valid_version(version) => Ok((id.clone(), version.clone())),
        _ => Err(ApiError::unprocessable("scan_rejected", "invalid mod id or version")),
    }
}

/// `POST /mods` — authenticated owner publishes a new mod package.
pub async fn create_mod(
    State(state): State<Arc<AppState>>,
    slot: UploadSlot,
    body: Body,
) -> Result<Response, ApiError> {
    let now = state.now();
    let upload = slot.receive(body).await?;
    // Scan in quarantine first; only a passing package is ever promoted.
    let report = scan_upload(&state, &upload).await?;
    if !report.ok {
        return Ok(scan_rejection_response(report));
    }
    let (mod_id, version) = scanned_name(&report)?;
    let st = Arc::clone(&state);
    blocking(move || {
        if st.db.find_mod(&mod_id)?.is_some() {
            return Err(ApiError::conflict(
                "mod_exists",
                "mod id already exists; publish new versions via POST /mods/{id}/versions",
            ));
        }
        publish(&st, &upload, &mod_id, &version, |stored| {
            let (path, size) = (&stored.relative_path, stored.size);
            st.db.create_mod(upload.user_id, &report, &upload.sha256, path, size, now, st.quota())
        })?;
        upload_result_response(&st, &mod_id, &version)
    })
    .await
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
    let now = state.now();
    let (st, id, user_id) = (Arc::clone(&state), mod_id.clone(), slot.user_id);
    blocking(move || may_add_version(&st, &id, user_id)).await?;
    let upload = slot.receive(body).await?;
    let report = scan_upload(&state, &upload).await?;
    if !report.ok {
        return Ok(scan_rejection_response(report));
    }
    let (named, version) = scanned_name(&report)?;
    if named != mod_id {
        return Err(ApiError::unprocessable("mod_id_mismatch", "package manifest id does not match URL"));
    }
    let st = Arc::clone(&state);
    blocking(move || {
        may_add_version(&st, &mod_id, upload.user_id)?;
        if st.db.find_version(&mod_id, &version)?.is_some() {
            return Err(ApiError::conflict("version_exists", "version already exists"));
        }
        publish(&st, &upload, &mod_id, &version, |stored| {
            let (path, size) = (&stored.relative_path, stored.size);
            st.db.add_version(&mod_id, upload.user_id, &report, &upload.sha256, path, size, now, st.quota())
        })?;
        upload_result_response(&st, &mod_id, &version)
    })
    .await
}

fn may_add_version(state: &AppState, mod_id: &str, user_id: i64) -> Result<(), ApiError> {
    let row = state.db.find_mod(mod_id)?.ok_or_else(|| ApiError::not_found("mod_not_found", "mod not found"))?;
    if row.owner_id != user_id {
        return Err(ApiError::forbidden("not_owner", "only the mod owner may publish versions"));
    }
    if row.status == "removed" {
        return Err(ApiError::conflict("mod_removed", "mod is removed and cannot receive new versions"));
    }
    Ok(())
}
