PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    github_id TEXT NOT NULL UNIQUE,
    login TEXT NOT NULL,
    is_admin INTEGER NOT NULL DEFAULT 0,
    banned INTEGER NOT NULL DEFAULT 0,
    created_at INTEGER NOT NULL,
    updated_at INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS oauth_states (
    state TEXT PRIMARY KEY,
    client_state TEXT NOT NULL,
    redirect_uri TEXT NOT NULL,
    code_challenge TEXT NOT NULL,
    created_at INTEGER NOT NULL,
    expires_at INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS exchange_codes (
    id TEXT PRIMARY KEY,
    code_hash TEXT NOT NULL,
    user_id INTEGER NOT NULL REFERENCES users(id),
    redirect_uri TEXT NOT NULL,
    client_state TEXT NOT NULL,
    code_challenge TEXT NOT NULL,
    created_at INTEGER NOT NULL,
    expires_at INTEGER NOT NULL,
    used_at INTEGER
);

CREATE TABLE IF NOT EXISTS sessions (
    id TEXT PRIMARY KEY,
    token_hash TEXT NOT NULL,
    user_id INTEGER NOT NULL REFERENCES users(id),
    created_at INTEGER NOT NULL,
    expires_at INTEGER NOT NULL,
    revoked_at INTEGER
);

CREATE TABLE IF NOT EXISTS recovery_codes (
    user_id INTEGER NOT NULL REFERENCES users(id),
    code_hash TEXT NOT NULL,
    used_at INTEGER,
    PRIMARY KEY (user_id, code_hash)
);

-- What GitHub said to a sign-in, a link or a new password begun on the site, until the browser that
-- began it asks for it.
CREATE TABLE IF NOT EXISTS github_returns (
    id TEXT PRIMARY KEY,
    code_hash TEXT NOT NULL,
    browser_hash TEXT NOT NULL,
    purpose TEXT NOT NULL,
    user_id INTEGER,
    proof TEXT NOT NULL,
    github_id TEXT NOT NULL,
    github_login TEXT NOT NULL,
    expires_at INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS mods (
    id TEXT PRIMARY KEY,
    owner_id INTEGER NOT NULL REFERENCES users(id),
    name TEXT NOT NULL,
    summary TEXT NOT NULL DEFAULT '',
    author TEXT NOT NULL,
    latest_version TEXT NOT NULL,
    status TEXT NOT NULL DEFAULT 'active' CHECK (status IN ('active', 'unlisted', 'removed')),
    unsafe INTEGER NOT NULL DEFAULT 0,
    enhancement INTEGER NOT NULL DEFAULT 0,
    permissions TEXT NOT NULL DEFAULT '[]',
    created_at INTEGER NOT NULL,
    updated_at INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS mod_versions (
    mod_id TEXT NOT NULL REFERENCES mods(id) ON DELETE CASCADE,
    version TEXT NOT NULL,
    sha256 TEXT NOT NULL,
    package_path TEXT NOT NULL,
    size INTEGER NOT NULL,
    scan_json TEXT NOT NULL,
    created_at INTEGER NOT NULL,
    review_state TEXT NOT NULL DEFAULT 'pending' CHECK (review_state IN ('pending', 'approved', 'rejected')),
    review_reason TEXT,
    pulled INTEGER NOT NULL DEFAULT 0,
    -- approved without the owner (by itself or by the model); a recall of an earlier version puts
    -- these back into review
    auto INTEGER NOT NULL DEFAULT 0,
    model_seen INTEGER NOT NULL DEFAULT 0,
    decided_at INTEGER,
    PRIMARY KEY (mod_id, version)
);

CREATE TABLE IF NOT EXISTS reports (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    mod_id TEXT NOT NULL,
    version TEXT NOT NULL,
    reporter_key TEXT NOT NULL,
    reason TEXT NOT NULL,
    details TEXT NOT NULL DEFAULT '',
    status TEXT NOT NULL DEFAULT 'open',
    created_at INTEGER NOT NULL,
    UNIQUE (mod_id, version, reporter_key, reason)
);
CREATE INDEX IF NOT EXISTS reports_mod_idx ON reports (mod_id, version);

CREATE TABLE IF NOT EXISTS ratings (
    mod_id TEXT NOT NULL,
    version TEXT NOT NULL,
    user_id INTEGER NOT NULL REFERENCES users(id),
    rating INTEGER NOT NULL CHECK (rating >= 1 AND rating <= 5),
    created_at INTEGER NOT NULL,
    updated_at INTEGER NOT NULL,
    PRIMARY KEY (mod_id, version, user_id)
);

CREATE TABLE IF NOT EXISTS moderation_audit (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    admin_user_id INTEGER NOT NULL REFERENCES users(id),
    mod_id TEXT NOT NULL,
    version TEXT,
    action TEXT NOT NULL,
    old_status TEXT,
    new_status TEXT,
    note TEXT NOT NULL DEFAULT '',
    created_at INTEGER NOT NULL
);
CREATE INDEX IF NOT EXISTS moderation_audit_mod_idx ON moderation_audit (mod_id, id);
