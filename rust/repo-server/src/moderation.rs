use std::sync::Arc;

use axum::extract::rejection::QueryRejection;
use axum::extract::{Path, Query, State};
use axum::response::{IntoResponse, Response};
use axum::Json;
use gtcore::approval::{Known, approval_text, known_text};
use serde::{Deserialize, Serialize};

use crate::api::package_response;
use crate::auth::{AdminUser, Moderator};
use crate::db::{AuditRow, ReportRow, VersionRow};
use crate::error::{json_body, ApiError};
use crate::state::AppState;

#[derive(Debug, Deserialize)]
pub struct StatusRequest {
    pub status: String,
    #[serde(default)]
    pub note: String,
}

#[derive(Debug, Serialize)]
pub struct StatusResponse {
    pub mod_id: String,
    pub status: String,
}

/// `PATCH /mods/{id}/status` — admin-only moderation; hides or restores a mod
/// and writes an audit row. Admin auth runs before the JSON body is read.
pub async fn set_status(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    admin: AdminUser,
    body: Result<Json<StatusRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<StatusResponse>, ApiError> {
    let request = json_body(body)?;
    let now = state.now();
    let row = state.db.set_mod_status(&id, admin.0.id, &request.status, &request.note, now)?;
    Ok(Json(StatusResponse {
        mod_id: row.id,
        status: row.status,
    }))
}

#[derive(Debug, Serialize)]
pub struct AuditResponse {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub mod_id: Option<String>,
    pub audit: Vec<AuditRow>,
}

/// `GET /mods/{id}/audit` — admin-only audit trail for one mod.
pub async fn mod_audit(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    _admin: AdminUser,
) -> Result<Response, ApiError> {
    if state.db.find_mod(&id)?.is_none() {
        return Err(ApiError::not_found("mod_not_found", "mod not found"));
    }
    let audit = state.db.audit_rows(Some(&id))?;
    Ok(Json(AuditResponse { mod_id: Some(id), audit }).into_response())
}

#[derive(Debug, Deserialize)]
pub struct AuditQuery {
    pub mod_id: Option<String>,
}

/// `GET /admin/audit?mod_id=` — admin-only recent audit log.
pub async fn admin_audit(
    State(state): State<Arc<AppState>>,
    _admin: AdminUser,
    query: Result<Query<AuditQuery>, QueryRejection>,
) -> Result<Response, ApiError> {
    let Query(query) = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid audit query"))?;
    let audit = state.db.audit_rows(query.mod_id.as_deref())?;
    Ok(Json(AuditResponse { mod_id: query.mod_id, audit }).into_response())
}

#[derive(Debug, Serialize)]
pub struct StatusOfRoom {
    /// What all mods and pictures take, and may take.
    pub stored_bytes: u64,
    pub stored_max_bytes: u64,
    /// Of that, what accounts without an approved mod take, and may take.
    pub newcomers_bytes: u64,
    pub newcomers_max_bytes: u64,
    /// What uploads on their way will take.
    pub arriving_bytes: u64,
    pub disk_free_bytes: u64,
    /// What stays free on the disk whatever the settings say.
    pub disk_kept_free_bytes: u64,
    /// What another upload may have at most: whichever runs out first.
    pub room_bytes: u64,
}

/// `GET /admin/status` — how much is used and free; owner only.
pub async fn status(State(state): State<Arc<AppState>>, _admin: AdminUser) -> Result<Json<StatusOfRoom>, ApiError> {
    let quota = state.quota();
    let (stored_bytes, newcomers_bytes) = state.db.stored_bytes()?;
    Ok(Json(StatusOfRoom {
        stored_bytes,
        stored_max_bytes: quota.total_bytes,
        newcomers_bytes,
        newcomers_max_bytes: quota.newcomers_bytes,
        arriving_bytes: quota.arriving,
        disk_free_bytes: state.storage.free_bytes(),
        disk_kept_free_bytes: state.config.keep_free_bytes,
        room_bytes: quota.total_bytes.saturating_sub(stored_bytes).saturating_sub(quota.arriving).min(quota.free_bytes),
    }))
}

/// What the server knows about one version. `name`, `author` and `scan` are the author's words.
#[derive(Debug, Serialize)]
pub struct ReviewItem {
    pub mod_id: String,
    pub version: String,
    pub owner_id: i64,
    /// The name of that account.
    pub publisher: String,
    pub review_state: String,
    pub review_reason: Option<String>,
    pub pulled: bool,
    /// Approved without the owner: by itself or by the model.
    pub auto: bool,
    /// The GitHub repository the server took it from by itself; none for one its author sent.
    pub repository: Option<String>,
    /// The owner's signature. Always sent: its absence tells an older server from an unsigned version.
    pub signature: Option<String>,
    #[serde(rename = "unsafe")]
    pub is_unsafe: bool,
    pub reviewer_may_approve: bool,
    /// The model was asked about it; the reviewer's loop does not ask again.
    pub model_seen: bool,
    pub sha256: String,
    pub size: i64,
    pub created_at: i64,
    pub name: String,
    pub author: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub scan: Option<serde_json::Value>,
}

impl ReviewItem {
    fn new(state: &AppState, row: VersionRow, with_scan: bool) -> Result<Self, ApiError> {
        let (owner_id, down) =
            state.db.find_mod(&row.mod_id)?.map(|m| (m.owner_id, m.takedown.is_some())).unwrap_or_default();
        let publisher = state.db.find_user_by_id(owner_id)?.map(|user| user.publisher).unwrap_or_default();
        let is_unsafe = row.is_unsafe();
        let scan = row.scan();
        let text = |f: fn(gtcore::scan::ScanReport) -> Option<String>| scan.clone().and_then(f).unwrap_or_default();
        let model_seen = state.db.model_seen(&row.mod_id, &row.version)?;
        Ok(Self {
            model_seen,
            owner_id,
            publisher,
            name: text(|s| s.name),
            author: text(|s| s.author),
            reviewer_may_approve: !is_unsafe && row.repository.is_none() && !row.pulled && !down && row.review_state == "pending",
            auto: row.auto,
            repository: row.repository,
            signature: row.signature,
            is_unsafe,
            scan: with_scan.then(|| serde_json::to_value(&scan).unwrap_or_default()),
            mod_id: row.mod_id,
            version: row.version,
            review_state: row.review_state,
            review_reason: row.review_reason,
            pulled: row.pulled,
            sha256: row.sha256,
            size: row.size,
            created_at: row.created_at,
        })
    }
}

#[derive(Debug, Deserialize)]
pub struct Cursor {
    #[serde(default)]
    pub after: i64,
}

#[derive(Debug, Serialize)]
pub struct PendingResponse {
    pub pending: Vec<ReviewItem>,
    /// Ask again with `?after=` this for more.
    pub next: Option<i64>,
}

pub(crate) const PAGE: usize = 200;

#[derive(Debug, Serialize)]
pub struct LiveResponse {
    pub live: Vec<ReviewItem>,
    pub next: Option<i64>,
}

/// `GET /admin/live?after=` — the versions players can download, for the owner to sign; owner only.
pub async fn live(
    State(state): State<Arc<AppState>>,
    _admin: AdminUser,
    query: Result<Query<Cursor>, QueryRejection>,
) -> Result<Json<LiveResponse>, ApiError> {
    let Query(cursor) = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid cursor"))?;
    let rows = state.db.live_versions(cursor.after, PAGE)?;
    let next = rows.last().filter(|_| rows.len() == PAGE).map(|(seq, _)| *seq);
    let live = rows.into_iter().map(|(_, row)| ReviewItem::new(&state, row, false)).collect::<Result<_, _>>()?;
    Ok(Json(LiveResponse { live, next }))
}

#[derive(Debug, Deserialize)]
pub struct SignRequest {
    /// Of `gt.approval.v1`, over this version.
    pub signature: String,
    /// The contents of this version that are approved, with their own signature.
    pub known: Known,
}

/// `POST /admin/mods/{id}/{version}/signature` — owner only. Kept only when the built-in keys accept it.
pub async fn sign(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    admin: AdminUser,
    body: Result<Json<SignRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<ReviewItem>, ApiError> {
    let request = json_body(body)?;
    let row = version_row(&state, &id, &version)?;
    let keys = &state.config.owner_keys;
    let approval = approval_text(&id, &version, &row.sha256, row.is_unsafe());
    if !keys.is_empty()
        && !(keys.verify(&approval, &request.signature)
            && keys.verify(&known_text(&id, &request.known.files), &request.known.signature))
    {
        let message = "not the owner's signature of this version: check the key and that gtmod and the server are one release";
        return Err(ApiError::bad_request("bad_signature", message));
    }
    state.db.sign(&id, &version, admin.0.id, &request.signature, &request.known, state.now())?;
    Ok(Json(ReviewItem::new(&state, version_row(&state, &id, &version)?, false)?))
}

#[derive(Debug, Deserialize)]
pub struct TakedownRequest {
    /// `false` lifts it.
    pub down: bool,
    #[serde(default)]
    pub reason: String,
}

#[derive(Debug, Serialize)]
pub struct TakedownResponse {
    pub mod_id: String,
    pub taken_down: bool,
    /// The versions players could see: all of them are pulled, or back as they were.
    pub versions: Vec<String>,
}

/// `POST /admin/takedown/{id} {down, reason}` — a whole mod at once; owner only.
pub async fn takedown(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    admin: AdminUser,
    body: Result<Json<TakedownRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<TakedownResponse>, ApiError> {
    let request = json_body(body)?;
    let reason = request.reason.trim();
    if request.down && reason.is_empty() {
        return Err(ApiError::bad_request("reason_required", "taking a mod down needs a reason"));
    }
    let down = request.down.then_some(reason);
    let versions = state.db.set_takedown(&id, admin.0.id, down, reason, state.now())?;
    Ok(Json(TakedownResponse { mod_id: id, taken_down: request.down, versions }))
}

#[derive(Debug, Deserialize)]
pub struct PickRequest {
    pub picked: bool,
}

/// `POST /admin/mods/{id}/pick {picked}` — the owner's pick for the showcase; owner only.
pub async fn pick(
    State(state): State<Arc<AppState>>,
    Path(id): Path<String>,
    admin: AdminUser,
    body: Result<Json<PickRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<serde_json::Value>, ApiError> {
    let picked = json_body(body)?.picked;
    state.db.set_picked(&id, admin.0.id, picked, state.now())?;
    Ok(Json(serde_json::json!({"mod_id": id, "picked": picked})))
}

/// `GET /admin/pending?after=` — versions waiting for a decision, oldest first.
pub async fn pending(
    State(state): State<Arc<AppState>>,
    _who: Moderator,
    query: Result<Query<Cursor>, QueryRejection>,
) -> Result<Json<PendingResponse>, ApiError> {
    let Query(cursor) = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid cursor"))?;
    let rows = state.db.pending_versions(cursor.after, PAGE)?;
    let next = rows.last().filter(|_| rows.len() == PAGE).map(|(seq, _)| *seq);
    let pending = rows
        .into_iter()
        .map(|(_, row)| ReviewItem::new(&state, row, false))
        .collect::<Result<_, _>>()?;
    Ok(Json(PendingResponse { pending, next }))
}

#[derive(Debug, Serialize)]
pub struct ReportsResponse {
    pub reports: Vec<ReportRow>,
    pub next: Option<i64>,
}

/// `GET /admin/reports?after=` — player reports, newest first; owner only.
pub async fn reports(
    State(state): State<Arc<AppState>>,
    _admin: AdminUser,
    query: Result<Query<Cursor>, QueryRejection>,
) -> Result<Json<ReportsResponse>, ApiError> {
    let Query(cursor) = query.map_err(|_| ApiError::bad_request("invalid_query", "invalid cursor"))?;
    let reports = state.db.list_reports(cursor.after)?;
    let next = reports.last().filter(|_| reports.len() == PAGE).map(|r| r.id);
    Ok(Json(ReportsResponse { reports, next }))
}

#[derive(Debug, Deserialize)]
pub struct BanRequest {
    pub banned: bool,
    #[serde(default)]
    pub reason: String,
}

/// `POST /admin/users/{id}/ban {banned, reason}` — owner only.
pub async fn ban(
    State(state): State<Arc<AppState>>,
    Path(id): Path<i64>,
    admin: AdminUser,
    body: Result<Json<BanRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<serde_json::Value>, ApiError> {
    let request = json_body(body)?;
    let packages = state.db.set_banned(id, request.banned, admin.0.id, request.reason.trim(), state.now())?;
    packages.iter().for_each(|path| state.storage.remove_package(path));
    if request.banned {
        state.storage.drop_part(id);
    }
    Ok(Json(serde_json::json!({"user_id": id, "banned": request.banned})))
}

fn version_row(state: &AppState, id: &str, version: &str) -> Result<VersionRow, ApiError> {
    state
        .db
        .find_version(id, version)?
        .ok_or_else(|| ApiError::not_found("version_not_found", "mod version not found"))
}

/// `GET /admin/mods/{id}/{version}` — one version with its scan report.
pub async fn review_item(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    _who: Moderator,
) -> Result<Json<ReviewItem>, ApiError> {
    Ok(Json(ReviewItem::new(&state, version_row(&state, &id, &version)?, true)?))
}

/// `GET /admin/mods/{id}/{version}/package` — the package, whatever its state.
pub async fn review_package(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    _who: Moderator,
) -> Result<Response, ApiError> {
    package_response(&state, &version_row(&state, &id, &version)?, 0).await
}

#[derive(Debug, Deserialize)]
pub struct ReviewRequest {
    pub decision: String,
    #[serde(default)]
    pub reason: String,
}

/// `POST /admin/mods/{id}/{version}/review {decision, reason}` — logged; see [`crate::db::Db::review`].
pub async fn review(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    who: Moderator,
    body: Result<Json<ReviewRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<ReviewItem>, ApiError> {
    let request = json_body(body)?;
    let reason = request.reason.trim();
    if reason.is_empty() && !who.is_owner {
        return Err(ApiError::bad_request("reason_required", "a review needs a reason"));
    }
    let now = state.now();
    let row = state.db.review(&id, &version, who.user.id, who.is_owner, &request.decision, reason, now)?;
    Ok(Json(ReviewItem::new(&state, row, false)?))
}

#[derive(Debug, Deserialize)]
pub struct SeenRequest {
    pub seen: bool,
}

/// `POST /admin/mods/{id}/{version}/seen {seen}` — the reviewer's note on a waiting version.
pub async fn seen(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    _who: Moderator,
    body: Result<Json<SeenRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<serde_json::Value>, ApiError> {
    let request = json_body(body)?;
    state.db.set_model_seen(&id, &version, request.seen)?;
    Ok(Json(serde_json::json!({"seen": request.seen})))
}

#[derive(Debug, Deserialize)]
pub struct PullRequest {
    pub pulled: bool,
    #[serde(default)]
    pub reason: String,
}

/// `POST /admin/mods/{id}/{version}/pull {pulled, reason}` — owner only.
pub async fn pull(
    State(state): State<Arc<AppState>>,
    Path((id, version)): Path<(String, String)>,
    admin: AdminUser,
    body: Result<Json<PullRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Json<ReviewItem>, ApiError> {
    let request = json_body(body)?;
    let now = state.now();
    let row = state.db.set_pulled(&id, &version, admin.0.id, request.pulled, request.reason.trim(), now)?;
    Ok(Json(ReviewItem::new(&state, row, false)?))
}
