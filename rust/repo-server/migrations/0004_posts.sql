-- A post never changes but for its state. Its picture lies in the storage as 'posts/<id>/picture.jpg' and
-- has a row in `pictures`; a video has neither.
CREATE TABLE IF NOT EXISTS posts (
    -- never given again: a decision or a report names it
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL REFERENCES users(id),
    title TEXT NOT NULL,
    -- a YouTube id, or the SHA-256 of the picture
    video TEXT,
    picture TEXT,
    width INTEGER NOT NULL,
    height INTEGER NOT NULL,
    state TEXT NOT NULL CHECK (state IN ('pending', 'live', 'hidden')),
    -- the owner's words when he hid it
    reason TEXT,
    created_at INTEGER NOT NULL
);
CREATE INDEX IF NOT EXISTS posts_user_idx ON posts (user_id);
CREATE INDEX IF NOT EXISTS posts_state_idx ON posts (state, id);
