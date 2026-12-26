//! hdart-pack ASSETS_DIR OUT.zip: the drawings the game ships, in one file. Every drawing of table.tsv and every
//! letter is drawn once; a missing, broken or empty one, or one that asks for a font or an image, fails the build.
use std::collections::BTreeSet;
use std::io::Write;
use std::path::Path;
use std::process::ExitCode;

fn check(path: &str, svg: &[u8]) -> Result<(), String> {
    let text = std::str::from_utf8(svg).map_err(|e| format!("{path}: {e}"))?;
    for element in ["<text", "<image", "<style", "<!ENTITY"] {
        if text.contains(element) {
            return Err(format!("{path}: {element}> is not drawn by the game"));
        }
    }
    let tree = hdart::parse(svg).map_err(|e| format!("{path}: {e}"))?;
    let (w, h) = (tree.size().width().round() as u32, tree.size().height().round() as u32);
    let mut pixels = vec![0; w as usize * h as usize * 4];
    hdart::draw(&tree, w, h, &mut pixels).ok_or(format!("{path}: cannot be drawn at {w}x{h}"))?;
    if pixels.iter().all(|&p| p == 0) {
        return Err(format!("{path}: draws nothing"));
    }
    Ok(())
}

fn pack(assets: &Path, out: &Path) -> Result<String, String> {
    let read = |path: &str| std::fs::read(assets.join(path)).map_err(|e| format!("{path}: {e}"));
    let mut names = BTreeSet::new();
    let table = read("table.tsv")?;
    for line in String::from_utf8_lossy(&table).lines().filter(|l| !l.starts_with('#')) {
        let (_, svg) = line.split_once('\t').ok_or(format!("table.tsv: no drawing in {line:?}"))?;
        names.insert(svg.to_string());
    }
    let drawings = names.len();
    let letters = assets.join("letters");
    for font in std::fs::read_dir(&letters).map_err(|e| format!("letters: {e}"))?.flatten() {
        for letter in std::fs::read_dir(font.path()).into_iter().flatten().flatten() {
            let name = letter.file_name().to_string_lossy().into_owned();
            if name.ends_with(".svg") {
                names.insert(format!("letters/{}/{name}", font.file_name().to_string_lossy()));
            }
        }
    }
    let mut zip = zip::ZipWriter::new(std::io::Cursor::new(Vec::new()));
    let options = zip::write::SimpleFileOptions::default(); // deflate, one fixed date
    let mut errors = Vec::new();
    let mut add = |name: &str, data: &[u8]| {
        zip.start_file(name, options).and_then(|()| Ok(zip.write_all(data)?)).map_err(|e| e.to_string())
    };
    add("table.tsv", &table)?;
    for name in &names {
        match read(name).and_then(|svg| check(name, &svg).map(|()| svg)) {
            Ok(svg) => add(name, &svg)?,
            Err(e) => errors.push(e),
        }
    }
    if !errors.is_empty() {
        return Err(errors.join("\n"));
    }
    let bytes = zip.finish().map_err(|e| e.to_string())?.into_inner();
    std::fs::write(out, &bytes).map_err(|e| format!("{}: {e}", out.display()))?;
    Ok(format!("hdart: {drawings} drawings, {} letters, {} KiB", names.len() - drawings, bytes.len() / 1024))
}

fn main() -> ExitCode {
    let args: Vec<_> = std::env::args_os().collect();
    let [_, assets, out] = &args[..] else {
        eprintln!("usage: hdart-pack ASSETS_DIR OUT.zip");
        return ExitCode::from(2);
    };
    match pack(Path::new(assets), Path::new(out)) {
        Ok(done) => println!("{done}"),
        Err(e) => {
            eprintln!("{e}");
            return ExitCode::FAILURE;
        }
    }
    ExitCode::SUCCESS
}
