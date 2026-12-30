use std::fs::{self, File, OpenOptions};
use std::io::Write;
use std::path::{Path, PathBuf};
use std::sync::Arc;
use std::sync::atomic::{AtomicBool, Ordering};
use std::time::SystemTime;

fn random_hex(bytes: usize) -> Result<String, String> {
    let mut buf = vec![0u8; bytes];
    getrandom::fill(&mut buf).map_err(|e| format!("random bytes unavailable: {e}"))?;
    Ok(buf.iter().map(|b| format!("{b:02x}")).collect())
}

fn safe_component(value: &str) -> bool {
    !value.is_empty()
        && value.len() <= 128
        && value != "."
        && value != ".."
        && value
            .bytes()
            .all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'-' | b'.' | b'+'))
}

fn safe_relative(rel: &str) -> bool {
    !rel.is_empty()
        && !rel.starts_with('/')
        && !rel.contains('\\')
        && !rel.contains(':')
        && rel.split('/').all(|p| p != "." && p != ".." && safe_component(p))
}

/// Walk an existing relative path from `base`, refusing any symlinked component.
fn checked_existing_path(base: &Path, relative: &str) -> Result<PathBuf, String> {
    if !safe_relative(relative) {
        return Err("unsafe storage path".to_string());
    }
    let mut current = base.to_path_buf();
    for part in relative.split('/') {
        current.push(part);
        let meta = fs::symlink_metadata(&current).map_err(|e| format!("storage stat: {e}"))?;
        if meta.file_type().is_symlink() {
            return Err("symlinked storage path component".to_string());
        }
    }
    Ok(current)
}

/// Ensure every existing parent component below `base` is a real directory
/// (not a symlink) before creating files underneath it.
fn ensure_safe_parent(base: &Path, relative: &str) -> Result<(), String> {
    if !safe_relative(relative) {
        return Err("unsafe storage path".to_string());
    }
    let parts: Vec<&str> = relative.split('/').collect();
    let mut current = base.to_path_buf();
    for part in &parts[..parts.len().saturating_sub(1)] {
        current.push(part);
        match fs::symlink_metadata(&current) {
            Ok(meta) => {
                if meta.file_type().is_symlink() || !meta.is_dir() {
                    return Err("unsafe storage directory component".to_string());
                }
            }
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => {
                fs::create_dir(&current).map_err(|e| format!("storage dir: {e}"))?;
            }
            Err(e) => return Err(format!("storage dir: {e}")),
        }
    }
    Ok(())
}

/// An upload in quarantine. Its file goes when this does, however the request ends; only one in parts stays while the
/// server stops, which goes on with it at the next start.
pub struct Staged {
    path: PathBuf,
    stopping: Option<Arc<AtomicBool>>,
}

impl Staged {
    pub fn path(&self) -> &Path {
        &self.path
    }
}

impl Drop for Staged {
    fn drop(&mut self) {
        if self.stopping.as_ref().is_some_and(|stopping| stopping.load(Ordering::Relaxed)) {
            return;
        }
        // A stored upload is gone already; a file that cannot be deleted goes at the next start.
        let _ = fs::remove_file(&self.path);
    }
}

/// What has arrived of an upload in parts, one for each account. All about it stands in the name of its file,
/// `part-<account>-<length of the whole>-<SHA-256 of the whole>`, so that it goes on after a restart.
#[derive(Debug, Clone)]
pub struct Part {
    path: PathBuf,
    pub user_id: i64,
    pub total: u64,
    pub received: u64,
    /// Nothing was added for an hour.
    pub idle: bool,
    /// `None` from a program that cannot go on with it.
    pub sha256: Option<String>,
}

impl Part {
    fn read(entry: &fs::DirEntry) -> Option<Self> {
        Self::read_at(entry, SystemTime::now())
    }

    fn read_at(entry: &fs::DirEntry, now: SystemTime) -> Option<Self> {
        let name = entry.file_name().into_string().ok()?;
        let [user_id, total, sha256] = name.strip_prefix("part-")?.split('-').collect::<Vec<_>>()[..] else { return None };
        let meta = entry.metadata().ok()?;
        let older = |at: std::io::Result<SystemTime>, seconds| {
            at.is_ok_and(|at| now.duration_since(at).is_ok_and(|age| age.as_secs() > seconds))
        };
        Some(Self {
            // However lately: one begun two days ago would else hold its room by a byte an hour for ever.
            idle: older(meta.modified(), 3600) || older(meta.created(), 48 * 3600),
            path: entry.path(),
            user_id: user_id.parse().ok()?,
            total: total.parse().ok()?,
            received: meta.len(),
            sha256: (sha256 != NO_SHA256).then(|| sha256.to_string()),
        })
    }

    /// The parts, all there, as an upload in quarantine.
    pub fn staged(self, stopping: &Arc<AtomicBool>) -> Staged {
        Staged { path: self.path, stopping: self.sha256.map(|_| Arc::clone(stopping)) }
    }
}

const NO_SHA256: &str = "unknown";

fn icon_path(package: &str) -> String {
    format!("{}.png", package.strip_suffix(".gtmod").unwrap_or(package))
}

#[derive(Debug, Clone)]
pub struct StoredPackage {
    pub relative_path: String,
    pub size: u64,
}

#[derive(Debug, Clone)]
pub struct Storage {
    root: PathBuf,
    quarantine: PathBuf,
}

impl Storage {
    pub fn new(root: impl Into<PathBuf>, quarantine: impl Into<PathBuf>) -> Result<Self, String> {
        let root = root.into();
        let quarantine = quarantine.into();
        fs::create_dir_all(&root).map_err(|e| format!("storage dir: {e}"))?;
        fs::create_dir_all(&quarantine).map_err(|e| format!("quarantine dir: {e}"))?;
        let root = fs::canonicalize(&root).map_err(|e| format!("storage canonicalize: {e}"))?;
        let quarantine = fs::canonicalize(&quarantine).map_err(|e| format!("quarantine canonicalize: {e}"))?;
        Ok(Self { root, quarantine })
    }

    pub fn root(&self) -> &Path {
        &self.root
    }

    /// A new file in the quarantine area for an upload. Never call `promote` unless its scan passed.
    pub fn stage(&self) -> Result<(Staged, File), String> {
        let path = self.quarantine.join(format!("upload-{}.tmp", random_hex(16)?));
        let file = OpenOptions::new()
            .write(true)
            .create_new(true)
            .open(&path)
            .map_err(|e| format!("quarantine open: {e}"))?;
        Ok((Staged { path, stopping: None }, file))
    }

    /// Every upload in parts that is here.
    pub fn parts(&self) -> Vec<Part> {
        fs::read_dir(&self.quarantine).into_iter().flatten().flatten().filter_map(|entry| Part::read(&entry)).collect()
    }

    pub fn part_of(&self, user_id: i64) -> Option<Part> {
        self.parts().into_iter().find(|part| part.user_id == user_id)
    }

    /// The file a part goes into that starts at `offset`, or how much of that upload is there instead. A new first part
    /// replaces whatever the account sent before.
    pub fn open_part(
        &self,
        user_id: i64,
        total: u64,
        sha256: Option<&str>,
        offset: u64,
    ) -> Result<Result<(Part, File), u64>, String> {
        let failed = |e: std::io::Error| format!("quarantine part: {e}");
        if offset == 0 {
            self.drop_part(user_id);
            let path = self.quarantine.join(format!("part-{user_id}-{total}-{}", sha256.unwrap_or(NO_SHA256)));
            let file = OpenOptions::new().write(true).create_new(true).open(&path).map_err(failed)?;
            let sha256 = sha256.map(str::to_string);
            return Ok(Ok((Part { path, user_id, total, received: 0, idle: false, sha256 }, file)));
        }
        let part = self.part_of(user_id).filter(|part| part.total == total && part.sha256.as_deref() == sha256);
        match part {
            Some(part) if part.received == offset => {
                let file = OpenOptions::new().append(true).open(&part.path).map_err(failed)?;
                // It goes on: its room is its own again before the first byte arrives.
                let _ = file.set_modified(SystemTime::now());
                Ok(Ok((part, file)))
            }
            other => Ok(Err(other.map_or(0, |part| part.received))),
        }
    }

    pub fn drop_part(&self, user_id: i64) {
        for part in self.parts().into_iter().filter(|part| part.user_id == user_id) {
            let _ = fs::remove_file(part.path);
        }
    }

    /// What a stopped server leaves in quarantine, but for the uploads that go on.
    pub fn clear_quarantine(&self) -> Result<(), String> {
        for entry in fs::read_dir(&self.quarantine).map_err(|e| format!("quarantine dir: {e}"))?.flatten() {
            if Part::read(&entry).is_some_and(|part| part.sha256.is_some()) {
                continue;
            }
            let path = entry.path();
            let _ = if path.is_dir() { fs::remove_dir_all(&path) } else { fs::remove_file(&path) };
        }
        Ok(())
    }

    /// How much is free where packages are kept and where they arrive, whichever is less.
    pub fn free_bytes(&self) -> u64 {
        let free = |dir: &Path| {
            // Not knowing it is no reason to fill the disk.
            fs4::available_space(dir).unwrap_or_else(|e| {
                eprintln!("repo-server: cannot tell what is free on the disk of {}: {e}", dir.display());
                0
            })
        };
        free(&self.root).min(free(&self.quarantine))
    }

    /// Uploads in parts that nobody has added to for a day.
    pub fn sweep_parts(&self) {
        for entry in fs::read_dir(&self.quarantine).into_iter().flatten().flatten() {
            let old = entry
                .metadata()
                .and_then(|meta| meta.modified())
                .is_ok_and(|at| at.elapsed().is_ok_and(|age| age.as_secs() > 24 * 3600));
            if old && entry.file_name().to_string_lossy().starts_with("part-") {
                let _ = fs::remove_file(entry.path());
            }
        }
    }

    pub fn promote(
        &self,
        temp: &Path,
        mod_id: &str,
        version: &str,
    ) -> Result<StoredPackage, String> {
        if !safe_component(mod_id) || !safe_component(version) {
            return Err("invalid mod id/version for storage".to_string());
        }
        self.place(temp, &format!("mods/{mod_id}/{version}.gtmod"))
    }

    /// Move a checked upload to `relative_path`, where nothing may be yet.
    pub fn place(&self, temp: &Path, relative_path: &str) -> Result<StoredPackage, String> {
        let temp_canon = fs::canonicalize(temp).map_err(|e| format!("quarantine canonicalize: {e}"))?;
        if !temp_canon.starts_with(&self.quarantine) {
            return Err("temporary upload is outside quarantine".to_string());
        }
        ensure_safe_parent(&self.root, relative_path)?;
        let target = self.root.join(relative_path);
        if fs::symlink_metadata(&target).is_ok() {
            return Err("package already exists".to_string());
        }
        // Publish without overwriting an existing package. `hard_link` is
        // atomic on the same filesystem; the create_new copy is a portable
        // fallback that also refuses to clobber existing targets.
        match fs::hard_link(&temp_canon, &target) {
            Ok(()) => {
                let _ = fs::remove_file(&temp_canon);
            }
            Err(e) if e.kind() == std::io::ErrorKind::AlreadyExists => {
                return Err("package already exists".to_string());
            }
            Err(_) => {
                let mut src = File::open(&temp_canon).map_err(|e| format!("storage open: {e}"))?;
                let mut dst = OpenOptions::new()
                    .write(true)
                    .create_new(true)
                    .open(&target)
                    .map_err(|e| format!("storage create: {e}"))?;
                if let Err(e) = std::io::copy(&mut src, &mut dst) {
                    let _ = fs::remove_file(&target);
                    return Err(format!("storage copy: {e}"));
                }
                dst.sync_all().map_err(|e| format!("storage sync: {e}"))?;
                let _ = fs::remove_file(&temp_canon);
            }
        }
        if let Some(parent) = target.parent() {
            if let Ok(dir) = File::open(parent) {
                let _ = dir.sync_all();
            }
        }
        let size = fs::symlink_metadata(&target)
            .map_err(|e| format!("storage stat: {e}"))?
            .len();
        Ok(StoredPackage { relative_path: relative_path.to_string(), size })
    }

    pub fn remove_relative(&self, relative: &str) {
        if let Ok(path) = checked_existing_path(&self.root, relative) {
            let _ = fs::remove_file(&path);
        }
    }

    /// A package and the icon saved beside it.
    pub fn remove_package(&self, relative: &str) {
        self.remove_relative(relative);
        self.remove_relative(&icon_path(relative));
    }

    pub fn write_icon(&self, package: &str, png: &[u8]) -> Result<(), String> {
        let relative = icon_path(package);
        ensure_safe_parent(&self.root, &relative)?;
        self.remove_relative(&relative);
        OpenOptions::new()
            .write(true)
            .create_new(true)
            .open(self.root.join(&relative))
            .and_then(|mut file| file.write_all(png))
            .map_err(|e| format!("icon write: {e}"))
    }

    /// The full path of a stored regular file, and its length.
    pub fn stored_file(&self, relative: &str) -> Result<(PathBuf, u64), String> {
        let path = checked_existing_path(&self.root, relative)?;
        let meta = fs::symlink_metadata(&path).map_err(|e| format!("package stat: {e}"))?;
        if !meta.is_file() {
            return Err("storage path is not a regular file".to_string());
        }
        Ok((path, meta.len()))
    }

    /// Every stored package, as the relative paths the database holds.
    pub fn package_files(&self) -> Result<Vec<String>, String> {
        self.files("mods", ".gtmod")
    }

    /// The files `<folder>/<any>/<name><ending>`, as relative paths.
    pub fn files(&self, folder: &str, ending: &str) -> Result<Vec<String>, String> {
        let mut out = Vec::new();
        let dirs = match fs::read_dir(self.root.join(folder)) {
            Ok(dirs) => dirs,
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => return Ok(out),
            Err(e) => return Err(format!("storage dir: {e}")),
        };
        for dir in dirs.flatten() {
            for file in fs::read_dir(dir.path()).map_err(|e| format!("storage dir: {e}"))?.flatten() {
                let name = file.file_name().to_string_lossy().into_owned();
                if name.ends_with(ending) {
                    out.push(format!("{folder}/{}/{name}", dir.file_name().to_string_lossy()));
                }
            }
        }
        Ok(out)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    /// One byte an hour must not hold its room for ever.
    #[test]
    fn a_part_begun_two_days_ago_is_idle_however_lately_it_was_added_to() {
        let dir = std::env::temp_dir().join(format!("gt-part-age-{}", std::process::id()));
        fs::create_dir_all(&dir).unwrap();
        let file = File::create(dir.join("part-1-100-unknown")).unwrap();
        let idle = |now: std::time::SystemTime| {
            // Added to a moment ago, as `now` sees it.
            file.set_modified(now - std::time::Duration::from_secs(60)).unwrap();
            let entry = fs::read_dir(&dir).unwrap().next().unwrap().unwrap();
            Part::read_at(&entry, now).unwrap().idle
        };
        let now = std::time::SystemTime::now();
        let day = std::time::Duration::from_secs(24 * 3600);
        assert_eq!([idle(now + day), idle(now + 3 * day)], [false, true]);
        fs::remove_dir_all(dir).unwrap();
    }
}
