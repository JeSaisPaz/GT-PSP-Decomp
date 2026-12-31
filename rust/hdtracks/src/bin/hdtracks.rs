//! hdtracks list VOL OUT.tsv: every texture of the game's 45 courses and 27 reverses, and of the
//! race's common texture file, with the files it is in.
//! hdtracks pack ASSETS LIBRARY OUT.zip: the download with recipes, drawings and materials.
use std::collections::{BTreeMap, BTreeSet};
use std::io::Write;
use std::path::Path;
use std::process::ExitCode;

use gtcore::art::vol::Vol;

fn run() -> Result<(), String> {
    let mut args = std::env::args().skip(1);
    let command = args.next().ok_or("usage: hdtracks list VOL OUT.tsv | hdtracks pack ASSETS LIBRARY OUT.zip")?;
    if command == "pack" {
        let assets = args.next().ok_or("usage: hdtracks pack ASSETS LIBRARY OUT.zip")?;
        let library = args.next().ok_or("usage: hdtracks pack ASSETS LIBRARY OUT.zip")?;
        let out = args.next().ok_or("usage: hdtracks pack ASSETS LIBRARY OUT.zip")?;
        if args.next().is_some() {
            return Err("usage: hdtracks pack ASSETS LIBRARY OUT.zip".into());
        }
        let done = hdtracks::pack::pack(Path::new(&assets), Path::new(&library), Path::new(&out))
            .map_err(|e| e.message)?;
        println!("{done}");
        return Ok(());
    }
    if command != "list" {
        return Err(format!("unknown command {command:?}; usage: hdtracks list VOL OUT.tsv | hdtracks pack ASSETS LIBRARY OUT.zip"));
    }
    let vol_path = args.next().ok_or("usage: hdtracks list VOL OUT.tsv")?;
    let out_path = args.next().ok_or("usage: hdtracks list VOL OUT.tsv")?;
    if args.next().is_some() {
        return Err("usage: hdtracks list VOL OUT.tsv".into());
    }

    let mut vol = Vol::open(Path::new(&vol_path)).map_err(|e| e.to_string())?;
    let courses = hdtracks::course::shown(&mut vol).map_err(|e| e.to_string())?;

    let mut uses: BTreeMap<String, BTreeSet<String>> = BTreeMap::new();
    let mut done: BTreeMap<String, Vec<String>> = BTreeMap::new();
    for course in &courses {
        let keys = match done.get(&course.file) {
            Some(keys) => keys,
            None => {
                let entry = format!("crs/{}x", course.file);
                let pack = vol.read(&entry).map_err(|e| e.to_string())?;
                let keys: Vec<String> = hdtracks::course::textures(&pack).map_err(|e| format!("{entry}: {e}"))?.into_iter().map(|t| t.key).collect();
                done.insert(course.file.clone(), keys);
                done.get(&course.file).unwrap()
            }
        };
        for key in keys {
            uses.entry(key.clone()).or_default().insert(course.file.clone());
        }
    }
    // The common texture file of every race: its pictures count as the file named `race`.
    let race = vol.read("crs/race.txs").map_err(|e| e.to_string())?;
    for texture in hdtracks::course::textures(&race).map_err(|e| format!("crs/race.txs: {e}"))? {
        uses.entry(texture.key).or_default().insert("race".into());
    }

    let mut text = String::new();
    for (key, files) in &uses {
        text.push_str(key);
        text.push('\t');
        text.push_str(&files.iter().cloned().collect::<Vec<_>>().join(","));
        text.push('\n');
    }
    let mut file = std::fs::File::create(&out_path).map_err(|e| format!("{out_path}: {e}"))?;
    file.write_all(text.as_bytes()).map_err(|e| format!("{out_path}: {e}"))?;
    println!("{} files, {} distinct keys, {} written to {}", done.len(), uses.len(), uses.len(), out_path);
    Ok(())
}

fn main() -> ExitCode {
    match run() {
        Ok(()) => ExitCode::SUCCESS,
        Err(e) => {
            eprintln!("hdtracks: {e}");
            ExitCode::FAILURE
        }
    }
}
