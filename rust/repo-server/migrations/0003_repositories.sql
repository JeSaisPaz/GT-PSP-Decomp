-- What was last seen of the GitHub repository a mod's page names.
CREATE TABLE IF NOT EXISTS repositories (
    mod_id TEXT PRIMARY KEY REFERENCES mods(id) ON DELETE CASCADE,
    repository TEXT NOT NULL,
    -- GitHub's number of the repository that proved itself: a name may be somebody else's later
    repository_id INTEGER,
    repository_etag TEXT,
    -- of the list of releases, once everything in it is dealt with
    etag TEXT,
    readme_etag TEXT,
    readme TEXT,
    releases_json TEXT,
    -- GitHub's numbers of the releases in its list that were taken, refused, or passed over for a newer one
    dealt TEXT NOT NULL DEFAULT '[]',
    -- why the last release was not taken; stays until a later one is
    refused TEXT,
    -- why the last look failed
    last_error TEXT,
    checked_at INTEGER NOT NULL
);
