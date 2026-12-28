//! GT Beyond mod repository service (C19-C21).
//!
//! Configuration is environment-only; secrets are never logged or stored in
//! plaintext. Uploads are scanned (filter, not a guarantee — see
//! `gtcore::scan`) before any package is moved out of quarantine.

pub mod api;
pub mod auth;
pub mod config;
pub mod db;
pub mod error;
pub mod moderation;
pub mod ratings;
pub mod reports;
pub mod serve;
pub mod state;
pub mod storage;
pub mod upload;

use std::sync::Arc;
use std::time::Duration;

use axum::extract::{DefaultBodyLimit, Request};
use axum::middleware::{Next, from_fn};
use axum::routing::{get, patch, post};
use axum::Router;

use crate::state::AppState;

pub const JSON_BODY_LIMIT: usize = 16 * 1024;
/// A signature comes with the list of every binary file of the version, at most 4096.
pub const SIGNATURE_BODY_LIMIT: usize = 2 * 1024 * 1024;

pub fn build_router(state: Arc<AppState>) -> Router {
    let stall = Duration::from_secs(state.config.stall_secs);
    let in_time = move |request: Request, next: Next| serve::answer_within(stall, request, next);
    let json_limit = || (DefaultBodyLimit::max(JSON_BODY_LIMIT), from_fn(in_time));
    Router::new()
        .route("/health", get(api::health))
        .route("/auth/github/start", get(auth::start))
        .route("/auth/github/callback", get(auth::callback))
        .route("/auth/exchange", post(auth::exchange).layer(json_limit()))
        .route("/mods", get(api::search_mods).post(upload::create_mod))
        .route("/mods/{id}", get(api::get_mod))
        .route("/mods/{id}/known", get(api::known))
        .route("/mods/{id}/versions", post(upload::add_version))
        .route("/mods/{id}/{version}/download", get(api::download))
        .route("/mods/{id}/{version}/icon", get(api::icon))
        .route("/mods/{id}/status", patch(moderation::set_status).layer(json_limit()))
        .route("/mods/{id}/audit", get(moderation::mod_audit))
        .route("/admin/audit", get(moderation::admin_audit))
        .route("/admin/pending", get(moderation::pending))
        .route("/admin/live", get(moderation::live))
        .route("/admin/takedown/{id}", post(moderation::takedown).layer(json_limit()))
        .route("/admin/reports", get(moderation::reports))
        .route("/admin/users/{id}/ban", post(moderation::ban).layer(json_limit()))
        .route("/admin/mods/{id}/{version}", get(moderation::review_item))
        .route("/admin/mods/{id}/{version}/package", get(moderation::review_package))
        .route("/admin/mods/{id}/{version}/review", post(moderation::review).layer(json_limit()))
        .route(
            "/admin/mods/{id}/{version}/signature",
            post(moderation::sign).layer((DefaultBodyLimit::max(SIGNATURE_BODY_LIMIT), from_fn(in_time))),
        )
        .route("/admin/mods/{id}/{version}/seen", post(moderation::seen).layer(json_limit()))
        .route("/admin/mods/{id}/{version}/pull", post(moderation::pull).layer(json_limit()))
        .route("/me/mods", get(api::my_mods))
        .route("/mods/{id}/{version}/report", post(reports::submit).layer(json_limit()))
        .route(
            "/mods/{id}/{version}/ratings",
            get(ratings::summary).post(ratings::submit).layer(json_limit()),
        )
        .route("/mods/{id}/{version}/rating", post(ratings::submit).layer(json_limit()))
        .with_state(state)
}
