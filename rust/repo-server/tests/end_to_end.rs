//! The Workshop client of the launcher and the Studio, and the real owner's commands, against a server on this
//! computer: sign in, send a mod, approve and sign it, download it, update it, take it down. The large one sends
//! about 250 MB in parts: `cargo test --release -p repo-server --test end_to_end -- --ignored`, with the server's
//! own time limits.

mod common;

use std::fs;
use std::path::{Path, PathBuf};
use std::sync::{Arc, Mutex};
use std::time::Instant;

use common::*;
use gtcore::approval::{Keys, approval_text};
use gtcore::job::Job;
use gtcore::{Manifest, sha256_file, sha256_hex};
use gtmod::admin::{Client, keygen, signing_key};
use repo_server::auth::sha256_hex as token_hash;
use workshop_client::publish::{
    ACCOUNT_PAGE, E_GITHUB_NEEDED, E_ID_TAKEN, E_VERSION_SENT, Page, Sent, Session, mine, obstacles, publish, send,
    send_page, sign_in,
};
use workshop_client::source::{HttpSource, ModSource, RemoteVersion};

const REVIEWER: &str = "end-to-end-reviewer";

/// Bytes that do not compress.
fn noise(len: usize, seed: u64) -> Vec<u8> {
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

/// Where the address sends a browser on.
fn next(url: &str) -> String {
    let agent: ureq::Agent = ureq::Agent::config_builder().max_redirects(0).build().into();
    let response = agent.get(url).call().unwrap();
    response.headers()["location"].to_str().unwrap().to_string()
}

/// Signs in as a client does, with the browser's steps made by hand: GitHub's button on the site.
fn session(base: &str, code: &str) -> Session {
    sign_in(base, &Job::default(), |start| {
        assert!(start.starts_with(&format!("{base}/auth/start?")), "{start}");
        let state = query_params(&next(&start.replace("/auth/start?", "/auth/github/start?")))["state"].clone();
        let back = next(&format!("{base}/auth/github/callback?code={code}&state={}", percent_encode(&state)));
        // The client listens only once this returns.
        std::thread::spawn(move || drop(ureq::get(&back).call()));
        Ok(())
    })
    .unwrap()
}

/// Sends the folder; returns what the server made of it and how often progress was told.
fn upload(base: &str, session: &Session, folder: &Path) -> (Sent, usize) {
    let told = Arc::new(Mutex::new(0));
    let count = Arc::clone(&told);
    let job = Job::with_cancel(Arc::default(), move |_, _| *count.lock().unwrap() += 1);
    let sent = send(base, session, folder, &job).unwrap();
    let told = *told.lock().unwrap();
    (sent, told)
}

fn state(sent: Sent) -> String {
    match sent {
        Sent::Taken(published) => published.review_state,
        Sent::Refused(refused) => panic!("{}", refused.reason()),
    }
}

fn write_mod(root: &Path, blobs: &[usize]) -> PathBuf {
    let dir = make_mod_dir(root, "e2e", "e2e-mod", "1.0.0", "source = \"modelled by its author\"\n", &[]);
    fs::create_dir_all(dir.join("cars")).unwrap();
    let data = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../runtime/mod/tests/data");
    for file in ["box.gtcar", "box.1.gtpaint"] {
        fs::copy(data.join(file), dir.join("cars").join(file)).unwrap();
    }
    // A file of the game is no reason to refuse.
    fs::write(dir.join("cars/a.texture"), b"3SXT\0\0\0\0").unwrap();
    fs::write(dir.join("notes.txt"), "first").unwrap();
    for (number, len) in blobs.iter().enumerate() {
        fs::write(dir.join(format!("blob{number}.bin")), noise(*len, number as u64)).unwrap();
    }
    dir
}

fn version(dir: &Path, from: &str, to: &str) {
    let manifest = fs::read_to_string(dir.join("mod.toml")).unwrap();
    fs::write(dir.join("mod.toml"), manifest.replace(from, to)).unwrap();
}

/// The newest version the server offers, downloaded, and whether the owner signed it or what it holds.
fn download(source: &HttpSource, keys: &Keys, to: &Path) -> (RemoteVersion, bool) {
    let v = source.latest("e2e-mod").unwrap().unwrap();
    let _ = fs::remove_file(to);
    source.fetch(&v, to).unwrap();
    assert_eq!(sha256_file(to).unwrap(), v.sha256);
    let scan = gtcore::scan::scan_package(to).unwrap();
    let text = approval_text(&v.id, &v.version, &v.sha256, scan.unsafe_flag);
    let signed = v.signature.as_deref().is_some_and(|signature| keys.verify(&text, signature))
        || keys.cover(&v.id, &scan.needs_approval, &source.known(&v.id).unwrap());
    (v, signed)
}

async fn run(name: &str, blobs: &'static [usize], updates: bool) {
    let key_root = temp_root(&format!("{name}-key"));
    let public = keygen(&key_root.join("signing-key")).unwrap()["public_key"].as_str().unwrap().to_string();
    let keys = Keys::parse(&public).unwrap();
    let server_keys = keys.clone();
    let h = start_harness_with(name, |config| {
        config.owner_keys = server_keys;
        config.reviewer_token_sha256 = Some(token_hash(REVIEWER.as_bytes()));
    })
    .await;
    h.mock.add_code("e2e", "100", "alice");
    h.mock.add_code("e2e-bob", "101", "bob");
    let admin = h.login("e2e-admin", "42", "admin").await;
    let (base, root) = (h.base.clone(), h.root.clone());

    tokio::task::spawn_blocking(move || {
        let key = signing_key(&key_root.join("signing-key")).unwrap();
        let owner = Client::new(&base, &admin).unwrap();
        let source = HttpSource::new(&base, Job::default()).unwrap();
        let alice = session(&base, "e2e");
        assert!(alice.login == "alice" && alice.expires_at > 0);
        let folder = write_mod(&root, blobs);
        let package = root.join("downloaded.gtmod");

        let started = Instant::now();
        let (sent, told) = upload(&base, &alice, &folder);
        eprintln!("sent in {:?}, progress told {told} times", started.elapsed());
        assert_eq!(state(sent), "pending");
        // One report for each part before the last.
        assert_eq!(told, blobs.iter().sum::<usize>() / (64 << 20));
        let approved = owner.approve(&key, "e2e-mod", "1.0.0", "looks right").unwrap();
        assert!(approved["signed"]["approved_files"].as_u64().unwrap() >= 2, "{approved}");

        let started = Instant::now();
        let (v, signed) = download(&source, &keys, &package);
        assert!(signed && v.signature.is_some());
        gtcore::package::unpack_file(&package, &root.join("installed")).unwrap();
        eprintln!("downloaded, checked and unpacked in {:?}", started.elapsed());
        for file in (0..blobs.len()).map(|n| format!("blob{n}.bin")) {
            let sha = |dir: &Path| sha256_hex(&fs::read(dir.join(&file)).unwrap());
            assert_eq!(sha(&root.join("installed")), sha(&folder), "{file}");
        }

        // What the Studio asks before it sends.
        let manifest = Manifest::load(&folder).unwrap();
        let codes = |session: &Session| {
            let sent = mine(&base, session, &Job::default()).unwrap();
            let found = obstacles(&base, session, &manifest, &sent, &Job::default()).unwrap();
            found.into_iter().map(|e| e.code).collect::<Vec<_>>()
        };
        assert_eq!(codes(&alice), [E_VERSION_SENT]);
        assert_eq!(codes(&session(&base, "e2e-bob")), [E_ID_TAKEN]);

        if updates {
            // Plain text only: it goes out by itself and counts as signed.
            fs::write(folder.join("notes.txt"), "second").unwrap();
            version(&folder, "1.0.0", "1.1.0");
            assert_eq!(state(upload(&base, &alice, &folder).0), "approved");
            let (v, signed) = download(&source, &keys, &package);
            assert!(v.version == "1.1.0" && v.signature.is_none() && signed);

            // The model lets a changed car through: live, and the launcher says it is not signed.
            fs::write(folder.join("cars/a.texture"), b"3SXT\0\0\0\x01").unwrap();
            version(&folder, "1.1.0", "1.2.0");
            assert_eq!(state(upload(&base, &alice, &folder).0), "pending");
            Client::new(&base, REVIEWER).unwrap().decide("e2e-mod", "1.2.0", "approve", "fine").unwrap();
            let (v, signed) = download(&source, &keys, &package);
            assert!(v.version == "1.2.0" && !signed);

            // The one command that signs what is live and not signed yet.
            let all = owner.sign_all(&key).unwrap();
            let done: Vec<_> = all["signed"].as_array().unwrap().iter().map(|v| v["version"].clone()).collect();
            assert_eq!(done, ["1.1.0", "1.2.0"], "{all}");
            assert_eq!(owner.sign_all(&key).unwrap()["signed_before"], 3);
            assert!(download(&source, &keys, &package).1);
        }

        owner.takedown("e2e-mod", true, "not the author's model").unwrap();
        let (latest, pulled) = source.listing("e2e-mod").unwrap();
        assert!(latest.is_none() && pulled.contains(&"1.0.0".to_string()));
        assert!(mine(&base, &alice, &Job::default()).unwrap().iter().all(|sent| sent.pulled || sent.review_state != "approved"));
        version(&folder, "version = \"1.", "version = \"2.");
        let Sent::Refused(refused) = upload(&base, &alice, &folder).0 else { panic!("taken after the takedown") };
        assert_eq!((refused.status, refused.code.as_str()), (409, "mod_taken_down"));
        assert!(refused.reason().contains("not the author's model"), "{refused:?}");
        fs::remove_dir_all(&root).unwrap();
    })
    .await
    .unwrap();
}

#[tokio::test(flavor = "multi_thread")]
async fn an_account_with_a_password_signs_in_by_the_site_and_needs_github_to_send() {
    let h = start_harness("e2e-password").await;
    let made = call(&h.base, "POST", "/account", None, Some(serde_json::json!({"name": "ann", "password": "a long password"})), &[]).await;
    assert_eq!(made.status, 200, "{}", String::from_utf8_lossy(&made.body));
    let site_token = made.json()["token"].as_str().unwrap().to_string();
    let (base, root) = (h.base.clone(), h.root.clone());

    tokio::task::spawn_blocking(move || {
        let session = sign_in(&base, &Job::default(), |start| {
            // The server sends the browser to the site, and the site grants the program a code.
            let page = next(start);
            assert!(page.contains("/signin?"), "{page}");
            let query = query_params(&page);
            let grant = ureq::post(format!("{base}/auth/grant"))
                .header("authorization", format!("Bearer {site_token}"))
                .header("content-type", "application/json")
                .send(
                    serde_json::json!({
                        "redirect_uri": query["redirect_uri"], "state": query["state"], "code_challenge": query["code_challenge"],
                    })
                    .to_string(),
                )
                .unwrap()
                .body_mut()
                .read_to_string()
                .unwrap();
            let code = serde_json::from_str::<serde_json::Value>(&grant).unwrap()["code"].as_str().unwrap().to_string();
            let back = format!("{}?code={}&state={}", query["redirect_uri"], percent_encode(&code), percent_encode(&query["state"]));
            std::thread::spawn(move || drop(ureq::get(&back).call()));
            Ok(())
        })
        .unwrap();
        assert_eq!(session.login, "ann");
        let folder = write_mod(&root, &[]);
        let refused = publish(&base, &session, &folder, &Job::default()).unwrap_err();
        assert_eq!((refused.code.as_str(), refused.message.as_str()), (E_GITHUB_NEEDED, ACCOUNT_PAGE));
        fs::remove_dir_all(&root).unwrap();
    })
    .await
    .unwrap();
}

/// Runs what a program does, off the server's threads.
async fn program<T: Send + 'static>(work: impl FnOnce() -> T + Send + 'static) -> T {
    tokio::task::spawn_blocking(work).await.unwrap()
}

#[tokio::test(flavor = "multi_thread")]
async fn the_page_the_client_sends_is_the_page_the_server_keeps() {
    let h = start_harness("e2e-page").await;
    h.mock.add_code("e2e", "100", "alice");
    let owner = h.login("e2e-page-owner", "42", "admin").await;
    let (base, root) = (h.base.clone(), h.root.clone());
    let alice = Arc::new(
        program(move || {
            let alice = session(&base, "e2e");
            assert_eq!(state(upload(&base, &alice, &write_mod(&root, &[])).0), "pending");
            alice
        })
        .await,
    );
    h.approve("e2e-mod", "1.0.0");

    let page = Page {
        bio: "Night races.\nhttps://example.org".into(),
        accent: Some("#c8322a".into()),
        videos: vec!["https://youtu.be/dQw4w9WgXcQ".into()],
        shots: Vec::new(),
        repository: Some("alice/night-races".into()),
    };
    let shots = [png(64, 36, 1), png(64, 36, 2)];
    let hashes: Vec<String> = shots.iter().map(|shot| sha256_hex(shot)).collect();
    let send = |page: Page, shots: Vec<Vec<u8>>| {
        let (base, alice) = (h.base.clone(), Arc::clone(&alice));
        program(move || send_page(&base, &alice, "e2e-mod", &page, &shots, &Job::default()).unwrap())
    };
    let standing = || {
        let (base, alice) = (h.base.clone(), Arc::clone(&alice));
        program(move || {
            let sent = mine(&base, &alice, &Job::default()).unwrap().remove(0);
            (sent.page_state.unwrap(), sent.page_reason, sent.github_error)
        })
    };
    let decide = |decision: &'static str| {
        let (base, owner) = (h.base.clone(), owner.clone());
        async move {
            let waiting = http(&base, "GET", "/admin/pages", Some(&owner), None, None).await.json();
            let body = serde_json::json!({"decision": decision, "reason": "too loud", "sha256": waiting["pages"][0]["sha256"]});
            let body = body.to_string().into_bytes();
            let reply = http(&base, "POST", "/admin/pages/e2e-mod/review", Some(&owner), Some(body), None).await;
            assert_eq!(reply.status, 200, "{}", String::from_utf8_lossy(&reply.body));
        }
    };

    let refused = send(page.clone(), vec![b"GIF89a".to_vec()]).await.unwrap_err();
    assert_eq!((refused.status, refused.code.as_str()), (422, "invalid_shot"));
    assert_eq!(send(page.clone(), shots.to_vec()).await.unwrap(), "pending");
    assert_eq!(standing().await, ("pending".into(), None, None));
    decide("approve").await;

    let kept = http(&h.base, "GET", "/mods/e2e-mod/page", None, None, None).await.json();
    assert_eq!(kept["bio"], page.bio);
    assert_eq!(kept["accent"], "#c8322a");
    assert_eq!(kept["videos"], serde_json::json!(["dQw4w9WgXcQ"]));
    assert_eq!(kept["repository"], "https://github.com/alice/night-races");
    assert_eq!(kept["shots"], serde_json::json!(hashes));

    // Sent again, the pictures the server has stay with it.
    assert_eq!(send(page.clone(), shots.to_vec()).await.unwrap(), "live");
    decide("hide").await;
    assert_eq!(send(page, shots.to_vec()).await.unwrap(), "hidden");
    assert_eq!(standing().await, ("hidden".into(), Some("too loud".into()), None));
}

#[tokio::test(flavor = "multi_thread")]
async fn a_mod_goes_from_its_author_to_a_player_signed_and_is_taken_down() {
    run("e2e-small", &[1000], true).await;
}

#[tokio::test(flavor = "multi_thread")]
#[ignore = "about 250 MB each way; run it in release"]
async fn a_250_mb_mod_is_sent_in_parts_and_downloaded() {
    const BLOB: usize = 62 << 20;
    run("e2e-large", &[BLOB, BLOB, BLOB, BLOB], false).await;
}
