//! `/account`: what the site asks for its visitors. Programs sign in through the site too, but their
//! sessions cannot change an account.

use std::sync::Arc;

use axum::extract::rejection::JsonRejection;
use axum::extract::State;
use axum::http::HeaderMap;
use axum::response::Response;
use axum::Json;
use serde::Deserialize;
use serde_json::json;

use crate::accounts::{self, Proven};
use crate::auth::{
    begin_github, client_ip, hash_eq, limit_start, new_session, no_store, random_hex, require_site,
    sha256_hex, split_token, ClientIp, SiteSession,
};
use crate::db::{OAuthState, Purpose, Session, User};
use crate::error::{json_body, ApiError};
use crate::points;
use crate::state::AppState;

/// Wrong passwords or codes, before a pause.
const WRONG_LIMIT: usize = 10;
const WRONG_WINDOW_SECS: i64 = 15 * 60;

type Body<T> = Result<Json<T>, JsonRejection>;

/// Counts wrong guesses only. A guess is counted before it is looked at, so that many at once do not
/// slip through, and given back unless it was wrong (`None`).
async fn guess<T>(
    state: &AppState,
    key: String,
    work: impl Future<Output = Result<Option<T>, ApiError>>,
    wrong: impl FnOnce() -> ApiError,
) -> Result<T, ApiError> {
    if !state.limiter.check(&key, state.now(), WRONG_WINDOW_SECS, WRONG_LIMIT) {
        return Err(ApiError::rate_limited("too many wrong attempts; try again in 15 minutes"));
    }
    let result = work.await;
    if !matches!(result, Ok(None)) {
        state.limiter.give_back(&key);
    }
    result?.ok_or_else(wrong)
}

/// Address and name together: a stranger cannot lock somebody out.
fn guess_key(kind: &str, connect: &ClientIp, name: &str) -> String {
    // No name is longer, and the key must not grow with what is sent.
    let name: String = name.chars().take(21).collect();
    format!("{kind}:{}:{}", client_ip(connect), name.to_ascii_lowercase())
}

fn limit_address(state: &AppState, kind: &str, connect: &ClientIp, limit: usize) -> Result<String, ApiError> {
    let key = format!("{kind}:{}", client_ip(connect));
    if !state.limiter.check(&key, state.now(), state.config.rate_window_secs, limit) {
        return Err(ApiError::rate_limited("too many attempts from this address; try again later"));
    }
    Ok(key)
}

/// Whoever was told to come back later has not had his try yet.
fn unless_busy<T>(state: &AppState, key: &str, result: Result<T, ApiError>) -> Result<T, ApiError> {
    if result.as_ref().is_err_and(|error| error.code == "busy") {
        state.limiter.give_back(key);
    }
    result
}

/// The password again, for what a stolen session must not do. Counted for each session: whoever
/// stole one must not use up the owner's tries. And for each address, whatever the sessions, or
/// one visitor with many could keep the hashing busy for everybody; right ones count there too.
async fn confirm(
    state: &AppState,
    connect: &ClientIp,
    session: &Session,
    password: &str,
) -> Result<Proven, ApiError> {
    let limit = state.config.signin_rate_limit;
    let own = format!("{}:{}", session.user.id, session.id);
    if !state.limiter.check(&format!("confirm_all:{own}"), state.now(), state.config.rate_window_secs, limit) {
        return Err(ApiError::rate_limited("too many changes to this account; try again later"));
    }
    let tried = limit_address(state, "confirm", connect, limit)?;
    // Without a name there is no password either.
    let name = session.user.name.as_deref().unwrap_or_default();
    let checked = guess(state, format!("confirm:{own}"), accounts::check(&state.db, name, password), || {
        ApiError::forbidden("wrong_password", "the password is wrong")
    })
    .await;
    unless_busy(state, &tried, checked)
}

#[derive(Deserialize)]
pub struct Login {
    name: String,
    password: String,
}

#[derive(Deserialize)]
pub struct Password {
    password: String,
}

/// `POST /account {name, password}` -> `{token, name, codes}`
pub async fn create(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    body: Body<Login>,
) -> Result<Response, ApiError> {
    let Login { name, password } = json_body(body)?;
    let tried = limit_address(&state, "signup_try", &connect, state.config.signin_rate_limit)?;
    let counted = limit_address(&state, "signup", &connect, state.config.signup_rate_limit)?;
    let (token, session) = new_session(&state)?;
    let created = accounts::sign_up(&state.db, &name, &password, &session).await;
    if created.is_err() {
        // A name that is taken is no new account.
        state.limiter.give_back(&counted);
    }
    let (user, codes) = unless_busy(&state, &tried, created)?;
    Ok(no_store(json!({ "token": token, "name": user.name, "codes": codes })))
}

/// `POST /account/session {name, password}` -> `{token, name}`
pub async fn sign_in(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    body: Body<Login>,
) -> Result<Response, ApiError> {
    let Login { name, password } = json_body(body)?;
    let tried = limit_address(&state, "signin", &connect, state.config.signin_rate_limit)?;
    let key = guess_key("wrong", &connect, &name);
    let checked = guess(&state, key, accounts::check(&state.db, &name, &password), accounts::wrong_login).await;
    let proven = unless_busy(&state, &tried, checked)?;
    let (token, session) = new_session(&state)?;
    accounts::begin_session(&state.db, &proven, &session)?;
    Ok(no_store(json!({ "token": token, "name": proven.name() })))
}

/// `DELETE /account/session`: signs out.
pub async fn sign_out(
    State(state): State<Arc<AppState>>,
    SiteSession(session): SiteSession,
) -> Result<Response, ApiError> {
    state.db.end_session(&session.id)?;
    Ok(no_store(json!({})))
}

#[derive(Deserialize)]
pub struct Recover {
    name: String,
    code: String,
    password: String,
}

/// `POST /account/recover {name, code, password}` -> `{codes, github}`: a GitHub account that somebody
/// else linked still opens the account, so the owner has to see it.
pub async fn recover(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    body: Body<Recover>,
) -> Result<Response, ApiError> {
    let Recover { name, code, password } = json_body(body)?;
    let tried = limit_address(&state, "signin", &connect, state.config.signin_rate_limit)?;
    // Not the count of wrong passwords: who has run out of those comes here.
    let key = guess_key("wrong_code", &connect, &name);
    let work = async {
        match accounts::recover(&state.db, &name, &code, &password, state.now()).await {
            Err(error) if error.code == accounts::wrong_code().code => Ok(None),
            result => result.map(Some),
        }
    };
    let codes = unless_busy(&state, &tried, guess(&state, key, work, accounts::wrong_code).await)?;
    let github = state.db.find_user_by_name(&name)?.and_then(|user| user.github);
    Ok(no_store(json!({ "codes": codes, "github": github })))
}

/// `POST /account/codes {password}` -> `{codes}`
pub async fn new_codes(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    SiteSession(session): SiteSession,
    body: Body<Password>,
) -> Result<Response, ApiError> {
    let proven = confirm(&state, &connect, &session, &json_body(body)?.password).await?;
    let codes = accounts::new_codes(&state.db, &proven, state.now())?;
    Ok(no_store(json!({ "codes": codes })))
}

#[derive(Deserialize)]
pub struct ChangePassword {
    old: String,
    new: String,
}

/// `POST /account/password {old, new}` -> `{codes}`: every other session ends, and the old codes.
pub async fn change_password(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    SiteSession(session): SiteSession,
    body: Body<ChangePassword>,
) -> Result<Response, ApiError> {
    let ChangePassword { old, new } = json_body(body)?;
    let proven = confirm(&state, &connect, &session, &old).await?;
    let codes = accounts::change_password(&state.db, &session, &proven, &new, state.now()).await?;
    Ok(no_store(json!({ "codes": codes })))
}

/// `POST /account/name {name, password}` -> `{name, codes}`, for a GitHub account without a name.
pub async fn claim(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    SiteSession(session): SiteSession,
    body: Body<Login>,
) -> Result<Response, ApiError> {
    let Login { name, password } = json_body(body)?;
    let tried = limit_address(&state, "signup_try", &connect, state.config.signin_rate_limit)?;
    let claimed = accounts::claim(&state.db, session.user.id, &name, &password, state.now()).await;
    let (user, codes) = unless_busy(&state, &tried, claimed)?;
    Ok(no_store(json!({ "name": user.name, "codes": codes })))
}

/// `GET /account` -> `{name, github, rank, points}`; `name` is null until one is chosen.
pub async fn show(
    State(state): State<Arc<AppState>>,
    SiteSession(session): SiteSession,
) -> Result<Response, ApiError> {
    let User { id, name, github, .. } = session.user;
    let points = points::of(&state.db, id)?;
    Ok(no_store(json!({ "name": name, "github": github, "rank": points::rank(points), "points": points })))
}

/// `GET /account/export`: everything stored about the account.
pub async fn export(
    State(state): State<Arc<AppState>>,
    SiteSession(session): SiteSession,
) -> Result<Response, ApiError> {
    Ok(no_store(state.db.export_user(session.user.id)?))
}

/// `DELETE /account {password}`: approved mods stay, under "deleted account".
pub async fn delete(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    SiteSession(session): SiteSession,
    body: Body<Password>,
) -> Result<Response, ApiError> {
    let proven = confirm(&state, &connect, &session, &json_body(body)?.password).await?;
    let leftover = accounts::delete(&state.db, &proven, state.now())?;
    leftover.packages.iter().for_each(|path| state.storage.remove_package(path));
    leftover.pictures.iter().for_each(|path| state.storage.remove_relative(path));
    state.storage.drop_part(session.user.id);
    Ok(no_store(json!({})))
}

#[derive(Deserialize)]
pub struct GithubStart {
    purpose: String,
    password: Option<String>,
}

/// `POST /account/github/start {purpose, password?}` -> `{address, browser}`. The site keeps
/// `browser` in the browser that asked; [`github_finish`] wants it back.
pub async fn github_start(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    headers: HeaderMap,
    body: Body<GithubStart>,
) -> Result<Response, ApiError> {
    let GithubStart { purpose, password } = json_body(body)?;
    let purpose = Purpose::parse(&purpose)
        .filter(|purpose| *purpose != Purpose::Program)
        .ok_or_else(|| ApiError::bad_request("invalid_purpose", "purpose must be sign_in, link or reset"))?;
    limit_start(&state, &connect)?;
    let (mut user_id, mut proof) = (None, String::new());
    if purpose == Purpose::Link {
        let session = require_site(&state, &headers)?;
        proof = confirm(&state, &connect, &session, password.as_deref().unwrap_or_default()).await?.mark();
        if session.user.github.is_some() {
            return Err(accounts::github_linked());
        }
        user_id = Some(session.user.id);
    }
    let browser = random_hex(32)?;
    let address = begin_github(
        &state,
        &OAuthState {
            code_challenge: String::new(),
            client_state: String::new(),
            redirect_uri: String::new(),
            purpose,
            user_id,
            proof,
            browser_hash: sha256_hex(browser.as_bytes()),
        },
    )?;
    Ok(no_store(json!({ "address": address, "browser": browser })))
}

/// `POST /account/github/unlink {password}` -> `{codes}`
pub async fn github_unlink(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    SiteSession(session): SiteSession,
    body: Body<Password>,
) -> Result<Response, ApiError> {
    let password = json_body(body)?.password;
    if session.user.github.is_none() {
        return Err(accounts::github_not_linked());
    }
    if session.user.name.is_none() {
        return Err(ApiError::conflict("name_needed", "without a password nothing would open this account any more"));
    }
    let proven = confirm(&state, &connect, &session, &password).await?;
    let codes = accounts::unlink_github(&state.db, &session, &proven, state.now())?;
    Ok(no_store(json!({ "codes": codes })))
}

#[derive(Deserialize)]
pub struct GithubFinish {
    code: String,
    browser: String,
    password: Option<String>,
}

/// `POST /account/github/finish {code, browser, password?}` -> `{token, name}`, with `codes`
/// after a new password, or `{name, github}` after linking, which also asks for the session that began it.
pub async fn github_finish(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    headers: HeaderMap,
    body: Body<GithubFinish>,
) -> Result<Response, ApiError> {
    let GithubFinish { code, browser, password } = json_body(body)?;
    let tried = limit_address(&state, "signin", &connect, state.config.signin_rate_limit)?;
    let back = split_token(&code)
        .map(|(id, _)| state.db.github_return(id, state.now()))
        .transpose()?
        .flatten()
        .filter(|back| hash_eq(&back.code_hash, &sha256_hex(code.as_bytes())))
        .ok_or_else(accounts::invalid_github_code)?;
    if !hash_eq(&back.browser_hash, &sha256_hex(browser.as_bytes())) {
        state.db.drop_github_return(&back.id)?;
        return Err(accounts::invalid_github_code());
    }
    let linking = match back.purpose {
        Purpose::Link => Some(require_site(&state, &headers)?),
        _ => None,
    };
    let is_admin = state.config.admin_ids.contains(&back.github_id);
    let (token, session) = new_session(&state)?;
    let finished =
        accounts::finish_github(&state.db, &back, linking.as_ref(), password.as_deref(), is_admin, &session).await;
    let (user, codes) = unless_busy(&state, &tried, finished)?;
    Ok(no_store(match (linking, codes) {
        (Some(_), _) => json!({ "name": user.name, "github": user.github }),
        (None, Some(codes)) => json!({ "token": token, "name": user.name, "codes": codes }),
        (None, None) => json!({ "token": token, "name": user.name }),
    }))
}
