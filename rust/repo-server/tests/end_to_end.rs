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
use workshop_client::publish::{E_ID_TAKEN, E_VERSION_SENT, Sent, Session, mine, obstacles, send, sign_in};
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

/// Signs in as a client does, with the browser's steps made by hand.
fn session(base: &str, code: &str) -> Session {
    sign_in(base, &Job::default(), |start| {
        let agent: ureq::Agent = ureq::Agent::config_builder().max_redirects(0).build().into();
        let next = |url: &str| {
            let response = agent.get(url).call().unwrap();
            response.headers()["location"].to_str().unwrap().to_string()
        };
        let state = query_params(&next(start))["state"].clone();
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
async fn a_mod_goes_from_its_author_to_a_player_signed_and_is_taken_down() {
    run("e2e-small", &[1000], true).await;
}

#[tokio::test(flavor = "multi_thread")]
#[ignore = "about 250 MB each way; run it in release"]
async fn a_250_mb_mod_is_sent_in_parts_and_downloaded() {
    const BLOB: usize = 62 << 20;
    run("e2e-large", &[BLOB, BLOB, BLOB, BLOB], false).await;
}
