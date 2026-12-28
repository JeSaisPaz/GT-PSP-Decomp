//! Save folders: backup, copy and PSP/PPSSPP import that never destroy a save.
//!
//! A save root is a memory stick root; the saves are in `PSP/SAVEDATA`. A change
//! is built beside that folder and swapped in with renames, so a killed or failed
//! operation leaves the whole old or the whole new folder; [`recover_saves`]
//! finishes an interrupted swap.

use std::collections::BTreeSet;
use std::fs;
use std::io::Write;
use std::path::{Path, PathBuf};

use crate::{CoreError, Result};

pub const BACKUPS_KEPT: usize = 5;
pub const E_SAVE_IO: &str = "E_SAVE_IO";
pub const E_SAVE_SYMLINK: &str = "E_SAVE_SYMLINK";

/// Save folders of the one supported disc start with its id.
const GAME_PREFIX: &str = "UCES01245";
/// Beside `SAVEDATA`: the folder being built, and the one being replaced.
const STAGE: &str = ".gt-new";
const OLD: &str = ".gt-old";

#[cfg(test)]
thread_local!(static KILL_AT: std::cell::Cell<u32> = const { std::cell::Cell::new(u32::MAX) });

/// Sits before every step that changes the disk, so tests can kill the process there.
fn checkpoint() {
    #[cfg(test)]
    KILL_AT.with(|steps| {
        if steps.get() == 0 {
            panic!("killed");
        }
        steps.set(steps.get() - 1);
    });
}

fn savedata(save_root: &Path) -> PathBuf {
    save_root.join("PSP").join("SAVEDATA")
}

fn io_err(path: &Path, e: std::io::Error) -> CoreError {
    CoreError::new(E_SAVE_IO, format!("{}: {e}", path.display()))
}

fn exists(path: &Path) -> bool {
    path.symlink_metadata().is_ok()
}

fn refuse_symlink(path: &Path) -> Result<fs::Metadata> {
    let meta = fs::symlink_metadata(path).map_err(|e| io_err(path, e))?;
    if meta.file_type().is_symlink() {
        return Err(CoreError::new(
            E_SAVE_SYMLINK,
            format!("links are not allowed in a save: {}", path.display()),
        ));
    }
    Ok(meta)
}

fn entries(dir: &Path) -> Result<Vec<PathBuf>> {
    let mut out = fs::read_dir(dir)
        .and_then(|read| read.map(|e| e.map(|e| e.path())).collect::<std::io::Result<Vec<_>>>())
        .map_err(|e| io_err(dir, e))?;
    out.sort();
    Ok(out)
}

fn remove(path: &Path) -> Result<()> {
    if !exists(path) {
        return Ok(());
    }
    checkpoint();
    fs::remove_dir_all(path).map_err(|e| io_err(path, e))
}

fn rename(from: &Path, to: &Path) -> Result<()> {
    checkpoint();
    fs::rename(from, to).map_err(|e| io_err(from, e))
}

fn copy_tree(from: &Path, to: &Path) -> Result<()> {
    let meta = refuse_symlink(from)?;
    if meta.is_dir() {
        checkpoint();
        fs::create_dir_all(to).map_err(|e| io_err(to, e))?;
        for entry in entries(from)? {
            let name = entry.file_name().expect("a directory entry has a name");
            copy_tree(&entry, &to.join(name))?;
        }
    } else if meta.is_file() {
        let bytes = fs::read(from).map_err(|e| io_err(from, e))?;
        checkpoint();
        let mut file = fs::File::create(to).map_err(|e| io_err(to, e))?;
        let (head, tail) = bytes.split_at(bytes.len() / 2);
        file.write_all(head).map_err(|e| io_err(to, e))?;
        checkpoint();
        file.write_all(tail).and_then(|()| file.sync_all()).map_err(|e| io_err(to, e))?;
    } else {
        return Err(CoreError::new(E_SAVE_IO, format!("not a file or folder: {}", from.display())));
    }
    Ok(())
}

/// Whether `a` and `b` hold the same files. A link in `a` is an error, as when it is copied.
fn same_tree(a: &Path, b: &Path) -> Result<bool> {
    let (kind, other) = (refuse_symlink(a)?, refuse_symlink(b)?);
    if !kind.is_dir() || !other.is_dir() {
        let read = |path: &Path| fs::read(path).map_err(|e| io_err(path, e));
        return Ok(kind.is_file() && other.is_file() && kind.len() == other.len() && read(a)? == read(b)?);
    }
    let (ours, theirs) = (entries(a)?, entries(b)?);
    if ours.len() != theirs.len() {
        return Ok(false);
    }
    for (x, y) in ours.iter().zip(&theirs) {
        if x.file_name() != y.file_name() || !same_tree(x, y)? {
            return Ok(false);
        }
    }
    Ok(true)
}

/// Finish or undo a swap that was interrupted. Call before the game or anything
/// else uses `save_root`.
pub fn recover_saves(save_root: &Path) -> Result<()> {
    let live = savedata(save_root);
    let old = live.with_file_name(OLD);
    if exists(&old) {
        if exists(&live) {
            remove(&old)?;
        } else {
            rename(&old, &live)?;
        }
    }
    remove(&live.with_file_name(STAGE))
}

/// Copy the saves to `<backups>/<number>/PSP/SAVEDATA` and drop all but the
/// newest `keep`. A save the newest backup already holds is not copied again, so that the older
/// ones stay. `None` when there is nothing to back up.
pub fn backup_save(save_root: &Path, backups: &Path, keep: usize) -> Result<Option<PathBuf>> {
    recover_saves(save_root)?;
    snapshot(&savedata(save_root), backups, keep)
}

fn snapshot(live: &Path, backups: &Path, keep: usize) -> Result<Option<PathBuf>> {
    if !exists(live) || (refuse_symlink(live)?.is_dir() && entries(live)?.is_empty()) {
        return Ok(None);
    }
    checkpoint();
    fs::create_dir_all(backups).map_err(|e| io_err(backups, e))?;
    let mut numbers: Vec<(u64, PathBuf)> = entries(backups)?
        .into_iter()
        .filter_map(|p| Some((p.file_name()?.to_str()?.parse().ok()?, p)))
        .collect();
    numbers.sort();
    if let Some((_, newest)) = numbers.last()
        && same_tree(live, &savedata(newest))?
    {
        return Ok(Some(newest.clone()));
    }
    let next = numbers.last().map_or(1, |(n, _)| n + 1);
    // Numbered folders are only ever complete backups.
    let partial = backups.join(".partial");
    remove(&partial)?;
    copy_tree(live, &savedata(&partial))?;
    let done = backups.join(format!("{next:06}"));
    rename(&partial, &done)?;
    let excess = (numbers.len() + 1).saturating_sub(keep.max(1));
    for (_, oldest) in &numbers[..excess] {
        rename(oldest, &partial)?;
        remove(&partial)?;
    }
    Ok(Some(done))
}

/// Build a new `SAVEDATA` with `fill`, back the present one up, then swap.
fn replace_savedata(save_root: &Path, backups: &Path, fill: impl FnOnce(&Path) -> Result<()>) -> Result<()> {
    recover_saves(save_root)?;
    let live = savedata(save_root);
    if exists(&live) {
        refuse_symlink(&live)?;
    }
    let stage = live.with_file_name(STAGE);
    let old = live.with_file_name(OLD);
    fill(&stage)?;
    snapshot(&live, backups, BACKUPS_KEPT)?;
    if exists(&live) {
        rename(&live, &old)?;
    }
    if let Err(error) = rename(&stage, &live) {
        recover_saves(save_root)?;
        return Err(error);
    }
    // The new saves are in place; a leftover is removed by the next recovery.
    let _ = remove(&old);
    Ok(())
}

/// Give `save_root` exactly the saves of `from_root`, or none, backing up what
/// it had. Nothing happens when neither has saves.
pub fn reset_saves(save_root: &Path, from_root: Option<&Path>, backups: &Path) -> Result<()> {
    let from = match from_root {
        Some(root) => {
            recover_saves(root)?;
            Some(savedata(root)).filter(|from| exists(from))
        }
        None => None,
    };
    recover_saves(save_root)?;
    if from.is_none() && !exists(&savedata(save_root)) {
        return Ok(());
    }
    replace_savedata(save_root, backups, |stage| match &from {
        Some(from) => copy_tree(from, stage),
        None => {
            checkpoint();
            fs::create_dir_all(stage).map_err(|e| io_err(stage, e))
        }
    })
}

fn is_game_save(dir: &Path) -> bool {
    dir.file_name().and_then(|n| n.to_str()).is_some_and(|n| n.starts_with(GAME_PREFIX))
        && dir.join("PARAM.SFO").is_file()
}

/// The game's save folders in `dir`: a memory stick root, its `PSP/SAVEDATA`,
/// or one save folder.
pub fn find_psp_saves(dir: &Path) -> Result<Vec<PathBuf>> {
    if is_game_save(dir) {
        return Ok(vec![dir.to_path_buf()]);
    }
    let stick = savedata(dir);
    let base = if stick.is_dir() { stick } else { dir.to_path_buf() };
    Ok(entries(&base)?.into_iter().filter(|p| is_game_save(p)).collect())
}

/// Copy the folders in `found` into `save_root`, each replacing the folder of the
/// same name. The sources are only read. Returns how many were imported.
pub fn import_saves(found: &[PathBuf], save_root: &Path, backups: &Path) -> Result<usize> {
    let mut names = BTreeSet::new();
    for folder in found {
        if !is_game_save(folder) || !names.insert(folder.file_name().expect("checked above")) {
            return Err(CoreError::new(
                E_SAVE_IO,
                format!("not a {GAME_PREFIX} save, or listed twice: {}", folder.display()),
            ));
        }
    }
    if found.is_empty() {
        return Ok(0);
    }
    let live = savedata(save_root);
    replace_savedata(save_root, backups, |stage| {
        if exists(&live) {
            copy_tree(&live, stage)?;
        }
        for folder in found {
            let target = stage.join(folder.file_name().expect("checked above"));
            remove(&target)?;
            copy_tree(folder, &target)?;
        }
        Ok(())
    })?;
    Ok(found.len())
}

#[cfg(test)]
mod tests {
    use std::collections::BTreeMap;
    use std::panic::{AssertUnwindSafe, catch_unwind};

    use super::*;

    fn temp_dir(name: &str) -> PathBuf {
        let dir = std::env::temp_dir().join(format!("gtcore-saves-{}-{name}", std::process::id()));
        let _ = fs::remove_dir_all(&dir);
        dir
    }

    fn save(root: &Path, folder: &str, data: &str) {
        let dir = savedata(root).join(folder);
        fs::create_dir_all(&dir).unwrap();
        fs::write(dir.join("PARAM.SFO"), "sfo").unwrap();
        fs::write(dir.join("GAME.DAT"), data).unwrap();
    }

    /// Every file of the saves under `root`, by relative path.
    fn saves(root: &Path) -> BTreeMap<PathBuf, String> {
        let base = savedata(root);
        let mut out = BTreeMap::new();
        let mut stack = vec![base.clone()];
        while let Some(dir) = stack.pop() {
            for entry in fs::read_dir(&dir).into_iter().flatten() {
                let path = entry.unwrap().path();
                if path.is_dir() {
                    stack.push(path);
                } else {
                    out.insert(path.strip_prefix(&base).unwrap().to_path_buf(), fs::read_to_string(&path).unwrap());
                }
            }
        }
        out
    }

    /// Run `op`, dying before disk step `step`. True when it finished first.
    fn survives(step: u32, op: impl FnOnce() -> Result<()>) -> bool {
        KILL_AT.set(step);
        let run = catch_unwind(AssertUnwindSafe(op));
        KILL_AT.set(u32::MAX);
        run.map(Result::unwrap).is_ok()
    }

    /// Kill `op` at every step, and the recovery after it at every step too.
    /// The saves in `root/live` must always end up as before or as `op` leaves them,
    /// and `untouched` must never change.
    fn kill_everywhere(name: &str, setup: impl Fn(&Path), op: impl Fn(&Path) -> Result<()>, untouched: &[&str]) {
        let root = temp_dir(name);
        setup(&root);
        let before = saves(&root.join("live"));
        let others: Vec<_> = untouched.iter().map(|d| saves(&root.join(d))).collect();
        op(&root).unwrap();
        let after = saves(&root.join("live"));
        for step in 0.. {
            let mut finished = false;
            for recovery_step in 0.. {
                fs::remove_dir_all(&root).unwrap();
                setup(&root);
                finished = survives(step, || op(&root));
                let recovered = survives(recovery_step, || recover_saves(&root.join("live")));
                recover_saves(&root.join("live")).unwrap();
                let now = saves(&root.join("live"));
                assert!(now == before || now == after, "step {step}/{recovery_step}: {now:?}");
                for (dir, was) in untouched.iter().zip(&others) {
                    assert_eq!(&saves(&root.join(dir)), was, "step {step}: {dir} changed");
                }
                // The next attempt completes the job.
                op(&root).unwrap();
                assert_eq!(saves(&root.join("live")), after, "step {step}: retry");
                if recovered {
                    break;
                }
            }
            if finished {
                break;
            }
        }
        let _ = fs::remove_dir_all(root);
    }

    #[test]
    fn killed_import_leaves_the_old_or_the_new_save() {
        kill_everywhere(
            "import",
            |root| {
                save(&root.join("psp"), "UCES01245-A", "psp a");
                save(&root.join("psp"), "UCES01245-B", "psp b");
                save(&root.join("live"), "UCES01245-A", "old a");
                save(&root.join("live"), "UCES01245-C", "old c");
            },
            |root| {
                let found = find_psp_saves(&root.join("psp"))?;
                import_saves(&found, &root.join("live"), &root.join("backups")).map(drop)
            },
            &["psp"],
        );
    }

    #[test]
    fn killed_reset_leaves_source_and_destination_intact() {
        for (copy, had_a_save) in [(true, false), (true, true), (false, true)] {
            kill_everywhere(
                "reset",
                |root| {
                    save(&root.join("from"), "UCES01245-A", "source");
                    if had_a_save {
                        save(&root.join("live"), "UCES01245-A", "left by a deleted preset");
                    }
                },
                |root| {
                    let from = root.join("from");
                    let from = copy.then_some(from.as_path());
                    reset_saves(&root.join("live"), from, &root.join("backups"))
                },
                &["from"],
            );
        }
    }

    #[test]
    fn a_save_that_is_backed_up_already_is_not_backed_up_again() {
        let root = temp_dir("equal");
        let (live, backups) = (root.join("live"), root.join("backups"));
        save(&live, "UCES01245-A", "40 hours");
        save(&root.join("psp"), "UCES01245-A", "a friend's");
        import_saves(&find_psp_saves(&root.join("psp")).unwrap(), &live, &backups).unwrap();
        // Every installed mod backs the save up first.
        for _ in 0..BACKUPS_KEPT {
            assert_eq!(backup_save(&live, &backups, BACKUPS_KEPT).unwrap(), Some(backups.join("000002")));
        }
        let file = Path::new("UCES01245-A/GAME.DAT");
        assert_eq!(saves(&backups.join("000001"))[file], "40 hours");
        assert_eq!(entries(&backups).unwrap().len(), 2);
        // Any difference counts: a changed file, one more, one less.
        save(&live, "UCES01245-A", "a friend'z");
        assert_eq!(backup_save(&live, &backups, BACKUPS_KEPT).unwrap(), Some(backups.join("000003")));
        save(&live, "UCES01245-B", "x");
        assert_eq!(backup_save(&live, &backups, BACKUPS_KEPT).unwrap(), Some(backups.join("000004")));
        fs::remove_dir_all(savedata(&live).join("UCES01245-B")).unwrap();
        assert_eq!(backup_save(&live, &backups, BACKUPS_KEPT).unwrap(), Some(backups.join("000005")));
        let _ = fs::remove_dir_all(root);
    }

    #[test]
    fn killed_backup_keeps_the_save_and_the_older_backups() {
        let root = temp_dir("backup");
        let (live, backups) = (root.join("live"), root.join("backups"));
        for step in 0.. {
            let _ = fs::remove_dir_all(&root);
            for n in 1..=2 {
                save(&live, "UCES01245-A", &format!("save {n}"));
                backup_save(&live, &backups, 2).unwrap();
            }
            save(&live, "UCES01245-A", "save 3");
            let now = saves(&live);
            let finished = survives(step, || backup_save(&live, &backups, 2).map(drop));
            assert_eq!(saves(&live), now, "step {step}");
            // Backup 2 always survives; backup 1 goes only once 3 is complete.
            let file = Path::new("UCES01245-A/GAME.DAT");
            assert_eq!(saves(&backups.join("000002"))[file], "save 2", "step {step}");
            if backups.join("000003").exists() {
                assert_eq!(saves(&backups.join("000003")), now, "step {step}");
            } else {
                assert_eq!(saves(&backups.join("000001"))[file], "save 1", "step {step}");
            }
            if finished {
                assert!(!backups.join("000001").exists());
                break;
            }
        }
        let _ = fs::remove_dir_all(root);
    }
}
