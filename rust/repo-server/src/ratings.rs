use std::sync::Arc;

use axum::extract::{Path, State};
use axum::Json;
use serde::{Deserialize, Serialize};

use crate::api::require_public_version;
use crate::auth::AuthUser;
use crate::db::RatingSummary;
use crate::error::{json_body, ApiError};
use crate::state::AppState;

#[derive(Debug, Deserialize)]
pub struct RatingRequest {
    pub rating: i64,
}

#[derive(Debug, Serialize)]
pub struct RatingResponse {
    pub mod_id: String,
    pub version: String,
    pub rating: i64,
    pub average: Option<f64>,
    pub count: i64,
}

#[derive(Debug, Serialize)]
pub struct SummaryResponse {
    pub mod_id: String,
    pub version: String,
    pub average: Option<f64>,
    pub count: i64,
}

/// `POST /mods/{id}/{version}/ratings {rating}` — 1-5, one per user/mod/version
/// (submitting again updates the existing rating). Requires auth.
pub async fn submit(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    user: AuthUser,
    body: Result<Json<RatingRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<RatingResponse>, ApiError> {
    let request = json_body(body)?;
    if !(1..=5).contains(&request.rating) {
        return Err(ApiError::bad_request("invalid_rating", "rating must be an integer from 1 to 5"));
    }
    if state.db.is_banned(user.0.id)? {
        return Err(ApiError::forbidden("banned", "this account may not rate"));
    }
    let now = state.now();
    if !state.limiter.check(
        &format!("rating:{}", user.0.id),
        now,
        state.config.rate_window_secs,
        state.config.rating_rate_limit,
    ) {
        return Err(ApiError::rate_limited("rating rate limit exceeded"));
    }
    require_public_version(&state, &id, &version)?;
    let summary: RatingSummary = state.db.upsert_rating(&id, &version, user.0.id, request.rating, now)?;
    Ok(Json(RatingResponse {
        mod_id: id,
        version,
        rating: request.rating,
        average: summary.average,
        count: summary.count,
    }))
}

/// `GET /mods/{id}/{version}/ratings` — public rating summary.
pub async fn summary(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
) -> Result<Json<SummaryResponse>, ApiError> {
    require_public_version(&state, &id, &version)?;
    let summary = state.db.rating_summary(&id, Some(&version))?;
    Ok(Json(SummaryResponse {
        mod_id: id,
        version,
        average: summary.average,
        count: summary.count,
    }))
}
