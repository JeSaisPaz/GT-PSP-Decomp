use std::collections::{HashMap, HashSet};
use std::sync::{Arc, Mutex};
use std::time::Duration;

use gtcore::scan::KnownHashes;

use crate::config::{now_unix, Config};
use crate::db::{Db, Quota};
use crate::storage::Storage;

#[derive(Default)]
pub struct RateLimiter {
    /// The time of the last cleanup, and each key's window start and count.
    buckets: Mutex<(i64, HashMap<String, (i64, usize)>)>,
}

impl RateLimiter {
    /// Fixed-window limiter. Returns true if the call is allowed.
    pub fn check(&self, key: &str, now: i64, window_secs: i64, limit: usize) -> bool {
        let mut guard = self.buckets.lock().expect("rate limiter mutex");
        let (swept, buckets) = &mut *guard;
        // Walking the whole map on every call would make many addresses slow everybody down.
        if now.saturating_sub(*swept) >= window_secs.min(60) {
            *swept = now;
            buckets.retain(|_, (start, _)| now.saturating_sub(*start) < window_secs);
        }
        let entry = buckets.entry(key.to_string()).or_insert((now, 0));
        if now.saturating_sub(entry.0) >= window_secs {
            *entry = (now, 0);
        }
        if entry.1 >= limit {
            return false;
        }
        entry.1 += 1;
        true
    }
}

pub struct AppState {
    pub config: Config,
    pub db: Db,
    pub storage: Storage,
    pub known_hashes: KnownHashes,
    pub http: ureq::Agent,
    pub limiter: RateLimiter,
    /// Held while a request body is received.
    pub upload_semaphore: Arc<tokio::sync::Semaphore>,
    /// Held by everything that scans or unpacks a package.
    pub package_semaphore: Arc<tokio::sync::Semaphore>,
    /// Accounts with an upload in progress: one at a time each.
    pub uploading: Mutex<HashSet<i64>>,
}

impl AppState {
    pub fn new(config: Config) -> Result<Arc<Self>, String> {
        config.validate()?;
        let db = Db::open(&config.db_path)?;
        let storage = Storage::new(&config.storage_dir, &config.quarantine_dir)?;
        let known_hashes = KnownHashes::load(&config.known_hashes_path)
            .map_err(|e| format!("known hash deny-list: {e}"))?;
        let http = build_http_agent();
        let upload_semaphore = Arc::new(tokio::sync::Semaphore::new(config.max_receiving_uploads));
        let package_semaphore = Arc::new(tokio::sync::Semaphore::new(config.max_concurrent_scans));
        clean_start(&db, &storage, &config.quarantine_dir)?;
        let state = Arc::new(Self {
            config,
            db,
            storage,
            known_hashes,
            http,
            limiter: RateLimiter::default(),
            upload_semaphore,
            package_semaphore,
            uploading: Mutex::default(),
        });
        state.sweep(state.now());
        state.list_areas();
        Ok(state)
    }

    /// Packages stored before the scan listed what a mod changes are read once more for that alone, so that the
    /// listing tells it of every mod.
    fn list_areas(&self) {
        let Ok(old) = self.db.without_areas() else { return };
        for (mod_id, version, package) in old {
            let areas = self.storage.stored_file(&package).ok().and_then(|(path, _)| {
                gtcore::scan::scan_package(&path, &self.known_hashes).ok()?.areas
            });
            let done = match areas {
                Some(areas) => self.db.set_areas(&mod_id, &version, &areas).is_ok(),
                None => false,
            };
            if !done {
                eprintln!("repo-server: cannot list what {mod_id} {version} changes");
            }
        }
    }

    pub fn quota(&self) -> Quota {
        Quota {
            user_bytes: self.config.user_max_bytes,
            user_pending: self.config.user_max_pending,
            total_bytes: self.config.storage_max_bytes,
        }
    }

    /// Delete the packages rejected longer ago than the configured delay.
    pub fn sweep(&self, now: i64) {
        self.storage.sweep_parts();
        match self.db.purge_rejected(now.saturating_sub(self.config.rejected_keep_secs)) {
            Ok(paths) => paths.iter().for_each(|path| self.storage.remove_package(path)),
            Err(e) => eprintln!("repo-server: cannot purge rejected packages: {e}"),
        }
    }

    pub fn now(&self) -> i64 {
        now_unix()
    }
}

/// What a crash leaves behind: staged uploads, and packages whose database row never came,
/// which would block their version for good. Only safe before the server takes requests.
fn clean_start(db: &Db, storage: &Storage, quarantine: &std::path::Path) -> Result<(), String> {
    for entry in std::fs::read_dir(quarantine).map_err(|e| format!("quarantine dir: {e}"))?.flatten() {
        let path = entry.path();
        let _ = if path.is_dir() { std::fs::remove_dir_all(&path) } else { std::fs::remove_file(&path) };
    }
    let stored = storage.package_files()?;
    // A lost or replaced database must not take the packages with it.
    if !stored.is_empty() && !db.has_users().map_err(|e| e.to_string())? {
        return Err(format!(
            "{} packages are stored but the database is empty: restore the database, or move the storage away",
            stored.len()
        ));
    }
    let known = db.package_paths().map_err(|e| e.to_string())?;
    for path in stored {
        if !known.contains(&path) {
            storage.remove_package(&path);
        }
    }
    Ok(())
}

pub fn build_http_agent() -> ureq::Agent {
    #[allow(deprecated)]
    let provider = std::sync::Arc::new(rustls::crypto::ring::default_provider());
    let tls = ureq::tls::TlsConfig::builder()
        .provider(ureq::tls::TlsProvider::Rustls)
        .unversioned_rustls_crypto_provider(provider)
        .build();
    ureq::Agent::config_builder()
        .tls_config(tls)
        .max_redirects(0)
        .timeout_global(Some(Duration::from_secs(10)))
        .build()
        .into()
}
