//! Accounts with a name and a password, and the recovery codes that set a new one.
//!
//! No e-mail is known, so a lost password comes back only by a code (or a linked GitHub account).

use std::sync::Arc;

use argon2::password_hash::{Error as HashError, PasswordHasher, PasswordVerifier};
use argon2::{Algorithm, Argon2, Params, Version};
use axum::http::StatusCode;
use rusqlite::{params, Connection, OptionalExtension};
use tokio::sync::Semaphore;

use crate::auth::{random_hex, sha256_hex};
use crate::db::{
    create_session_in, db_err, delete_account_in, end_links_in, end_sessions_in, row_to_user, session_holds_in,
    upsert_user_in, user_in, Db, GithubReturn, Leftover, NewSession, Purpose, Session, User, USER_COLUMNS,
};
use crate::error::ApiError;

const CODES: usize = 10;
const BASE32: &[u8; 32] = b"ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";

/// Names that would speak for the Workshop, written without `-` and `_`.
const RESERVED: &[&str] = &[
    "admin", "administrator", "aireviewer", "anonymous", "deleted", "deletedaccount", "github", "gtbeyond", "mod",
    "moderator", "official", "owner", "reviewer", "root", "staff", "support", "system", "team", "workshop",
];

/// Checked when the name is unknown, so that the answer takes as long as for a wrong password.
const DUMMY: &str = "$argon2id$v=19$m=19456,t=2,p=1$AAAAAAAAAAAAAAAAAAAAAA$AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";

/// Each hash takes 19 MiB and a core: 2 at a time, and 16 more may wait.
const HASHES: usize = 2;
const WAITING: usize = 16;

pub(crate) struct Hashing {
    running: Arc<Semaphore>,
    let_in: Arc<Semaphore>,
}

impl Default for Hashing {
    fn default() -> Self {
        Self { running: Arc::new(Semaphore::new(HASHES)), let_in: Arc::new(Semaphore::new(HASHES + WAITING)) }
    }
}

async fn hashing<T: Send + 'static>(
    db: &Db,
    work: impl FnOnce(Argon2<'static>) -> Result<T, ApiError> + Send + 'static,
) -> Result<T, ApiError> {
    let failed = || ApiError::internal("password hashing failed");
    let place = Arc::clone(&db.hashing.let_in).try_acquire_owned().map_err(|_| {
        ApiError::new(StatusCode::SERVICE_UNAVAILABLE, "busy", "too many people sign in right now; try again in a moment")
    })?;
    let permit = Arc::clone(&db.hashing.running).acquire_owned().await.map_err(|_| failed())?;
    tokio::task::spawn_blocking(move || {
        // Held by the work itself: a caller that goes away does not end it.
        let _held = (place, permit);
        let params = Params::new(19 * 1024, 2, 1, None).map_err(|_| failed())?;
        work(Argon2::new(Algorithm::Argon2id, Version::V0x13, params))
    })
    .await
    .map_err(|_| failed())?
}

fn random<const N: usize>() -> Result<[u8; N], ApiError> {
    let mut bytes = [0; N];
    getrandom::fill(&mut bytes).map_err(|_| ApiError::internal("secure random source unavailable"))?;
    Ok(bytes)
}

async fn hash(db: &Db, password: &str) -> Result<String, ApiError> {
    if !(10..=200).contains(&password.chars().count()) {
        return Err(ApiError::unprocessable("invalid_password", "a password has 10 to 200 characters"));
    }
    let password = password.to_string();
    let salt = random::<16>()?;
    hashing(db, move |argon2| {
        let hash = argon2.hash_password_with_salt(password.as_bytes(), &salt);
        hash.map(|hash| hash.to_string()).map_err(|_| ApiError::internal("password hashing failed"))
    })
    .await
}

fn check_name(name: &str) -> Result<(), ApiError> {
    if !(3..=20).contains(&name.len())
        || !name.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'-'))
    {
        return Err(ApiError::unprocessable("invalid_name", "a name has 3 to 20 of the characters a-z 0-9 _ -"));
    }
    if RESERVED.contains(&name.to_ascii_lowercase().replace(['-', '_'], "").as_str()) {
        return Err(ApiError::unprocessable("name_reserved", "this name is reserved"));
    }
    Ok(())
}

/// Refuses a name another account has, or is known by from GitHub. When GitHub gave a login to
/// somebody else later on, the account that had it first keeps it.
fn refuse_taken_in(conn: &Connection, name: &str, user_id: Option<i64>) -> Result<(), ApiError> {
    let (named, known_as): (bool, Option<i64>) = conn
        .query_row(
            "SELECT EXISTS (SELECT 1 FROM users WHERE name = ?1 COLLATE NOCASE),
                    (SELECT MIN(id) FROM users WHERE login = ?1 COLLATE NOCASE)",
            params![name],
            |r| Ok((r.get(0)?, r.get(1)?)),
        )
        .map_err(db_err)?;
    if named || (known_as.is_some() && known_as != user_id) {
        return Err(ApiError::conflict("name_taken", "this name is taken"));
    }
    Ok(())
}

/// Ten new codes in place of those not used yet; only their hashes are kept.
fn replace_codes_in(conn: &Connection, user_id: i64) -> Result<Vec<String>, ApiError> {
    conn.execute("DELETE FROM recovery_codes WHERE user_id = ?1 AND used_at IS NULL", params![user_id])
        .map_err(db_err)?;
    let mut codes = Vec::with_capacity(CODES);
    for _ in 0..CODES {
        let bits = random::<10>()?.iter().fold(0u128, |bits, byte| bits << 8 | u128::from(*byte));
        let letters: String = (0..16).rev().map(|i| BASE32[(bits >> (5 * i)) as usize & 31] as char).collect();
        conn.execute(
            "INSERT INTO recovery_codes (user_id, code_hash) VALUES (?1, ?2)",
            params![user_id, sha256_hex(letters.as_bytes())],
        )
        .map_err(db_err)?;
        codes.push([&letters[..4], &letters[4..8], &letters[8..12], &letters[12..]].join("-"));
    }
    Ok(codes)
}

/// A new account without GitHub, and its recovery codes, which are never shown again.
pub async fn create(db: &Db, name: &str, password: &str, now: i64) -> Result<(User, Vec<String>), ApiError> {
    make(db, name, password, None, now).await
}

/// [`create`], and signed in to the site at once.
pub async fn sign_up(
    db: &Db,
    name: &str,
    password: &str,
    session: &NewSession,
) -> Result<(User, Vec<String>), ApiError> {
    make(db, name, password, Some(session), session.now).await
}

async fn make(
    db: &Db,
    name: &str,
    password: &str,
    session: Option<&NewSession>,
    now: i64,
) -> Result<(User, Vec<String>), ApiError> {
    check_name(name)?;
    refuse_taken_in(&db.conn(), name, None)?;
    let hash = hash(db, password).await?;
    let github_id = format!("local:{}", random_hex(16)?);
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    refuse_taken_in(&tx, name, None)?;
    // `login` is what an older server shows.
    tx.execute(
        "INSERT INTO users (github_id, login, name, password, created_at, updated_at) VALUES (?1, ?2, ?2, ?3, ?4, ?4)",
        params![github_id, name, hash, now],
    )
    .map_err(db_err)?;
    if let Some(session) = session {
        create_session_in(&tx, session, tx.last_insert_rowid(), true, false)?;
    }
    finish(tx, &github_id)
}

/// A name and a password for a GitHub account that has none yet. The name stays for good.
pub async fn claim(
    db: &Db,
    user_id: i64,
    name: &str,
    password: &str,
    now: i64,
) -> Result<(User, Vec<String>), ApiError> {
    check_name(name)?;
    refuse_claim_in(&db.conn(), user_id, name)?;
    let hash = hash(db, password).await?;
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    let github_id = refuse_claim_in(&tx, user_id, name)?;
    tx.execute(
        "UPDATE users SET name = ?2, password = ?3, updated_at = ?4 WHERE id = ?1",
        params![user_id, name, hash, now],
    )
    .map_err(db_err)?;
    finish(tx, &github_id)
}

/// The GitHub number of an account that may take `name`.
fn refuse_claim_in(conn: &Connection, user_id: i64, name: &str) -> Result<String, ApiError> {
    let user = user_in(conn, "u.id = ?1", &user_id)?
        .filter(|user| user.name.is_some() || user.github.is_some())
        .ok_or_else(|| ApiError::not_found("user_not_found", "user not found"))?;
    if user.name.is_some() {
        return Err(ApiError::conflict("name_set", "this account has a name already"));
    }
    refuse_taken_in(conn, name, Some(user_id))?;
    Ok(user.github_id)
}

fn finish(tx: rusqlite::Transaction<'_>, github_id: &str) -> Result<(User, Vec<String>), ApiError> {
    let user = user_in(&tx, "u.github_id = ?1", &github_id)?
        .ok_or_else(|| ApiError::internal("account disappeared"))?;
    let codes = replace_codes_in(&tx, user.id)?;
    tx.commit().map_err(db_err)?;
    Ok((user, codes))
}

/// An account whose password was right, and the hash that said so. Hashing takes a while, and the
/// password may change meanwhile: whatever is done on the strength of it asks [`Proven::holds_in`]
/// in the transaction that does it.
///
/// Both are private: a session made from the user's number alone would skip that question.
pub struct Proven {
    user: User,
    hash: String,
}

impl Proven {
    /// The name to show.
    pub fn name(&self) -> &str {
        &self.user.publisher
    }

    /// Stands for this proof where it has to be stored; another password, even the same words, has another.
    pub(crate) fn mark(&self) -> String {
        sha256_hex(self.hash.as_bytes())
    }

    fn holds_in(&self, conn: &Connection) -> Result<(), ApiError> {
        let holds: bool = conn
            .query_row(
                "SELECT EXISTS (SELECT 1 FROM users WHERE id = ?1 AND password = ?2)",
                params![self.user.id, self.hash],
                |r| r.get(0),
            )
            .map_err(db_err)?;
        if !holds {
            return Err(wrong_login());
        }
        Ok(())
    }
}

/// The account of that name, when the password is its own.
pub async fn check(db: &Db, name: &str, password: &str) -> Result<Option<Proven>, ApiError> {
    let found: Option<(User, Option<String>)> = db
        .conn()
        .query_row(
            &format!("SELECT {USER_COLUMNS}, u.password FROM users u WHERE u.name = ?1 COLLATE NOCASE"),
            params![name],
            |r| Ok((row_to_user(r)?, r.get("password")?)),
        )
        .optional()
        .map_err(db_err)?;
    // An account without a password has nothing that could be right.
    let proven = found.and_then(|(user, hash)| hash.map(|hash| Proven { user, hash }));
    let stored = proven.as_ref().map_or_else(|| DUMMY.to_string(), |proven| proven.hash.clone());
    let password = password.to_string();
    let right = hashing(db, move |argon2| match argon2.verify_password(password.as_bytes(), stored.as_str()) {
        Ok(()) => Ok(true),
        Err(HashError::PasswordInvalid) => Ok(false),
        Err(_) => Err(ApiError::internal("stored password is damaged")),
    })
    .await?;
    Ok(proven.filter(|_| right))
}

/// A session of the site, opened with the password.
pub fn begin_session(db: &Db, proven: &Proven, new: &NewSession) -> Result<(), ApiError> {
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    proven.holds_in(&tx)?;
    create_session_in(&tx, new, proven.user.id, true, false)?;
    tx.commit().map_err(db_err)
}

/// Set a new password with a recovery code. Ends every session and every sign-in on its way, and
/// returns new codes: whoever read the old list can do nothing with it any more.
pub async fn recover(
    db: &Db,
    name: &str,
    code: &str,
    new_password: &str,
    now: i64,
) -> Result<Vec<String>, ApiError> {
    let hash = hash(db, new_password).await?;
    let letters: String =
        code.chars().filter(|c| *c != '-' && !c.is_whitespace()).map(|c| c.to_ascii_uppercase()).collect();
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    let user_id: Option<i64> = tx
        .query_row(
            "UPDATE recovery_codes SET used_at = ?3
             WHERE used_at IS NULL AND code_hash = ?2
               AND user_id = (SELECT id FROM users WHERE name = ?1 COLLATE NOCASE)
             RETURNING user_id",
            params![name, sha256_hex(letters.as_bytes()), now],
            |r| r.get(0),
        )
        .optional()
        .map_err(db_err)?;
    let Some(user_id) = user_id else {
        return Err(wrong_code());
    };
    let codes = set_password_in(&tx, user_id, &hash, None, now)?;
    tx.commit().map_err(db_err)?;
    Ok(codes)
}

/// New codes for an account that showed its password; the old ones end.
pub fn new_codes(db: &Db, proven: &Proven, now: i64) -> Result<Vec<String>, ApiError> {
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    proven.holds_in(&tx)?;
    let user_id = proven.user.id;
    tx.execute("UPDATE users SET updated_at = ?2 WHERE id = ?1", params![user_id, now]).map_err(db_err)?;
    end_links_in(&tx, user_id)?;
    let codes = replace_codes_in(&tx, user_id)?;
    tx.commit().map_err(db_err)?;
    Ok(codes)
}

/// Nothing that opened the account before opens it afterwards, but the session `keep`: returns the new codes.
fn set_password_in(
    conn: &Connection,
    user_id: i64,
    hash: &str,
    keep: Option<&str>,
    now: i64,
) -> Result<Vec<String>, ApiError> {
    conn.execute("UPDATE users SET password = ?2, updated_at = ?3 WHERE id = ?1", params![user_id, hash, now])
        .map_err(db_err)?;
    end_sessions_in(conn, user_id, keep)?;
    replace_codes_in(conn, user_id)
}

/// Another password for an account that showed the old one. Ends every session but this one, and
/// returns new codes: whoever knew the old password may have made the old ones.
pub async fn change_password(
    db: &Db,
    session: &Session,
    proven: &Proven,
    new_password: &str,
    now: i64,
) -> Result<Vec<String>, ApiError> {
    let hash = hash(db, new_password).await?;
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    proven.holds_in(&tx)?;
    let codes = set_password_in(&tx, proven.user.id, &hash, Some(&session.id), now)?;
    tx.commit().map_err(db_err)?;
    Ok(codes)
}

/// Deletes an account that showed its password; returns the stored files to delete.
pub fn delete(db: &Db, proven: &Proven, now: i64) -> Result<Leftover, ApiError> {
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    proven.holds_in(&tx)?;
    let leftover = delete_account_in(&tx, proven.user.id, now)?;
    tx.commit().map_err(db_err)?;
    Ok(leftover)
}

/// Ends a way to GitHub that the site began, once: signs in (`new` becomes the session), sets a new
/// password and signs in (with new codes), or links GitHub to the account of `session`, which began it.
pub async fn finish_github(
    db: &Db,
    back: &GithubReturn,
    session: Option<&Session>,
    new_password: Option<&str>,
    is_admin: bool,
    new: &NewSession,
) -> Result<(User, Option<Vec<String>>), ApiError> {
    // Before the code is used up: a password may be typed again.
    let hash = match back.purpose {
        Purpose::Reset => Some(hash(db, new_password.unwrap_or_default()).await?),
        _ => None,
    };
    let now = new.now;
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    if tx.execute("DELETE FROM github_returns WHERE id = ?1", params![back.id]).map_err(db_err)? == 0 {
        return Err(invalid_github_code());
    }
    let known = user_in(&tx, "u.github_id = ?1", &back.github_id)?;
    let mut codes = None;
    let user = match hash {
        Some(hash) => {
            let user = known.ok_or_else(|| ApiError::not_found("no_account", "no account has this GitHub account"))?;
            if user.name.is_none() {
                return Err(ApiError::conflict("name_needed", "sign in with GitHub and choose a name first"));
            }
            codes = Some(set_password_in(&tx, user.id, &hash, None, now)?);
            user
        }
        None if back.purpose == Purpose::Link => {
            let session = session.filter(|session| Some(session.user.id) == back.user_id).ok_or_else(invalid_github_code)?;
            session_holds_in(&tx, session)?;
            // The password shown at the start may have been changed while the browser was at GitHub.
            let password: Option<String> = tx
                .query_row("SELECT password FROM users WHERE id = ?1", params![session.user.id], |r| r.get(0))
                .map_err(db_err)?;
            if password.is_none_or(|hash| sha256_hex(hash.as_bytes()) != back.proof) {
                return Err(invalid_github_code());
            }
            if known.is_some() {
                return Err(ApiError::conflict("github_in_use", "this GitHub account belongs to another account"));
            }
            let linked = tx
                .execute(
                    "UPDATE users SET github_id = ?2, github = ?3, is_admin = ?4, updated_at = ?5
                     WHERE id = ?1 AND github_id GLOB 'local:*'",
                    params![session.user.id, back.github_id, back.github_login, is_admin, now],
                )
                .map_err(db_err)?;
            if linked == 0 {
                return Err(github_linked());
            }
            user_in(&tx, "u.id = ?1", &session.user.id)?.ok_or_else(|| ApiError::internal("account disappeared"))?
        }
        None => upsert_user_in(&tx, &back.github_id, &back.github_login, is_admin, now)?,
    };
    if back.purpose != Purpose::Link {
        create_session_in(&tx, new, user.id, true, true)?;
    }
    tx.commit().map_err(db_err)?;
    Ok((user, codes))
}

/// Takes GitHub off an account that showed its password; the GitHub account is free again. Ends
/// every session GitHub opened but this one, which goes on as one by password, and returns new codes.
pub fn unlink_github(db: &Db, session: &Session, proven: &Proven, now: i64) -> Result<Vec<String>, ApiError> {
    let local = format!("local:{}", random_hex(16)?);
    let user_id = proven.user.id;
    let mut conn = db.conn();
    let tx = conn.transaction().map_err(db_err)?;
    proven.holds_in(&tx)?;
    session_holds_in(&tx, session)?;
    let banned: bool =
        tx.query_row("SELECT banned FROM users WHERE id = ?1", params![user_id], |r| r.get(0)).map_err(db_err)?;
    if banned {
        // Its GitHub account would open a new one that is not.
        return Err(ApiError::forbidden("banned", "a banned account keeps its GitHub account"));
    }
    let unlinked = tx
        .execute(
            "UPDATE users SET github_id = ?2, github = NULL, is_admin = 0, updated_at = ?3
             WHERE id = ?1 AND github_id GLOB '[0-9]*'",
            params![user_id, local, now],
        )
        .map_err(db_err)?;
    if unlinked == 0 {
        return Err(github_not_linked());
    }
    tx.execute("DELETE FROM sessions WHERE user_id = ?1 AND by_github = 1 AND id != ?2", params![user_id, session.id])
        .map_err(db_err)?;
    tx.execute("UPDATE sessions SET by_github = 0 WHERE id = ?1", params![session.id]).map_err(db_err)?;
    tx.execute("DELETE FROM exchange_codes WHERE user_id = ?1", params![user_id]).map_err(db_err)?;
    end_links_in(&tx, user_id)?;
    let codes = replace_codes_in(&tx, user_id)?;
    tx.commit().map_err(db_err)?;
    Ok(codes)
}

pub(crate) fn wrong_login() -> ApiError {
    ApiError::unauthorized("wrong_login", "the name or the password is wrong")
}

pub(crate) fn wrong_code() -> ApiError {
    ApiError::unauthorized("invalid_code", "the name or the recovery code is wrong")
}

pub(crate) fn invalid_github_code() -> ApiError {
    ApiError::unauthorized("invalid_github_code", "begin again: this sign-in with GitHub is over or belongs to another browser")
}

pub(crate) fn github_not_linked() -> ApiError {
    ApiError::conflict("github_not_linked", "this account has no GitHub account")
}

pub(crate) fn github_linked() -> ApiError {
    ApiError::conflict("github_linked", "this account has a GitHub account already")
}

#[cfg(test)]
mod tests {
    use std::time::Duration;

    use super::*;

    /// What a hash costs is in its text, before the salt; salt and result have a fixed length.
    #[tokio::test]
    async fn an_unknown_name_costs_as_much_as_a_wrong_password() {
        let shape = |hash: &str| {
            let parts: Vec<&str> = hash.split('$').collect();
            (parts[..4].join("$"), parts[4].len(), parts[5].len(), parts.len())
        };
        let db = Db::open(":memory:").unwrap();
        assert_eq!(shape(&hash(&db, "correct horse battery").await.unwrap()), shape(DUMMY));

        // It is hashed, too: with both places taken the answer waits like any other.
        let places = db.hashing.running.acquire_many(HASHES as u32).await.unwrap();
        let mut unknown = std::pin::pin!(check(&db, "nobody", "correct horse battery"));
        assert!(tokio::time::timeout(Duration::from_millis(100), &mut unknown).await.is_err());
        drop(places);
        assert!(unknown.await.unwrap().is_none());
    }
}
