//! GT Beyond G1 pointer-width tooling: idempotent GT_PTR32 transform, layout parity, folder gate.
pub mod clang;
pub mod facts;
pub mod gate;
pub mod layout;
pub mod slots;
pub mod transform;

use std::fs;
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicUsize, Ordering};

pub struct TempDir {
    path: PathBuf,
}

impl TempDir {
    pub fn path(&self) -> &Path {
        &self.path
    }
}

impl Drop for TempDir {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.path);
    }
}

pub fn temp_dir(tag: &str) -> TempDir {
    static SEQ: AtomicUsize = AtomicUsize::new(0);
    let n = SEQ.fetch_add(1, Ordering::SeqCst);
    let dir = std::env::temp_dir().join(format!("gt-ptr32-{}-{}-{}", tag, std::process::id(), n));
    let _ = fs::remove_dir_all(&dir);
    let _ = fs::create_dir_all(&dir);
    TempDir { path: dir }
}

/// Find the repository/tree root by walking up from cwd then the executable path.
pub fn find_root() -> PathBuf {
    if let Ok(cwd) = std::env::current_dir() {
        for anc in cwd.ancestors() {
            if anc.join("rewrite/include/gt_types.h").exists() {
                return anc.to_path_buf();
            }
        }
    }
    if let Ok(exe) = std::env::current_exe() {
        for anc in exe.ancestors() {
            if anc.join("rewrite/include/gt_types.h").exists() {
                return anc.to_path_buf();
            }
        }
    }
    std::env::current_dir().unwrap_or_else(|_| PathBuf::from("."))
}

/// Default job count: --jobs or JOBS env or available parallelism.
pub fn default_jobs(explicit: Option<usize>) -> usize {
    if let Some(j) = explicit {
        return j.max(1);
    }
    if let Ok(s) = std::env::var("JOBS") {
        if let Ok(j) = s.parse::<usize>() {
            if j > 0 {
                return j;
            }
        }
    }
    std::thread::available_parallelism().map(|n| n.get()).unwrap_or(4)
}
