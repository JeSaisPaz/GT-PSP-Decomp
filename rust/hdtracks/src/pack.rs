//! The download pack: recipes, drawings and materials in one zip (or read from folders).

use std::collections::{BTreeMap, BTreeSet};
use std::fs;
use std::io::{Read, Write};
use std::path::Path;

use gtcore::{CoreError, Result};

use crate::Image;
use crate::recipe::Recipe;

pub const E_PACK: &str = "E_PACK";
pub const VERSION: u32 = 1;

fn bad(message: impl Into<String>) -> CoreError {
    CoreError::new(E_PACK, message)
}

#[derive(Clone)]
pub struct Material {
    pub picture: Image,
    /// Texels of the material for one metre.
    pub metre: f64,
    /// The PNG bytes as shipped (hashed into the store's file names).
    pub raw: Vec<u8>,
}

pub struct Pack {
    pub version: u32,
    pub recipes: Vec<Recipe>,
    by_key: BTreeMap<String, usize>,
    drawings: BTreeMap<String, Vec<u8>>,
    materials: BTreeMap<String, Material>,
}

impl Pack {
    pub fn empty(version: u32) -> Self {
        Self { version, recipes: Vec::new(), by_key: BTreeMap::new(), drawings: BTreeMap::new(), materials: BTreeMap::new() }
    }

    pub fn add_recipe(&mut self, recipe: Recipe) {
        let at = self.recipes.len();
        self.by_key.insert(recipe.key.clone(), at);
        self.recipes.push(recipe);
    }

    pub fn add_drawing(&mut self, name: &str, bytes: Vec<u8>) {
        self.drawings.insert(name.to_string(), bytes);
    }

    pub fn add_material(&mut self, name: &str, metre: f64, picture: Image, raw: Vec<u8>) {
        self.materials.insert(name.to_string(), Material { picture, metre, raw });
    }

    pub fn recipe(&self, key: &str) -> Option<&Recipe> {
        self.by_key.get(key).map(|&i| &self.recipes[i])
    }

    pub fn drawing(&self, name: &str) -> Option<&[u8]> {
        self.drawings.get(name).map(Vec::as_slice)
    }

    pub fn material(&self, name: &str) -> Option<&Material> {
        self.materials.get(name)
    }

    pub fn materials(&self) -> &BTreeMap<String, Material> {
        &self.materials
    }

    /// The bytes of every source a recipe reads, in recipe order (drawing, then over material,
    /// surface bands, cutout/model picture).
    pub fn source_bytes(&self, recipe: &Recipe) -> Result<Vec<&[u8]>> {
        let mut out = Vec::new();
        if let Some(drawing) = recipe.drawing() {
            out.push(self.drawing(drawing).ok_or_else(|| bad(format!("{}: drawing {drawing} is missing", recipe.key)))?);
        }
        for name in recipe.materials() {
            let material = self.material(&name).ok_or_else(|| bad(format!("{}: material {name} is missing", recipe.key)))?;
            out.push(material.raw.as_slice());
        }
        Ok(out)
    }

    /// Load an unpacked assets/library pair, as `hdtracks pack` takes them.
    pub fn from_dir(assets: &Path, library: &Path) -> Result<Self> {
        let text = fs::read_to_string(assets.join("recipes.tsv")).map_err(|e| bad(format!("recipes.tsv: {e}")))?;
        let recipes = Recipe::read(&text)?;
        let mut pack = Self::empty(VERSION);
        for recipe in recipes {
            if let Some(drawing) = recipe.drawing() {
                let path = assets.join("drawings").join(drawing);
                let bytes = fs::read(&path).map_err(|e| bad(format!("{}: drawing {drawing}: {e}", recipe.key)))?;
                pack.drawings.insert(drawing.to_string(), bytes);
            }
            for name in recipe.materials() {
                if pack.materials.contains_key(&name) {
                    continue;
                }
                let (path, metre) = material_path(library, &name)?;
                let raw = fs::read(&path).map_err(|e| bad(format!("material {name}: {}: {e}", path.display())))?;
                let picture = decode_png(&raw).map_err(|e| bad(format!("material {name}: {e}")))?;
                pack.add_material(&name, metre, picture, raw);
            }
            pack.add_recipe(recipe);
        }
        Ok(pack)
    }

    pub fn from_zip(path: &Path) -> Result<Self> {
        let bytes = fs::read(path).map_err(|e| bad(format!("{}: {e}", path.display())))?;
        Self::from_zip_bytes(&bytes)
    }

    pub fn from_zip_bytes(bytes: &[u8]) -> Result<Self> {
        let mut archive = zip::ZipArchive::new(std::io::Cursor::new(bytes)).map_err(|e| bad(format!("the pack is no zip: {e}")))?;
        let mut entries: BTreeMap<String, Vec<u8>> = BTreeMap::new();
        for i in 0..archive.len() {
            let mut file = archive.by_index(i).map_err(|e| bad(format!("zip: {e}")))?;
            let name = file
                .name()
                .map_err(|e| bad(format!("zip: {e}")))?
                .trim_start_matches("./")
                .to_string();
            if name.ends_with('/') {
                continue;
            }
            let mut data = Vec::new();
            file.read_to_end(&mut data).map_err(|e| bad(format!("{name}: {e}")))?;
            entries.insert(name, data);
        }
        let version_text = entries.get("version").ok_or_else(|| bad("the pack has no version"))?;
        let version: u32 = std::str::from_utf8(version_text)
            .map_err(|_| bad("version is not text"))?
            .trim()
            .parse()
            .map_err(|_| bad("version is not a number"))?;
        let recipes_text = entries.get("recipes.tsv").ok_or_else(|| bad("the pack has no recipes.tsv"))?;
        let recipes = Recipe::read(std::str::from_utf8(recipes_text).map_err(|_| bad("recipes.tsv is not UTF-8"))?)?;
        let library_text = entries.get("library.tsv").ok_or_else(|| bad("the pack has no library.tsv"))?;
        let library = std::str::from_utf8(library_text).map_err(|_| bad("library.tsv is not UTF-8"))?;
        let mut pack = Self::empty(version);
        for (name, data) in &entries {
            if let Some(drawing) = name.strip_prefix("drawings/") {
                pack.drawings.insert(drawing.to_string(), data.clone());
            }
        }
        let mut files: BTreeMap<String, (String, f64)> = BTreeMap::new();
        for line in library.lines().filter(|l| !l.trim().is_empty()) {
            let parts: Vec<&str> = line.split('\t').collect();
            if parts.len() != 3 {
                return Err(bad(format!("library.tsv: bad line {line:?}")));
            }
            let metre: f64 = parts[2].parse().map_err(|_| bad(format!("library.tsv: bad metre {:?}", parts[2])))?;
            files.insert(parts[0].to_string(), (parts[1].to_string(), metre));
        }
        for recipe in recipes {
            for name in recipe.materials() {
                if pack.materials.contains_key(&name) {
                    continue;
                }
                let (file, metre) =
                    files.get(&name).cloned().ok_or_else(|| bad(format!("{}: material {name} is not in library.tsv", recipe.key)))?;
                let entry = format!("materials/{file}");
                let raw = entries.get(&entry).ok_or_else(|| bad(format!("material {name}: {entry} is missing from the pack")))?;
                let picture = decode_png(raw).map_err(|e| bad(format!("material {name}: {e}")))?;
                pack.add_material(&name, metre, picture, raw.clone());
            }
            pack.add_recipe(recipe);
        }
        Ok(pack)
    }
}

/// Where a material name's PNG lies beside `library` and how many texels it has for one metre.
fn material_path(library: &Path, name: &str) -> Result<(std::path::PathBuf, f64)> {
    if let Some((file, metre)) = library_table(library)?.get(name) {
        return Ok((library.join(file), *metre));
    }
    if let Some((kind, stem)) = name.split_once('/') {
        let path = library.parent().unwrap_or(library).join(kind).join(format!("{stem}.png"));
        if path.is_file() {
            return Ok((path, 1.0));
        }
    }
    Err(bad(format!("no material {name}")))
}

fn library_table(library: &Path) -> Result<BTreeMap<String, (String, f64)>> {
    let text = fs::read_to_string(library.join("library.tsv")).map_err(|e| bad(format!("library.tsv: {e}")))?;
    let mut out = BTreeMap::new();
    for line in text.lines().filter(|l| !l.trim().is_empty()) {
        let parts: Vec<&str> = line.split('\t').collect();
        if parts.len() != 3 {
            return Err(bad(format!("library.tsv: bad line {line:?}")));
        }
        let metre: f64 = parts[2].parse().map_err(|_| bad(format!("library.tsv: bad metre {:?}", parts[2])))?;
        out.insert(parts[0].to_string(), (parts[1].to_string(), metre));
    }
    Ok(out)
}

pub fn decode_png(bytes: &[u8]) -> std::result::Result<Image, String> {
    let mut decoder = png::Decoder::new(std::io::Cursor::new(bytes));
    decoder.set_transformations(png::Transformations::normalize_to_color8());
    let mut reader = decoder.read_info().map_err(|e| format!("png: {e}"))?;
    let mut buf = vec![0; reader.output_buffer_size().ok_or("png: too large")?];
    let info = reader.next_frame(&mut buf).map_err(|e| format!("png: {e}"))?;
    let (w, h) = (info.width, info.height);
    let rgba = match info.color_type {
        png::ColorType::Rgba => {
            buf.truncate(w as usize * h as usize * 4);
            buf
        }
        png::ColorType::Rgb => {
            let mut out = Vec::with_capacity(w as usize * h as usize * 4);
            for p in buf.chunks_exact(3) {
                out.extend_from_slice(&[p[0], p[1], p[2], 255]);
            }
            out
        }
        other => return Err(format!("png: unsupported colour type {other:?}")),
    };
    Ok(Image { width: w, height: h, rgba })
}

/// Make the download zip from `assets` (recipes.tsv and drawings/) and `library` (library.tsv,
/// PNGs, and trees/people beside it). Refuses a recipe whose source is missing or a drawing
/// nobody uses. (`drawings/merch` is the people-print art, not part of the pack.)
pub fn pack(assets: &Path, library: &Path, out: &Path) -> Result<String> {
    let recipes_text = fs::read(assets.join("recipes.tsv")).map_err(|e| bad(format!("recipes.tsv: {e}")))?;
    let recipes = Recipe::read(std::str::from_utf8(&recipes_text).map_err(|_| bad("recipes.tsv is not UTF-8"))?)?;
    let mut drawings: BTreeSet<String> = BTreeSet::new();
    let mut materials: BTreeSet<String> = BTreeSet::new();
    let table = library_table(library)?;
    let mut checked: BTreeSet<String> = BTreeSet::new();
    for r in &recipes {
        if let Some(d) = r.drawing() {
            let path = assets.join("drawings").join(d);
            if !path.is_file() {
                return Err(bad(format!("{}: drawing {d} is missing", r.key)));
            }
            drawings.insert(d.to_string());
        }
        for m in r.materials() {
            if checked.insert(m.clone()) {
                let (path, _) = material_path(library, &m)?;
                let bytes = fs::read(&path).map_err(|e| bad(format!("material {m}: {}: {e}", path.display())))?;
                decode_png(&bytes).map_err(|e| bad(format!("material {m}: {e}")))?;
            }
            materials.insert(m);
        }
    }
    // A drawing nobody uses does not belong in the download.
    let mut stack = vec![assets.join("drawings")];
    while let Some(dir) = stack.pop() {
        for entry in fs::read_dir(&dir).map_err(|e| bad(format!("{}: {e}", dir.display())))?.flatten() {
            let path = entry.path();
            if path.is_dir() {
                if path.file_name().is_some_and(|n| n == "merch") {
                    continue;
                }
                stack.push(path);
            } else if path.extension().is_some_and(|e| e == "svg") {
                let rel = path.strip_prefix(assets.join("drawings")).unwrap_or(&path).to_string_lossy().replace('\\', "/");
                if !drawings.contains(&rel) {
                    return Err(bad(format!("drawing {rel} is used by no recipe")));
                }
            }
        }
    }
    // Material files under library/ that library.tsv does not name and no recipe uses.
    for entry in fs::read_dir(library).map_err(|e| bad(format!("{}: {e}", library.display())))?.flatten() {
        let path = entry.path();
        if path.extension().is_some_and(|e| e == "png") {
            let file = path.file_name().and_then(|n| n.to_str()).unwrap_or("");
            if !table.values().any(|(f, _)| f == file) {
                return Err(bad(format!("file {file} is used by no recipe and is not in library.tsv")));
            }
        }
    }
    let mut library_lines = String::new();
    let mut zip = zip::ZipWriter::new(std::io::Cursor::new(Vec::new()));
    let options = zip::write::SimpleFileOptions::default();
    let mut add = |name: &str, data: &[u8]| -> Result<()> {
        zip.start_file(name, options).and_then(|()| Ok(zip.write_all(data)?)).map_err(|e| bad(format!("{name}: {e}")))
    };
    add("recipes.tsv", &recipes_text)?;
    add("version", format!("{VERSION}\n").as_bytes())?;
    let mut used_files = BTreeSet::new();
    for name in &materials {
        let (path, metre) = material_path(library, name)?;
        let file = if let Some((file, _)) = table.get(name) {
            file.clone()
        } else {
            format!("{}.png", name.replace('/', "_"))
        };
        if !used_files.insert(file.clone()) {
            return Err(bad(format!("two materials would both be {file}")));
        }
        let raw = fs::read(&path).map_err(|e| bad(format!("material {name}: {}: {e}", path.display())))?;
        add(&format!("materials/{file}"), &raw)?;
        library_lines.push_str(&format!("{name}\t{file}\t{metre}\n"));
    }
    add("library.tsv", library_lines.as_bytes())?;
    for d in &drawings {
        let raw = fs::read(assets.join("drawings").join(d)).map_err(|e| bad(format!("drawing {d}: {e}")))?;
        add(&format!("drawings/{d}"), &raw)?;
    }
    let bytes = zip.finish().map_err(|e| bad(e.to_string()))?.into_inner();
    fs::write(out, &bytes).map_err(|e| bad(format!("{}: {e}", out.display())))?;
    Ok(format!(
        "hdtracks: {} recipes, {} drawings, {} materials, {} KiB",
        recipes.len(),
        drawings.len(),
        materials.len(),
        bytes.len() / 1024
    ))
}
