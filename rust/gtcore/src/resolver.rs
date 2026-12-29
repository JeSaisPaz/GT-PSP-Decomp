//! Deterministic mod resolver: depends/conflicts/load hints + explicit profile order.

use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet};
use std::fs;
use std::path::Path;

use serde::Serialize;

use crate::profile::mod_entry;
use crate::table_patch::{Group, MAX_ROWS, TablePatch};
use crate::{
    API_VERSION, CoreError, E_CAR_ID, E_CONFLICT, E_DEP_MISSING, E_DUPLICATE_ID,
    E_MANIFEST_FIELD, E_MANIFEST_IO, E_ORDER_CYCLE, E_PATCH_CONFLICT, E_PATCH_FILE,
    E_PATCH_OVERLAP, E_PROFILE_ORDER_DUP, E_PROFILE_UNKNOWN, GAME_ID, Manifest, PROFILE_VERSION,
    PatchLevel, Result, ResolvedProfile, ScriptPatch,
};

fn table_patch_target_path(format: &str, table: &str) -> String {
    match format {
        "gt.specdb.row.v1" => {
            if table.starts_with("specdb/") {
                table.to_string()
            } else {
                format!("specdb/GT_PSP_JP2817/{table}.dbt")
            }
        }
        "gt.strdb.v1" => {
            if table.starts_with("specdb/") {
                table.to_string()
            } else {
                format!("specdb/GT_PSP_JP2817/{table}.sdb")
            }
        }
        "gt.xmllist.v1" => format!("textdata/gt5m/{table}.xml"),
        "gt.content.v1" => format!("content/{table}"),
        _ => String::new(),
    }
}

struct TablePatchRef {
    mod_id: String,
    format: String,
    table: String,
    record: String,
    path: String,
}

pub(crate) const BUILT_PATCHES: &str = "build/patches/patches.json";

/// The files in a mod's `GT.VOL` folder, as paths from it with `/`.
pub fn volume_files(vol_dir: &Path) -> Vec<String> {
    let mut files = Vec::new();
    collect_whole_files(vol_dir, "", &mut files);
    files
}

fn collect_whole_files(dir: &Path, rel: &str, out: &mut Vec<String>) {
    let base = if rel.is_empty() { dir.to_path_buf() } else { dir.join(rel) };
    let Ok(entries) = fs::read_dir(&base) else { return };
    let mut entries: Vec<_> = entries.flatten().collect();
    entries.sort_by_key(|e| e.file_name());
    for entry in entries {
        let name = entry.file_name();
        let name = name.to_str().unwrap_or_default();
        let child_rel = if rel.is_empty() { name.to_string() } else { format!("{rel}/{name}") };
        // The game does not go into a linked folder either.
        if entry.file_type().is_ok_and(|kind| kind.is_dir()) {
            collect_whole_files(dir, &child_rel, out);
        } else if entry.path().is_file() {
            out.push(child_rel.replace('\\', "/"));
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Hash, Serialize)]
pub enum ClashKind {
    /// One of the two lists the other in `conflicts`.
    Declared,
    /// Both add a new car of this id.
    CarId { id: String },
    /// Both patch the same script target.
    Script { target: String },
    /// Both change the same record of a table.
    Row { table: String, record: String },
    /// Both replace the same GT.VOL file, or one replaces a table the other patches.
    File { path: String },
}

/// Two mods that change the same thing. `first == second` when one mod clashes with itself.
#[derive(Debug, Clone, PartialEq, Eq, Hash, Serialize)]
pub struct Clash {
    pub first: String,
    pub second: String,
    pub what: ClashKind,
}

/// Every clash among `mods`; `resolve` refuses the first one.
pub fn find_clashes(mods: &[Manifest]) -> Result<Vec<Clash>> {
    let mut sorted: Vec<&Manifest> = mods.iter().collect();
    sorted.sort_by(|a, b| a.id.cmp(&b.id));
    Ok(clashes(&sorted)?.into_iter().map(|(clash, _)| clash).collect())
}

/// What of the game two mods can replace and still play together.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub enum Replaced {
    /// `pictures/replace/`
    Picture,
    /// `sounds/replace/`
    Sound,
    /// `setCarModel`, its `model` and its `engine`.
    CarModel,
    CarEngine,
}

/// What of the game two mods both replace. No clash: the game starts, and of the two `second`, later in the load
/// order, wins.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Overlap {
    pub first: String,
    pub second: String,
    pub what: Replaced,
    /// What they share: the names of the files without their ending, or the ids of the cars.
    pub names: Vec<String>,
}

/// The names a mod replaces, as the game reads them (`runtime/mod/replace.cpp`).
fn replaces(manifest: &Manifest, folder: &str, endings: &[&str]) -> Vec<String> {
    let files = fs::read_dir(Path::new(&manifest.root).join(folder)).into_iter().flatten().flatten();
    files
        .filter_map(|f| {
            let name = f.file_name().to_string_lossy().into_owned();
            let (stem, ending) = name.rsplit_once('.')?;
            endings.contains(&ending.to_ascii_lowercase().as_str()).then(|| stem.to_ascii_lowercase())
        })
        .collect()
}

/// The cars of the game a mod gives another model or engine. A patch file that cannot be read shows when the game is
/// started.
fn changed_cars(manifest: &Manifest) -> Vec<(Replaced, String)> {
    let root = Path::new(&manifest.root);
    let files = manifest.patches.iter().map(String::as_str).chain([BUILT_PATCHES]);
    files
        .filter_map(|rel| serde_json::from_str(&fs::read_to_string(root.join(rel)).ok()?).ok())
        .flat_map(|patch: serde_json::Value| crate::table_patch::changed_cars(&patch))
        .map(|(what, car)| (if what == "model" { Replaced::CarModel } else { Replaced::CarEngine }, car))
        .collect()
}

/// Every pair of `mods` of which one replaces what the other does, by the load order `resolve` gives them with
/// `explicit_order` (the preset's).
pub fn find_overlaps(mods: &[Manifest], explicit_order: &[String]) -> Vec<Overlap> {
    let ids: Vec<String> = match resolve(mods, explicit_order, "") {
        Ok(profile) => profile.mods.into_iter().map(|m| m.id).collect(),
        // Mods that do not start together yet: as the preset lists them.
        Err(_) => explicit_order.iter().chain(mods.iter().map(|m| &m.id).filter(|id| !explicit_order.contains(id))).cloned().collect(),
    };
    let ordered: Vec<&Manifest> = ids.iter().filter_map(|id| mods.iter().find(|m| m.id == *id)).collect();
    // Who replaces each, in load order.
    let mut by_name: BTreeMap<(Replaced, String), Vec<usize>> = BTreeMap::new();
    for (at, manifest) in ordered.iter().enumerate() {
        let pictures = replaces(manifest, "pictures/replace", &["png"]).into_iter().map(|n| (Replaced::Picture, n));
        let sounds = replaces(manifest, "sounds/replace", &["ogg", "wav"]).into_iter().map(|n| (Replaced::Sound, n));
        for name in pictures.chain(sounds).chain(changed_cars(manifest)) {
            let who = by_name.entry(name).or_default();
            if who.last() != Some(&at) {
                who.push(at);
            }
        }
    }
    // A palette's name without a size stands for every size (`find_replacements` in `runtime/mod/replace.cpp`): who
    // replaces it replaces each single size too.
    let every_size: Vec<(String, Vec<usize>)> = by_name
        .iter()
        .filter(|((what, name), _)| *what == Replaced::Picture && name.starts_with("p-") && name.matches('-').count() == 2)
        .map(|((_, name), who)| (format!("{name}-"), who.clone()))
        .collect();
    for (prefix, also) in every_size {
        for ((what, name), who) in &mut by_name {
            if *what == Replaced::Picture && name.starts_with(&prefix) {
                who.extend(&also);
                who.sort_unstable();
                who.dedup();
            }
        }
    }
    let mut pairs: BTreeMap<(usize, usize, Replaced), Vec<String>> = BTreeMap::new();
    for ((what, name), who) in by_name {
        let Some((&winner, others)) = who.split_last() else { continue };
        for &loser in others {
            pairs.entry((winner, loser, what)).or_default().push(name.clone());
        }
    }
    pairs
        .into_iter()
        .map(|((winner, loser, what), names)| Overlap {
            first: ordered[loser].id.clone(),
            second: ordered[winner].id.clone(),
            what,
            names,
        })
        .collect()
}

/// Each clash once, with the error `resolve` reports for it. `sorted` is in id order.
fn clashes(sorted: &[&Manifest]) -> Result<Vec<(Clash, CoreError)>> {
    let mut found: Vec<(Clash, CoreError)> = Vec::new();
    let mut seen: HashSet<Clash> = HashSet::new();
    let mut add = |first: &str, second: &str, what: ClashKind, code: &str, message: String, blame: &str| {
        let clash = Clash { first: first.to_string(), second: second.to_string(), what };
        if seen.insert(clash.clone()) {
            found.push((clash, CoreError::new(code, message).with_mod(blame)));
        }
    };

    // Declared conflicts, symmetric.
    for i in 0..sorted.len() {
        for j in (i + 1)..sorted.len() {
            let (a, b) = (sorted[i], sorted[j]);
            let conflict =
                a.conflicts.iter().any(|id| id == &b.id) || b.conflicts.iter().any(|id| id == &a.id);
            if conflict {
                let message = format!("mods '{}' and '{}' conflict", a.id, b.id);
                add(&a.id, &b.id, ClashKind::Declared, E_CONFLICT, message, &a.id);
            }
        }
    }

    // Script patch overlap: same (target, level, class, symbol) key, or a
    // module-level patch against any inner patch on the same target.
    let all_patches: Vec<(&Manifest, &ScriptPatch)> = sorted
        .iter()
        .flat_map(|m| m.script_patches.iter().map(move |p| (*m, p)))
        .collect();
    for i in 0..all_patches.len() {
        for j in (i + 1)..all_patches.len() {
            let (ma, pa) = all_patches[i];
            let (mb, pb) = all_patches[j];
            if patches_overlap(pa, pb) {
                let message = format!(
                    "script patch overlap on target '{}' ({:?}) between mod '{}' and mod '{}'",
                    pa.target, pa.level, ma.id, mb.id
                );
                let what = ClashKind::Script { target: pa.target.clone() };
                add(&ma.id, &mb.id, what, E_PATCH_OVERLAP, message, &ma.id);
            }
        }
    }

    // Table patch conflicts (C4): record-level overlap across mods, whole-file
    // GT.VOL overrides against another mod's record patch or another override.
    let mut refs: Vec<TablePatchRef> = Vec::new();
    let mut whole_files: Vec<(String, String)> = Vec::new();
    for manifest in sorted {
        if manifest.patches.is_empty() && manifest.root.is_empty() {
            continue;
        }
        if manifest.root.is_empty() {
            return Err(CoreError::new(
                E_MANIFEST_IO,
                "table patches declared without a mod root directory",
            )
            .with_mod(&manifest.id));
        }
        let root = Path::new(&manifest.root);
        let mut rows = 0;
        // What `gtmod build` writes: the game loads it beside the mod's own patch files.
        let built = root.join(BUILT_PATCHES).is_file().then(|| BUILT_PATCHES.to_string());
        for rel in manifest.patches.iter().chain(&built) {
            let path = root.join(rel);
            let text = fs::read_to_string(&path).map_err(|e| {
                CoreError::new(
                    E_MANIFEST_IO,
                    format!("cannot read table patch '{}': {e}", path.display()),
                )
                .with_mod(&manifest.id)
            })?;
            let blame = |code: &str, message: String| CoreError::new(code, message).with_mod(&manifest.id);
            let patch = TablePatch::parse(&text)
                .map_err(|e| blame(E_PATCH_FILE, format!("invalid table patch JSON in '{rel}': {e}")))?;
            if let Some(m) = patch.owner.as_ref().filter(|m| **m != manifest.id) {
                let message = format!("table patch '{rel}' belongs to mod '{m}', not '{}'", manifest.id);
                return Err(blame(E_PATCH_FILE, message));
            }
            rows += patch.rows();
            if rows > MAX_ROWS {
                return Err(blame(E_PATCH_FILE, format!("the mod changes more than {MAX_ROWS} table rows")));
            }
            // Other/legacy patch formats (e.g. test fixtures) are outside the C1-C3 table conflict
            // schema and are left to their own validators.
            for Group { format, table, ops } in patch.groups.into_iter().filter(Group::is_known) {
                if table.is_empty() {
                    return Err(blame(E_MANIFEST_FIELD, format!("table patch '{rel}' has no table name")));
                }
                let path = table_patch_target_path(&format, &table);
                let ops = ops.ok_or_else(|| blame(E_PATCH_FILE, format!("table patch '{rel}' has no ops array")))?;
                for op in ops {
                    let record = op.record().ok_or_else(|| {
                        blame(E_PATCH_FILE, format!("patch op in table '{table}' is missing a record key"))
                    })?;
                    // Many mods may add cars of one new brand: the first in load order gives its name, country and
                    // logo, and what they add to its dealer adds up. Only a car's id is one mod's alone.
                    if format == "gt.content.v1" && table != "car" {
                        continue;
                    }
                    refs.push(TablePatchRef {
                        mod_id: manifest.id.clone(),
                        format: format.clone(),
                        table: table.clone(),
                        record,
                        path: path.clone(),
                    });
                }
            }
        }
        let vol_dir = root.join("GT.VOL");
        if vol_dir.is_dir() {
            for rel in volume_files(&vol_dir) {
                whole_files.push((manifest.id.clone(), rel));
            }
        }
    }
    // Which mods change each row, in id order, and whether one does so twice.
    let mut by_row: HashMap<(&str, &str, &str), Vec<(&str, bool)>> = HashMap::new();
    let mut by_path: HashMap<&str, Vec<&str>> = HashMap::new();
    for r in &refs {
        let mods = by_row.entry((&r.format, &r.table, &r.record)).or_default();
        match mods.last_mut() {
            Some((last, twice)) if *last == r.mod_id => *twice = true,
            _ => mods.push((&r.mod_id, false)),
        }
        let mods = by_path.entry(&r.path).or_default();
        if mods.last() != Some(&r.mod_id.as_str()) {
            mods.push(&r.mod_id);
        }
    }
    // A new car's id is its own words, and comes before the rows the two mods share with it.
    let car_id = |r: &TablePatchRef| r.format == "gt.content.v1";
    for a in refs.iter().filter(|r| car_id(r)) {
        let mods = &by_row[&(a.format.as_str(), a.table.as_str(), a.record.as_str())];
        for &(other, _) in mods.iter().skip_while(|(id, _)| *id != a.mod_id).skip(1) {
            let message = format!(
                "mods '{}' and '{other}' both add the car '{}'; only one of the two can be on",
                a.mod_id, a.record
            );
            add(&a.mod_id, other, ClashKind::CarId { id: a.record.clone() }, E_CAR_ID, message, other);
        }
    }
    for a in &refs {
        let mods = &by_row[&(a.format.as_str(), a.table.as_str(), a.record.as_str())];
        for &(other, twice) in mods.iter().skip_while(|(id, _)| *id != a.mod_id) {
            let key = format!("{}:{}:{}", a.format, a.table, a.record);
            let message = if other != a.mod_id && car_id(a) {
                continue;
            } else if other != a.mod_id {
                format!("table patch conflict on {key} between '{}' and '{other}'", a.mod_id)
            } else if twice {
                format!("intra-mod table patch conflict on {key} in '{other}'")
            } else {
                continue;
            };
            let what = ClashKind::Row { table: a.table.clone(), record: a.record.clone() };
            add(&a.mod_id, other, what, E_PATCH_CONFLICT, message, &a.mod_id);
        }
    }
    for (override_mod, path) in &whole_files {
        for other in by_path.get(path.as_str()).into_iter().flatten().filter(|id| **id != override_mod) {
            let message = format!(
                "whole-file override of table '{path}' by '{override_mod}' conflicts with record patch from '{other}'"
            );
            let what = ClashKind::File { path: path.clone() };
            add(override_mod, other, what, E_PATCH_CONFLICT, message, override_mod);
        }
    }
    let mut by_file: HashMap<&str, Vec<&str>> = HashMap::new();
    for (id, path) in &whole_files {
        by_file.entry(path).or_default().push(id);
    }
    for (first, path) in &whole_files {
        for second in by_file[path.as_str()].iter().skip_while(|id| **id != first).skip(1) {
            let message = format!("whole-file override of '{path}' by both '{first}' and '{second}'");
            let what = ClashKind::File { path: path.clone() };
            add(first, second, what, E_PATCH_CONFLICT, message, first);
        }
    }
    Ok(found)
}

/// Resolve the enabled `mods` into a load-ordered profile.
///
/// `explicit_order` is the profile's priority list (lower index loads earlier); it
/// breaks ties but does not override dependency/load constraints. `data_root` is
/// the profile's writable data directory prefix (`<data_root>/<mod_id>` per mod).
pub fn resolve(
    mods: &[Manifest],
    explicit_order: &[String],
    data_root: &str,
) -> Result<ResolvedProfile> {
    // Validate individual manifests and per-mod API compatibility in id order.
    let mut sorted: Vec<&Manifest> = mods.iter().collect();
    sorted.sort_by(|a, b| a.id.cmp(&b.id));

    for pair in sorted.windows(2) {
        if pair[0].id == pair[1].id {
            return Err(CoreError::new(
                E_DUPLICATE_ID,
                format!("duplicate mod id '{}'", pair[0].id),
            )
            .with_mod(&pair[0].id));
        }
    }

    for manifest in &sorted {
        manifest.validate()?;
        manifest.check_api()?;
    }

    let by_id: BTreeMap<&str, usize> = sorted
        .iter()
        .enumerate()
        .map(|(i, m)| (m.id.as_str(), i))
        .collect();

    // Missing dependencies (depends must name an enabled mod).
    for manifest in &sorted {
        for dep in &manifest.depends {
            if !by_id.contains_key(dep.as_str()) {
                return Err(CoreError::new(
                    E_DEP_MISSING,
                    format!("mod '{}' depends on missing mod '{dep}'", manifest.id),
                )
                .with_mod(&manifest.id));
            }
        }
    }

    if let Some((_, error)) = clashes(&sorted)?.into_iter().next() {
        return Err(error);
    }

    // Explicit profile order: every listed id must be enabled and appear once.
    let mut rank: HashMap<&str, usize> = HashMap::new();
    for (position, id) in explicit_order.iter().enumerate() {
        if !by_id.contains_key(id.as_str()) {
            return Err(CoreError::new(
                E_PROFILE_UNKNOWN,
                format!("profile order references unknown mod '{id}'"),
            ));
        }
        if rank.insert(id.as_str(), position).is_some() {
            return Err(CoreError::new(
                E_PROFILE_ORDER_DUP,
                format!("profile order lists mod '{id}' more than once"),
            ));
        }
    }

    // Ordering graph: edge u -> v means u loads before v.
    let n = sorted.len();
    let mut adjacency: Vec<BTreeSet<usize>> = vec![BTreeSet::new(); n];
    let mut indegree = vec![0usize; n];
    let mut add_edge = |from: usize, to: usize| {
        if adjacency[from].insert(to) {
            indegree[to] += 1;
        }
    };
    for (i, manifest) in sorted.iter().enumerate() {
        for dep in &manifest.depends {
            let dep_index = by_id[dep.as_str()];
            add_edge(dep_index, i);
        }
        for other in &manifest.load_after {
            if let Some(&j) = by_id.get(other.as_str()) {
                add_edge(j, i);
            }
        }
        for other in &manifest.load_before {
            if let Some(&j) = by_id.get(other.as_str()) {
                add_edge(i, j);
            }
        }
    }

    // Kahn's algorithm with (explicit_order rank, id) priority for determinism.
    let priority = |index: usize| -> (usize, String) {
        let id = sorted[index].id.as_str();
        (
            rank.get(id).copied().unwrap_or(usize::MAX),
            id.to_string(),
        )
    };
    let mut ready: BTreeSet<(usize, String, usize)> = BTreeSet::new();
    for (index, &deg) in indegree.iter().enumerate() {
        if deg == 0 {
            let (r, id) = priority(index);
            ready.insert((r, id, index));
        }
    }
    let mut load_order: Vec<usize> = Vec::with_capacity(n);
    while let Some(entry) = ready.iter().next().cloned() {
        let (_, _, index) = entry;
        ready.remove(&entry);
        load_order.push(index);
        let neighbors: Vec<usize> = adjacency[index].iter().copied().collect();
        for neighbor in neighbors {
            indegree[neighbor] -= 1;
            if indegree[neighbor] == 0 {
                let (r, id) = priority(neighbor);
                ready.insert((r, id, neighbor));
            }
        }
    }
    if load_order.len() != n {
        let mut cyclic: Vec<&str> = (0..n)
            .filter(|i| !load_order.contains(i))
            .map(|i| sorted[i].id.as_str())
            .collect();
        cyclic.sort_unstable();
        return Err(CoreError::new(
            E_ORDER_CYCLE,
            format!("load-order cycle among mods: {}", cyclic.join(", ")),
        ));
    }

    let resolved_mods = load_order
        .into_iter()
        .enumerate()
        .map(|(order, index)| mod_entry(sorted[index], order as u32, data_root))
        .collect();

    Ok(ResolvedProfile {
        version: PROFILE_VERSION,
        game: GAME_ID.to_string(),
        api_version: API_VERSION.to_string(),
        mods: resolved_mods,
        car_numbers: BTreeMap::new(),
        brand_numbers: BTreeMap::new(),
    })
}

fn patches_overlap(a: &ScriptPatch, b: &ScriptPatch) -> bool {
    if a.target != b.target {
        return false;
    }
    let same_key =
        a.level == b.level && a.class == b.class && a.symbol == b.symbol;
    same_key || a.level == PatchLevel::Module || b.level == PatchLevel::Module
}
