mod common;

use common::*;

fn good_start() -> String {
    let challenge = gtcore::sha256_hex(VERIFIER.as_bytes());
    format!("/auth/github/start?redirect_uri=http%3A%2F%2F127.0.0.1%3A45678%2Fcb&state=clientstate123&code_challenge={challenge}")
}

#[tokio::test]
async fn oauth_start_callback_exchange_happy_path_and_secret_hygiene() {
    let h = start_harness("auth-happy").await;
    let token = h.login("code-happy", "100", "alice").await;
    assert!(token.contains('.'));
    let secret = h.state.config.github_client_secret.clone();
    // The server secret never appears in API responses or the SQLite database.
    let exchange = http(
        &h.base,
        "POST",
        "/auth/exchange",
        None,
        Some(br#"{"code":"bogus"}"#.to_vec()),
        Some("application/json"),
    )
    .await;
    assert_eq!(exchange.status, 401);
    assert!(!String::from_utf8_lossy(&exchange.body).contains(&secret));
    assert!(!format!("{:?}", h.state.config).contains(&secret));
    let db_bytes = std::fs::read(&h.state.config.db_path).unwrap();
    assert!(!db_bytes.windows(secret.len()).any(|w| w == secret.as_bytes()));
    let token_bytes = token.as_bytes();
    assert!(!db_bytes.windows(token_bytes.len()).any(|w| w == token_bytes));
    let id = token.split_once('.').unwrap().0;
    let stored: String = h
        .state
        .db
        .conn()
        .query_row("SELECT token_hash FROM sessions WHERE id = ?1", [id], |r| r.get(0))
        .unwrap();
    assert_eq!(stored, gtcore::sha256_hex(token.as_bytes()));
    assert_ne!(stored, token);
}

#[tokio::test]
async fn oauth_bad_state_code_reuse_and_session_expiry() {
    let h = start_harness("auth-errors").await;
    let bad_state = http(&h.base, "GET", "/auth/github/callback?code=x&state=unknown", None, None, None).await;
    assert_eq!(bad_state.status, 400);
    assert_eq!(bad_state.json()["error"]["code"], "oauth_bad_state");

    let bad_redirect = http(
        &h.base,
        "GET",
        "/auth/github/start?redirect_uri=http%3A%2F%2Fevil.example%2Fcb&state=clientstate123&code_challenge=x",
        None,
        None,
        None,
    )
    .await;
    assert_eq!(bad_redirect.status, 400);
    assert_eq!(bad_redirect.json()["error"]["code"], "invalid_redirect_uri");

    // Valid state but mock GitHub rejects the code.
    let start = http(
        &h.base,
        "GET",
        &good_start(),
        None,
        None,
        None,
    )
    .await;
    assert_eq!(start.status, 302);
    let flow = query_params(start.header("location").unwrap()).get("state").cloned().unwrap();
    let bad_code = http(
        &h.base,
        "GET",
        &format!("/auth/github/callback?code=not-a-code&state={flow}"),
        None,
        None,
        None,
    )
    .await;
    assert_eq!(bad_code.status, 401);
    assert_eq!(bad_code.json()["error"]["code"], "oauth_failed");

    // Bad exchange code and one-time reuse.
    let bad_exchange = http(
        &h.base,
        "POST",
        "/auth/exchange",
        None,
        Some(br#"{"code":"nope"}"#.to_vec()),
        Some("application/json"),
    )
    .await;
    assert_eq!(bad_exchange.status, 401);
    assert_eq!(bad_exchange.json()["error"]["code"], "invalid_exchange_code");

    h.mock.add_code("reuse-code", "100", "alice");
    let start2 = http(
        &h.base,
        "GET",
        &good_start(),
        None,
        None,
        None,
    )
    .await;
    let flow2 = query_params(start2.header("location").unwrap()).get("state").cloned().unwrap();
    let cb = http(
        &h.base,
        "GET",
        &format!("/auth/github/callback?code=reuse-code&state={flow2}"),
        None,
        None,
        None,
    )
    .await;
    let loopback = cb.header("location").unwrap().to_string();
    let exchange_code = query_params(&loopback).get("code").cloned().unwrap();
    let body = serde_json::json!({"code": exchange_code, "code_verifier": VERIFIER}).to_string().into_bytes();
    let first = http(&h.base, "POST", "/auth/exchange", None, Some(body.clone()), Some("application/json")).await;
    assert_eq!(first.status, 200);
    let token = first.json()["token"].as_str().unwrap().to_string();
    let second = http(&h.base, "POST", "/auth/exchange", None, Some(body), Some("application/json")).await;
    assert_eq!(second.status, 401);

    // Expire the session and confirm it is rejected.
    let session_id = token.split_once('.').unwrap().0;
    h.state
        .db
        .set_session_expiry_for_test(session_id, repo_server::config::now_unix() - 1)
        .unwrap();
    let expired = http(&h.base, "POST", "/mods", Some(&token), Some(Vec::new()), Some("application/octet-stream")).await;
    assert_eq!(expired.status, 401);
    assert_eq!(expired.json()["error"]["code"], "invalid_token");
}

#[tokio::test]
async fn auth_start_rate_limit() {
    let h = start_harness_with("auth-rate", |config| config.start_rate_limit = 1).await;
    let path = &good_start();
    let first = http(&h.base, "GET", path, None, None, None).await;
    assert_eq!(first.status, 302);
    let second = http(&h.base, "GET", path, None, None, None).await;
    assert_eq!(second.status, 429);
    assert_eq!(second.json()["error"]["code"], "rate_limited");
}


#[tokio::test]
async fn github_urls_are_allowlisted_and_mock_mode_is_explicit() {
    let root = common::temp_root("url-config");
    let mut config = repo_server::config::Config::for_mock(&root, "http://127.0.0.1:9", "id", "secret");
    assert!(config.validate().is_ok());
    assert_eq!(repo_server::state::build_http_agent().config().max_redirects(), 0);
    assert!(repo_server::state::build_http_agent().config().timeouts().global.is_some());

    config.allow_insecure_mock = false;
    assert!(config.validate().is_err(), "plain-http mock URLs must require explicit mock mode");
    config.allow_insecure_mock = true;
    config.github_token_url = "https://evil.example/login/oauth/access_token".to_string();
    assert!(config.validate().is_err(), "non-GitHub host must be rejected");
    config.github_token_url = "https://user@github.com/login/oauth/access_token".to_string();
    assert!(config.validate().is_err(), "userinfo must be rejected");
    config.github_token_url = "http://169.254.169.254/login/oauth/access_token".to_string();
    assert!(config.validate().is_err(), "absolute non-loopback HTTP URL must be rejected");
    config.github_token_url = "https://github.com/login/oauth/access_token".to_string();
    config.github_user_url = "https://api.github.com/user".to_string();
    config.github_authorize_url = "https://github.com/login/oauth/authorize".to_string();
    config.allow_insecure_mock = false;
    assert!(config.validate().is_ok());
    config.admin_ids.insert("alice".to_string());
    assert!(config.validate().is_err(), "admin ids must be numeric GitHub ids");
}

#[tokio::test]
async fn callback_rate_limit_rejects_floods_before_state_lookup() {
    let h = start_harness_with("callback-rate", |config| config.callback_rate_limit = 1).await;
    let first = http(&h.base, "GET", "/auth/github/callback?code=x&state=unknown", None, None, None).await;
    assert_eq!(first.status, 400);
    let second = http(&h.base, "GET", "/auth/github/callback?code=x&state=unknown", None, None, None).await;
    assert_eq!(second.status, 429);
    assert_eq!(second.json()["error"]["code"], "rate_limited");
}
