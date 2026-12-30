//! GT Beyond mod repository service (C19-C21).
//!
//! Configuration is environment-only; secrets are never logged or stored in
//! plaintext. Uploads are scanned (filter, not a guarantee — see
//! `gtcore::scan`) before any package is moved out of quarantine.

pub mod account_routes;
pub mod accounts;
pub mod api;
pub mod auth;
pub mod config;
pub mod db;
pub mod error;
pub mod github;
pub mod moderation;
pub mod needs;
pub mod pages;
pub mod points;
pub mod posts;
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
use axum::routing::{delete, get, patch, post, put};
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
        .route("/auth/start", get(auth::start_on_site))
        .route("/auth/grant", post(auth::grant).layer(json_limit()))
        .route(
            "/account",
            get(account_routes::show).post(account_routes::create).delete(account_routes::delete).layer(json_limit()),
        )
        .route(
            "/account/session",
            post(account_routes::sign_in).delete(account_routes::sign_out).layer(json_limit()),
        )
        .route("/account/recover", post(account_routes::recover).layer(json_limit()))
        .route("/account/codes", post(account_routes::new_codes).layer(json_limit()))
        .route("/account/password", post(account_routes::change_password).layer(json_limit()))
        .route("/account/name", post(account_routes::claim).layer(json_limit()))
        .route("/account/export", get(account_routes::export))
        .route("/account/github/start", post(account_routes::github_start).layer(json_limit()))
        .route("/account/github/unlink", post(account_routes::github_unlink).layer(json_limit()))
        .route("/account/github/finish", post(account_routes::github_finish).layer(json_limit()))
        .route("/mods", get(api::search_mods).post(upload::create_mod))
        .route("/mods/{id}", get(api::get_mod))
        .route("/mods/{id}/known", get(api::known))
        .route("/mods/{id}/versions", post(upload::add_version))
        .route("/mods/{id}/{version}/download", get(api::download))
        .route("/mods/{id}/{version}/icon", get(api::icon))
        .route(
            "/mods/{id}/page",
            put(pages::put_page)
                .layer((DefaultBodyLimit::max(pages::PAGE_BODY_LIMIT), from_fn(in_time)))
                .get(pages::get_page),
        )
        .route("/mods/{id}/page/shots/{sha256}", get(pages::get_shot).put(pages::put_shot))
        .route("/mods/{id}/page/report", post(reports::submit_page).layer(json_limit()))
        .route("/mods/{id}/status", patch(moderation::set_status).layer(json_limit()))
        .route("/mods/{id}/audit", get(moderation::mod_audit))
        .route("/admin/audit", get(moderation::admin_audit))
        .route("/admin/status", get(moderation::status))
        .route("/admin/pending", get(moderation::pending))
        .route("/admin/live", get(moderation::live))
        .route("/admin/takedown/{id}", post(moderation::takedown).layer(json_limit()))
        .route("/admin/reports", get(moderation::reports))
        .route("/admin/mods/{id}/pick", post(moderation::pick).layer(json_limit()))
        .route("/posts", get(posts::index).post(posts::create))
        .route("/posts/{id}", delete(posts::delete))
        .route("/posts/{id}/picture", get(posts::picture))
        .route("/posts/{id}/report", post(posts::report).layer(json_limit()))
        .route("/me/posts", get(posts::mine))
        .route("/admin/posts", get(posts::pending))
        .route("/admin/posts/{id}/review", post(posts::review).layer(json_limit()))
        .route("/admin/pages", get(pages::pending))
        .route("/admin/pages/{id}/review", post(pages::review).layer(json_limit()))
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
        .route("/me/uploads/{sha256}", get(upload::upload_state))
        .route("/mods/{id}/{version}/report", post(reports::submit).layer(json_limit()))
        .route(
            "/mods/{id}/{version}/ratings",
            get(ratings::summary).post(ratings::submit).layer(json_limit()),
        )
        .route("/mods/{id}/{version}/rating", post(ratings::submit).layer(json_limit()))
        .with_state(state)
}
