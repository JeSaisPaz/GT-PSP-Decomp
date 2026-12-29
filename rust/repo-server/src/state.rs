use std::collections::{HashMap, HashSet};
use std::sync::{Arc, Mutex};
use std::time::Duration;

use crate::config::{now_unix, Config};
use crate::db::{Db, Quota};
use crate::points::Downloads;
use crate::storage::Storage;

#[derive(Default)]
pub struct RateLimiter {
    /// The time of the last cleanup, and the window of each key.
    buckets: Mutex<(i64, HashMap<String, Window>)>,
}

struct Window {
    start: i64,
    secs: i64,
    count: usize,
}

impl Window {
    fn over(&self, now: i64) -> bool {
        now.saturating_sub(self.start) >= self.secs
    }
}

impl RateLimiter {
    /// Fixed-window limiter. Returns true if the call is allowed.
    pub fn check(&self, key: &str, now: i64, window_secs: i64, limit: usize) -> bool {
        let mut guard = self.buckets.lock().expect("rate limiter mutex");
        let (swept, buckets) = &mut *guard;
        // Walking the whole map on every call would make many addresses slow everybody down.
        if now.saturating_sub(*swept) >= window_secs.min(60) {
            *swept = now;
            buckets.retain(|_, window| !window.over(now));
        }
        let fresh = || Window { start: now, secs: window_secs, count: 0 };
        let window = buckets.entry(key.to_string()).or_insert_with(fresh);
        if window.over(now) {
            *window = fresh();
        }
        if window.count >= limit {
            return false;
        }
        window.count += 1;
        true
    }

    /// Takes one [`RateLimiter::check`] back: what it was counted for did not happen.
    pub fn give_back(&self, key: &str) {
        if let Some(window) = self.buckets.lock().expect("rate limiter mutex").1.get_mut(key) {
            window.count = window.count.saturating_sub(1);
        }
    }
}

pub struct AppState {
    pub config: Config,
    pub db: Db,
    pub storage: Storage,
    pub http: ureq::Agent,
    pub limiter: RateLimiter,
    pub downloads: Downloads,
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
        let http = build_http_agent();
        let upload_semaphore = Arc::new(tokio::sync::Semaphore::new(config.max_receiving_uploads));
        let package_semaphore = Arc::new(tokio::sync::Semaphore::new(config.max_concurrent_scans));
        clean_start(&db, &storage, &config.quarantine_dir)?;
        let state = Arc::new(Self {
            config,
            db,
            storage,
            http,
            limiter: RateLimiter::default(),
            downloads: Downloads::default(),
            upload_semaphore,
            package_semaphore,
            uploading: Mutex::default(),
        });
        state.sweep(state.now());
        state.scan_again();
        state.db.refresh_listings().map_err(|e| format!("listings: {e}"))?;
        Ok(state)
    }

    /// Packages the scan of another release looked at are read once more, so that the listing tells the same of every
    /// mod, and an update of an approved one is compared with what the scan notes today.
    fn scan_again(&self) {
        let Ok(old) = self.db.scanned_by_other_rules() else { return };
        for (mod_id, version, package) in old {
            let scan = self.storage.stored_file(&package).ok().and_then(|(path, _)| {
                gtcore::scan::scan_package(&path).ok().filter(|scan| scan.areas.is_some())
            });
            if !scan.is_some_and(|scan| self.db.set_scanned(&mod_id, &version, &scan).is_ok()) {
                eprintln!("repo-server: cannot list what {mod_id} {version} changes");
            }
        }
    }

    pub fn quota(&self) -> Quota {
        Quota {
            user_bytes: self.config.user_max_bytes,
            user_pending: self.config.user_max_pending,
            newcomer_bytes: self.config.max_upload_bytes as u64,
            newcomers_bytes: self.config.newcomers_max_bytes,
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
        if let Err(e) = crate::pages::sweep(&self.db, &self.storage, now) {
            eprintln!("repo-server: cannot delete unused pictures: {e}");
        }
        if let Err(e) = crate::posts::sweep(&self.db, &self.storage, now) {
            eprintln!("repo-server: cannot delete pictures of hidden posts: {e}");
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
    crate::pages::clean_start(db, storage)?;
    crate::posts::clean_start(db, storage)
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

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn each_key_keeps_its_own_window() {
        let limiter = RateLimiter::default();
        assert!(limiter.check("hour", 0, 3600, 1));
        assert!(limiter.check("quarter", 0, 900, 1));
        // The cleanup of a short window leaves the long ones.
        assert!(limiter.check("quarter", 900, 900, 1));
        assert!(!limiter.check("hour", 901, 3600, 1));
        assert!(!limiter.check("quarter", 901, 900, 1));
        limiter.give_back("quarter");
        assert!(limiter.check("quarter", 902, 900, 1));
        assert!(limiter.check("hour", 3600, 3600, 1));
    }
}
