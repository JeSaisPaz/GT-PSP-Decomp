#![allow(dead_code)]

use std::collections::HashMap;
use std::fs;
use std::io::{Read, Write};
use std::net::{Shutdown, TcpListener, TcpStream};
use std::path::PathBuf;
use std::sync::atomic::{AtomicU64, AtomicUsize, Ordering};
use std::sync::{Arc, Mutex};

use axum::body::Bytes;
use axum::extract::State;
use axum::http::{HeaderMap, StatusCode};
use axum::response::{IntoResponse, Response};
use axum::routing::{get, post};
use axum::{Json, Router};
use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtcore::package::pack_dir;
use gtcore::sha256_hex;
use repo_server::build_router;
use repo_server::config::Config;
use repo_server::state::AppState;

pub const VERIFIER: &str = "a-secret-only-the-launcher-has";
pub const TEST_CLIENT_ID: &str = "mock-client";
pub const TEST_CLIENT_SECRET: &str = "mock-secret";
pub const MOD_MANIFEST_BASE: &str = "author = \"test author\"\ngame = \"UCES01245@2.00\"\napi = \"^1\"\n";

static COUNTER: AtomicUsize = AtomicUsize::new(0);

pub fn temp_root(name: &str) -> PathBuf {
    let n = COUNTER.fetch_add(1, Ordering::SeqCst);
    let root = std::env::temp_dir().join(format!("gt-repo-server-{}-{}-{name}", std::process::id(), n));
    let _ = fs::remove_dir_all(&root);
    fs::create_dir_all(&root).unwrap();
    root
}

#[derive(Clone)]
pub struct MockGitHub {
    pub base: String,
    state: Arc<MockState>,
    client_id: String,
    client_secret: String,
}

struct MockState {
    client_id: String,
    client_secret: String,
    codes: Mutex<HashMap<String, (String, String)>>,
    tokens: Mutex<HashMap<String, (String, String)>>,
}

fn parse_form(text: &str) -> HashMap<String, String> {
    let mut out = HashMap::new();
    for pair in text.split('&') {
        if let Some((k, v)) = pair.split_once('=') {
            out.insert(percent_decode(k), percent_decode(v));
        }
    }
    out
}

async fn mock_token(State(state): State<Arc<MockState>>, body: Bytes) -> Response {
    let form = parse_form(&String::from_utf8_lossy(&body));
    if form.get("client_id").map(String::as_str) != Some(state.client_id.as_str())
        || form.get("client_secret").map(String::as_str) != Some(state.client_secret.as_str())
    {
        return (StatusCode::BAD_REQUEST, Json(serde_json::json!({"error": "invalid_client"}))).into_response();
    }
    let code = form.get("code").cloned().unwrap_or_default();
    let Some((id, login)) = state.codes.lock().unwrap().get(&code).cloned() else {
        return (StatusCode::BAD_REQUEST, Json(serde_json::json!({"error": "bad_verification_code"}))).into_response();
    };
    let token = format!("mock-access-{code}");
    state.tokens.lock().unwrap().insert(token.clone(), (id, login));
    (StatusCode::OK, Json(serde_json::json!({"access_token": token, "token_type": "bearer"}))).into_response()
}

async fn mock_user(State(state): State<Arc<MockState>>, headers: HeaderMap) -> Response {
    let Some(token) = headers
        .get("authorization")
        .and_then(|v| v.to_str().ok())
        .and_then(|v| v.strip_prefix("Bearer "))
    else {
        return (StatusCode::UNAUTHORIZED, Json(serde_json::json!({"message": "Bad credentials"}))).into_response();
    };
    let Some((id, login)) = state.tokens.lock().unwrap().get(token).cloned() else {
        return (StatusCode::UNAUTHORIZED, Json(serde_json::json!({"message": "Bad credentials"}))).into_response();
    };
    let id_value = match id.parse::<i64>() {
        Ok(n) => serde_json::json!(n),
        Err(_) => serde_json::json!(id),
    };
    (StatusCode::OK, Json(serde_json::json!({"id": id_value, "login": login}))).into_response()
}

impl MockGitHub {
    pub async fn spawn() -> Self {
        let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await.unwrap();
        let addr = listener.local_addr().unwrap();
        let state = Arc::new(MockState {
            client_id: TEST_CLIENT_ID.to_string(),
            client_secret: TEST_CLIENT_SECRET.to_string(),
            codes: Mutex::new(HashMap::new()),
            tokens: Mutex::new(HashMap::new()),
        });
        let router = Router::new()
            .route("/login/oauth/access_token", post(mock_token))
            .route("/user", get(mock_user))
            .route("/login/oauth/authorize", get(|| async { Json(serde_json::json!({"ok": true})) }))
            .with_state(state.clone());
        tokio::spawn(async move {
            let _ = axum::serve(listener, router).await;
        });
        Self {
            base: format!("http://{addr}"),
            state,
            client_id: TEST_CLIENT_ID.to_string(),
            client_secret: TEST_CLIENT_SECRET.to_string(),
        }
    }

    pub fn add_code(&self, code: &str, github_id: &str, login: &str) {
        self.state
            .codes
            .lock()
            .unwrap()
            .insert(code.to_string(), (github_id.to_string(), login.to_string()));
    }
}

pub struct Harness {
    pub state: Arc<AppState>,
    pub base: String,
    pub mock: MockGitHub,
    pub root: PathBuf,
}

pub async fn start_harness(name: &str) -> Harness {
    start_harness_with(name, |_| {}).await
}

pub async fn start_harness_with<F: FnOnce(&mut Config)>(name: &str, configure: F) -> Harness {
    let root = temp_root(name);
    let mock = MockGitHub::spawn().await;
    let mut config = Config::for_mock(&root, &mock.base, TEST_CLIENT_ID, TEST_CLIENT_SECRET);
    config.admin_ids.insert("42".to_string());
    configure(&mut config);
    let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await.unwrap();
    let addr = listener.local_addr().unwrap();
    config.public_url = format!("http://{addr}");
    let state = AppState::new(config).unwrap();
    serve(listener, state.clone());
    Harness {
        state,
        base: format!("http://{addr}"),
        mock,
        root,
    }
}

/// The longest any request has taken.
pub static LONGEST_REQUEST: Mutex<std::time::Duration> = Mutex::new(std::time::Duration::ZERO);

async fn timed(request: axum::extract::Request, next: axum::middleware::Next) -> Response {
    let started = std::time::Instant::now();
    let response = next.run(request).await;
    let mut longest = LONGEST_REQUEST.lock().unwrap();
    *longest = started.elapsed().max(*longest);
    response
}

fn serve(listener: tokio::net::TcpListener, state: Arc<AppState>) {
    let stall = std::time::Duration::from_secs(state.config.stall_secs);
    let router = build_router(state).layer(axum::middleware::from_fn(timed));
    tokio::spawn(async move {
        repo_server::serve::serve(listener, router, stall, std::future::pending()).await;
    });
}

pub fn percent_encode(input: &str) -> String {
    let mut out = String::new();
    for b in input.bytes() {
        if b.is_ascii_alphanumeric() || matches!(b, b'-' | b'_' | b'.' | b'~') {
            out.push(b as char);
        } else {
            out.push_str(&format!("%{b:02X}"));
        }
    }
    out
}

pub fn percent_decode(input: &str) -> String {
    let bytes = input.as_bytes();
    let mut out = Vec::new();
    let mut i = 0;
    while i < bytes.len() {
        if bytes[i] == b'%' && i + 2 < bytes.len() {
            if let Ok(v) = u8::from_str_radix(&input[i + 1..i + 3], 16) {
                out.push(v);
                i += 3;
                continue;
            }
        }
        out.push(bytes[i]);
        i += 1;
    }
    String::from_utf8_lossy(&out).into_owned()
}

pub fn query_params(url: &str) -> HashMap<String, String> {
    let mut out = HashMap::new();
    let Some((_, query)) = url.split_once('?') else {
        return out;
    };
    for pair in query.split('&') {
        if let Some((k, v)) = pair.split_once('=') {
            out.insert(percent_decode(k), percent_decode(v));
        }
    }
    out
}

#[derive(Debug)]
pub struct HttpResponse {
    pub status: u16,
    pub headers: HashMap<String, String>,
    pub body: Vec<u8>,
}

impl HttpResponse {
    pub fn header(&self, name: &str) -> Option<&str> {
        self.headers.get(&name.to_ascii_lowercase()).map(String::as_str)
    }

    pub fn json(&self) -> serde_json::Value {
        serde_json::from_slice(&self.body).unwrap_or_else(|e| {
            panic!("response body is not JSON ({e}): {}", String::from_utf8_lossy(&self.body))
        })
    }
}

fn collect_response(mut response: ureq::http::Response<ureq::Body>) -> HttpResponse {
    let status = response.status().as_u16();
    let mut headers = HashMap::new();
    for (name, value) in response.headers().iter() {
        if let Ok(text) = value.to_str() {
            headers.insert(name.as_str().to_ascii_lowercase(), text.to_string());
        }
    }
    let body = response.body_mut().read_to_vec().unwrap_or_default();
    HttpResponse { status, headers, body }
}

pub async fn http(
    base: &str,
    method: &str,
    path: &str,
    token: Option<&str>,
    body: Option<Vec<u8>>,
    content_type: Option<&str>,
) -> HttpResponse {
    let base = base.to_string();
    let method = method.to_string();
    let path = path.to_string();
    let token = token.map(str::to_string);
    let content_type = content_type.map(str::to_string);
    tokio::task::spawn_blocking(move || {
        let agent: ureq::Agent = ureq::Agent::config_builder()
            .http_status_as_error(false)
            .max_redirects(0)
            .build()
            .into();
        let url = format!("{base}{path}");
        let with_headers = |mut req: ureq::RequestBuilder<ureq::typestate::WithoutBody>| {
            if let Some(token) = &token {
                req = req.header("Authorization", &format!("Bearer {token}"));
            }
            req
        };
        let response = match (method.as_str(), body) {
            ("GET", None) => with_headers(agent.get(&url)).call(),
            ("POST", Some(bytes)) => {
                let mut req = agent.post(&url);
                if let Some(token) = &token {
                    req = req.header("Authorization", &format!("Bearer {token}"));
                }
                req = req.header("Content-Type", content_type.as_deref().unwrap_or("application/json"));
                req.send(bytes.as_slice())
            }
            ("POST", None) => {
                let mut req = agent.post(&url);
                if let Some(token) = &token {
                    req = req.header("Authorization", &format!("Bearer {token}"));
                }
                req.send_empty()
            }
            ("PATCH", Some(bytes)) => {
                let mut req = agent.patch(&url);
                if let Some(token) = &token {
                    req = req.header("Authorization", &format!("Bearer {token}"));
                }
                req = req.header("Content-Type", content_type.as_deref().unwrap_or("application/json"));
                req.send(bytes.as_slice())
            }
            ("PATCH", None) => {
                let mut req = agent.patch(&url);
                if let Some(token) = &token {
                    req = req.header("Authorization", &format!("Bearer {token}"));
                }
                req.send_empty()
            }
            ("PUT", Some(bytes)) => {
                let mut req = agent.put(&url);
                if let Some(token) = &token {
                    req = req.header("Authorization", &format!("Bearer {token}"));
                }
                req.header("Content-Type", content_type.as_deref().unwrap_or("application/json")).send(bytes.as_slice())
            }
            other => panic!("unsupported test request {other:?}"),
        }
        .unwrap_or_else(|e| panic!("HTTP request to {url} failed: {e}"));
        collect_response(response)
    })
    .await
    .unwrap()
}

/// A request with JSON and headers, by any method.
pub async fn call(
    base: &str,
    method: &str,
    path: &str,
    token: Option<&str>,
    body: Option<serde_json::Value>,
    headers: &[(&str, &str)],
) -> HttpResponse {
    let mut request = ureq::http::Request::builder().method(method).uri(format!("{base}{path}"));
    if let Some(token) = token {
        request = request.header("Authorization", format!("Bearer {token}"));
    }
    if body.is_some() {
        request = request.header("Content-Type", "application/json");
    }
    for (name, value) in headers {
        request = request.header(*name, *value);
    }
    let body = body.map(|json| json.to_string()).unwrap_or_default();
    let request = request.body(body).unwrap();
    tokio::task::spawn_blocking(move || {
        let agent: ureq::Agent = ureq::Agent::config_builder()
            .http_status_as_error(false)
            .max_redirects(0)
            .allow_non_standard_methods(true)
            .build()
            .into();
        collect_response(agent.run(request).unwrap())
    })
    .await
    .unwrap()
}

impl Harness {
    pub async fn login(&self, code: &str, github_id: &str, login: &str) -> String {
        self.mock.add_code(code, github_id, login);
        let nonce = "client-state-123456";
        let redirect = "http://127.0.0.1:45678/cb";
        let start_path = format!(
            "/auth/github/start?redirect_uri={}&state={}&code_challenge={}",
            percent_encode(redirect),
            percent_encode(nonce),
            sha256_hex(VERIFIER.as_bytes())
        );
        let start = http(&self.base, "GET", &start_path, None, None, None).await;
        assert_eq!(start.status, 302, "start failed: {}", String::from_utf8_lossy(&start.body));
        let authorize_location = start.header("location").unwrap();
        let flow_state = query_params(authorize_location).get("state").cloned().unwrap();
        assert!(!flow_state.is_empty());
        let cb_path = format!(
            "/auth/github/callback?code={}&state={}",
            percent_encode(code),
            percent_encode(&flow_state)
        );
        let callback = http(&self.base, "GET", &cb_path, None, None, None).await;
        assert_eq!(callback.status, 302, "callback failed: {}", String::from_utf8_lossy(&callback.body));
        let loopback = callback.header("location").unwrap();
        assert!(loopback.starts_with(redirect));
        let params = query_params(loopback);
        assert_eq!(params.get("state").map(String::as_str), Some(nonce));
        let exchange_code = params.get("code").cloned().unwrap();
        let exchange = http(
            &self.base,
            "POST",
            "/auth/exchange",
            None,
            Some(serde_json::json!({"code": exchange_code, "code_verifier": VERIFIER}).to_string().into_bytes()),
            Some("application/json"),
        )
        .await;
        assert_eq!(exchange.status, 200, "exchange failed: {}", String::from_utf8_lossy(&exchange.body));
        let value = exchange.json();
        value["token"].as_str().unwrap().to_string()
    }
}

pub fn make_mod_dir(
    root: &std::path::Path,
    name: &str,
    id: &str,
    version: &str,
    extra_toml: &str,
    extra_files: &[(&str, &[u8])],
) -> PathBuf {
    let dir = root.join(format!("modsrc-{name}"));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(dir.join("scripts")).unwrap();
    fs::create_dir_all(dir.join("build/adc/scripts")).unwrap();
    let toml = format!(
        "id = \"{id}\"\nname = \"{id} mod\"\nversion = \"{version}\"\n{MOD_MANIFEST_BASE}{extra_toml}"
    );
    fs::write(dir.join("mod.toml"), toml).unwrap();
    fs::write(dir.join("scripts/main.ts"), b"export function main(): void {}\n").unwrap();
    fs::write(dir.join("build/adc/scripts/main.adc"), b"ADCH012\0mod-authored").unwrap();
    for (rel, bytes) in extra_files {
        let path = dir.join(rel);
        if let Some(parent) = path.parent() {
            fs::create_dir_all(parent).unwrap();
        }
        fs::write(path, bytes).unwrap();
    }
    dir
}

pub fn make_package(
    root: &std::path::Path,
    name: &str,
    id: &str,
    version: &str,
    extra_toml: &str,
    extra_files: &[(&str, &[u8])],
) -> Vec<u8> {
    let dir = make_mod_dir(root, name, id, version, extra_toml, extra_files);
    let out = root.join(format!("{name}-{version}.gtmod"));
    pack_dir(&dir, &out).unwrap();
    fs::read(out).unwrap()
}

pub fn make_bomb_package(root: &std::path::Path, id: &str, version: &str) -> Vec<u8> {
    let toml = format!(
        "id = \"{id}\"\nname = \"bomb\"\nversion = \"{version}\"\n{MOD_MANIFEST_BASE}"
    );
    let out = root.join("bomb.gtmod");
    let entries = vec![
        ZipInput { name: "mod.toml".to_string(), data: toml.into_bytes(), deflate: true },
        ZipInput { name: "scripts/bomb.ts.zst".to_string(), data: vec![b'A'; 5 * 1024 * 1024], deflate: true },
    ];
    write_zip_atomic(&out, &entries, &Limits::default()).unwrap();
    fs::read(out).unwrap()
}

pub fn count_stored_packages(root: &std::path::Path) -> usize {
    let mut count = 0;
    fn walk(dir: &std::path::Path, count: &mut usize) {
        if let Ok(entries) = fs::read_dir(dir) {
            for entry in entries.flatten() {
                let path = entry.path();
                if path.is_dir() {
                    walk(&path, count);
                } else if path.extension().and_then(|e| e.to_str()) == Some("gtmod") {
                    *count += 1;
                }
            }
        }
    }
    walk(&root.join("storage"), &mut count);
    count
}

impl Harness {
    /// What another start of the server makes of the files and the database; it listens on an address of its own.
    pub async fn restart(&mut self) {
        self.state.stopping.store(true, Ordering::SeqCst);
        // What is under way hears of it.
        while !self.state.uploading.lock().unwrap().is_empty() {
            tokio::time::sleep(std::time::Duration::from_millis(20)).await;
        }
        let listener = tokio::net::TcpListener::bind("127.0.0.1:0").await.unwrap();
        self.base = format!("http://{}", listener.local_addr().unwrap());
        self.state = AppState::new(self.state.config.clone()).unwrap();
        serve(listener, self.state.clone());
    }

    /// The owner approves a version (the HTTP route is exercised in tests/review.rs).
    pub fn approve(&self, id: &str, version: &str) {
        let owner = self.state.db.upsert_user("42", "admin", true, 0).unwrap();
        self.state.db.review(id, version, owner.id, true, "approve", "ok", 0).unwrap();
    }
}

/// A picture that differs with `shade`, marked with a text by `gtmod`'s encoder.
pub fn marked_png(width: u32, height: u32, shade: u8) -> Vec<u8> {
    let pixels = [shade, shade, shade, 255].repeat((width * height) as usize);
    gtcore::picture::encode(&pixels, width, height).unwrap()
}

/// The same without the text.
pub fn png(width: u32, height: u32, shade: u8) -> Vec<u8> {
    let mut png = marked_png(width, height, shade);
    let at = png.windows(4).position(|name| name == b"tEXt").unwrap() - 4;
    let length = u32::from_be_bytes(png[at..at + 4].try_into().unwrap()) as usize;
    png.drain(at..at + 12 + length);
    png
}

/// Bytes that do not compress.
pub fn noise(len: usize, seed: u64) -> Vec<u8> {
    let mut x = 0x2545_f491_4f6c_dd1du64 ^ seed;
    let mut out = Vec::with_capacity(len + 8);
    while out.len() < len {
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        out.extend_from_slice(&x.to_le_bytes());
    }
    out.truncate(len);
    out
}

/// What stands between a program and the server.
pub struct Proxy {
    pub base: String,
    /// Bytes that passed from the program, and to it.
    pub sent: Arc<AtomicU64>,
    pub got: Arc<AtomicU64>,
}

/// Passes everything on to the server. The first connection to pass its limit, on the way there or back, is dropped,
/// once for each way.
pub fn proxy(server: &str, cut_sent: Option<u64>, cut_got: Option<u64>) -> Proxy {
    let listener = TcpListener::bind("127.0.0.1:0").unwrap();
    let base = format!("http://{}", listener.local_addr().unwrap());
    let server = server.strip_prefix("http://").unwrap().to_string();
    let (sent, got) = (Arc::new(AtomicU64::new(0)), Arc::new(AtomicU64::new(0)));
    let proxy = Proxy { base, sent: Arc::clone(&sent), got: Arc::clone(&got) };
    let (cut_sent, cut_got) = (Arc::new(Mutex::new(cut_sent)), Arc::new(Mutex::new(cut_got)));
    std::thread::spawn(move || {
        for client in listener.incoming() {
            let (Ok(client), Ok(server)) = (client, TcpStream::connect(&server)) else { continue };
            let ways = [
                (client.try_clone().unwrap(), server.try_clone().unwrap(), &sent, &cut_sent),
                (server, client, &got, &cut_got),
            ];
            for (from, to, count, cut) in ways {
                let (count, cut) = (Arc::clone(count), Arc::clone(cut));
                std::thread::spawn(move || pass(from, to, &count, &cut));
            }
        }
    });
    proxy
}

fn pass(mut from: TcpStream, mut to: TcpStream, count: &AtomicU64, cut: &Mutex<Option<u64>>) {
    let mut piece = [0; 64 * 1024];
    while let Ok(read @ 1..) = from.read(&mut piece) {
        let all = count.fetch_add(read as u64, Ordering::Relaxed) + read as u64;
        let cuts = cut.lock().unwrap().take_if(|cut| all > *cut).is_some();
        if cuts || to.write_all(&piece[..read]).is_err() {
            break;
        }
    }
    let _ = from.shutdown(Shutdown::Both);
    let _ = to.shutdown(Shutdown::Both);
}
