use std::sync::Arc;
use std::sync::atomic::{AtomicU64, Ordering};

use axum::body::{Body, Bytes};
use axum::extract::rejection::QueryRejection;
use axum::extract::{Path, Query, State};
use axum::http::{header, HeaderMap, HeaderValue, StatusCode};
use axum::response::{IntoResponse, Response};
use axum::Json;
use tokio::io::{AsyncReadExt, AsyncSeekExt};
use serde::{Deserialize, Serialize};

use crate::auth::{authenticate, client_ip, is_admin, AuthUser, ClientIp};
use crate::db::{ModWithRating, RatingSummary, VersionInfo, VersionRow};
use crate::error::ApiError;
use crate::state::AppState;

#[derive(Debug, Serialize)]
pub struct ModSummary {
    pub id: String,
    pub name: String,
    pub author: String,
    /// The GitHub name of the account it belongs to.
    pub publisher: String,
    pub summary: String,
    pub latest_version: String,
    pub status: String,
    #[serde(rename = "unsafe")]
    pub is_unsafe: bool,
    pub enhancement: bool,
    pub permissions: Vec<String>,
    /// What the mod changes, as the server's scan found it (`gtcore::areas`).
    #[serde(skip_serializing_if = "Option::is_none")]
    pub areas: Option<Vec<String>>,
    /// Where the mod says its models and pictures come from.
    #[serde(skip_serializing_if = "Option::is_none")]
    pub source: Option<String>,
    pub ratings: RatingSummary,
    pub created_at: i64,
    pub updated_at: i64,
}

impl From<&ModWithRating> for ModSummary {
    fn from(value: &ModWithRating) -> Self {
        Self {
            id: value.row.id.clone(),
            name: value.row.name.clone(),
            author: value.row.author.clone(),
            publisher: value.publisher.clone(),
            summary: value.row.summary.clone(),
            latest_version: value.row.latest_version.clone(),
            status: value.row.status.clone(),
            is_unsafe: value.row.is_unsafe,
            enhancement: value.row.enhancement,
            permissions: value.row.permissions.clone(),
            areas: value.areas.clone(),
            source: value.source.clone(),
            ratings: value.ratings.clone(),
            created_at: value.row.created_at,
            updated_at: value.row.updated_at,
        }
    }
}

#[derive(Debug, Deserialize)]
pub struct SearchQuery {
    pub q: Option<String>,
    pub page: Option<u32>,
    pub per_page: Option<u32>,
}

#[derive(Debug, Serialize)]
pub struct SearchResponse {
    pub mods: Vec<ModSummary>,
    pub page: u32,
    pub per_page: u32,
    pub total: i64,
}

/// `GET /mods?q=&page=` — search active mods.
pub async fn search_mods(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    query: Result<Query<SearchQuery>, QueryRejection>,
) -> Result<Json<SearchResponse>, ApiError> {
    limit_reads(&state, &connect)?;
    let Query(query) = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid search query"))?;
    let q = query.q.unwrap_or_default();
    if q.len() > 256 {
        return Err(ApiError::bad_request("query_too_long", "search query exceeds 256 characters"));
    }
    let page = query.page.unwrap_or(1);
    if page == 0 {
        return Err(ApiError::bad_request("invalid_page", "page must be >= 1"));
    }
    let per_page = query.per_page.unwrap_or(20).clamp(1, 100);
    let (mods, total) = state.db.search_mods(&q, page, per_page)?;
    Ok(Json(SearchResponse {
        mods: mods.iter().map(ModSummary::from).collect(),
        page,
        per_page,
        total,
    }))
}

#[derive(Debug, Serialize)]
pub struct ModDetailResponse {
    pub mod_data: ModSummary,
    pub versions: Vec<VersionInfo>,
}

/// `GET /mods/{id}` — what players may see: approved and pulled versions of an active mod.
/// A hidden mod's page is visible to the owner of the server. A mod that was taken down stays
/// readable with every version pulled, so that launchers switch it off.
pub async fn get_mod(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    connect: ClientIp,
    headers: HeaderMap,
) -> Result<Response, ApiError> {
    limit_reads(&state, &connect)?;
    let Some(mod_row) = state.db.find_mod_with_rating(&id)? else {
        return Err(ApiError::not_found("mod_not_found", "mod not found"));
    };
    let down = mod_row.row.takedown.is_some();
    if (mod_row.row.status != "active" && !down) || !state.db.has_listed_version(&id)? {
        // Never leak existence/status via a 401/404 oracle: malformed tokens
        // are treated as non-admin and get the same 404 as missing mods.
        let admin_visible = match authenticate(&state, &headers) {
            Ok(Some(user)) if is_admin(&state, &user) => true,
            _ => false,
        };
        if !admin_visible {
            return Err(ApiError::not_found("mod_not_found", "mod not found"));
        }
    }
    let mut versions = state.db.list_versions(&id)?;
    versions.retain(VersionInfo::listed);
    // A reason may be a fooled reviewer's words: only the author reads it, in `/me/mods`.
    versions.iter_mut().for_each(|v| {
        v.review_reason = None;
        v.pulled |= down;
    });
    Ok(no_store(Json(detail(&mod_row, versions))))
}

#[derive(Debug, Serialize)]
pub struct KnownResponse {
    pub known: Vec<gtcore::approval::Known>,
}

/// `GET /mods/{id}/known` — the contents the owner approved and signed, for an update he did not sign itself.
pub async fn known(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    connect: ClientIp,
) -> Result<Response, ApiError> {
    limit_reads(&state, &connect)?;
    require_public_mod(&state, &id)?;
    Ok(no_store(Json(KnownResponse { known: state.db.known_lists(&id)? })))
}

fn limit_reads(state: &AppState, connect: &ClientIp) -> Result<(), ApiError> {
    let key = format!("read:{}", client_ip(connect));
    if !state.limiter.check(&key, state.now(), state.config.rate_window_secs, state.config.read_rate_limit) {
        return Err(ApiError::rate_limited("too many requests"));
    }
    Ok(())
}

fn detail(mod_row: &ModWithRating, versions: Vec<VersionInfo>) -> ModDetailResponse {
    ModDetailResponse {
        mod_data: ModSummary::from(mod_row),
        versions,
    }
}

fn no_store(body: impl IntoResponse) -> Response {
    let mut response = body.into_response();
    response.headers_mut().insert(header::CACHE_CONTROL, HeaderValue::from_static("no-store"));
    response
}

#[derive(Debug, Serialize)]
pub struct MyModsResponse {
    pub mods: Vec<ModDetailResponse>,
}

/// `GET /me/mods` — the signed-in author's mods with every version, whatever its review state.
pub async fn my_mods(State(state): State<Arc<AppState>>, user: AuthUser) -> Result<Response, ApiError> {
    let mut mods = Vec::new();
    for id in state.db.mods_of(user.0.id)? {
        if let Some(mod_row) = state.db.find_mod_with_rating(&id)? {
            let mut versions = state.db.list_versions(&id)?;
            let down = mod_row.row.takedown.is_some();
            versions.iter_mut().for_each(|v| v.pulled |= down);
            mods.push(detail(&mod_row, versions));
        }
    }
    Ok(no_store(Json(MyModsResponse { mods })))
}

/// The mod as players see it: active, with something approved.
pub fn require_public_mod(state: &AppState, id: &str) -> Result<(), ApiError> {
    match state.db.find_mod(id)? {
        Some(row) if row.status == "active" && row.takedown.is_none() && state.db.has_listed_version(id)? => Ok(()),
        _ => Err(ApiError::not_found("mod_not_found", "mod not found")),
    }
}

/// An approved version of a public mod.
pub fn require_public_version(state: &AppState, id: &str, version: &str) -> Result<VersionRow, ApiError> {
    require_public_mod(state, id)?;
    state
        .db
        .find_version(id, version)?
        .filter(|row| row.review_state == "approved")
        .ok_or_else(|| ApiError::not_found("version_not_found", "mod version not found"))
}

fn valid_attachment_component(value: &str) -> bool {
    !value.is_empty()
        && value.len() <= 128
        && value.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'-' | b'.' | b'+'))
        && !value.contains("..")
}

/// The largest `icon.png` kept.
const MAX_ICON_BYTES: u64 = 1024 * 1024;

/// The stored row of a version players may download.
fn downloadable(state: &AppState, id: &str, version: &str) -> Result<VersionRow, ApiError> {
    let row = require_public_version(state, id, version)?;
    if !row.downloadable() || !valid_attachment_component(id) || !valid_attachment_component(version) {
        return Err(ApiError::not_found("version_not_found", "mod version not found"));
    }
    Ok(row)
}

/// A stored file from byte `from` on, as a response body read from disk as the client takes it, and its whole length.
async fn file_body(state: &AppState, relative: &str, from: u64) -> Result<(Body, u64), ApiError> {
    let missing = || ApiError::not_found("package_missing", "package file is missing");
    let (path, len) = state.storage.stored_file(relative).map_err(|_| missing())?;
    let mut file = tokio::fs::File::open(path).await.map_err(|_| missing())?;
    file.seek(std::io::SeekFrom::Start(from)).await.map_err(|_| missing())?;
    let chunks = futures_util::stream::try_unfold(file, |mut file| async move {
        let mut chunk = vec![0; 64 * 1024];
        let read = file.read(&mut chunk).await?;
        chunk.truncate(read);
        Ok::<_, std::io::Error>((read > 0).then(|| (Bytes::from(chunk), file)))
    });
    Ok((Body::from_stream(chunks), len))
}

/// Where a download goes on that broke off: `Range: bytes=<from>-`. Any other range counts as none, and the whole
/// package is the answer.
fn range_start(headers: &HeaderMap) -> u64 {
    let range = headers.get(header::RANGE).and_then(|v| v.to_str().ok());
    range.and_then(|v| v.strip_prefix("bytes=")?.strip_suffix('-')?.parse().ok()).unwrap_or(0)
}

/// A version's package from byte `from` on, whatever its state. The client checks it against the listed SHA-256.
pub async fn package_response(state: &AppState, row: &VersionRow, from: u64) -> Result<Response, ApiError> {
    let (body, len) = file_body(state, &row.package_path, from).await?;
    if len != row.size as u64 {
        return Err(ApiError::internal("stored package failed integrity check"));
    }
    if from >= len {
        let range = [(header::CONTENT_RANGE, format!("bytes */{len}"))];
        return Ok((StatusCode::RANGE_NOT_SATISFIABLE, range).into_response());
    }
    let answer = match from {
        0 => Response::builder().status(StatusCode::OK),
        _ => Response::builder()
            .status(StatusCode::PARTIAL_CONTENT)
            .header(header::CONTENT_RANGE, format!("bytes {from}-{}/{len}", len - 1)),
    };
    answer
        .header(header::CONTENT_TYPE, "application/octet-stream")
        .header(
            header::CONTENT_DISPOSITION,
            format!("attachment; filename=\"{}-{}.gtmod\"", row.mod_id, row.version),
        )
        .header("x-content-sha256", &row.sha256)
        .header(header::X_CONTENT_TYPE_OPTIONS, "nosniff")
        .header(header::CACHE_CONTROL, "no-store")
        .header(header::ACCEPT_RANGES, "bytes")
        .header(header::CONTENT_LENGTH, (len - from).to_string())
        .body(body)
        .map_err(|_| ApiError::internal("could not build download response"))
}

/// The `icon.png` of the package at `package`, unpacked in `quarantine` and removed again.
pub fn package_icon(quarantine: &std::path::Path, package: &std::path::Path) -> Result<Option<Vec<u8>>, ApiError> {
    static NEXT: AtomicU64 = AtomicU64::new(0);
    let dir = quarantine.join(format!("icon-{}-{}", std::process::id(), NEXT.fetch_add(1, Ordering::Relaxed)));
    let unpacked = gtcore::package::unpack_file(package, &dir);
    let icon = dir.join("icon.png");
    let bytes = match std::fs::metadata(&icon) {
        Ok(meta) if meta.is_file() && meta.len() <= MAX_ICON_BYTES => std::fs::read(&icon).ok(),
        _ => None,
    };
    let _ = std::fs::remove_dir_all(&dir);
    unpacked.map_err(|e| ApiError::unprocessable("package_unreadable", format!("cannot unpack: {e}")))?;
    Ok(bytes)
}

/// `GET /mods/{id}/{version}/icon` — the mod's picture, 404 when it has none.
pub async fn icon(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    connect: ClientIp,
) -> Result<Response, ApiError> {
    let now = state.now();
    let ip = client_ip(&connect);
    // Its own count: a page of mods asks for a picture each.
    if !state.limiter.check(
        &format!("icon:{ip}"),
        now,
        state.config.rate_window_secs,
        state.config.download_rate_limit.saturating_mul(10),
    ) {
        return Err(ApiError::rate_limited("picture rate limit exceeded"));
    }
    let row = downloadable(&state, &id, &version)?;
    let relative = format!("{}.png", row.package_path.strip_suffix(".gtmod").unwrap_or(&row.package_path));
    let (body, len) = file_body(&state, &relative, 0)
        .await
        .map_err(|_| ApiError::not_found("icon_not_found", "the mod has no picture"))?;
    Response::builder()
        .status(StatusCode::OK)
        .header(header::CONTENT_TYPE, "image/png")
        .header(header::X_CONTENT_TYPE_OPTIONS, "nosniff")
        .header(header::CONTENT_LENGTH, len.to_string())
        .body(body)
        .map_err(|_| ApiError::internal("could not build the picture response"))
}

/// `GET /mods/{id}/{version}/download` — package bytes plus SHA-256 header.
pub async fn download(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    connect: ClientIp,
    headers: HeaderMap,
) -> Result<Response, ApiError> {
    let now = state.now();
    let ip = client_ip(&connect);
    if !state.limiter.check(
        &format!("download:{ip}"),
        now,
        state.config.rate_window_secs,
        state.config.download_rate_limit,
    ) {
        return Err(ApiError::rate_limited("download rate limit exceeded"));
    }
    package_response(&state, &downloadable(&state, &id, &version)?, range_start(&headers)).await
}

pub async fn health() -> Json<serde_json::Value> {
    Json(serde_json::json!({"status": "ok"}))
}
