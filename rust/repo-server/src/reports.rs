use std::sync::Arc;

use axum::extract::{Path, State};
use axum::http::StatusCode;
use axum::response::Response;
use axum::Json;
use serde::Deserialize;

use crate::api::{no_store, require_public_mod, require_public_version};
use crate::auth::{client_ip, ClientIp, OptionalUser};
use crate::db::ReportRow;
use crate::error::{json_body, ApiError};
use crate::pages::live_page;
use crate::state::AppState;

#[derive(Debug, Deserialize)]
pub struct ReportRequest {
    pub reason: String,
    #[serde(default)]
    pub details: String,
}

/// `POST /mods/{id}/{version}/report {reason, details}` — deduped per
/// session/IP and rate-limited; active mod/version required.
pub async fn submit(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    connect: ClientIp,
    user: OptionalUser,
    body: Result<Json<ReportRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Response, ApiError> {
    let row = enter(&state, &id, &connect, user, json_body(body)?, || {
        require_public_version(&state, &id, &version)?;
        Ok(version.clone())
    })?;
    Ok(no_store((StatusCode::CREATED, Json(row))))
}

/// What the site offers to choose from.
const PAGE_REASONS: [&str; 4] = ["spam", "offensive", "stolen", "other"];

/// `POST /mods/{id}/page/report {reason, details}` — the same about the mod's page. Its version is
/// `page@<time of its last change>`, so that a changed page can be reported again.
pub async fn submit_page(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    connect: ClientIp,
    user: OptionalUser,
    body: Result<Json<ReportRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Response, ApiError> {
    let request = listed_reason(json_body(body)?)?;
    enter(&state, &id, &connect, user, request, || {
        require_public_mod(&state, &id)?;
        Ok(format!("page@{}", live_page(&state.db, &id)?.1))
    })?;
    Ok(no_store(StatusCode::NO_CONTENT))
}

/// A report of a page or a post gives one of the reasons above.
pub(crate) fn listed_reason(request: ReportRequest) -> Result<ReportRequest, ApiError> {
    if !PAGE_REASONS.contains(&request.reason.as_str()) {
        return Err(ApiError::bad_request("invalid_reason", "the reason is spam, offensive, stolen or other"));
    }
    if request.details.chars().count() > 500 {
        return Err(ApiError::bad_request("details_too_long", "details exceeds 500 characters"));
    }
    Ok(request)
}

/// `version` names what is reported, or refuses.
pub(crate) fn enter(
    state: &AppState,
    id: &str,
    connect: &ClientIp,
    user: OptionalUser,
    request: ReportRequest,
    version: impl FnOnce() -> Result<String, ApiError>,
) -> Result<ReportRow, ApiError> {
    let reason = request.reason.trim().to_string();
    if reason.is_empty()
        || reason.len() > 64
        || !reason.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'-' | b'.'))
    {
        return Err(ApiError::bad_request("invalid_reason", "reason must be 1-64 chars of [A-Za-z0-9._-]"));
    }
    let details = request.details.trim().to_string();
    if details.len() > 2000 {
        return Err(ApiError::bad_request("details_too_long", "details exceeds 2000 characters"));
    }
    let reporter_key = match user.0 {
        Some(user) => format!("user:{}", user.id),
        None => format!("ip:{}", client_ip(connect)),
    };
    let now = state.now();
    // Rate limit at entry, before any mod/version/dedupe lookup: duplicate or
    // missing-mod reports still consume quota and cannot bypass the limiter.
    if !state.limiter.check(
        &format!("report:{reporter_key}"),
        now,
        state.config.rate_window_secs,
        state.config.report_rate_limit,
    ) {
        return Err(ApiError::rate_limited("report rate limit exceeded"));
    }
    let version = version()?;
    if state.db.report_exists(id, &version, &reporter_key, &reason)? {
        return Err(ApiError::conflict("duplicate_report", "report already submitted"));
    }
    state.db.insert_report(id, &version, &reporter_key, &reason, &details, now)
}
