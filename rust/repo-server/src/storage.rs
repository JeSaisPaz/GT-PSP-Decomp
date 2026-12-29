use std::fs::{self, File, OpenOptions};
use std::io::Write;
use std::path::{Path, PathBuf};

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

/// An upload in quarantine. Its file goes when this does, however the request ends.
pub struct Staged(PathBuf);

impl Staged {
    pub fn path(&self) -> &Path {
        &self.0
    }
}

impl Drop for Staged {
    fn drop(&mut self) {
        // A stored upload is gone already; a file that cannot be deleted goes at the next start.
        let _ = fs::remove_file(&self.0);
    }
}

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
        Ok((Staged(path), file))
    }

    /// Where the parts of one account's upload are put together. A new first part replaces what is there.
    fn part_path(&self, user_id: i64) -> PathBuf {
        self.quarantine.join(format!("part-{user_id}"))
    }

    /// The file a part that starts at `offset` goes behind, or how much of the upload is there instead.
    pub fn part(&self, user_id: i64, offset: u64) -> Result<Result<File, u64>, String> {
        let path = self.part_path(user_id);
        let failed = |e: std::io::Error| format!("quarantine part: {e}");
        if offset == 0 {
            return Ok(Ok(File::create(path).map_err(failed)?));
        }
        let there = fs::metadata(&path).map_or(0, |meta| meta.len());
        if there != offset {
            return Ok(Err(there));
        }
        Ok(Ok(OpenOptions::new().append(true).open(path).map_err(failed)?))
    }

    /// The parts, all there, as a staged upload.
    pub fn whole(&self, user_id: i64) -> Result<Staged, String> {
        let path = self.quarantine.join(format!("upload-{}.tmp", random_hex(16)?));
        fs::rename(self.part_path(user_id), &path).map_err(|e| format!("quarantine part: {e}"))?;
        Ok(Staged(path))
    }

    pub fn drop_part(&self, user_id: i64) {
        let _ = fs::remove_file(self.part_path(user_id));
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
