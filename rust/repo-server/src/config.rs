use std::collections::BTreeSet;
use std::fmt;
use std::net::IpAddr;
use std::path::PathBuf;

use gtcore::approval::Keys;
use gtcore::archive::MAX_MOD_BYTES;
use gtcore::track::MAX_TRACK_MOD_BYTES;

pub const DEFAULT_BIND: &str = "127.0.0.1:8787";
pub const DEFAULT_PUBLIC_URL: &str = "http://127.0.0.1:8787";
pub const DEFAULT_SITE_URL: &str = "https://gtbeyond.android-dev-network.win";
pub const DEFAULT_DB_PATH: &str = "work/repo-server/repo.sqlite3";
pub const DEFAULT_STORAGE_DIR: &str = "work/repo-server/storage";
pub const DEFAULT_GITHUB_AUTHORIZE_URL: &str = "https://github.com/login/oauth/authorize";
pub const DEFAULT_GITHUB_TOKEN_URL: &str = "https://github.com/login/oauth/access_token";
pub const DEFAULT_GITHUB_USER_URL: &str = "https://api.github.com/user";
/// Where README and releases of a mod's repository are read, and where GitHub keeps the files of releases.
pub const GITHUB_API_URL: &str = "https://api.github.com";
pub const GITHUB_RAW_URL: &str = "https://raw.githubusercontent.com";
pub const GITHUB_DOWNLOAD_URLS: [&str; 2] =
    ["https://release-assets.githubusercontent.com", "https://objects.githubusercontent.com"];
/// What a repository gets to say what is new; its file then has the grace of an upload to begin.
pub const DEFAULT_GITHUB_WAIT_SECS: u64 = 10;
pub const DEFAULT_CLIENT_IP_HEADER: &str = "cf-connecting-ip";
pub const DEFAULT_SESSION_TTL_SECS: i64 = 24 * 3600;
pub const DEFAULT_OAUTH_STATE_TTL_SECS: i64 = 10 * 60;
pub const DEFAULT_EXCHANGE_TTL_SECS: i64 = 2 * 60;
/// The largest mod without tracks (`gtcore::archive::MAX_MOD_BYTES`).
pub const DEFAULT_MAX_UPLOAD_BYTES: usize = MAX_MOD_BYTES as usize;
/// The largest of all, from an account with an approved mod: one with tracks.
pub const DEFAULT_MAX_LARGE_UPLOAD_BYTES: u64 = MAX_TRACK_MOD_BYTES;
pub const DEFAULT_RATE_WINDOW_SECS: i64 = 3600;
pub const DEFAULT_START_RATE_LIMIT: usize = 30;
/// New accounts of one address, and its sign-ins with a password, a recovery code or GitHub.
pub const DEFAULT_SIGNUP_RATE_LIMIT: usize = 5;
pub const DEFAULT_SIGNIN_RATE_LIMIT: usize = 30;
pub const DEFAULT_EXCHANGE_RATE_LIMIT: usize = 30;
pub const DEFAULT_UPLOAD_RATE_LIMIT: usize = 20;
pub const DEFAULT_REPORT_RATE_LIMIT: usize = 5;
pub const DEFAULT_CALLBACK_RATE_LIMIT: usize = 60;
pub const DEFAULT_RATING_RATE_LIMIT: usize = 30;
/// One count for each package: a full preset is 64 mods, and several players may share an address.
pub const DEFAULT_DOWNLOAD_RATE_LIMIT: usize = 240;
pub const DEFAULT_READ_RATE_LIMIT: usize = 1200;
/// Room for two versions of the largest mod.
pub const DEFAULT_USER_MAX_BYTES: u64 = 2 * MAX_TRACK_MOD_BYTES;
pub const DEFAULT_USER_MAX_PENDING: usize = 5;
pub const DEFAULT_STORAGE_MAX_BYTES: u64 = 40 << 30;
/// What stays free on the disk whatever the settings say, for the database, its backups and the system.
pub const KEEP_FREE_BYTES: u64 = 5 << 30;
pub const DEFAULT_REJECTED_KEEP_SECS: i64 = 7 * 24 * 3600;
pub const DEFAULT_MAX_RECEIVING_UPLOADS: usize = 12;
pub const DEFAULT_UPLOAD_GRACE_SECS: u64 = 10;
pub const DEFAULT_UPLOAD_MIN_RATE: u64 = 64 * 1024;
pub const DEFAULT_PACKAGE_WAIT_SECS: u64 = 60;
pub const DEFAULT_STALL_SECS: u64 = 30;
/// What `gtmod` packs and the launcher installs is what the scan takes (`gtcore::archive::Limits`).
pub const DEFAULT_SCAN_MAX_TOTAL_BYTES: u64 = MAX_MOD_BYTES;
pub const DEFAULT_SCAN_MAX_ENTRY_BYTES: u64 = 64 * 1024 * 1024;
pub const DEFAULT_SCAN_MAX_ENTRIES: usize = 4096;
pub const DEFAULT_SCAN_TIMEOUT_SECS: u64 = 30;
pub const DEFAULT_MAX_CONCURRENT_SCANS: usize = 2;

#[derive(Clone)]
pub struct Config {
    pub bind: String,
    pub db_path: String,
    pub storage_dir: PathBuf,
    pub quarantine_dir: PathBuf,
    /// What the owner's signatures are checked against: built in, from `gtcore`'s `owner_keys.txt`.
    pub owner_keys: Keys,
    pub public_url: String,
    /// Where accounts are made and signed in to.
    pub site_url: String,
    /// What the site proves itself with when it names a visitor's address; `None`: nobody is believed.
    pub site_secret: Option<String>,
    pub github_client_id: String,
    pub github_client_secret: String,
    pub github_authorize_url: String,
    pub github_token_url: String,
    pub github_user_url: String,
    pub github_api_url: String,
    pub github_raw_url: String,
    pub github_download_urls: Vec<String>,
    /// Asks GitHub in place of the sign-in app's id and secret; read-only and without any rights.
    pub github_token: Option<String>,
    pub github_wait_secs: u64,
    pub allow_insecure_mock: bool,
    pub admin_ids: BTreeSet<String>,
    /// SHA-256 (hex) of the reviewer account's token; `None` disables the account.
    pub reviewer_token_sha256: Option<String>,
    /// Peers whose client-address header is believed (the tunnel or reverse proxy).
    pub trusted_proxies: BTreeSet<IpAddr>,
    pub client_ip_header: String,
    pub session_ttl_secs: i64,
    pub oauth_state_ttl_secs: i64,
    pub exchange_ttl_secs: i64,
    pub max_upload_bytes: usize,
    pub max_large_upload_bytes: u64,
    pub rate_window_secs: i64,
    pub start_rate_limit: usize,
    pub signup_rate_limit: usize,
    pub signin_rate_limit: usize,
    pub exchange_rate_limit: usize,
    pub upload_rate_limit: usize,
    pub report_rate_limit: usize,
    pub callback_rate_limit: usize,
    pub rating_rate_limit: usize,
    pub download_rate_limit: usize,
    pub read_rate_limit: usize,
    pub user_max_bytes: u64,
    pub user_max_pending: usize,
    pub storage_max_bytes: u64,
    /// Of that, what accounts without an approved mod may fill together, so that they cannot shut out the others: half
    /// of it, if nothing else is set.
    pub newcomers_max_bytes: u64,
    /// [`KEEP_FREE_BYTES`]; no setting changes it.
    pub keep_free_bytes: u64,
    pub rejected_keep_secs: i64,
    pub max_receiving_uploads: usize,
    pub upload_grace_secs: u64,
    pub upload_min_rate: u64,
    pub package_wait_secs: u64,
    /// How long a client may take over a request's headers or a small body, or take nothing of an answer.
    pub stall_secs: u64,
    pub scan_max_total_bytes: u64,
    pub scan_max_entry_bytes: u64,
    pub scan_max_entries: usize,
    pub scan_timeout_secs: u64,
    pub max_concurrent_scans: usize,
}

impl fmt::Debug for Config {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.debug_struct("Config")
            .field("bind", &self.bind)
            .field("db_path", &self.db_path)
            .field("storage_dir", &self.storage_dir)
            .field("quarantine_dir", &self.quarantine_dir)
            .field("signatures_checked", &!self.owner_keys.is_empty())
            .field("public_url", &self.public_url)
            .field("site_url", &self.site_url)
            .field("site_secret", &self.site_secret.as_ref().map(|_| "[redacted]"))
            .field("github_client_id", &self.github_client_id)
            .field("github_client_secret", &"[redacted]")
            .field("github_authorize_url", &self.github_authorize_url)
            .field("github_token_url", &self.github_token_url)
            .field("github_user_url", &self.github_user_url)
            .field("github_api_url", &self.github_api_url)
            .field("github_raw_url", &self.github_raw_url)
            .field("github_download_urls", &self.github_download_urls)
            .field("github_token", &self.github_token.as_ref().map(|_| "[redacted]"))
            .field("github_wait_secs", &self.github_wait_secs)
            .field("allow_insecure_mock", &self.allow_insecure_mock)
            .field("admin_ids", &self.admin_ids)
            .field("reviewer_account", &self.reviewer_token_sha256.is_some())
            .field("trusted_proxies", &self.trusted_proxies)
            .field("client_ip_header", &self.client_ip_header)
            .field("session_ttl_secs", &self.session_ttl_secs)
            .field("oauth_state_ttl_secs", &self.oauth_state_ttl_secs)
            .field("exchange_ttl_secs", &self.exchange_ttl_secs)
            .field("max_upload_bytes", &self.max_upload_bytes)
            .field("max_large_upload_bytes", &self.max_large_upload_bytes)
            .field("rate_window_secs", &self.rate_window_secs)
            .field("start_rate_limit", &self.start_rate_limit)
            .field("signup_rate_limit", &self.signup_rate_limit)
            .field("signin_rate_limit", &self.signin_rate_limit)
            .field("exchange_rate_limit", &self.exchange_rate_limit)
            .field("upload_rate_limit", &self.upload_rate_limit)
            .field("report_rate_limit", &self.report_rate_limit)
            .field("callback_rate_limit", &self.callback_rate_limit)
            .field("rating_rate_limit", &self.rating_rate_limit)
            .field("download_rate_limit", &self.download_rate_limit)
            .field("read_rate_limit", &self.read_rate_limit)
            .field("user_max_bytes", &self.user_max_bytes)
            .field("user_max_pending", &self.user_max_pending)
            .field("storage_max_bytes", &self.storage_max_bytes)
            .field("newcomers_max_bytes", &self.newcomers_max_bytes)
            .field("keep_free_bytes", &self.keep_free_bytes)
            .field("rejected_keep_secs", &self.rejected_keep_secs)
            .field("max_receiving_uploads", &self.max_receiving_uploads)
            .field("upload_grace_secs", &self.upload_grace_secs)
            .field("upload_min_rate", &self.upload_min_rate)
            .field("package_wait_secs", &self.package_wait_secs)
            .field("stall_secs", &self.stall_secs)
            .field("scan_max_total_bytes", &self.scan_max_total_bytes)
            .field("scan_max_entry_bytes", &self.scan_max_entry_bytes)
            .field("scan_max_entries", &self.scan_max_entries)
            .field("scan_timeout_secs", &self.scan_timeout_secs)
            .field("max_concurrent_scans", &self.max_concurrent_scans)
            .finish()
    }
}

fn env_opt(name: &str) -> Option<String> {
    std::env::var(name).ok().filter(|v| !v.is_empty())
}

fn env_string(name: &str, default: &str) -> String {
    env_opt(name).unwrap_or_else(|| default.to_string())
}

fn env_parse<T: std::str::FromStr>(name: &str, default: T) -> Result<T, String> {
    match env_opt(name) {
        None => Ok(default),
        Some(text) => text
            .parse::<T>()
            .map_err(|_| format!("environment variable {name} has an invalid value")),
    }
}

impl Config {
    /// Load all configuration from environment variables. No secrets are
    /// returned in error messages or Debug output.
    pub fn from_env() -> Result<Self, String> {
        let github_client_id = env_opt("GT_GITHUB_CLIENT_ID")
            .ok_or_else(|| "GT_GITHUB_CLIENT_ID is required".to_string())?;
        let github_client_secret = env_opt("GT_GITHUB_CLIENT_SECRET")
            .ok_or_else(|| "GT_GITHUB_CLIENT_SECRET is required".to_string())?;
        Self::from_env_with(github_client_id, github_client_secret)
    }

    fn from_env_with(github_client_id: String, github_client_secret: String) -> Result<Self, String> {
        let storage_dir = PathBuf::from(env_string("GT_STORAGE_DIR", DEFAULT_STORAGE_DIR));
        let quarantine_dir = env_opt("GT_QUARANTINE_DIR")
            .map(PathBuf::from)
            .unwrap_or_else(|| storage_dir.join(".quarantine"));
        let admin_ids = env_opt("GT_ADMIN_IDS")
            .map(|raw| {
                raw.split(',')
                    .map(str::trim)
                    .filter(|s| !s.is_empty())
                    .map(str::to_string)
                    .collect::<BTreeSet<_>>()
            })
            .unwrap_or_default();
        let trusted_proxies = env_opt("GT_TRUSTED_PROXIES")
            .unwrap_or_default()
            .split(',')
            .map(str::trim)
            .filter(|s| !s.is_empty())
            .map(|s| s.parse::<IpAddr>().map_err(|_| "GT_TRUSTED_PROXIES must be a list of IP addresses".to_string()))
            .collect::<Result<BTreeSet<_>, _>>()?;
        let public_url = env_string("GT_PUBLIC_URL", DEFAULT_PUBLIC_URL)
            .trim_end_matches('/')
            .to_string();
        let storage_max_bytes = env_parse("GT_STORAGE_MAX_BYTES", DEFAULT_STORAGE_MAX_BYTES)?;
        let config = Self {
            bind: env_string("GT_BIND", DEFAULT_BIND),
            db_path: env_string("GT_DB_PATH", DEFAULT_DB_PATH),
            storage_dir,
            quarantine_dir,
            owner_keys: Keys::built_in(),
            public_url,
            site_url: env_string("GT_SITE_URL", DEFAULT_SITE_URL).trim_end_matches('/').to_string(),
            site_secret: env_opt("GT_SITE_SECRET"),
            github_client_id,
            github_client_secret,
            github_authorize_url: env_string("GT_GITHUB_AUTHORIZE_URL", DEFAULT_GITHUB_AUTHORIZE_URL),
            github_token_url: env_string("GT_GITHUB_TOKEN_URL", DEFAULT_GITHUB_TOKEN_URL),
            github_user_url: env_string("GT_GITHUB_USER_URL", DEFAULT_GITHUB_USER_URL),
            github_api_url: GITHUB_API_URL.to_string(),
            github_raw_url: GITHUB_RAW_URL.to_string(),
            github_download_urls: GITHUB_DOWNLOAD_URLS.map(str::to_string).to_vec(),
            github_token: env_opt("GT_GITHUB_TOKEN"),
            github_wait_secs: DEFAULT_GITHUB_WAIT_SECS,
            allow_insecure_mock: false,
            admin_ids,
            reviewer_token_sha256: env_opt("GT_REVIEWER_TOKEN_SHA256").map(|h| h.to_ascii_lowercase()),
            trusted_proxies,
            client_ip_header: env_string("GT_CLIENT_IP_HEADER", DEFAULT_CLIENT_IP_HEADER).to_ascii_lowercase(),
            session_ttl_secs: env_parse("GT_SESSION_TTL_SECS", DEFAULT_SESSION_TTL_SECS)?,
            oauth_state_ttl_secs: env_parse("GT_OAUTH_STATE_TTL_SECS", DEFAULT_OAUTH_STATE_TTL_SECS)?,
            exchange_ttl_secs: env_parse("GT_EXCHANGE_TTL_SECS", DEFAULT_EXCHANGE_TTL_SECS)?,
            max_upload_bytes: env_parse("GT_MAX_UPLOAD_BYTES", DEFAULT_MAX_UPLOAD_BYTES)?,
            max_large_upload_bytes: env_parse("GT_MAX_LARGE_UPLOAD_BYTES", DEFAULT_MAX_LARGE_UPLOAD_BYTES)?,
            rate_window_secs: env_parse("GT_RATE_WINDOW_SECS", DEFAULT_RATE_WINDOW_SECS)?,
            start_rate_limit: env_parse("GT_START_RATE_LIMIT", DEFAULT_START_RATE_LIMIT)?,
            signup_rate_limit: env_parse("GT_SIGNUP_RATE_LIMIT", DEFAULT_SIGNUP_RATE_LIMIT)?,
            signin_rate_limit: env_parse("GT_SIGNIN_RATE_LIMIT", DEFAULT_SIGNIN_RATE_LIMIT)?,
            exchange_rate_limit: env_parse("GT_EXCHANGE_RATE_LIMIT", DEFAULT_EXCHANGE_RATE_LIMIT)?,
            upload_rate_limit: env_parse("GT_UPLOAD_RATE_LIMIT", DEFAULT_UPLOAD_RATE_LIMIT)?,
            report_rate_limit: env_parse("GT_REPORT_RATE_LIMIT", DEFAULT_REPORT_RATE_LIMIT)?,
            callback_rate_limit: env_parse("GT_CALLBACK_RATE_LIMIT", DEFAULT_CALLBACK_RATE_LIMIT)?,
            rating_rate_limit: env_parse("GT_RATING_RATE_LIMIT", DEFAULT_RATING_RATE_LIMIT)?,
            download_rate_limit: env_parse("GT_DOWNLOAD_RATE_LIMIT", DEFAULT_DOWNLOAD_RATE_LIMIT)?,
            read_rate_limit: env_parse("GT_READ_RATE_LIMIT", DEFAULT_READ_RATE_LIMIT)?,
            user_max_bytes: env_parse("GT_USER_MAX_BYTES", DEFAULT_USER_MAX_BYTES)?,
            user_max_pending: env_parse("GT_USER_MAX_PENDING", DEFAULT_USER_MAX_PENDING)?,
            storage_max_bytes,
            newcomers_max_bytes: env_parse("GT_NEWCOMERS_MAX_BYTES", storage_max_bytes / 2)?,
            keep_free_bytes: KEEP_FREE_BYTES,
            rejected_keep_secs: env_parse("GT_REJECTED_KEEP_SECS", DEFAULT_REJECTED_KEEP_SECS)?,
            max_receiving_uploads: env_parse("GT_MAX_RECEIVING_UPLOADS", DEFAULT_MAX_RECEIVING_UPLOADS)?,
            upload_grace_secs: env_parse("GT_UPLOAD_GRACE_SECS", DEFAULT_UPLOAD_GRACE_SECS)?,
            upload_min_rate: env_parse("GT_UPLOAD_MIN_RATE", DEFAULT_UPLOAD_MIN_RATE)?,
            package_wait_secs: env_parse("GT_PACKAGE_WAIT_SECS", DEFAULT_PACKAGE_WAIT_SECS)?,
            stall_secs: env_parse("GT_STALL_SECS", DEFAULT_STALL_SECS)?,
            scan_max_total_bytes: env_parse("GT_SCAN_MAX_TOTAL_BYTES", DEFAULT_SCAN_MAX_TOTAL_BYTES)?,
            scan_max_entry_bytes: env_parse("GT_SCAN_MAX_ENTRY_BYTES", DEFAULT_SCAN_MAX_ENTRY_BYTES)?,
            scan_max_entries: env_parse("GT_SCAN_MAX_ENTRIES", DEFAULT_SCAN_MAX_ENTRIES)?,
            scan_timeout_secs: env_parse("GT_SCAN_TIMEOUT_SECS", DEFAULT_SCAN_TIMEOUT_SECS)?,
            max_concurrent_scans: env_parse("GT_MAX_CONCURRENT_SCANS", DEFAULT_MAX_CONCURRENT_SCANS)?,
        };
        config.validate()?;
        Ok(config)
    }

    /// Local/mock configuration used by tests and local development.
    pub fn for_mock(
        root: &std::path::Path,
        mock_base_url: &str,
        client_id: &str,
        client_secret: &str,
    ) -> Self {
        let storage_dir = root.join("storage");
        Self {
            bind: "127.0.0.1:0".to_string(),
            db_path: root.join("repo.sqlite3").to_string_lossy().into_owned(),
            quarantine_dir: storage_dir.join(".quarantine"),
            storage_dir,
            owner_keys: Keys::built_in(),
            public_url: "http://127.0.0.1:8787".to_string(),
            site_url: DEFAULT_SITE_URL.to_string(),
            site_secret: None,
            github_client_id: client_id.to_string(),
            github_client_secret: client_secret.to_string(),
            github_authorize_url: format!("{mock_base_url}/login/oauth/authorize"),
            github_token_url: format!("{mock_base_url}/login/oauth/access_token"),
            github_user_url: format!("{mock_base_url}/user"),
            github_api_url: GITHUB_API_URL.to_string(),
            github_raw_url: GITHUB_RAW_URL.to_string(),
            github_download_urls: GITHUB_DOWNLOAD_URLS.map(str::to_string).to_vec(),
            github_token: None,
            github_wait_secs: DEFAULT_GITHUB_WAIT_SECS,
            allow_insecure_mock: true,
            admin_ids: BTreeSet::new(),
            reviewer_token_sha256: None,
            trusted_proxies: BTreeSet::new(),
            client_ip_header: DEFAULT_CLIENT_IP_HEADER.to_string(),
            session_ttl_secs: DEFAULT_SESSION_TTL_SECS,
            oauth_state_ttl_secs: DEFAULT_OAUTH_STATE_TTL_SECS,
            exchange_ttl_secs: DEFAULT_EXCHANGE_TTL_SECS,
            max_upload_bytes: DEFAULT_MAX_UPLOAD_BYTES,
            max_large_upload_bytes: DEFAULT_MAX_LARGE_UPLOAD_BYTES,
            rate_window_secs: DEFAULT_RATE_WINDOW_SECS,
            start_rate_limit: DEFAULT_START_RATE_LIMIT,
            signup_rate_limit: DEFAULT_SIGNUP_RATE_LIMIT,
            signin_rate_limit: DEFAULT_SIGNIN_RATE_LIMIT,
            exchange_rate_limit: DEFAULT_EXCHANGE_RATE_LIMIT,
            upload_rate_limit: DEFAULT_UPLOAD_RATE_LIMIT,
            report_rate_limit: DEFAULT_REPORT_RATE_LIMIT,
            callback_rate_limit: DEFAULT_CALLBACK_RATE_LIMIT,
            rating_rate_limit: DEFAULT_RATING_RATE_LIMIT,
            download_rate_limit: DEFAULT_DOWNLOAD_RATE_LIMIT,
            read_rate_limit: DEFAULT_READ_RATE_LIMIT,
            user_max_bytes: DEFAULT_USER_MAX_BYTES,
            user_max_pending: DEFAULT_USER_MAX_PENDING,
            storage_max_bytes: DEFAULT_STORAGE_MAX_BYTES,
            newcomers_max_bytes: DEFAULT_STORAGE_MAX_BYTES / 2,
            keep_free_bytes: KEEP_FREE_BYTES,
            rejected_keep_secs: DEFAULT_REJECTED_KEEP_SECS,
            max_receiving_uploads: DEFAULT_MAX_RECEIVING_UPLOADS,
            upload_grace_secs: DEFAULT_UPLOAD_GRACE_SECS,
            upload_min_rate: DEFAULT_UPLOAD_MIN_RATE,
            package_wait_secs: DEFAULT_PACKAGE_WAIT_SECS,
            stall_secs: DEFAULT_STALL_SECS,
            scan_max_total_bytes: DEFAULT_SCAN_MAX_TOTAL_BYTES,
            scan_max_entry_bytes: DEFAULT_SCAN_MAX_ENTRY_BYTES,
            scan_max_entries: DEFAULT_SCAN_MAX_ENTRIES,
            scan_timeout_secs: DEFAULT_SCAN_TIMEOUT_SECS,
            max_concurrent_scans: DEFAULT_MAX_CONCURRENT_SCANS,
        }
    }

    pub fn validate(&self) -> Result<(), String> {
        if self.github_client_id.is_empty() || self.github_client_secret.is_empty() {
            return Err("GitHub OAuth client id/secret must not be empty".to_string());
        }
        if self.session_ttl_secs <= 0 || self.oauth_state_ttl_secs <= 0 || self.exchange_ttl_secs <= 0 {
            return Err("token/state TTLs must be positive".to_string());
        }
        if self.rate_window_secs <= 0 {
            return Err("GT_RATE_WINDOW_SECS must be positive".to_string());
        }
        if self.max_upload_bytes < 1024 || self.max_upload_bytes > 256 * 1024 * 1024 {
            return Err("GT_MAX_UPLOAD_BYTES must be between 1 KiB and 256 MiB".to_string());
        }
        if self.max_large_upload_bytes > MAX_TRACK_MOD_BYTES {
            return Err("GT_MAX_LARGE_UPLOAD_BYTES must be at most 5 GiB; 0 takes no large mods".to_string());
        }
        if self.start_rate_limit == 0
            || self.signup_rate_limit == 0
            || self.signin_rate_limit == 0
            || self.exchange_rate_limit == 0
            || self.upload_rate_limit == 0
            || self.report_rate_limit == 0
            || self.callback_rate_limit == 0
            || self.rating_rate_limit == 0
            || self.download_rate_limit == 0
            || self.read_rate_limit == 0
            || self.max_receiving_uploads == 0
            || self.upload_min_rate == 0
        {
            return Err("rate limits must be positive".to_string());
        }
        if self.stall_secs == 0 || self.stall_secs > 600 {
            return Err("GT_STALL_SECS must be between 1 and 600".to_string());
        }
        if self.scan_max_entry_bytes == 0
            || self.scan_max_total_bytes == 0
            || self.scan_max_total_bytes > 512 * 1024 * 1024
            || self.scan_max_entry_bytes > self.scan_max_total_bytes
        {
            return Err("GT_SCAN_MAX_ENTRY_BYTES/TOTAL_BYTES must be positive and entry <= total <= 512 MiB".to_string());
        }
        if self.scan_max_entries == 0 || self.scan_max_entries > 16384 {
            return Err("GT_SCAN_MAX_ENTRIES must be between 1 and 16384".to_string());
        }
        if self.scan_timeout_secs == 0 || self.scan_timeout_secs > 300 {
            return Err("GT_SCAN_TIMEOUT_SECS must be between 1 and 300".to_string());
        }
        if self.max_concurrent_scans == 0 || self.max_concurrent_scans > 16 {
            return Err("GT_MAX_CONCURRENT_SCANS must be between 1 and 16".to_string());
        }
        if let Some(hash) = &self.reviewer_token_sha256 {
            if hash.len() != 64 || !hash.bytes().all(|b| b.is_ascii_digit() || (b'a'..=b'f').contains(&b)) {
                return Err("GT_REVIEWER_TOKEN_SHA256 must be 64 hex digits".to_string());
            }
        }
        if axum::http::HeaderName::from_bytes(self.client_ip_header.as_bytes()).is_err() {
            return Err("GT_CLIENT_IP_HEADER must be a header name".to_string());
        }
        if self.site_secret.as_ref().is_some_and(|secret| secret.len() < 32) {
            return Err("GT_SITE_SECRET must have at least 32 characters".to_string());
        }
        validate_base_url("GT_PUBLIC_URL", &self.public_url)?;
        validate_base_url("GT_SITE_URL", &self.site_url)?;
        for admin in &self.admin_ids {
            if admin.is_empty() || admin.len() > 32 || !admin.bytes().all(|b| b.is_ascii_digit()) {
                return Err("GT_ADMIN_IDS entries must be numeric GitHub user IDs".to_string());
            }
        }
        validate_service_url(&self.github_authorize_url, &["github.com"], "/login/oauth/authorize", self.allow_insecure_mock)?;
        validate_service_url(&self.github_token_url, &["github.com"], "/login/oauth/access_token", self.allow_insecure_mock)?;
        validate_service_url(&self.github_user_url, &["api.github.com"], "/user", self.allow_insecure_mock)?;
        Ok(())
    }
}

pub fn now_unix() -> i64 {
    std::time::SystemTime::now()
        .duration_since(std::time::UNIX_EPOCH)
        .map(|d| d.as_secs() as i64)
        .unwrap_or(0)
}

fn validate_base_url(name: &str, url: &str) -> Result<(), String> {
    if url.is_empty() || url.len() > 2048 || url.contains('?') || url.contains('#') || url.contains('@')
        || url.chars().any(|c| c.is_control() || c.is_whitespace())
    {
        return Err(format!("{name} must be a base URL without query, fragment, userinfo or whitespace"));
    }
    let (scheme, rest) = url.split_once("://").ok_or_else(|| format!("{name} must use http or https"))?;
    if !matches!(scheme, "http" | "https") || rest.is_empty() || rest.contains('\\') {
        return Err(format!("{name} must be an http(s) base URL"));
    }
    Ok(())
}

fn validate_service_url(
    url: &str,
    https_hosts: &[&str],
    expected_path: &str,
    allow_mock: bool,
) -> Result<(), String> {
    if url.is_empty() || url.len() > 2048 || url.contains('@')
        || url.contains('?') || url.contains('#')
        || url.chars().any(|c| c.is_control() || c.is_whitespace())
    {
        return Err("GitHub endpoint URL contains forbidden characters".to_string());
    }
    let (scheme, rest) = url
        .split_once("://")
        .ok_or_else(|| "GitHub endpoint URL must include a scheme".to_string())?;
    let (authority, path) = match rest.find('/') {
        Some(index) => (&rest[..index], &rest[index..]),
        None => (rest, "/"),
    };
    if authority.is_empty() || authority.contains('\\') || rest.contains('\\') {
        return Err("GitHub endpoint URL has an invalid authority/path".to_string());
    }
    if scheme == "https" {
        let host = authority.to_ascii_lowercase();
        if !https_hosts.iter().any(|allowed| host == *allowed) || path != expected_path {
            return Err("GitHub endpoint URL must use an allowlisted HTTPS GitHub host/path".to_string());
        }
        return Ok(());
    }
    if allow_mock && scheme == "http" {
        let (host, port) = authority
            .rsplit_once(':')
            .ok_or_else(|| "mock GitHub endpoint must be 127.0.0.1:<port>".to_string())?;
        if host != "127.0.0.1"
            || port.parse::<u16>().map_err(|_| "invalid mock port".to_string())? == 0
        {
            return Err("mock GitHub endpoints must use http://127.0.0.1:<port>".to_string());
        }
        if !path.starts_with('/') {
            return Err("mock GitHub endpoint path is invalid".to_string());
        }
        return Ok(());
    }
    Err("GitHub endpoint URL must be HTTPS and on the allowlisted GitHub hosts (HTTP loopback only in explicit mock mode)".to_string())
}
