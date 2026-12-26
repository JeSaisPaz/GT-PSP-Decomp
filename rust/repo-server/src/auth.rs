use std::net::{IpAddr, SocketAddr};
use std::sync::Arc;

use axum::extract::{ConnectInfo, FromRequestParts, Query, State};
use axum::http::{header, HeaderMap, HeaderValue, StatusCode};
use axum::response::{IntoResponse, Response};
use axum::Json;
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use subtle::ConstantTimeEq;

use crate::config::{now_unix, Config};
use crate::db::{PublicUser, User};
use crate::error::{json_body, ApiError};
use crate::state::AppState;

pub fn sha256_hex(bytes: &[u8]) -> String {
    let digest = Sha256::digest(bytes);
    digest.iter().map(|b| format!("{b:02x}")).collect()
}

fn random_hex(bytes: usize) -> Result<String, ApiError> {
    let mut buf = vec![0u8; bytes];
    getrandom::fill(&mut buf).map_err(|_| ApiError::internal("secure random source unavailable"))?;
    Ok(buf.iter().map(|b| format!("{b:02x}")).collect())
}

fn hash_eq(expected: &str, actual: &str) -> bool {
    expected.len() == actual.len() && bool::from(expected.as_bytes().ct_eq(actual.as_bytes()))
}

fn new_token_pair() -> Result<(String, String, String), ApiError> {
    let id = random_hex(16)?;
    let secret = random_hex(32)?;
    let token = format!("{id}.{secret}");
    let hash = sha256_hex(token.as_bytes());
    Ok((id, token, hash))
}

fn split_token(token: &str) -> Option<(&str, &str)> {
    let (id, secret) = token.split_once('.')?;
    if id.len() == 32
        && secret.len() == 64
        && id.bytes().all(|b| b.is_ascii_hexdigit())
        && secret.bytes().all(|b| b.is_ascii_hexdigit())
    {
        Some((id, secret))
    } else {
        None
    }
}

pub fn percent_encode(input: &str) -> String {
    let mut out = String::with_capacity(input.len());
    for b in input.bytes() {
        if b.is_ascii_alphanumeric() || matches!(b, b'-' | b'_' | b'.' | b'~') {
            out.push(b as char);
        } else {
            out.push('%');
            out.push_str(&format!("{b:02X}"));
        }
    }
    out
}

pub fn bearer_token(headers: &HeaderMap) -> Result<Option<String>, ApiError> {
    let Some(value) = headers.get(header::AUTHORIZATION) else {
        return Ok(None);
    };
    let Ok(text) = value.to_str() else {
        return Err(ApiError::unauthorized("invalid_token", "malformed authorization header"));
    };
    let Some(token) = text.strip_prefix("Bearer ") else {
        return Err(ApiError::unauthorized("invalid_token", "authorization must use a Bearer token"));
    };
    if token.is_empty() || token.chars().any(char::is_whitespace) {
        return Err(ApiError::unauthorized("invalid_token", "malformed bearer token"));
    }
    Ok(Some(token.to_string()))
}

/// Resolve an optional bearer token into a user. Missing auth is `Ok(None)`;
/// malformed/expired/unknown tokens are `401`.
pub fn authenticate(state: &AppState, headers: &HeaderMap) -> Result<Option<User>, ApiError> {
    let Some(token) = bearer_token(headers)? else {
        return Ok(None);
    };
    let Some((id, _)) = split_token(&token) else {
        return Err(ApiError::unauthorized("invalid_token", "invalid session token"));
    };
    let computed = sha256_hex(token.as_bytes());
    let now = state.now();
    let user = state
        .db
        .session_user(id, now, |stored| hash_eq(stored, &computed))
        .map_err(|_| ApiError::internal("session lookup failed"))?;
    match user {
        Some(user) => Ok(Some(user)),
        None => Err(ApiError::unauthorized("invalid_token", "session token is invalid or expired")),
    }
}

pub fn require_user(state: &AppState, headers: &HeaderMap) -> Result<User, ApiError> {
    authenticate(state, headers)?
        .ok_or_else(|| ApiError::unauthorized("unauthorized", "authentication required"))
}

pub fn is_admin(state: &AppState, user: &User) -> bool {
    // Admin authority comes from configuration and is bound only to the
    // immutable numeric GitHub user id (never the mutable login or a DB flag).
    state.config.admin_ids.contains(&user.github_id)
}

pub fn require_admin(state: &AppState, headers: &HeaderMap) -> Result<User, ApiError> {
    let user = require_user(state, headers)?;
    if !is_admin(state, &user) {
        return Err(ApiError::forbidden("admin_required", "administrator privileges required"));
    }
    Ok(user)
}

/// The address rate limits count against: the peer, or, when the peer is a configured proxy,
/// the address that proxy put into the configured header. From anybody else the header is ignored.
pub struct ClientIp(pub String);

fn resolve_client_ip(config: &Config, peer: Option<IpAddr>, headers: &HeaderMap) -> String {
    let Some(peer) = peer else {
        return "local".to_string();
    };
    if config.trusted_proxies.contains(&peer) {
        // A proxy appends, so only the last entry of the last header is its own.
        let forwarded = headers
            .get_all(config.client_ip_header.as_str())
            .iter()
            .next_back()
            .and_then(|value| value.to_str().ok())
            .and_then(|text| text.rsplit(',').next())
            .and_then(|text| text.trim().parse::<IpAddr>().ok());
        if let Some(address) = forwarded {
            return rate_key(address);
        }
    }
    rate_key(peer)
}

/// One IPv6 customer holds at least a /64, so that is what counts as one address.
fn rate_key(address: IpAddr) -> String {
    match address.to_canonical() {
        IpAddr::V4(v4) => v4.to_string(),
        IpAddr::V6(v6) => std::net::Ipv6Addr::from_bits(v6.to_bits() & !u128::from(u64::MAX)).to_string(),
    }
}

impl FromRequestParts<Arc<AppState>> for ClientIp {
    type Rejection = std::convert::Infallible;

    fn from_request_parts(
        parts: &mut axum::http::request::Parts,
        state: &Arc<AppState>,
    ) -> impl std::future::Future<Output = Result<Self, Self::Rejection>> + Send {
        let peer = parts
            .extensions
            .get::<ConnectInfo<SocketAddr>>()
            .map(|ConnectInfo(addr)| addr.ip())
            .or_else(|| {
                parts
                    .extensions
                    .get::<axum::extract::connect_info::MockConnectInfo<SocketAddr>>()
                    .map(|axum::extract::connect_info::MockConnectInfo(addr)| addr.ip())
            });
        let ip = resolve_client_ip(&state.config, peer, &parts.headers);
        async move { Ok(ClientIp(ip)) }
    }
}

pub fn client_ip(connect: &ClientIp) -> String {
    connect.0.clone()
}

/// Whoever may review: the owner (an admin session) or the reviewer (its static token,
/// which no other route accepts).
pub struct Moderator {
    pub user: User,
    pub is_owner: bool,
}

fn require_moderator(state: &AppState, headers: &HeaderMap) -> Result<Moderator, ApiError> {
    if let (Some(expected), Some(token)) = (&state.config.reviewer_token_sha256, bearer_token(headers)?) {
        if hash_eq(expected, &sha256_hex(token.as_bytes())) {
            // GitHub ids are numbers, so this account collides with nobody and is never an admin.
            let user = state.db.upsert_user("reviewer", "ai-reviewer", false, state.now())?;
            return Ok(Moderator { user, is_owner: false });
        }
    }
    require_admin(state, headers).map(|user| Moderator { user, is_owner: true })
}

impl FromRequestParts<Arc<AppState>> for Moderator {
    type Rejection = ApiError;

    fn from_request_parts(
        parts: &mut axum::http::request::Parts,
        state: &Arc<AppState>,
    ) -> impl std::future::Future<Output = Result<Self, Self::Rejection>> + Send {
        let result = require_moderator(state, &parts.headers);
        async move { result }
    }
}

/// Extractor that authenticates and returns the user before any large body is
/// consumed by a later extractor (auth runs before body buffering).
pub struct AuthUser(pub User);

impl FromRequestParts<Arc<AppState>> for AuthUser {
    type Rejection = ApiError;

    fn from_request_parts(
        parts: &mut axum::http::request::Parts,
        state: &Arc<AppState>,
    ) -> impl std::future::Future<Output = Result<Self, Self::Rejection>> + Send {
        let result = require_user(state, &parts.headers);
        async move { result.map(AuthUser) }
    }
}

pub struct AdminUser(pub User);

impl FromRequestParts<Arc<AppState>> for AdminUser {
    type Rejection = ApiError;

    fn from_request_parts(
        parts: &mut axum::http::request::Parts,
        state: &Arc<AppState>,
    ) -> impl std::future::Future<Output = Result<Self, Self::Rejection>> + Send {
        let result = require_admin(state, &parts.headers);
        async move { result.map(AdminUser) }
    }
}

/// Optional authentication for public endpoints; malformed/expired tokens are
/// still rejected before the body is read.
pub struct OptionalUser(pub Option<User>);

impl FromRequestParts<Arc<AppState>> for OptionalUser {
    type Rejection = ApiError;

    fn from_request_parts(
        parts: &mut axum::http::request::Parts,
        state: &Arc<AppState>,
    ) -> impl std::future::Future<Output = Result<Self, Self::Rejection>> + Send {
        let result = authenticate(state, &parts.headers);
        async move { result.map(OptionalUser) }
    }
}

fn validate_client_state(state: &str) -> Result<(), ApiError> {
    if !(8..=128).contains(&state.len())
        || !state
            .bytes()
            .all(|b| b.is_ascii_alphanumeric() || matches!(b, b'-' | b'_' | b'.' | b'~'))
    {
        return Err(ApiError::bad_request(
            "invalid_state",
            "state must be 8-128 characters of [A-Za-z0-9._~-]",
        ));
    }
    Ok(())
}

/// Only loopback HTTP redirect URIs are accepted for the OAuth loopback flow.
pub fn validate_redirect_uri(uri: &str) -> Result<(), ApiError> {
    if uri.len() > 2048 || uri.contains('#') || uri.contains('?') || uri.chars().any(char::is_whitespace) {
        return Err(ApiError::bad_request(
            "invalid_redirect_uri",
            "redirect_uri must be an http://127.0.0.1:<port>/<path> URI without query or fragment",
        ));
    }
    let rest = uri
        .strip_prefix("http://127.0.0.1:")
        .ok_or_else(|| ApiError::bad_request("invalid_redirect_uri", "redirect_uri must target http://127.0.0.1:<port>"))?;
    let (port_text, path) = rest
        .split_once('/')
        .ok_or_else(|| ApiError::bad_request("invalid_redirect_uri", "redirect_uri must include a path"))?;
    let port: u16 = port_text
        .parse()
        .map_err(|_| ApiError::bad_request("invalid_redirect_uri", "redirect_uri port is invalid"))?;
    if port == 0 {
        return Err(ApiError::bad_request("invalid_redirect_uri", "redirect_uri port must be non-zero"));
    }
    if path.is_empty() || path.contains('@') || path.chars().any(|c| c.is_control()) {
        return Err(ApiError::bad_request("invalid_redirect_uri", "redirect_uri path is invalid"));
    }
    Ok(())
}

#[derive(Debug, Deserialize)]
pub struct StartQuery {
    pub redirect_uri: String,
    pub state: String,
    /// Hex SHA-256 of a secret the client keeps; `/auth/exchange` then asks for the secret.
    pub code_challenge: String,
}

/// `GET /auth/github/start?redirect_uri=http://127.0.0.1:<port>/cb&state=<nonce>&code_challenge=<hash>`
pub async fn start(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    query: Result<Query<StartQuery>, axum::extract::rejection::QueryRejection>,
) -> Result<Response, ApiError> {
    let Query(query) = query.map_err(|_| ApiError::bad_request("invalid_query", "redirect_uri, state and code_challenge are required"))?;
    let now = state.now();
    let ip = client_ip(&connect);
    if !state
        .limiter
        .check(&format!("auth_start:{ip}"), now, state.config.rate_window_secs, state.config.start_rate_limit)
    {
        return Err(ApiError::rate_limited("too many OAuth start requests"));
    }
    validate_client_state(&query.state)?;
    validate_redirect_uri(&query.redirect_uri)?;
    if query.code_challenge.len() != 64
        || !query.code_challenge.bytes().all(|b| b.is_ascii_digit() || (b'a'..=b'f').contains(&b))
    {
        return Err(ApiError::bad_request("invalid_challenge", "code_challenge must be 64 lowercase hex digits"));
    }

    let flow_state = random_hex(24)?;
    let flow_hash = sha256_hex(flow_state.as_bytes());
    let expires = now.saturating_add(state.config.oauth_state_ttl_secs);
    state
        .db
        .create_oauth_state(&flow_hash, &query.state, &query.redirect_uri, &query.code_challenge, now, expires)?;

    let callback_uri = format!("{}/auth/github/callback", state.config.public_url);
    let authorize_url = format!(
        "{}?client_id={}&redirect_uri={}&scope={}&state={}&allow_signup=false",
        state.config.github_authorize_url,
        percent_encode(&state.config.github_client_id),
        percent_encode(&callback_uri),
        percent_encode("read:user"),
        percent_encode(&flow_state),
    );
    let mut response = (StatusCode::FOUND, ()).into_response();
    response.headers_mut().insert(
        header::LOCATION,
        HeaderValue::from_str(&authorize_url)
            .map_err(|_| ApiError::internal("could not build authorize redirect"))?,
    );
    response.headers_mut().insert(header::CACHE_CONTROL, HeaderValue::from_static("no-store"));
    Ok(response)
}

#[derive(Debug, Deserialize)]
pub struct CallbackQuery {
    pub code: Option<String>,
    pub state: Option<String>,
}

#[derive(Debug, Deserialize)]
struct GitHubTokenResponse {
    access_token: Option<String>,
    #[serde(default)]
    error: Option<String>,
}

#[derive(Debug, Deserialize)]
struct GitHubUser {
    id: serde_json::Value,
    login: String,
}

fn github_id_string(value: &serde_json::Value) -> Option<String> {
    match value {
        serde_json::Value::Number(n) => Some(n.to_string()),
        serde_json::Value::String(s) if !s.is_empty() => Some(s.clone()),
        _ => None,
    }
}

async fn exchange_github_code(
    state: Arc<AppState>,
    code: String,
    redirect_uri: String,
) -> Result<String, ApiError> {
    let config = state.config.clone();
    let agent = state.http.clone();
    let result = tokio::task::spawn_blocking(move || {
        let form = [
            ("client_id", config.github_client_id.as_str()),
            ("client_secret", config.github_client_secret.as_str()),
            ("code", code.as_str()),
            ("redirect_uri", redirect_uri.as_str()),
        ];
        let mut response = agent
            .post(&config.github_token_url)
            .header("Accept", "application/json")
            .header("User-Agent", "gt-repo-server")
            .send_form(form)
            .map_err(|e| match e {
                ureq::Error::StatusCode(code) if (400..500).contains(&code) => "rejected",
                _ => "unavailable",
            })?;
        let parsed: GitHubTokenResponse = response
            .body_mut()
            .read_json()
            .map_err(|_| "invalid_response")?;
        if parsed.error.is_some() {
            return Err("rejected");
        }
        parsed.access_token.ok_or("invalid_response")
    })
    .await
    .map_err(|_| ApiError::internal("GitHub token task failed"))?;
    match result {
        Ok(token) if !token.is_empty() => Ok(token),
        Ok(_) => Err(ApiError::unauthorized("oauth_failed", "GitHub did not return an access token")),
        Err("rejected") => Err(ApiError::unauthorized("oauth_failed", "GitHub rejected the authorization code")),
        Err("invalid_response") => Err(ApiError::new(
            StatusCode::BAD_GATEWAY,
            "github_bad_response",
            "GitHub token response was invalid",
        )),
        Err(_) => Err(ApiError::new(
            StatusCode::BAD_GATEWAY,
            "github_unavailable",
            "GitHub token endpoint is unavailable",
        )),
    }
}

async fn fetch_github_user(state: Arc<AppState>, access_token: String) -> Result<GitHubUser, ApiError> {
    let url = state.config.github_user_url.clone();
    let agent = state.http.clone();
    let result = tokio::task::spawn_blocking(move || {
        let mut response = agent
            .get(&url)
            .header("Accept", "application/json")
            .header("User-Agent", "gt-repo-server")
            .header("Authorization", &format!("Bearer {access_token}"))
            .call()
            .map_err(|_| "unavailable")?;
        let parsed: GitHubUser = response
            .body_mut()
            .read_json()
            .map_err(|_| "invalid_response")?;
        if github_id_string(&parsed.id).is_none() || parsed.login.trim().is_empty() {
            return Err("invalid_response");
        }
        Ok(parsed)
    })
    .await
    .map_err(|_| ApiError::internal("GitHub user task failed"))?;
    match result {
        Ok(user) => Ok(user),
        Err("invalid_response") => Err(ApiError::new(
            StatusCode::BAD_GATEWAY,
            "github_bad_response",
            "GitHub user response was invalid",
        )),
        Err(_) => Err(ApiError::new(
            StatusCode::BAD_GATEWAY,
            "github_unavailable",
            "GitHub user endpoint is unavailable",
        )),
    }
}

/// `GET /auth/github/callback?code=...&state=...`
pub async fn callback(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    query: Result<Query<CallbackQuery>, axum::extract::rejection::QueryRejection>,
) -> Result<Response, ApiError> {
    let now = now_unix();
    let ip = client_ip(&connect);
    if !state.limiter.check(
        &format!("auth_callback:{ip}"),
        now,
        state.config.rate_window_secs,
        state.config.callback_rate_limit,
    ) {
        return Err(ApiError::rate_limited("too many OAuth callback requests"));
    }
    let Query(query) = query.map_err(|_| ApiError::bad_request("invalid_query", "missing callback parameters"))?;
    let Some(code) = query.code.filter(|c| !c.is_empty()) else {
        return Err(ApiError::bad_request("missing_code", "GitHub code is required"));
    };
    let Some(flow_state) = query.state.filter(|s| !s.is_empty()) else {
        return Err(ApiError::bad_request("oauth_bad_state", "OAuth state is missing or unknown"));
    };
    let flow_hash = sha256_hex(flow_state.as_bytes());
    let oauth = state
        .db
        .take_oauth_state(&flow_hash, now)?
        .ok_or_else(|| ApiError::bad_request("oauth_bad_state", "OAuth state is missing, expired or already used"))?;

    let redirect_uri = format!("{}/auth/github/callback", state.config.public_url);
    let access_token = exchange_github_code(state.clone(), code, redirect_uri).await?;
    let github_user = fetch_github_user(state.clone(), access_token).await?;
    let github_id = github_id_string(&github_user.id)
        .ok_or_else(|| ApiError::new(StatusCode::BAD_GATEWAY, "github_bad_response", "GitHub user id was invalid"))?;
    let is_admin = state.config.admin_ids.contains(&github_id);
    let user = state.db.upsert_user(&github_id, &github_user.login, is_admin, now)?;

    let (id, code_token, code_hash) = new_token_pair()?;
    let expires = now.saturating_add(state.config.exchange_ttl_secs);
    state.db.create_exchange_code(
        &id,
        &code_hash,
        user.id,
        &oauth.redirect_uri,
        &oauth.client_state,
        &oauth.code_challenge,
        now,
        expires,
    )?;
    let location = format!(
        "{}?code={}&state={}",
        oauth.redirect_uri,
        percent_encode(&code_token),
        percent_encode(&oauth.client_state)
    );
    let mut response = (StatusCode::FOUND, ()).into_response();
    response.headers_mut().insert(
        header::LOCATION,
        HeaderValue::from_str(&location).map_err(|_| ApiError::internal("could not build loopback redirect"))?,
    );
    response.headers_mut().insert(header::CACHE_CONTROL, HeaderValue::from_static("no-store"));
    Ok(response)
}

#[derive(Debug, Deserialize)]
pub struct ExchangeRequest {
    pub code: String,
    pub code_verifier: Option<String>,
}

#[derive(Debug, Serialize)]
pub struct ExchangeResponse {
    pub token: String,
    pub token_type: &'static str,
    pub expires_at: i64,
    pub user: PublicUser,
}

/// `POST /auth/exchange {code, code_verifier}` -> bearer session token (one-time code).
pub async fn exchange(
    State(state): State<Arc<AppState>>,
    connect: ClientIp,
    headers: HeaderMap,
    body: Result<Json<ExchangeRequest>, axum::extract::rejection::JsonRejection>,
) -> Result<Response, ApiError> {
    let request = json_body(body)?;
    let now = state.now();
    let ip = client_ip(&connect);
    if !state
        .limiter
        .check(&format!("auth_exchange:{ip}"), now, state.config.rate_window_secs, state.config.exchange_rate_limit)
    {
        return Err(ApiError::rate_limited("too many token exchange attempts"));
    }
    if request.code.trim().is_empty() {
        return Err(ApiError::unauthorized("invalid_exchange_code", "exchange code is invalid or expired"));
    }
    let Some((id, _)) = split_token(&request.code) else {
        return Err(ApiError::unauthorized("invalid_exchange_code", "exchange code is invalid or expired"));
    };
    let code_hash = sha256_hex(request.code.as_bytes());
    let consumed = state.db.consume_exchange_code(id, now, |stored| hash_eq(stored, &code_hash))?;
    let Some(record) = consumed else {
        return Err(ApiError::unauthorized("invalid_exchange_code", "exchange code is invalid or expired"));
    };
    if !request.code_verifier.is_some_and(|v| hash_eq(&record.code_challenge, &sha256_hex(v.as_bytes()))) {
        return Err(ApiError::unauthorized("invalid_exchange_code", "exchange code is invalid or expired"));
    }
    let user = state
        .db
        .find_user_by_id(record.user_id)?
        .ok_or_else(|| ApiError::unauthorized("invalid_exchange_code", "exchange code user no longer exists"))?;
    let (session_id, session_token, session_hash) = new_token_pair()?;
    let expires_at = now.saturating_add(state.config.session_ttl_secs);
    state
        .db
        .create_session(&session_id, &session_hash, user.id, now, expires_at)?;
    let mut response = Json(ExchangeResponse {
        token: session_token,
        token_type: "bearer",
        expires_at,
        user: PublicUser::from(&user),
    })
    .into_response();
    response.headers_mut().insert(header::CACHE_CONTROL, HeaderValue::from_static("no-store"));
    // Suppress unused header map warning while keeping the extractor for symmetry.
    let _ = headers;
    Ok(response)
}
