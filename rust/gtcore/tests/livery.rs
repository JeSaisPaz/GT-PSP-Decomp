use std::fs;
use std::path::{Path, PathBuf};

use gtcore::livery::{self, E_LIVERY, E_LIVERY_MODEL, Layer, LayerKind, Livery, MAX_LIVERIES, Shape};
use gtcore::scan::{E_SCAN_CAR, E_SCAN_PICTURE, E_SCAN_UNBUILT, ScanReport, scan_mod_dir};

const MANIFEST: &str = "id = \"stripes\"\nname = \"Stripes\"\nversion = \"0.1.0\"\nauthor = \"test\"\ngame = \"UCES01245@2.00\"\napi = \"^1.6\"\n";
const HEAD: &str = "schema = \"gt.livery.v1\"\nname = \"Night run\"\ncar = \"integra_r_98\"\nbase = \"#1c4fa0\"\n\
    car_sha256 = \"0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef\"\n";
const STRIPES: &str = "[[layer]]\nkind = \"stripes\"\ncolour = \"#e06010\"\nposition = [0, 1.0, 0]\ndirection = [0, 1, 0]\nsize = [0.55, 5.2]\n";

/// A mod folder that goes when the test ends.
struct Mod(PathBuf);

impl Drop for Mod {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.0);
    }
}

impl Mod {
    fn new(name: &str) -> Self {
        let dir = std::env::temp_dir().join(format!("gtcore-livery-{}-{name}", std::process::id()));
        let _ = fs::remove_dir_all(&dir);
        let new = Self(dir);
        new.put("mod.toml", MANIFEST.as_bytes());
        new
    }

    fn put(&self, file: &str, bytes: &[u8]) {
        let path = self.0.join(file);
        fs::create_dir_all(path.parent().unwrap()).unwrap();
        fs::write(path, bytes).unwrap();
    }

    fn livery(&self, text: &str) {
        self.put("liveries/night.toml", text.as_bytes());
        self.cars(&["night"]);
    }

    /// The patch `gtmod build` writes: a car for each of these liveries.
    fn cars(&self, liveries: &[&str]) {
        let car = |id: &&str| format!(r##"{{"op":"upsert","row":"{}","fields":{{"like":"integra_r_98","name":"N","model":"made:{id}","colourName0":"N","colourRgb0":"#1c4fa0","colourPicture0":"made:{id}"}}}}"##, livery::car_id("stripes", id, "integra_r_98"));
        let ops: Vec<String> = liveries.iter().map(car).collect();
        let patch = format!(r#"{{"format":"gt.patches.v1","mod":"stripes","patches":[{{"format":"gt.content.v1","table":"car","ops":[{}]}}]}}"#, ops.join(","));
        self.put("build/patches/patches.json", patch.as_bytes());
    }

    fn scan(&self) -> ScanReport {
        scan_mod_dir(&self.0).unwrap()
    }

    /// The scan of the Workshop and the launcher's reader refuse it alike: the code, the file and every one of `words`.
    fn refused(&self, code: &str, file: &str, words: &[&str]) {
        let report = self.scan();
        let found = report.violations.iter().find(|v| v.code == code && v.path == file);
        let found = found.unwrap_or_else(|| panic!("{code} {file}: {:?}", report.violations));
        let error = livery::read(&self.0).unwrap_err();
        assert_eq!((error.code.as_str(), error.mod_id.as_deref()), (code, Some("stripes")), "{error}");
        assert!(error.message.contains(file), "{error}");
        for word in words {
            assert!(found.message.contains(word) && error.message.contains(word), "{word}: {found:?} {error}");
        }
    }
}

fn sticker(file: &str) -> String {
    format!("{HEAD}{STRIPES}[[layer]]\nkind = \"picture\"\nfile = \"{file}\"\nposition = [0.8, 0.6, 0]\ndirection = [1, 0, 0]\nsize = [0.4, 0.4]\n")
}

fn png() -> Vec<u8> {
    fs::read(Path::new(env!("CARGO_MANIFEST_DIR")).join("../../mods/samples/trophy-room/pictures/trophy.png")).unwrap()
}

#[test]
fn a_livery_is_read_and_written_as_it_was() {
    let folder = Mod::new("good");
    assert!(livery::read(&folder.0).unwrap().is_empty());
    folder.livery(&sticker("liveries/night/flame.png"));
    folder.put("liveries/night/flame.png", &png());
    folder.put("liveries/a.toml", format!("{HEAD}over_original = false\n").as_bytes());
    folder.cars(&["a", "night"]);

    let report = folder.scan();
    assert!(report.ok, "{:?}", report.violations);
    assert_eq!((report.areas.unwrap(), report.areas_rules), (vec!["livery".to_string(), "tables".to_string()], gtcore::areas::RULES));

    let read = livery::read(&folder.0).unwrap();
    assert_eq!(read.iter().map(|l| l.id.as_str()).collect::<Vec<_>>(), ["a", "night"]);
    assert!(!read[0].over_original && read[0].layers.is_empty());
    let night = &read[1];
    assert!(night.over_original && night.of_mod().is_none());
    assert_eq!((night.name.as_str(), night.car.as_str(), night.base.as_str()), ("Night run", "integra_r_98", "#1c4fa0"));
    assert_eq!(night.layers.iter().map(|l| l.kind).collect::<Vec<_>>(), [LayerKind::Stripes, LayerKind::Picture]);
    let again = Livery::parse("liveries/night.toml", night.render().as_bytes()).unwrap();
    assert_eq!(&again, night);
}

#[test]
fn a_livery_with_a_model_beside_it_is_refused() {
    let png = png();
    let files: [(&str, &[u8]); 6] = [
        ("cars/copy.gtcar", b"gtcar\0\0\0"),
        ("cars/copy.0.gtpaint", b"gtpaint\0"),
        ("extra/Copy.GLB", b"glTF"),
        ("extra/copy.bin", b"glTF\x02\0\0\0"),
        ("extra/body", b"3LDM and the rest"),
        ("GT.VOL/car/hq/01260014", b"CAR4"),
    ];
    for (n, (file, bytes)) in files.into_iter().enumerate() {
        let folder = Mod::new(&format!("model-{n}"));
        folder.livery(&format!("{HEAD}{STRIPES}"));
        folder.put("liveries/spare.png", &png);
        assert!(folder.scan().ok);
        folder.put(file, bytes);
        folder.refused(E_LIVERY_MODEL, file, &[]);
    }
}

#[test]
fn a_mod_without_liveries_may_have_a_model() {
    let folder = Mod::new("no-livery");
    folder.put("extra/copy.glb", b"glTF");
    assert!(folder.scan().violations.iter().all(|v| v.code != E_LIVERY_MODEL));
}

#[test]
fn sixty_five_layers() {
    let folder = Mod::new("layers");
    folder.livery(&format!("{HEAD}{}", STRIPES.repeat(64)));
    assert!(folder.scan().ok);
    assert_eq!(livery::read(&folder.0).unwrap()[0].layers.len(), 64);
    folder.livery(&format!("{HEAD}{}", STRIPES.repeat(65)));
    folder.refused(E_LIVERY, "liveries/night.toml", &["layer", "64"]);
}

#[test]
fn a_picture_outside_the_mod() {
    let folder = Mod::new("outside");
    folder.put("icon.png", &png());
    for file in ["../x.png", "liveries/../../x.png", "/etc/x.png", "liveries/..\\\\x.png", "C:/x.png", "icon.png", "liveries/x.toml", "liveries/gone.png"] {
        folder.livery(&sticker(file));
        folder.refused(E_LIVERY, "liveries/night.toml", &["layer.1.file"]);
    }
}

#[test]
fn a_picture_is_a_small_png() {
    let folder = Mod::new("png");
    folder.livery(&sticker("liveries/flame.png"));
    let png = png();
    folder.put("liveries/flame.png", &png[..png.len() / 2]);
    folder.refused(E_LIVERY, "liveries/night.toml", &["layer.1.file"]);
    let mut large = png.clone();
    large.resize((4 << 20) + 1, 0);
    folder.put("liveries/flame.png", &large);
    folder.refused(E_LIVERY, "liveries/night.toml", &["layer.1.file", "4 MiB"]);
}

#[test]
fn a_changed_livery_needs_a_look() {
    let folder = Mod::new("approval");
    folder.livery(HEAD);
    let noted = |text: &str| folder.scan().needs_approval.contains(&format!("{}  liveries/night.toml", gtcore::sha256_hex(text.as_bytes())));
    assert!(noted(HEAD));
    let other = HEAD.replace("Night run", "Go to evil.example");
    folder.livery(&other);
    assert!(noted(&other) && !noted(HEAD));
}

#[test]
fn a_hundred_liveries_and_no_more() {
    let folder = Mod::new("many");
    let ids: Vec<String> = (0..=MAX_LIVERIES).map(|n| format!("l{n}")).collect();
    let ids: Vec<&str> = ids.iter().map(String::as_str).collect();
    for id in &ids[1..] {
        folder.put(&format!("liveries/{id}.toml"), HEAD.as_bytes());
    }
    folder.cars(&ids[1..]);
    assert!(folder.scan().ok, "{:?}", folder.scan().violations);
    folder.put("liveries/l0.toml", HEAD.as_bytes());
    folder.cars(&ids);
    let report = folder.scan();
    assert!(report.violations.len() == 1 && report.violations[0].message.contains("100"), "{:?}", report.violations);
    assert!(livery::read(&folder.0).unwrap_err().message.contains("100"));
}

#[test]
fn a_later_version_is_named_as_such() {
    let folder = Mod::new("later");
    for more in ["decals = 3\n", "[[layer]]\nkind = \"flames\"\n", ""] {
        let text = HEAD.replace("gt.livery.v1", "gt.livery.v2").replace("name = \"Night run\"\n", "");
        folder.livery(&format!("{text}{more}"));
        folder.refused(E_LIVERY, "liveries/night.toml", &["schema", "gt.livery.v1"]);
    }
}

#[test]
fn a_livery_mod_asks_for_a_game_that_knows_liveries() {
    let folder = Mod::new("api");
    folder.livery(HEAD);
    for (api, good) in [("^1", false), ("*", false), ("^1.5", false), (">=1.4, <2", false), ("<2", false), ("^1.6", true), (">=1.6.0, <2", true), ("~1.7", true), ("^2", true)] {
        folder.put("mod.toml", MANIFEST.replace("^1.6", api).as_bytes());
        let report = folder.scan();
        let named = report.violations.iter().any(|v| v.code == E_LIVERY && v.path == "mod.toml" && v.message.contains("^1.6"));
        assert_eq!((named, livery::read(&folder.0).is_err()), (!good, !good), "{api}: {:?}", report.violations);
    }
    // Without a livery the mod may ask for what it likes.
    fs::remove_dir_all(folder.0.join("liveries")).unwrap();
    fs::remove_dir_all(folder.0.join("build")).unwrap();
    folder.put("mod.toml", MANIFEST.replace("^1.6", "^1").as_bytes());
    assert!(folder.scan().ok);
}

#[test]
fn the_mods_own_sounds_are_no_files_of_the_game() {
    let folder = Mod::new("sounds");
    folder.livery(HEAD);
    let mut wav = b"RIFF\x24\0\0\0WAVEfmt ".to_vec();
    wav.resize(4000, 0);
    let models = |report: &ScanReport| report.violations.iter().filter(|v| v.code == E_LIVERY_MODEL).map(|v| v.path.clone()).collect::<Vec<_>>();
    folder.put("sounds/replace/title.wav", &wav);
    folder.put("sounds/engine/x.wav", &wav);
    assert_eq!(models(&folder.scan()), [""; 0]);
    folder.put("sounds/body", b"3LDM and the rest");
    assert_eq!(models(&folder.scan()), ["sounds/body"]);
}

#[test]
fn an_unknown_key() {
    let folder = Mod::new("key");
    folder.livery(&format!("{HEAD}metal = 1\n"));
    folder.refused(E_LIVERY, "liveries/night.toml", &["metal"]);
    folder.livery(&format!("{HEAD}{STRIPES}sise = 1\n"));
    folder.refused(E_LIVERY, "liveries/night.toml", &["sise"]);
    // The word of old paint files.
    folder.livery(&format!("{HEAD}{STRIPES}mirrored = true\n"));
    folder.refused(E_LIVERY, "liveries/night.toml", &["layer.0.mirrored"]);
}

#[test]
fn a_wrong_value_is_named() {
    let folder = Mod::new("values");
    for (from, to, key) in [
        ("gt.livery.v1", "gt.livery.v2", "schema"),
        ("Night run", " ", "name"),
        ("Night run", "Night\u{202e}run", "name"),
        ("Night run", "夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜夜", "name"),
        ("integra_r_98", "Integra", "car"),
        ("integra_r_98", "../integra", "car"),
        ("#1c4fa0", "#1c4fa080", "base"),
        ("#1c4fa0", "blue", "base"),
        ("0123456789abcdef0", "0123456789ABCDEF0", "car_sha256"),
        ("kind = \"stripes\"", "kind = \"base\"", "layer.0.kind"),
        ("#e06010", "orange", "layer.0.colour"),
        ("size = [0.55, 5.2]", "size = [0.55, 0]", "layer.0.size"),
        ("size = [0.55, 5.2]", "size = [0.55, 1e300]", "layer.0.size"),
        ("size = [0.55, 5.2]", "size = [0.55, 1e-300]", "layer.0.size"),
        ("[0, 1.0, 0]", "[0, 1e6, 0]", "layer.0.position"),
        ("[0, 1, 0]", "[0, 1e30, 0]", "layer.0.direction"),
        ("size = [0.55, 5.2]", "size = [0.55, 5.2]\nturn = 1e300", "layer.0.turn"),
        ("size = [0.55, 5.2]", "size = [0.55, 5.2]\nopacity = nan", "layer.0.opacity"),
        ("size = [0.55, 5.2]", "size = [0.55, 5.2]\ncount = 17", "layer.0.count"),
        ("kind = \"stripes\"\ncolour = \"#e06010\"", "kind = \"picture\"\nfile = \"liveries/a.png\"\ncolour = \"red\"", "layer.0.colour"),
    ] {
        let good = format!("{HEAD}{STRIPES}");
        let bad = good.replacen(from, to, 1);
        assert_ne!(good, bad, "{from}");
        folder.livery(&bad);
        folder.refused(E_LIVERY, "liveries/night.toml", &[key]);
    }
}

#[test]
fn its_file_has_a_plain_name() {
    for file in ["liveries/Night.toml", "liveries/more/night.toml", "liveries/night run.toml"] {
        let folder = Mod::new("names");
        folder.put(file, format!("{HEAD}{STRIPES}").as_bytes());
        folder.refused(E_LIVERY, file, &[]);
    }
}

#[test]
fn a_livery_of_another_mod_needs_it() {
    let folder = Mod::new("depends");
    folder.livery(&HEAD.replace("integra_r_98", "fox-pack:fox"));
    // GT Beyond 0.6.0 has the library 1.6: it would start with a livery it cannot paint.
    folder.put("mod.toml", format!("{MANIFEST}depends = [\"fox-pack\"]\n").as_bytes());
    folder.refused(E_LIVERY, "mod.toml", &["another mod", "^1.7"]);
    let newer = MANIFEST.replace("^1.6", "^1.7");
    folder.put("mod.toml", newer.as_bytes());
    folder.refused(E_LIVERY, "liveries/night.toml", &["car", "fox-pack", "depends"]);
    folder.put("mod.toml", format!("{newer}depends = [\"fox-pack\"]\n").as_bytes());
    assert!(folder.scan().ok, "{:?}", folder.scan().violations);
    assert_eq!(livery::read(&folder.0).unwrap()[0].of_mod(), Some(("fox-pack", "fox")));
}

#[test]
fn a_made_model_needs_its_livery() {
    let folder = Mod::new("made");
    folder.cars(&["night"]);
    let said = |report: &ScanReport, code: &str, path: &str| report.violations.iter().any(|v| v.code == code && v.path == path);
    let report = folder.scan();
    assert!(said(&report, E_SCAN_CAR, "made:night") && said(&report, E_SCAN_PICTURE, "made:night"), "{:?}", report.violations);
    folder.livery(HEAD);
    assert!(folder.scan().ok, "{:?}", folder.scan().violations);
    // One that is no good is none.
    folder.livery(&HEAD.replace("#1c4fa0", "blue"));
    assert!(said(&folder.scan(), E_SCAN_CAR, "made:night"));

    let read = |file: &str| fs::read(folder.0.join(file)).ok();
    assert!(gtcore::table_patch::check_car_model("made:night", &gtcore::Manifest::parse_str(MANIFEST).unwrap(), read).unwrap_err().contains("base"));
    folder.livery(HEAD);
    assert_eq!(gtcore::table_patch::check_car_model("made:night", &gtcore::Manifest::parse_str(MANIFEST).unwrap(), read), Ok(()));
    assert!(gtcore::table_patch::check_car_model("made:day", &gtcore::Manifest::parse_str(MANIFEST).unwrap(), read).unwrap_err().contains("liveries/day.toml"));
}

#[test]
fn made_names_stay_in_the_folder() {
    let folder = Mod::new("made-outside");
    folder.livery(HEAD);
    folder.put("x.toml", HEAD.as_bytes());
    for name in ["../x", "", "night.toml", "Night", "/etc/x", "a\\b"] {
        folder.cars(&[name]);
        let report = folder.scan();
        assert!(report.violations.iter().any(|v| v.code == E_SCAN_CAR && v.path.starts_with("made:")), "{name}: {:?}", report.violations);
        let asked = gtcore::table_patch::check_car_model(&format!("made:{name}"), &gtcore::Manifest::parse_str(MANIFEST).unwrap(), |file| panic!("{file} was read"));
        assert!(asked.is_err(), "{name}");
    }
}

#[test]
fn a_livery_without_its_car_was_not_built() {
    let folder = Mod::new("unbuilt");
    folder.livery(HEAD);
    folder.put("liveries/day.toml", HEAD.as_bytes());
    let report = folder.scan();
    let found: Vec<_> = report.violations.iter().map(|v| (v.code.as_str(), v.path.as_str())).collect();
    assert_eq!(found, [(E_SCAN_UNBUILT, "liveries/day.toml")]);
}

#[test]
fn the_id_of_a_painted_car_is_one_the_game_takes() {
    let long = "a_very_long_name_of_a_livery_1234";
    let id = |mod_id, livery, car| livery::car_id(mod_id, livery, car);
    let ids = [
        id("stripes", "night", "integra_r_98"),
        id("other", "night", "integra_r_98"),
        id("stripes", &long[..32], "integra_r_98"),
        // Else the integra of a player's save would come back as a cobra.
        id("stripes", "night", "ac_427_sc_66"),
    ];
    assert_eq!(ids.iter().collect::<std::collections::BTreeSet<_>>().len(), 4);
    for id in &ids {
        assert!((1..=32).contains(&id.len()) && id.bytes().all(|b| matches!(b, b'a'..=b'z' | b'0'..=b'9' | b'_')), "{id}");
    }
    // The save names the car by it.
    assert_eq!(ids[0], id("stripes", "night", "integra_r_98"));
}

#[test]
fn a_shape_needs_to_say_which() {
    let disc = "[[layer]]\nkind = \"shape\"\nshape = \"circle\"\ncolour = \"#ffffff\"\nposition = [0.8, 0.6, 0]\ndirection = [1, 0, 0]\nsize = [0.4, 0.4]\n";
    let parse = |text: &str| Livery::parse("liveries/night.toml", format!("{HEAD}{text}").as_bytes());
    let livery = parse(disc).unwrap();
    assert_eq!(livery.layers, [Layer::shape("#ffffff", Shape::Circle, [0.8, 0.6, 0.0], [1.0, 0.0, 0.0], [0.4, 0.4])]);
    assert_eq!(Livery::parse("liveries/night.toml", livery.render().as_bytes()).unwrap(), livery);
    for (from, key) in [("shape = \"circle\"\n", "layer.0.shape"), ("colour = \"#ffffff\"\n", "layer.0.colour")] {
        assert!(parse(&disc.replace(from, "")).unwrap_err().message.contains(key), "{key}");
    }
    assert!(parse(&disc.replace("circle", "blob")).unwrap_err().message.contains("blob"));
    let none = Layer { shape: None, ..livery.layers[0].clone() };
    assert_eq!(livery::check_layer(&none, "x").iter().map(|flaw| (flaw.code, flaw.key.as_str())).collect::<Vec<_>>(), [("E_PAINT_SHAPE", "x.shape")]);
}

#[test]
fn the_schema_says_the_same() {
    let schema = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../schemas/livery.schema.json");
    let schema: serde_json::Value = serde_json::from_str(&fs::read_to_string(schema).unwrap()).unwrap();
    let validator = jsonschema::validator_for(&schema).unwrap();
    let valid = |text: &str| validator.is_valid(&serde_json::to_value(toml::from_str::<toml::Table>(text).unwrap()).unwrap());
    let good = sticker("liveries/night/flame.png");
    assert!(valid(&good));
    assert!(valid(&HEAD.replace("integra_r_98", "fox-pack:fox")));
    assert!(!valid(&format!("{HEAD}{}", STRIPES.repeat(65))));
    let shape = |more: &str| valid(&format!("{HEAD}{}", STRIPES.replace("stripes", "shape") + more));
    for name in ["square", "circle", "ring", "triangle", "star"] {
        assert!(shape(&format!("shape = \"{name}\"\n")), "{name}");
    }
    assert!(!shape("") && !shape("shape = \"blob\"\n"));
    for (from, to) in [("v1", "v2"), ("#1c4fa0", "blue"), ("liveries/night", "../night"), ("kind = \"stripes\"", "kind = \"base\""), ("name", "nane")] {
        assert!(!valid(&good.replacen(from, to, 1)), "{to}");
    }
}
