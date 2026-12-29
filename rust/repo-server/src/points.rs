//! Creator points and ranks, worked out from what is stored, and who has downloaded what today.

use std::collections::HashSet;
use std::net::Ipv6Addr;
use std::sync::Mutex;

use rusqlite::params;
use sha2::{Digest, Sha256};

use crate::db::{db_err, Db};
use crate::error::ApiError;

const DAY_SECS: i64 = 24 * 3600;
/// So many downloads are remembered in a day; later ones are not counted.
pub const MOST_SEEN: usize = 100_000;

/// Of rating `r` by account `a`, which is a week old and not banned: it is the newest one of its person
/// for the mod, whatever the version, and not the owner's own of mod `m`.
macro_rules! counts_once {
    () => {
        "a.banned = 0 AND a.created_at <= unixepoch() - 7 * 24 * 3600 AND r.user_id != m.owner_id AND NOT EXISTS (SELECT 1 FROM ratings later
             WHERE later.mod_id = r.mod_id AND later.user_id = r.user_id
               AND (later.updated_at, later.rowid) > (r.updated_at, r.rowid))"
    };
}
pub(crate) use counts_once;

/// The points of the user whose number `$user` is, over his mods that are not hidden or taken down: 10
/// for each person whose rating of one counts and is 4 or 5 stars, 1 for ten downloads, 100 for each pick
/// of the owner.
macro_rules! points {
    ($user:literal) => {
        concat!(
            "(SELECT COALESCE(SUM(m.downloads), 0) / 10 + 100 * COALESCE(SUM(m.picked != 0), 0) FROM mods m
                 WHERE m.owner_id = ", $user, " AND m.status = 'active' AND m.takedown IS NULL)
             + 10 * (SELECT COUNT(*) FROM mods m JOIN ratings r ON r.mod_id = m.id JOIN users a ON a.id = r.user_id
                 WHERE m.owner_id = ", $user, " AND m.status = 'active' AND m.takedown IS NULL AND r.rating >= 4
                   AND ", $crate::points::counts_once!(), ")"
        )
    };
}
pub(crate) use points;

const RANKS: [(i64, &str); 5] =
    [(0, "novice"), (50, "amateur"), (250, "professional"), (1000, "expert"), (4000, "master")];

/// How many ranks above the first.
pub fn level(points: i64) -> usize {
    RANKS.iter().skip(1).take_while(|(from, _)| points >= *from).count()
}

pub fn rank(points: i64) -> &'static str {
    RANKS[level(points)].1
}

pub fn of(db: &Db, user_id: i64) -> Result<i64, ApiError> {
    db.conn()
        .query_row(concat!("SELECT ", points!("?1")), params![user_id], |r| r.get(0))
        .map_err(db_err)
}

/// Who downloaded what today, as hashes under a key that is only here: nobody can find an address in
/// them, and tomorrow they are gone. shortcut: a restart forgets them too, so that somebody may count
/// twice on that day; keep them in the database if downloads ever have to be exact.
#[derive(Default)]
pub struct Downloads(Mutex<Day>);

#[derive(Default)]
struct Day {
    day: i64,
    key: [u8; 32],
    seen: HashSet<[u8; 32]>,
}

impl Downloads {
    /// The first download of the mod by this address today. One IPv6 line may hold a /48.
    pub fn is_new(&self, mod_id: &str, address: &str, now: i64) -> bool {
        let line = address.parse::<Ipv6Addr>().map(|v6| Ipv6Addr::from_bits(v6.to_bits() >> 80 << 80).to_string());
        let mut today = self.0.lock().expect("downloads mutex");
        let day = now.div_euclid(DAY_SECS);
        if today.seen.is_empty() || today.day != day {
            let mut key = [0; 32];
            // Without a key an address could be guessed: rather count nothing.
            if getrandom::fill(&mut key).is_err() {
                return false;
            }
            *today = Day { day, key, seen: HashSet::new() };
        }
        if today.seen.len() >= MOST_SEEN {
            return false;
        }
        let mut hash = Sha256::new();
        hash.update(today.key);
        hash.update(mod_id);
        hash.update([0]);
        hash.update(line.as_deref().unwrap_or(address));
        today.seen.insert(hash.finalize().into())
    }
}
