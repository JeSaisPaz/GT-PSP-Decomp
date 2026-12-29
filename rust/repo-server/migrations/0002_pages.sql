-- live_json is what everybody reads while the state is 'live'; pending_json waits for the owner.
CREATE TABLE IF NOT EXISTS mod_pages (
    mod_id TEXT PRIMARY KEY REFERENCES mods(id) ON DELETE CASCADE,
    live_json TEXT,
    pending_json TEXT,
    state TEXT NOT NULL DEFAULT 'pending' CHECK (state IN ('pending', 'live', 'hidden')),
    -- the owner's words of the last rejection or hiding, until something newer happens
    refusal TEXT,
    -- the page he rejected last, which does not wait again when it is sent again
    refused_json TEXT,
    updated_at INTEGER NOT NULL
);

-- Every picture an account sent beside its mods, by its path in the storage ('pages/...', 'posts/...').
-- The quota and the backup go by this table.
CREATE TABLE IF NOT EXISTS pictures (
    path TEXT PRIMARY KEY,
    user_id INTEGER NOT NULL REFERENCES users(id),
    size INTEGER NOT NULL,
    -- when it was sent, or a page last seen to name it
    used_at INTEGER NOT NULL
);
CREATE INDEX IF NOT EXISTS pictures_user_idx ON pictures (user_id);
