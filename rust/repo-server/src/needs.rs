//! What a mod needs: the other mods that its manifest names in `depends`, for its page to name.

use rusqlite::{OptionalExtension, params};
use serde::Serialize;

use gtcore::scan::ScanReport;

use crate::db::{Db, db_err};
use crate::error::ApiError;

/// More than a launcher installs at once.
const MOST: usize = 64;

/// A mod that another needs. Without a name and an author it is not in the Workshop, as far as players see.
#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct Need {
    pub id: String,
    pub name: Option<String>,
    pub author: Option<String>,
}

impl Db {
    /// What the version of `mod_id` that players get needs. `None` for one whose package was scanned before there was a list.
    pub fn needs(&self, mod_id: &str) -> Result<Option<Vec<Need>>, ApiError> {
        let conn = self.conn();
        let depends: Option<String> = conn
            .query_row(
                "SELECT json_extract(v.scan_json, '$.depends') FROM mods m
                 JOIN mod_versions v ON v.mod_id = m.id AND v.version = m.latest_version WHERE m.id = ?1",
                [mod_id],
                |row| row.get(0),
            )
            .optional()
            .map_err(db_err)?
            .flatten();
        let Some(depends) = depends else { return Ok(None) };
        let mut found = conn
            .prepare(
                "SELECT d.value, m.name, m.author FROM json_each(?1) d
                 LEFT JOIN mods m ON m.id = d.value AND m.status = 'active' AND m.takedown IS NULL
                     AND EXISTS (SELECT 1 FROM mod_versions v WHERE v.mod_id = m.id AND v.review_state = 'approved' AND v.pulled = 0)
                 ORDER BY d.key LIMIT ?2",
            )
            .map_err(db_err)?;
        let needs = found.query_map(params![depends, MOST as i64], |row| Ok(Need { id: row.get(0)?, name: row.get(1)?, author: row.get(2)? }));
        needs.map_err(db_err)?.collect::<Result<_, _>>().map(Some).map_err(db_err)
    }

    /// Notes what the package needs, from a new scan of it.
    pub fn set_depends(&self, mod_id: &str, version: &str, scan: &ScanReport) -> Result<(), ApiError> {
        let depends = serde_json::to_string(&scan.depends).map_err(|_| ApiError::internal("scan"))?;
        self.conn()
            .execute(
                "UPDATE mod_versions SET scan_json = json_set(scan_json, '$.depends', json(?3)) WHERE mod_id = ?1 AND version = ?2",
                params![mod_id, version, depends],
            )
            .map_err(db_err)?;
        Ok(())
    }
}
