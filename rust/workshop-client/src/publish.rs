//! Publishing: sign in to the mod server, then send a mod folder. The sign-in is the loopback flow
//! (the system's browser signs in on the Workshop's site, by password or GitHub, and comes back to a
//! port of ours). The session holds the token; whether it is written down is the caller's choice (the
//! launcher keeps it in memory).

use std::collections::hash_map::RandomState;
use std::hash::{BuildHasher, Hasher};
use std::io::{self, BufRead, BufReader, Read, Write};
use std::net::{TcpListener, TcpStream};
use std::path::Path;
use std::time::{Duration, Instant};

use gtcore::job::Job;
use gtcore::package::pack_dir;
use gtcore::scan::ScanViolation;
use gtcore::{CoreError, Manifest, Result, sha256_hex};
use serde::{Deserialize, Serialize};

use crate::source::{HttpSource, RemoteMod, percent_encode};

pub const E_SIGN_IN: &str = "E_SIGN_IN";
pub const E_PUBLISH: &str = "E_PUBLISH";
/// The version is on the Workshop already.
pub const E_VERSION_SENT: &str = "E_VERSION_SENT";
/// Another author's mod has the id.
pub const E_ID_TAKEN: &str = "E_ID_TAKEN";
/// The account has no GitHub account linked, which sending a mod needs; the message is [`ACCOUNT_PAGE`].
pub const E_GITHUB_NEEDED: &str = "E_GITHUB_NEEDED";
/// Where an account of the Workshop links GitHub.
pub const ACCOUNT_PAGE: &str = "https://gtbeyond.android-dev-network.win/account";
/// How long the player has to finish signing in in the browser.
const SIGN_IN_TIME: Duration = Duration::from_secs(15 * 60);

/// A sign-in at one server. Its token gives the account's rights: keep it as such.
#[derive(Serialize, Deserialize)]
pub struct Session {
    token: String,
    /// The account's name, as everybody sees it: what a mod's `publisher` is compared with.
    pub login: String,
    /// Seconds since 1970 when the server forgets it; 0 when the server does not say.
    #[serde(default)]
    pub expires_at: i64,
}

/// The server's no.
#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct Refusal {
    /// The HTTP status; 401 says to sign in again.
    pub status: u16,
    /// The server's code, `scan_rejected`; empty when it sent none.
    pub code: String,
    pub message: String,
    /// What the scan of the package found.
    pub violations: Vec<ScanViolation>,
}

impl Refusal {
    fn new(status: u16, answer: &[u8]) -> Refusal {
        let value: serde_json::Value = serde_json::from_slice(answer).unwrap_or_default();
        let text = |key: &str| value["error"][key].as_str().unwrap_or_default().to_string();
        let violations = serde_json::from_value(value["scan"]["violations"].clone()).unwrap_or_default();
        Refusal { status, code: text("code"), message: text("message"), violations }
    }

    /// The server wants the account to link GitHub first.
    pub fn needs_github(&self) -> bool {
        self.status == 403 && self.code == "github_needed"
    }

    /// One sentence: what the scan found, with the files, else the server's message.
    pub fn reason(&self) -> String {
        let found = self.violations.iter().map(|v| format!("{}: {}", v.path, v.message)).collect::<Vec<_>>().join("; ");
        match (found.is_empty(), self.message.is_empty()) {
            (false, _) => found,
            (true, false) => self.message.clone(),
            (true, true) => format!("the server answered {}", self.status),
        }
    }
}

/// What became of a mod that was sent.
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Sent {
    Taken(Published),
    Refused(Refusal),
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct Published {
    pub id: String,
    pub version: String,
    /// `pending`, `approved` or `rejected`.
    pub review_state: String,
    pub review_reason: Option<String>,
}

/// One version the player has sent, and what became of it.
#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct Submission {
    pub id: String,
    pub name: String,
    pub version: String,
    pub review_state: String,
    pub review_reason: Option<String>,
    pub pulled: bool,
    /// Why the server last took nothing from the mod's GitHub repository; `None` when all is well or it has none.
    pub github_error: Option<String>,
    /// What became of the mod's page: `none`, `pending`, `live`, `rejected` or `hidden`; `None` from an older server.
    pub page_state: Option<String>,
    /// The owner's words about a page he refused or took off.
    pub page_reason: Option<String>,
}

/// A mod's page on the Workshop, as `PUT /mods/{id}/page` takes it.
#[derive(Debug, Clone, Default, PartialEq, Eq, Serialize)]
pub struct Page {
    pub bio: String,
    /// `#rrggbb`.
    pub accent: Option<String>,
    /// YouTube links or ids.
    pub videos: Vec<String>,
    /// The SHA-256 of each picture: [`send_page`] writes them from the pictures it is given.
    pub shots: Vec<String>,
    /// `owner/name` or its address on github.com.
    pub repository: Option<String>,
}

/// Sends the page of our mod `id`, whose pictures are `shots` (PNG) in this order; only those the server does not have
/// go over the wire. The answer is `live`, or `pending` while the owner has not approved the page.
pub fn send_page(
    server: &str,
    session: &Session,
    id: &str,
    page: &Page,
    shots: &[Vec<u8>],
    job: &Job,
) -> Result<std::result::Result<String, Refusal>> {
    #[derive(Deserialize)]
    struct Kept {
        state: String,
    }
    let failed = |why: String| CoreError::new(E_PUBLISH, why);
    let source = HttpSource::new(server, same_job(job))?;
    let at = format!("mods/{}/page", percent_encode(id));
    let total = shots.iter().map(|shot| shot.len() as u64).sum();
    let mut done = 0;
    let mut page = Page { shots: Vec::with_capacity(shots.len()), ..page.clone() };
    for shot in shots {
        job.check()?;
        let hash = sha256_hex(shot);
        let address = format!("{at}/shots/{hash}");
        match source.head_signed(&address, &session.token)? {
            200 => {}
            404 => {
                let (status, answer) = source.put(&address, &session.token, "image/png", shot)?;
                if !matches!(status, 200 | 201) {
                    return Ok(Err(Refusal::new(status, &answer)));
                }
            }
            status => return Ok(Err(Refusal::new(status, &[]))),
        }
        done += shot.len() as u64;
        job.report(done, total);
        page.shots.push(hash);
    }
    job.check()?;
    let body = serde_json::to_vec(&page).expect("serializes");
    let (status, answer) = source.put(&at, &session.token, "application/json", &body)?;
    if status != 200 {
        return Ok(Err(Refusal::new(status, &answer)));
    }
    let kept: Kept = serde_json::from_slice(&answer).map_err(|e| failed(e.to_string()))?;
    Ok(Ok(kept.state))
}

/// What the server says about a version's review.
#[derive(Deserialize)]
struct Review {
    #[serde(default)]
    version: String,
    #[serde(default = "pending")]
    review_state: String,
    #[serde(default)]
    review_reason: Option<String>,
    #[serde(default)]
    pulled: bool,
}

fn pending() -> String {
    "pending".to_string()
}

/// Every version of every mod of the player, whatever its review says.
pub fn mine(server: &str, session: &Session, job: &Job) -> Result<Vec<Submission>> {
    submissions(server, session, job)?.map_err(|refused| CoreError::new(E_PUBLISH, refused.reason()))
}

/// [`mine`], with the server's no (a session that has ended) told apart from other failures.
pub fn submissions(server: &str, session: &Session, job: &Job) -> Result<std::result::Result<Vec<Submission>, Refusal>> {
    #[derive(Deserialize)]
    struct Mine {
        mods: Vec<Own>,
    }
    #[derive(Deserialize)]
    struct Own {
        mod_data: RemoteMod,
        versions: Vec<Review>,
        #[serde(default)]
        github_error: Option<String>,
        #[serde(default)]
        page_state: Option<String>,
        #[serde(default)]
        page_reason: Option<String>,
    }
    let failed = |why: String| CoreError::new(E_PUBLISH, why);
    let source = HttpSource::new(server, same_job(job))?;
    let (status, answer) = source.get_signed("me/mods", &session.token)?;
    if status != 200 {
        return Ok(Err(Refusal::new(status, &answer)));
    }
    let mine: Mine = serde_json::from_slice(&answer).map_err(|e| failed(e.to_string()))?;
    Ok(Ok(mine
        .mods
        .into_iter()
        .flat_map(|own| {
            let (id, name) = (own.mod_data.id, own.mod_data.name);
            let (github_error, page_state, page_reason) = (own.github_error, own.page_state, own.page_reason);
            own.versions.into_iter().map(move |v| Submission {
                id: id.clone(),
                name: name.clone(),
                version: v.version,
                review_state: v.review_state,
                review_reason: v.review_reason,
                pulled: v.pulled,
                github_error: github_error.clone(),
                page_state: page_state.clone(),
                page_reason: page_reason.clone(),
            })
        })
        .collect()))
}

/// What the Workshop will say no to, known before anything is sent: `sent` (the answer of [`mine`]) has this version
/// already, or the id is another author's mod.
pub fn obstacles(
    server: &str,
    session: &Session,
    manifest: &Manifest,
    sent: &[Submission],
    job: &Job,
) -> Result<Vec<CoreError>> {
    let mut found = Vec::new();
    let mut ours = sent.iter().filter(|s| s.id == manifest.id).peekable();
    if ours.peek().is_none() {
        let listed = HttpSource::new(server, same_job(job))?.detail(&manifest.id)?;
        if let Some(other) = listed.and_then(|m| m.publisher).filter(|publisher| *publisher != session.login) {
            let message = format!("'{}' is the id of a mod by {other}; choose another id", manifest.id);
            found.push(CoreError::new(E_ID_TAKEN, message));
        }
    } else if ours.any(|s| s.version == manifest.version) {
        let message = format!("version {} is on the Workshop already; raise the version", manifest.version);
        found.push(CoreError::new(E_VERSION_SENT, message));
    }
    Ok(found)
}

/// A second handle on `job`: the same cancel flag, no progress.
fn same_job(job: &Job) -> Job {
    Job::with_cancel(job.cancel.clone(), |_, _| {})
}

fn sign_in_failed(why: impl std::fmt::Display) -> CoreError {
    CoreError::new(E_SIGN_IN, format!("signing in did not work: {why}"))
}

fn nonce() -> String {
    // Each RandomState is seeded from the system's random numbers.
    let part = || RandomState::new().build_hasher().finish();
    format!("{:016x}{:016x}", part(), part())
}

/// Signs in at `server`. `open` shows an address to the player in their browser; the call then
/// waits for the browser to come back, until `job` is cancelled.
pub fn sign_in(server: &str, job: &Job, open: impl FnOnce(&str) -> Result<()>) -> Result<Session> {
    let source = HttpSource::new(server, same_job(job))?;
    let listener = TcpListener::bind("127.0.0.1:0").map_err(sign_in_failed)?;
    listener.set_nonblocking(true).map_err(sign_in_failed)?;
    let port = listener.local_addr().map_err(sign_in_failed)?.port();
    let state = nonce();
    // PKCE: only whoever knows the verifier can trade the code the browser brings back.
    let verifier = format!("{}{}", nonce(), nonce());
    let back = format!("http://127.0.0.1:{port}/cb");
    // A server from before accounts has no such address: it knows GitHub's way alone. Asked without
    // parameters, the address counts against no limit.
    let start = if source.status("auth/start")? == 404 { "auth/github/start" } else { "auth/start" };
    open(&format!(
        "{}/{start}?redirect_uri={}&state={state}&code_challenge={}",
        server.trim_end_matches('/'),
        percent_encode(&back),
        sha256_hex(verifier.as_bytes())
    ))?;
    let code = wait_for_code(&listener, &state, job)?;

    #[derive(Serialize)]
    struct Exchange<'a> {
        code: &'a str,
        code_verifier: &'a str,
    }
    #[derive(Deserialize)]
    struct User {
        login: String,
    }
    #[derive(Deserialize)]
    struct Signed {
        token: String,
        user: User,
        #[serde(default)]
        expires_at: i64,
    }
    let body = serde_json::to_vec(&Exchange { code: &code, code_verifier: &verifier }).expect("serializes");
    let (status, answer) = source.post("auth/exchange", None, "application/json", &body)?;
    if status != 200 {
        return Err(sign_in_failed(Refusal::new(status, &answer).reason()));
    }
    let signed: Signed = serde_json::from_slice(&answer).map_err(sign_in_failed)?;
    Ok(Session { token: signed.token, login: signed.user.login, expires_at: signed.expires_at })
}

/// The one-time code the browser brings back to our port.
fn wait_for_code(listener: &TcpListener, state: &str, job: &Job) -> Result<String> {
    let until = Instant::now() + SIGN_IN_TIME;
    loop {
        job.check()?;
        if Instant::now() >= until {
            return Err(sign_in_failed("the browser did not come back in time"));
        }
        match listener.accept() {
            // A browser opens connections ahead that say nothing or end at once: the code comes on another.
            Ok((stream, _)) => {
                if let Ok(Some(code)) = answer_browser(stream, state) {
                    return Ok(code);
                }
            }
            Err(_) => std::thread::sleep(Duration::from_millis(50)),
        }
    }
}

/// Reads one request; a code only from `/cb` with our state.
fn answer_browser(mut stream: TcpStream, state: &str) -> io::Result<Option<String>> {
    stream.set_nonblocking(false)?;
    stream.set_read_timeout(Some(Duration::from_secs(1)))?;
    let mut line = String::new();
    BufReader::new((&stream).take(8192)).read_line(&mut line)?;
    let query = line
        .split_whitespace()
        .nth(1)
        .and_then(|target| target.strip_prefix("/cb?"))
        .unwrap_or_default();
    let value = |name: &str| {
        query
            .split('&')
            .filter_map(|pair| pair.split_once('='))
            .find(|(key, _)| *key == name)
            .map(|(_, value)| percent_decode(value))
    };
    let code = value("code").filter(|_| value("state").as_deref() == Some(state));
    let (status, text) = match code {
        Some(_) => ("200 OK", "You are signed in. Go back to GT Beyond."),
        None => ("404 Not Found", "Nothing here."),
    };
    // Once the code is here, it does not matter whether the browser still listens.
    let _ = write!(
        stream,
        "HTTP/1.1 {status}\r\nContent-Type: text/plain; charset=utf-8\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{text}",
        text.len()
    );
    Ok(code)
}

fn percent_decode(text: &str) -> String {
    let bytes = text.as_bytes();
    let mut out = Vec::with_capacity(bytes.len());
    let mut at = 0;
    while at < bytes.len() {
        let hex = bytes.get(at + 1..at + 3).and_then(|h| std::str::from_utf8(h).ok());
        match (bytes[at], hex.and_then(|h| u8::from_str_radix(h, 16).ok())) {
            (b'%', Some(byte)) => {
                out.push(byte);
                at += 3;
            }
            (byte, _) => {
                out.push(byte);
                at += 1;
            }
        }
    }
    String::from_utf8_lossy(&out).into_owned()
}

/// What one request carries at most: the Workshop's server stands behind Cloudflare, which passes 100 MB.
const PART: usize = 64 << 20;

/// [`send`], with a refusal as an error.
pub fn publish(server: &str, session: &Session, folder: &Path, job: &Job) -> Result<Published> {
    match send(server, session, folder, job)? {
        Sent::Taken(published) => Ok(published),
        Sent::Refused(refused) if refused.needs_github() => Err(CoreError::new(E_GITHUB_NEEDED, ACCOUNT_PAGE)),
        Sent::Refused(refused) => Err(CoreError::new(E_PUBLISH, refused.reason())),
    }
}

/// Packs the mod in `folder` and sends it: a new mod, or a new version of one of ours. A large one goes in parts,
/// with progress told and `job`'s cancel heard between them.
pub fn send(server: &str, session: &Session, folder: &Path, job: &Job) -> Result<Sent> {
    let failed = |why: String| CoreError::new(E_PUBLISH, why);
    let manifest = Manifest::load(folder)?;
    let package = std::env::temp_dir().join(format!("gt-beyond-publish-{}.gtmod", nonce()));
    let packed = pack_dir(folder, &package).and_then(|_| {
        std::fs::read(&package).map_err(|e| failed(format!("{}: {e}", package.display())))
    });
    let _ = std::fs::remove_file(&package);
    let bytes = packed?;
    let source = HttpSource::new(server, same_job(job))?;
    let versions = format!("mods/{}/versions", percent_encode(&manifest.id));
    // Only "that mod is there already": the other refusals of a 409 (a quota) are the answer.
    let exists = |body: &[u8]| serde_json::from_slice::<serde_json::Value>(body).is_ok_and(|v| v["error"]["code"] == "mod_exists");
    let (mut status, mut answer);
    if bytes.len() <= PART {
        let kind = "application/octet-stream";
        (status, answer) = source.post("mods", Some(&session.token), kind, &bytes)?;
        if status == 409 && exists(&answer) {
            (status, answer) = source.post(&versions, Some(&session.token), kind, &bytes)?;
        }
    } else {
        // Asked first: the server says "there already" only once all of it has arrived.
        let known = match submissions(server, session, job)? {
            Ok(sent) => sent.iter().any(|sent| sent.id == manifest.id),
            Err(refused) => return Ok(Sent::Refused(refused)),
        };
        let path = if known { versions.as_str() } else { "mods" };
        (status, answer) = (0, Vec::new());
        for (number, part) in bytes.chunks(PART).enumerate() {
            job.check()?;
            (status, answer) = source.post_part(path, &session.token, part, number * PART, bytes.len())?;
            // 202: this part is in, send the next.
            if status != 202 {
                break;
            }
            job.report((number * PART + part.len()) as u64, bytes.len() as u64);
        }
    }
    if !matches!(status, 200 | 201) {
        return Ok(Sent::Refused(Refusal::new(status, &answer)));
    }
    let review: Review = serde_json::from_slice(&answer).map_err(|e| failed(e.to_string()))?;
    Ok(Sent::Taken(Published {
        id: manifest.id,
        version: manifest.version,
        review_state: review.review_state,
        review_reason: review.review_reason,
    }))
}

#[cfg(test)]
mod tests {
    use super::*;

    /// A browser opens connections ahead: one that says nothing, one that is reset, one that asks for a picture.
    #[test]
    fn connections_that_bring_no_code_do_not_end_the_sign_in() {
        let listener = TcpListener::bind("127.0.0.1:0").unwrap();
        let address = listener.local_addr().unwrap();
        listener.set_nonblocking(true).unwrap();
        let browser = std::thread::spawn(move || {
            let silent = TcpStream::connect(address).unwrap();
            let mut odd = TcpStream::connect(address).unwrap();
            odd.write_all(b"\xff\xfe\x00 not a request\n").unwrap();
            let mut icon = TcpStream::connect(address).unwrap();
            icon.write_all(b"GET /favicon.ico HTTP/1.1\r\n\r\n").unwrap();
            let mut back = TcpStream::connect(address).unwrap();
            back.write_all(b"GET /cb?code=ab%2Ecd&state=mine HTTP/1.1\r\n\r\n").unwrap();
            // The browser does not wait for the answer.
            drop(back);
            silent
        });
        let started = Instant::now();
        assert_eq!(wait_for_code(&listener, "mine", &Job::default()).unwrap(), "ab.cd");
        assert!(started.elapsed() < Duration::from_secs(4), "{:?}", started.elapsed());
        drop(browser.join().unwrap());
    }

    #[test]
    fn signing_in_goes_by_the_site_unless_the_server_is_older() {
        for (status, path) in [("400 Bad Request", "/auth/start?"), ("404 Not Found", "/auth/github/start?")] {
            let listener = TcpListener::bind("127.0.0.1:0").unwrap();
            let server = format!("http://{}", listener.local_addr().unwrap());
            let served = std::thread::spawn(move || {
                let (mut stream, _) = listener.accept().unwrap();
                let mut head = BufReader::new(stream.try_clone().unwrap());
                let mut line = String::new();
                while head.read_line(&mut line).unwrap() > 0 && !line.ends_with("\r\n\r\n") {}
                write!(stream, "HTTP/1.1 {status}\r\nContent-Length: 0\r\nConnection: close\r\n\r\n").unwrap();
                line
            });
            let mut opened = String::new();
            let ended = sign_in(&server, &Job::default(), |address| {
                opened = address.to_string();
                Err(CoreError::new(E_SIGN_IN, "enough"))
            });
            assert!(ended.is_err());
            assert!(opened.starts_with(&format!("{server}{path}redirect_uri=http%3A%2F%2F127.0.0.1")), "{opened}");
            assert!(served.join().unwrap().starts_with("GET /auth/start HTTP/1.1\r\n"));
        }
    }

    #[test]
    fn a_refusal_names_the_file_and_the_reason() {
        // As `repo-server` answers a mod whose texts are damaged.
        let answer = br#"{"error": {"code": "scan_rejected", "message": "package failed the upload security scan"},
            "scan": {"ok": false, "violations": [{"path": "texts/en.json", "code": "E_SCAN_TEXTS", "message": "'a' must be a text"}]}}"#;
        let said = |status, answer: &[u8]| Refusal::new(status, answer).reason();
        assert_eq!(said(422, answer), "texts/en.json: 'a' must be a text");
        assert_eq!(said(409, br#"{"error": {"code": "quota_bytes", "message": "too much"}}"#), "too much");
        assert_eq!(said(502, b"<html>"), "the server answered 502");
    }
}
