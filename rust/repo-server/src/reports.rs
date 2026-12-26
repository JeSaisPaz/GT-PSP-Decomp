use std::sync::Arc;

use axum::extract::{Path, State};
use axum::http::StatusCode;
use axum::response::{IntoResponse, Response};
use axum::Json;
use serde::Deserialize;

use crate::api::require_public_version;
use crate::auth::{client_ip, ClientIp, OptionalUser};
use crate::error::{json_body, ApiError};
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
    let request = json_body(body)?;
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
        None => format!("ip:{}", client_ip(&connect)),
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
    require_public_version(&state, &id, &version)?;
    if state.db.report_exists(&id, &version, &reporter_key, &reason)? {
        return Err(ApiError::conflict("duplicate_report", "report already submitted"));
    }
    let row = state.db.insert_report(&id, &version, &reporter_key, &reason, &details, now)?;
    let mut response = (StatusCode::CREATED, Json(row)).into_response();
    response
        .headers_mut()
        .insert(axum::http::header::CACHE_CONTROL, axum::http::HeaderValue::from_static("no-store"));
    Ok(response)
}
