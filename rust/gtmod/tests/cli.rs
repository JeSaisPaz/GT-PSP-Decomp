//! gtmod CLI snapshot tests: every JSON output is compared with a committed
//! snapshot under tests/snapshots/. Set GTMOD_UPDATE_SNAPSHOTS=1 to regenerate.

use std::fs;
use std::path::{Path, PathBuf};
use std::process::Command;
use std::sync::atomic::{AtomicU64, Ordering};

static COUNTER: AtomicU64 = AtomicU64::new(1);

struct TempDir {
    path: PathBuf,
}

impl TempDir {
    fn new(label: &str) -> TempDir {
        let n = COUNTER.fetch_add(1, Ordering::Relaxed);
        let path = std::env::temp_dir().join(format!(
            "gtmod-test-{}-{}-{n}",
            std::process::id(),
            label
        ));
        let _ = fs::remove_dir_all(&path);
        fs::create_dir_all(&path).expect("create temp dir");
        TempDir { path }
    }
}

impl Drop for TempDir {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.path);
    }
}

fn run(cwd: &Path, args: &[&str]) -> (i32, String) {
    let out = Command::new(env!("CARGO_BIN_EXE_gtmod"))
        .args(args)
        .current_dir(cwd)
        .output()
        .expect("run gtmod");
    let stdout = String::from_utf8(out.stdout).expect("utf8 stdout");
    let stderr = String::from_utf8_lossy(&out.stderr);
    assert!(stderr.is_empty(), "gtmod wrote stderr for {args:?}: {stderr}");
    (out.status.code().unwrap_or(-1), stdout)
}

fn snapshots_dir() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR")).join("tests").join("snapshots")
}

fn assert_snapshot(name: &str, actual: &str) {
    let path = snapshots_dir().join(format!("{name}.json"));
    if std::env::var("GTMOD_UPDATE_SNAPSHOTS").ok().as_deref() == Some("1") {
        fs::create_dir_all(snapshots_dir()).unwrap();
        fs::write(&path, actual).unwrap();
        return;
    }
    let expected = fs::read_to_string(&path)
        .unwrap_or_else(|e| panic!("missing snapshot {}: {e}", path.display()));
    assert_eq!(expected, actual, "snapshot mismatch for {name}");
}

fn write_mod(root: &Path, id: &str, manifest_extra: &str, scripts: &[(&str, &str)]) {
    fs::create_dir_all(root.join("scripts")).unwrap();
    let toml = format!(
        "id = \"{id}\"\nname = \"{id}\"\nversion = \"0.1.0\"\nauthor = \"gtmod tests\"\ngame = \"UCES01245@2.00\"\napi = \"^1\"\n{manifest_extra}"
    );
    fs::write(root.join("mod.toml"), toml).unwrap();
    for (rel, content) in scripts {
        let path = root.join(rel);
        if let Some(parent) = path.parent() {
            fs::create_dir_all(parent).unwrap();
        }
        fs::write(path, content).unwrap();
    }
}

const DATA_SCRIPT: &str = r#"import { specdbUpsert, specdbDelete, xmlListUpsert, xmlListDelete, textKeySet } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const a = specdbUpsert("car_data", "car_compact", { "name": "Compact", "power": 120 });
  if (!a.ok) {
    return a;
  }
  const b = specdbDelete("car_data", "car_old");
  if (!b.ok) {
    return b;
  }
  const c = xmlListUpsert("carlist", "car_compact", { "name": "Compact", "maker": "generic" });
  if (!c.ok) {
    return c;
  }
  const d = xmlListDelete("carlist", "car_old");
  if (!d.ok) {
    return d;
  }
  const e = textKeySet("ui_strings", "menu.fixture_car", "Fixture Compact");
  if (!e.ok) {
    return e;
  }
  return { ok: true, value: null };
}
"#;

#[test]
fn new_ok_then_build_and_check() {
    let tmp = TempDir::new("new");
    let (code, out) = run(
        &tmp.path,
        &["new", "hello-mod", "--id", "hello-mod", "--name", "Hello Mod", "--author", "GT Beyond tests", "--json"],
    );
    assert_eq!(code, 0);
    assert_snapshot("new_ok", &out);
    assert!(tmp.path.join("hello-mod/mod.toml").is_file());
    assert!(tmp.path.join("hello-mod/scripts/main.ts").is_file());

    let (code, out) = run(&tmp.path, &["build", "hello-mod", "--json"]);
    assert_eq!(code, 0);
    assert_snapshot("build_hello", &out);

    let (code, out) = run(&tmp.path, &["check", "hello-mod", "--json"]);
    assert_eq!(code, 0);
    assert_snapshot("check_hello", &out);
}

#[test]
fn new_usage_and_exists() {
    let tmp = TempDir::new("new-errors");
    let (code, out) = run(&tmp.path, &["new", "no-id", "--json"]);
    assert_eq!(code, 2);
    assert_snapshot("new_usage_missing_id", &out);

    fs::create_dir_all(tmp.path.join("taken")).unwrap();
    fs::write(tmp.path.join("taken/file.txt"), "x").unwrap();
    let (code, out) = run(&tmp.path, &["new", "taken", "--id", "taken", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("new_exists", &out);
}

#[test]
fn build_and_check_data_entry() {
    let tmp = TempDir::new("data");
    write_mod(
        &tmp.path.join("data-mod"),
        "data-mod",
        "data_entry = \"scripts/data.ts\"\n",
        &[("scripts/data.ts", DATA_SCRIPT)],
    );
    let (code, out) = run(&tmp.path, &["build", "data-mod", "--json"]);
    assert_eq!(code, 0);
    assert_snapshot("build_data", &out);
    let patch_file = tmp.path.join("data-mod/build/patches/patches.json");
    assert!(patch_file.is_file());
    assert_snapshot("patches_data", &fs::read_to_string(&patch_file).unwrap());

    let (code, out) = run(&tmp.path, &["check", "data-mod", "--json"]);
    assert_eq!(code, 0);
    assert_snapshot("check_data", &out);

    // Check without a prior build runs the data entry in the sandbox.
    fs::remove_dir_all(tmp.path.join("data-mod/build")).unwrap();
    let (code, out) = run(&tmp.path, &["check", "data-mod", "--json"]);
    assert_eq!(code, 0);
    assert_snapshot("check_data_unbuilt", &out);
}

#[test]
fn svg_pictures_are_drawn_by_the_build_and_checked() {
    const DRAWING: &str = "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 80 68'><rect width='40' height='68' fill='red'/></svg>";
    let tmp = TempDir::new("pictures");
    let (code, _) = run(&tmp.path, &["new", "art", "--id", "art", "--name", "Art", "--author", "tests", "--json"]);
    assert_eq!(code, 0);
    let pictures = tmp.path.join("art/pictures");
    fs::create_dir_all(&pictures).unwrap();
    fs::write(pictures.join("logo.svg"), DRAWING).unwrap();
    let (code, out) = run(&tmp.path, &["check", "art", "--json"]);
    assert!(code == 1 && out.contains("run `gtmod build`"), "{out}");

    let (code, out) = run(&tmp.path, &["build", "art", "--json"]);
    assert_eq!(code, 0, "{out}");
    let png = fs::read(pictures.join("logo.png")).unwrap();
    let (code, out) = run(&tmp.path, &["build", "art", "--json"]);
    assert_eq!(code, 0, "its own PNG is written again: {out}");
    assert_eq!(fs::read(pictures.join("logo.png")).unwrap(), png);
    assert_eq!(run(&tmp.path, &["check", "art", "--json"]).0, 0);

    // A PNG the author made himself stays, and what the drawing links to is not opened.
    let trophy = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../mods/samples/trophy-room/icon.png");
    fs::copy(&trophy, pictures.join("logo.png")).unwrap();
    let (code, out) = run(&tmp.path, &["build", "art", "--json"]);
    assert!(code == 1 && out.contains("E_PICTURE") && out.contains("rename one"), "{out}");
    assert_eq!(fs::read(pictures.join("logo.png")).unwrap(), fs::read(&trophy).unwrap());
    fs::remove_file(pictures.join("logo.png")).unwrap();
    let linked = format!("<svg xmlns='http://www.w3.org/2000/svg' xmlns:xlink='http://www.w3.org/1999/xlink' viewBox='0 0 8 8'><image width='8' height='8' xlink:href='{}'/></svg>", trophy.display());
    fs::write(pictures.join("logo.svg"), linked).unwrap();
    let (code, out) = run(&tmp.path, &["build", "art", "--json"]);
    assert!(code == 1 && out.contains("draws nothing"), "{out}");
}

#[test]
fn a_damaged_car_model_is_named_by_the_check() {
    let tmp = TempDir::new("cars");
    assert_eq!(run(&tmp.path, &["new", "cars", "--id", "cars", "--name", "Cars", "--author", "tests", "--json"]).0, 0);
    let manifest = tmp.path.join("cars/mod.toml");
    let text = fs::read_to_string(&manifest).unwrap();
    fs::write(&manifest, format!("source = \"our own test car\"\n{text}")).unwrap();
    let models = tmp.path.join("cars/cars");
    fs::create_dir_all(&models).unwrap();
    let good = fs::read(Path::new(env!("CARGO_MANIFEST_DIR")).join("../../runtime/mod/tests/data/box.gtcar")).unwrap();
    let paint = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../runtime/mod/tests/data/box.1.gtpaint");
    fs::write(models.join("box.gtcar"), &good).unwrap();
    fs::copy(&paint, models.join("box.1.gtpaint")).unwrap();
    assert_eq!(run(&tmp.path, &["build", "cars", "--json"]).0, 0);
    let (code, out) = run(&tmp.path, &["check", "cars", "--json"]);
    assert!(code == 0 && !out.contains("warnings"), "{out}");
    fs::copy(&paint, models.join("box.5.gtpaint")).unwrap();
    let (code, out) = run(&tmp.path, &["check", "cars", "--json"]);
    assert!(code == 0 && out.contains("warnings") && out.contains("cars/box.5.gtpaint"), "{out}");
    fs::remove_file(models.join("box.1.gtpaint")).unwrap();
    let (code, out) = run(&tmp.path, &["check", "cars", "--json"]);
    assert!(code == 1 && out.contains("cars/box.1.gtpaint is missing"), "{out}");
    fs::write(models.join("box.gtcar"), &good[..good.len() / 2]).unwrap();
    let (code, out) = run(&tmp.path, &["check", "cars", "--json"]);
    assert!(code == 1 && out.contains("cars/box.gtcar") && out.contains("cut short"), "{out}");
}

#[test]
fn the_colours_of_a_new_car_are_checked_and_their_pictures_must_be_there() {
    let tmp = TempDir::new("colours");
    let script = |colours: &str| {
        format!(
            "import {{ addCar }} from \"gtts:data\";\nexport function main() {{\n  return addCar(\"c\", \"r34_gtr_v_99\", {{ name: \"C\", colours: {colours} }});\n}}\n"
        )
    };
    let good = "[{ name: \"Sun\", colour: \"#ffcc00\", picture: \"cars/c.0.png\" }, { name: \"Sea\", colour: \"#0044AA\" }]";
    write_mod(&tmp.path.join("paint"), "paint", "data_entry = \"scripts/data.ts\"\n", &[("scripts/data.ts", &script(good))]);
    let (code, out) = run(&tmp.path, &["build", "paint", "--json"]);
    assert!(code == 1 && out.contains("E_PICTURE") && out.contains("cars/c.0.png"), "{out}");
    let (code, out) = run(&tmp.path, &["check", "paint", "--json"]);
    assert!(code == 1 && out.contains("cars/c.0.png"), "{out}");

    fs::create_dir_all(tmp.path.join("paint/cars")).unwrap();
    fs::copy(Path::new(env!("CARGO_MANIFEST_DIR")).join("../../mods/samples/trophy-room/pictures/trophy.png"), tmp.path.join("paint/cars/c.0.png")).unwrap();
    let (code, out) = run(&tmp.path, &["build", "paint", "--json"]);
    assert_eq!(code, 0, "{out}");
    let patches = fs::read_to_string(tmp.path.join("paint/build/patches/patches.json")).unwrap();
    assert!(patches.contains("\"colourName1\": \"Sea\"") && patches.contains("\"colourRgb0\": \"#ffcc00\""), "{patches}");
    assert_eq!(run(&tmp.path, &["check", "paint", "--json"]).0, 0);

    let many = format!("[{}]", vec!["{ name: \"a\", colour: \"#000000\" }"; 33].join(", "));
    for (bad, why) in [("[]", "1 to 32"), (many.as_str(), "1 to 32"), ("[{ name: \"a\", colour: \"red\" }]", "#rrggbb"),
        ("[{ colour: \"#000000\" }]", "'name' is missing"), ("[{ name: \"a\", colour: \"#000000\", picture: \"../x.png\" }]", ".png file")] {
        fs::write(tmp.path.join("paint/scripts/data.ts"), script(bad)).unwrap();
        let (code, out) = run(&tmp.path, &["build", "paint", "--json"]);
        assert!(code == 1 && out.contains(why), "{bad}: {out}");
    }
}

#[test]
fn texts_the_game_would_leave_out_are_named() {
    let tmp = TempDir::new("texts");
    assert_eq!(run(&tmp.path, &["new", "said", "--id", "said", "--name", "Said", "--author", "tests", "--json"]).0, 0);
    let texts = tmp.path.join("said/texts");
    fs::create_dir_all(&texts).unwrap();
    fs::write(texts.join("en.json"), r#"{"hello": "Hello {1}"}"#).unwrap();
    let (code, out) = run(&tmp.path, &["build", "said", "--json"]);
    assert_eq!(code, 0, "{out}");
    fs::write(texts.join("zh.json"), "{}").unwrap();
    fs::write(texts.join("fr.json"), r#"{"hello": 5}"#).unwrap();
    for command in ["build", "check"] {
        let (code, out) = run(&tmp.path, &[command, "said", "--json"]);
        assert!(code == 1 && out.contains("E_TEXTS") && out.contains("no language zh") && out.contains("must be a text"), "{out}");
    }
}

#[test]
fn build_data_entry_error_result() {
    let tmp = TempDir::new("data-error");
    write_mod(
        &tmp.path.join("bad-data"),
        "bad-data",
        "data_entry = \"scripts/data.ts\"\n",
        &[(
            "scripts/data.ts",
            r#"import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const bad = specdbUpsert("", "car_x", { "name": "Broken" });
  if (!bad.ok) {
    return bad;
  }
  return { ok: true, value: null };
}
"#,
        )],
    );
    let (code, out) = run(&tmp.path, &["build", "bad-data", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("build_data_error", &out);
    assert!(!tmp.path.join("bad-data/build/patches/patches.json").exists());
}

#[test]
fn a_data_script_without_the_library_is_told_the_line() {
    let tmp = TempDir::new("data-library");
    let script = |body: &str| {
        format!("import {{ specdbUpsert }} from \"gtts:data\";\nimport type {{ DataResult }} from \"gtts:data\";\nlet cars = 0;\nlet total = 0.5;\nexport function main(): DataResult<nil> {{\n{body}\n  return {{ ok: true, value: null }};\n}}\n")
    };
    let build = |id: &str, body: &str| {
        write_mod(&tmp.path.join(id), id, "data_entry = \"scripts/data.ts\"\n", &[("scripts/data.ts", &script(body))]);
        run(&tmp.path, &["build", id, "--json"])
    };
    // What it has.
    let list = "  const prices: [string, number][] = [[\"a\", 7], [\"b\", 2.5]];\n  for (const [car, price] of prices) {\n    cars++;\n    total += price;\n    specdbUpsert(\"T\", `${car}_${cars}`, { \"price\": price, \"total\": total, \"flags\": (cars | 4) ^ 1 });\n  }";
    let (code, out) = build("listed", list);
    let patches = fs::read_to_string(tmp.path.join("listed/build/patches/patches.json")).unwrap_or(out);
    assert!(code == 0 && patches.contains("a_1") && patches.contains("7.5") && patches.contains("10.0") && patches.contains("\"flags\": 7"), "{patches}");
    // What it has not.
    for (id, line) in [("entries", "  for (const [car, price] of Object.entries({ \"a\": 1 })) specdbUpsert(\"T\", car, { \"p\": price });"), ("floor", "  specdbUpsert(\"T\", \"a\", { \"p\": Math.floor(total) });")] {
        let (code, out) = build(id, line);
        assert!(code == 1 && out.contains("a data script runs when the mod is built") && out.contains("\"line\": 6"), "{out}");
    }
    // A fault while it runs.
    let (code, out) = build("fault", "  const l: (() => number)[] = [];\n  specdbUpsert(\"T\", \"a\", { \"p\": l[3]() });");
    assert!(code == 1 && out.contains("E_DATA_ENTRY_VM") && out.contains("\"line\": 7") && out.contains("scripts/data.ts"), "{out}");
}

#[test]
fn a_script_is_built_with_the_files_it_imports() {
    let tmp = TempDir::new("parts");
    let root = tmp.path.join("parts");
    let main = "import { log } from \"gtts:devtools\";\nimport { twice } from \"./lib/numbers\";\n\nexport function main(): void {\n  log(`${twice(4)}`);\n}\n";
    let numbers = "import { log } from \"gtts:devtools\";\n\nexport function twice(n: number): number {\n  log(\"twice\");\n  return n * 2;\n}\n";
    write_mod(&root, "parts", "", &[("scripts/main.ts", main), ("scripts/lib/numbers.ts", numbers), ("scripts/lib/left.ts", "export const left = 1;\n")]);
    let out = Command::new(env!("CARGO_BIN_EXE_gtmod")).current_dir(&tmp.path).args(["build", "parts", "--json"]).output().unwrap();
    let (stdout, stderr) = (String::from_utf8_lossy(&out.stdout), String::from_utf8_lossy(&out.stderr));
    assert!(out.status.success(), "{stdout}{stderr}");
    assert!(stderr.contains("scripts/lib/left.ts: warning") && !stderr.contains("numbers.ts"), "{stderr}");
    let built = fs::read(root.join("build/adc/scripts/main.adc")).unwrap();
    assert!(!root.join("build/adc/scripts/lib").exists());
    assert!(String::from_utf8_lossy(&built).contains("twice"));

    // What a server builds again from the package is the same, wherever it unpacks it.
    let (code, out) = run(&tmp.path, &["pack", "parts", "-o", "parts.gtmod"]);
    assert_eq!(code, 0, "{out}");
    let other = tmp.path.join("elsewhere/deep");
    fs::create_dir_all(other.parent().unwrap()).unwrap();
    gtcore::package::unpack_file(&tmp.path.join("parts.gtmod"), &other).unwrap();
    let again = gtmod::paths::compile_script(&other, "parts", "scripts/main.ts", &other.join("again.adc"), &[], false, None, None).unwrap();
    assert!(again == built);

    // A mistake is told in the file that has it, and nothing outside scripts/ is read.
    fs::write(root.join("scripts/lib/numbers.ts"), numbers.replace("n * 2", "\"n\"")).unwrap();
    let (code, out) = run(&tmp.path, &["build", "parts", "--json"]);
    assert!(code == 1 && out.contains("\"file\": \"scripts/lib/numbers.ts\"") && out.contains("\"line\": 5"), "{out}");
    fs::write(root.join("notes.ts"), numbers).unwrap();
    fs::write(root.join("scripts/main.ts"), main.replace("./lib/numbers", "../notes")).unwrap();
    let (code, out) = run(&tmp.path, &["build", "parts", "--json"]);
    assert!(code == 1 && out.contains("Cannot find module '../notes'") && out.contains("\"line\": 2"), "{out}");
}

#[test]
fn build_data_entry_sandbox_denied() {
    let tmp = TempDir::new("data-sandbox");
    write_mod(
        &tmp.path.join("live-data"),
        "live-data",
        "data_entry = \"scripts/data.ts\"\n",
        &[(
            "scripts/data.ts",
            r#"import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";

function handle(payload: EventPayload): EventsResult<nil> {
  return { ok: true, value: null };
}

export function main(): EventsResult<nil> {
  const registered = on("game_start", handle);
  if (!registered.ok) {
    return registered;
  }
  return { ok: true, value: null };
}
"#,
        )],
    );
    let (code, out) = run(&tmp.path, &["build", "live-data", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("build_sandbox_denied", &out);
}

#[test]
fn build_compile_error() {
    let tmp = TempDir::new("compile-error");
    write_mod(
        &tmp.path.join("bad-script"),
        "bad-script",
        "",
        &[("scripts/main.ts", "export function main(): void {\n  throw \"nope\";\n}\n")],
    );
    let (code, out) = run(&tmp.path, &["build", "bad-script", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("build_compile_error", &out);
}

#[test]
fn build_rejects_live_script_importing_data() {
    let tmp = TempDir::new("build-only");
    write_mod(
        &tmp.path.join("build-only"),
        "build-only",
        "",
        &[(
            "scripts/main.ts",
            r#"import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  return specdbUpsert("car_data", "car_x", { "name": "X" });
}
"#,
        )],
    );
    let (code, out) = run(&tmp.path, &["build", "build-only", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("build_build_only_import", &out);
}

const UNSAFE_SCRIPT: &str = r#"import { readText } from "gtts:unsafe/fs";
import type { UnsafeFsResult } from "gtts:unsafe/fs";

export function main(): UnsafeFsResult<string> {
  return readText("own.txt");
}
"#;

#[test]
#[ignore = "no module asks for a permission until gtts:unsafe comes back (plan Task 10)"]
fn check_permissions_and_unsafe() {
    let tmp = TempDir::new("permissions");
    // Missing permission -> exit 1.
    write_mod(
        &tmp.path.join("no-perm"),
        "no-perm",
        "",
        &[("scripts/main.ts", UNSAFE_SCRIPT)],
    );
    let (code, out) = run(&tmp.path, &["check", "no-perm", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("check_permission_missing", &out);

    // Permission declared but unsafe = false -> exit 1.
    write_mod(
        &tmp.path.join("not-unsafe"),
        "not-unsafe",
        "permissions = [\"fs\"]\n",
        &[("scripts/main.ts", UNSAFE_SCRIPT)],
    );
    let (code, out) = run(&tmp.path, &["check", "not-unsafe", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("check_unsafe_required", &out);

    // Both permission and unsafe = true -> exit 0.
    write_mod(
        &tmp.path.join("unsafe-ok"),
        "unsafe-ok",
        "unsafe = true\npermissions = [\"fs\"]\n",
        &[("scripts/main.ts", UNSAFE_SCRIPT)],
    );
    let (code, out) = run(&tmp.path, &["check", "unsafe-ok", "--json"]);
    assert_eq!(code, 0);
    assert_snapshot("check_permission_ok", &out);
}

const ROW_SCRIPT: &str = r#"import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const r = specdbUpsert("car_data", "car_row", { "name": "Row" });
  if (!r.ok) {
    return r;
  }
  return { ok: true, value: null };
}
"#;

#[test]
fn check_table_patch_conflicts() {
    let tmp = TempDir::new("conflicts");
    write_mod(
        &tmp.path.join("mod-a"),
        "mod-a",
        "data_entry = \"scripts/data.ts\"\n",
        &[("scripts/data.ts", ROW_SCRIPT)],
    );
    write_mod(
        &tmp.path.join("mod-b"),
        "mod-b",
        "data_entry = \"scripts/data.ts\"\n",
        &[("scripts/data.ts", ROW_SCRIPT)],
    );
    let (code, out) = run(&tmp.path, &["check", "mod-a", "mod-b", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("check_conflict", &out);

    // Workspace directory expansion finds the two mods and reports the same conflict.
    let (code, out) = run(&tmp.path, &["check", ".", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("check_workspace_conflict", &out);

    // Disjoint records across two mods pass.
    write_mod(
        &tmp.path.join("mod-c"),
        "mod-c",
        "data_entry = \"scripts/data.ts\"\n",
        &[(
            "scripts/data.ts",
            &ROW_SCRIPT.replace("car_row", "car_other"),
        )],
    );
    let (code, out) = run(&tmp.path, &["check", "mod-a", "mod-c", "--json"]);
    assert_eq!(code, 0);
    assert_snapshot("check_disjoint", &out);
}

#[test]
fn check_manifest_api_and_dep_errors() {
    let tmp = TempDir::new("manifest-errors");
    write_mod(
        &tmp.path.join("bad-api"),
        "bad-api",
        "api = \"^2\"\n".replace("api = \"^2\"\n", "").as_str(),
        &[],
    );
    // Rewrite mod.toml with a bad api requirement.
    let text = fs::read_to_string(tmp.path.join("bad-api/mod.toml")).unwrap();
    fs::write(
        tmp.path.join("bad-api/mod.toml"),
        text.replace("api = \"^1\"", "api = \"^2\""),
    )
    .unwrap();
    let (code, out) = run(&tmp.path, &["check", "bad-api", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("check_bad_api", &out);

    write_mod(
        &tmp.path.join("missing-dep"),
        "missing-dep",
        "depends = [\"ghost\"]\n",
        &[],
    );
    let (code, out) = run(&tmp.path, &["check", "missing-dep", "--json"]);
    assert_eq!(code, 1);
    assert_snapshot("check_missing_dep", &out);

    let (code, out) = run(&tmp.path, &["check", "--json"]);
    assert_eq!(code, 2);
    assert_snapshot("check_usage", &out);
}

#[test]
fn check_declared_patch_files_and_whole_file_conflict() {
    let tmp = TempDir::new("table-patches");
    // Two mods with disjoint declared patches/*.json records pass.
    for (id, row) in [("patch-a", "1"), ("patch-b", "2")] {
        let root = tmp.path.join(id);
        write_mod(&root, id, "", &[]);
        fs::create_dir_all(root.join("patches")).unwrap();
        fs::write(
            root.join("patches/specdb.json"),
            format!(
                r#"{{"format":"gt.specdb.row.v1","table":"TEST","ops":[{{"op":"upsert","row":{row},"fields":{{"power":1}}}}]}}"#
            ),
        )
        .unwrap();
    }
    let (code, out) = run(&tmp.path, &["check", "patch-a", "patch-b", "--json"]);
    assert_eq!(code, 0, "{out}");
    assert!(out.contains("\"count\": 2"), "{out}");
    assert!(out.contains("\"conflicts\": []"), "{out}");

    // Whole-file table override in one mod conflicts with another mod's record patch.
    let whole = tmp.path.join("whole-mod");
    write_mod(&whole, "whole-mod", "", &[]);
    fs::create_dir_all(whole.join("GT.VOL/specdb/GT_PSP_JP2817")).unwrap();
    fs::write(whole.join("GT.VOL/specdb/GT_PSP_JP2817/TEST.dbt"), b"dummy").unwrap();
    let (code, out) = run(&tmp.path, &["check", "whole-mod", "patch-a", "--json"]);
    assert_eq!(code, 1, "{out}");
    assert!(out.contains("\"code\": \"E_PATCH_CONFLICT\""), "{out}");
    assert!(out.contains("vfs:specdb/GT_PSP_JP2817/TEST.dbt"), "{out}");
    assert!(out.contains("\"otherMod\": \"patch-a\""), "{out}");
}

/// The game enters no linked folder, and two that lead upwards would never end.
#[cfg(unix)]
#[test]
fn check_enters_no_linked_folder() {
    let tmp = TempDir::new("linked-folder");
    let (link, rows) = (tmp.path.join("link"), tmp.path.join("rows"));
    write_mod(&link, "link", "", &[]);
    write_mod(&rows, "rows", "", &[]);
    fs::create_dir_all(rows.join("patches")).unwrap();
    let patch = r#"{"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":1,"fields":{"power":1}}]}"#;
    fs::write(rows.join("patches/specdb.json"), patch).unwrap();
    fs::create_dir_all(tmp.path.join("tables/GT_PSP_JP2817")).unwrap();
    fs::write(tmp.path.join("tables/GT_PSP_JP2817/TEST.dbt"), b"dummy").unwrap();
    fs::create_dir_all(link.join("GT.VOL")).unwrap();
    std::os::unix::fs::symlink(tmp.path.join("tables"), link.join("GT.VOL/specdb")).unwrap();
    // The link itself is refused; the table it leads to is not the mod's, so nothing clashes.
    let (code, out) = run(&tmp.path, &["check", "link", "rows", "--json"]);
    assert!(code == 1 && out.contains("symlinks are forbidden"), "{out}");
    assert!(!out.contains("E_PATCH_CONFLICT"), "{out}");
}

#[test]
fn check_budget_over_and_under() {
    let root = Path::new(env!("CARGO_MANIFEST_DIR"));
    let (code, out) = run(root, &["check", "tests/fixtures/budget/over", "--json", "--budget-us", "10"]);
    assert_eq!(code, 1, "{out}");
    assert_snapshot("budget_over", &out);
    assert!(out.contains("\"mod\": \"budget-over\""), "{out}");
    assert!(out.contains("\"handler\": \"frame\""), "{out}");
    assert!(out.contains("\"code\": \"E_BUDGET_OVER\""), "{out}");
    assert!(out.contains("\"overBudget\": true"), "{out}");
    assert!(out.contains("\"nativeBodyIncluded\": false"), "{out}");
    // Deterministic counters: two runs report identical JSON.
    let (code2, again) = run(root, &["check", "tests/fixtures/budget/over", "--json", "--budget-us", "10"]);
    assert_eq!(code2, 1);
    assert_eq!(out, again);

    let (code, out) = run(root, &["check", "tests/fixtures/budget/under", "--json", "--budget-us", "100000"]);
    assert_eq!(code, 0, "{out}");
    assert_snapshot("budget_under", &out);
    assert!(out.contains("\"overBudget\": false"), "{out}");
    assert!(out.contains("\"budget\": true"), "{out}");
}

#[test]
fn check_rejects_internal_intrinsics_and_raw_unsafe_natives() {
    let tmp = TempDir::new("security");
    write_mod(
        &tmp.path.join("intrinsic"),
        "intrinsic",
        "",
        &[("scripts/main.ts", "export function main(): void { __var(\"x\"); }\n")],
    );
    let (code, out) = run(&tmp.path, &["check", "intrinsic", "--json"]);
    assert_eq!(code, 1, "{out}");
    assert!(out.contains("\"code\": \"E_INTERNAL_INTRINSIC\""), "{out}");

    let raw_script = "export function nativeName(): string { return \"gtts_unsafe_fs_readText\"; }\n";
    write_mod(
        &tmp.path.join("raw-unsafe"),
        "raw-unsafe",
        "",
        &[("scripts/main.ts", raw_script)],
    );
    let (code, out) = run(&tmp.path, &["check", "raw-unsafe", "--json"]);
    assert_eq!(code, 1, "{out}");
    assert!(out.contains("\"code\": \"E_UNSAFE_REQUIRED\""), "{out}");
    assert!(out.contains("\"code\": \"E_MISSING_PERMISSION\""), "{out}");

    write_mod(
        &tmp.path.join("raw-unsafe-ok"),
        "raw-unsafe-ok",
        "unsafe = true\npermissions = [\"fs\"]\n",
        &[("scripts/main.ts", raw_script)],
    );
    let (code, out) = run(&tmp.path, &["check", "raw-unsafe-ok", "--json"]);
    assert_eq!(code, 0, "{out}");
    assert!(out.contains("\"ok\": true"), "{out}");
}

#[test]
fn check_says_that_raw_hooks_do_nothing() {
    let tmp = TempDir::new("raw-hooks");
    let scripts = [("scripts/main.ts", "export function main(): void {}\n"), ("scripts/tyres.ts", "export function curve(): void {}\n")];
    let hook = "unsafe = true\n[[raw_hooks]]\nfunction = \"FUN_001427ac\"\nmode = \"replace\"\nscript = \"scripts/tyres.ts\"\nexport = \"curve\"\n";
    write_mod(&tmp.path.join("hooked"), "hooked", hook, &scripts);
    write_mod(&tmp.path.join("plain"), "plain", "", &scripts);
    let (code, out) = run(&tmp.path, &["check", "hooked", "--json"]);
    assert_eq!(code, 0, "{out}");
    assert!(out.contains("W_RAW_HOOKS") && out.contains("setTyreForces"), "{out}");
    let (_, out) = run(&tmp.path, &["check", "plain", "--json"]);
    assert!(!out.contains("W_RAW_HOOKS"), "{out}");
}

#[test]
fn pack_unpack_roundtrip_cli() {
    let tmp = TempDir::new("pack");
    let src = tmp.path.join("pkg-mod");
    write_mod(
        &src,
        "pkg-mod",
        "",
        &[("scripts/main.ts", "export function main(): void {}\n")],
    );
    fs::write(src.join("asset.txt"), "asset payload").unwrap();
    let (code, out) = run(&tmp.path, &["build", "pkg-mod", "--json"]);
    assert_eq!(code, 0, "build failed: {out}");
    let pkg1 = tmp.path.join("out1.gtmod");
    let pkg2 = tmp.path.join("out2.gtmod");
    let (code, out1) = run(
        &tmp.path,
        &["pack", "pkg-mod", "-o", pkg1.to_str().unwrap(), "--json"],
    );
    assert_eq!(code, 0, "pack failed: {out1}");
    let v1: serde_json::Value = serde_json::from_str(&out1).unwrap();
    assert_eq!(v1["command"], "pack");
    assert_eq!(v1["ok"], true);
    let hash1 = v1["package"]["hash"].as_str().unwrap().to_string();
    let (code, out2) = run(
        &tmp.path,
        &["pack", "pkg-mod", "-o", pkg2.to_str().unwrap(), "--json"],
    );
    assert_eq!(code, 0, "pack2 failed: {out2}");
    let v2: serde_json::Value = serde_json::from_str(&out2).unwrap();
    assert_eq!(hash1, v2["package"]["hash"].as_str().unwrap());
    assert_eq!(fs::read(&pkg1).unwrap(), fs::read(&pkg2).unwrap());

    let installed = tmp.path.join("installed");
    let (code, out) = run(
        &tmp.path,
        &["unpack", pkg1.to_str().unwrap(), "-d", installed.to_str().unwrap(), "--json"],
    );
    assert_eq!(code, 0, "unpack failed: {out}");
    let vu: serde_json::Value = serde_json::from_str(&out).unwrap();
    assert_eq!(vu["command"], "unpack");
    assert_eq!(vu["ok"], true);
    assert!(installed.join("mod.toml").is_file());
    assert!(installed.join("scripts/main.ts").is_file());
    assert!(installed.join("build/adc/scripts/main.adc").is_file());
    assert_eq!(fs::read_to_string(installed.join("asset.txt")).unwrap(), "asset payload");
    let (code, out) = run(&tmp.path, &["check", installed.to_str().unwrap(), "--json"]);
    assert_eq!(code, 0, "installed check failed: {out}");

    // Malicious archive rejection via CLI carries a stable code and writes nothing.
    let bad = tmp.path.join("bad.gtmod");
    {
        use std::io::{Cursor, Write};
        use zip::write::SimpleFileOptions;
        let mut w = zip::ZipWriter::new(Cursor::new(Vec::new()));
        w.start_file("../evil.txt", SimpleFileOptions::default()).unwrap();
        w.write_all(b"x").unwrap();
        fs::write(&bad, w.finish().unwrap().into_inner()).unwrap();
    }
    let bad_out = tmp.path.join("bad-out");
    let (code, out) = run(
        &tmp.path,
        &["unpack", bad.to_str().unwrap(), "-d", bad_out.to_str().unwrap(), "--json"],
    );
    assert_eq!(code, 1);
    let vb: serde_json::Value = serde_json::from_str(&out).unwrap();
    assert_eq!(vb["ok"], false);
    assert_eq!(vb["diagnostics"][0]["code"], "E_PACKAGE_PATH");
    assert!(!bad_out.exists());
}

#[test]
fn review_refuses_to_run_beside_the_owners_token() {
    let out = Command::new(env!("CARGO_BIN_EXE_gtmod"))
        .args(["admin", "review", "--server", "http://127.0.0.1:1"])
        .env("GT_OWNER_TOKEN", "owner-session")
        .env("GT_REVIEWER_TOKEN", "reviewer")
        .output()
        .expect("run gtmod");
    assert_eq!(out.status.code(), Some(1));
    assert!(String::from_utf8_lossy(&out.stdout).contains("unset GT_OWNER_TOKEN"));
}

/// `check` says what the Workshop's server would, before the author sends anything.
#[test]
fn check_says_what_the_server_would_refuse() {
    let tmp = TempDir::new("workshop");
    let dir = tmp.path.join("m");
    write_mod(&dir, "m", "", &[("scripts/main.ts", "export function main(): void {}\n")]);
    let checked = || run(&tmp.path, &["check", "m", "--json"]);
    assert_eq!(checked().0, 0);
    fs::write(dir.join("setup.bat"), "@echo off").unwrap();
    let (code, out) = checked();
    assert!(code == 1 && out.contains("E_SCAN_EXECUTABLE") && out.contains("\"workshop\": false"), "{out}");
    fs::remove_file(dir.join("setup.bat")).unwrap();
    assert_eq!(run(&tmp.path, &["build", "m", "--json"]).0, 0);
    assert_eq!(checked().0, 0);
    // Changed after the build: the game would run the old one.
    fs::write(dir.join("scripts/main.ts"), "export function main(): string { return \"new\"; }\n").unwrap();
    let (code, out) = checked();
    assert!(code == 1 && out.contains("gtmod build"), "{out}");
}

#[test]
fn a_cars_engine_is_checked_with_its_recordings() {
    let tmp = TempDir::new("engine");
    let dir = tmp.path.join("v8");
    let script = |change: &str| {
        format!(
            r#"import {{ setCarModel }} from "gtts:data";
import type {{ DataResult }} from "gtts:data";

export function main(): DataResult<nil> {{
  return setCarModel("s2000_99", {{ engine: {change} }});
}}
"#
        )
    };
    let own = r#"{ on: [{ rpm: 1000, file: "sounds/engine/v8/on_1000.wav" }], gears: { 2: { on: [{ rpm: 900, file: "sounds/engine/v8/on_1000.wav" }] } } }"#;
    write_mod(&dir, "v8", "data_entry = \"scripts/data.ts\"\n", &[("scripts/data.ts", &script(own))]);
    let build = || run(&tmp.path, &["build", "v8", "--json"]);

    let (code, out) = build();
    assert_eq!(code, 1);
    assert!(out.contains("the engine of s2000_99: on[0].file: the mod has no file sounds/engine/v8/on_1000.wav"), "{out}");

    let mut wave = b"RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x44\xac\0\0\x88\x58\x01\0\x02\0\x10\0data".to_vec();
    wave.extend(88200u32.to_le_bytes());
    wave.resize(wave.len() + 88200, 0);
    fs::create_dir_all(dir.join("sounds/engine/v8")).unwrap();
    fs::write(dir.join("sounds/engine/v8/on_1000.wav"), &wave).unwrap();
    let (code, out) = build();
    assert_eq!(code, 0, "{out}");
    let patches = fs::read_to_string(dir.join("build/patches/patches.json")).unwrap();
    let patches: serde_json::Value = serde_json::from_str(&patches).unwrap();
    let engine = patches["patches"][0]["ops"][0]["fields"]["engine"].as_str().unwrap();
    let engine: serde_json::Value = serde_json::from_str(engine).unwrap();
    assert_eq!((engine["on"][0]["rpm"].as_i64(), engine["gears"]["2"]["on"][0]["rpm"].as_i64()), (Some(1000), Some(900)));

    fs::write(dir.join("scripts/data.ts"), script(r#"{ like: "viper_gts_99", pitch: 40 }"#)).unwrap();
    let (code, out) = build();
    assert_eq!(code, 1);
    assert!(out.contains("engine: pitch must be a number from 0.25 to 4"), "{out}");
}

#[test]
fn a_cars_model_is_checked_with_its_paint_designs() {
    let tmp = TempDir::new("model");
    let dir = tmp.path.join("box");
    let script = |change: &str| {
        format!(
            r#"import {{ addCar }} from "gtts:data";
import type {{ DataResult }} from "gtts:data";

export function main(): DataResult<nil> {{
  return addCar("box", "s2000_99", {{ name: "Box", model: {change} }});
}}
"#
        )
    };
    write_mod(&dir, "box", "data_entry = \"scripts/data.ts\"\n", &[("scripts/data.ts", &script("\"cars/box.gtcar\""))]);
    let build = || run(&tmp.path, &["build", "box", "--json"]);
    let refused = |why: &str| {
        let (code, out) = build();
        assert!(code == 1 && out.contains(why), "{why}: {out}");
    };
    refused("the mod has no such file");

    let files = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("../../runtime/mod/tests/data");
    fs::create_dir_all(dir.join("cars")).unwrap();
    fs::copy(files.join("box.gtcar"), dir.join("cars/box.gtcar")).unwrap();
    refused("the mod has no file cars/box.1.gtpaint");
    fs::copy(files.join("box.gtcar"), dir.join("cars/box.1.gtpaint")).unwrap();
    refused("cars/box.1.gtpaint: ");
    fs::copy(files.join("box.1.gtpaint"), dir.join("cars/box.1.gtpaint")).unwrap();
    let (code, out) = build();
    assert_eq!(code, 0, "{out}");
    let patches = fs::read_to_string(dir.join("build/patches/patches.json")).unwrap();
    let patches: serde_json::Value = serde_json::from_str(&patches).unwrap();
    assert_eq!(patches["patches"][0]["ops"][0]["fields"]["model"], "cars/box.gtcar");

    // One that an older game refuses: the player has to be told that he needs a newer one.
    let mut newer = gtcar::read(&fs::read(files.join("box.gtcar")).unwrap()).unwrap();
    newer.materials.iter_mut().find(|m| m.kind == gtcar::MaterialKind::Paint).unwrap().cut_out = true;
    fs::write(dir.join("cars/box.race.gtcar"), gtcar::write(&newer).unwrap()).unwrap();
    fs::copy(files.join("box.1.gtpaint"), dir.join("cars/box.race.1.gtpaint")).unwrap();
    refused("mod.toml needs api = \\\"^1.6\\\"");
    let (code, out) = run(&tmp.path, &["check", "box", "--json"]);
    assert!(code == 1 && out.contains("mod.toml needs api"), "{out}");
    let toml = fs::read_to_string(dir.join("mod.toml")).unwrap();
    fs::write(dir.join("mod.toml"), toml.replace("^1", "^1.6")).unwrap();
    let (code, out) = build();
    assert_eq!(code, 0, "{out}");

    let mut damaged = fs::read(files.join("box.gtcar")).unwrap();
    damaged.truncate(1000);
    fs::write(dir.join("cars/box.race.gtcar"), &damaged).unwrap();
    refused("cars/box.race.gtcar");
    fs::remove_file(dir.join("cars/box.race.gtcar")).unwrap();
    fs::write(dir.join("cars/box.gtcar"), damaged).unwrap();
    refused("cars/box.gtcar");
    fs::write(dir.join("scripts/data.ts"), script("\"../box.gtcar\"")).unwrap();
    refused("model must be a .gtcar file in the folder cars of the mod");
}

#[test]
fn a_livery_becomes_a_car_the_launcher_paints() {
    let tmp = TempDir::new("livery");
    let dir = tmp.path.join("night");
    write_mod(&dir, "night", "", &[]);
    let newer = || {
        let manifest = fs::read_to_string(dir.join("mod.toml")).unwrap().replace("^1", "^1.6");
        fs::write(dir.join("mod.toml"), manifest).unwrap();
    };
    newer();
    fs::create_dir_all(dir.join("liveries")).unwrap();
    let livery = |base: &str| {
        let text = format!(
            "schema = \"gt.livery.v1\"\nname = \"Night run\"\ncar = \"integra_r_98\"\nbase = \"{base}\"\ncar_sha256 = \"{}\"\n",
            "0".repeat(64)
        );
        fs::write(dir.join("liveries/run.toml"), text).unwrap();
    };
    livery("#1c4fa0");
    let (code, out) = run(&tmp.path, &["check", "night", "--json"]);
    assert_eq!(code, 0, "before it is built: {out}");
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert_eq!(code, 0, "{out}");
    let patches = fs::read_to_string(dir.join("build/patches/patches.json")).unwrap();
    let patches: serde_json::Value = serde_json::from_str(&patches).unwrap();
    let car = &patches["patches"][0]["ops"][0];
    assert_eq!((patches["patches"][0]["table"].as_str(), car["row"].as_str()), (Some("car"), Some(&*gtcore::livery::car_id("night", "run", "integra_r_98"))));
    let expected = serde_json::json!({
        "like": "integra_r_98", "name": "Night run", "model": "made:run",
        "colourName0": "Night run", "colourRgb0": "#1c4fa0", "colourPicture0": "made:run",
    });
    assert_eq!(car["fields"], expected);
    let (code, out) = run(&tmp.path, &["check", "night", "--json"]);
    assert_eq!(code, 0, "{out}");

    // Beside the cars of a data script, and never two of one mod's groups lost.
    let script = "import { addCar } from \"gtts:data\";\nimport type { DataResult } from \"gtts:data\";\n\nexport function main(): DataResult<nil> {\n  return addCar(\"fox\", \"s2000_99\", { name: \"Fox\" });\n}\n";
    write_mod(&dir, "night", "data_entry = \"scripts/data.ts\"\n", &[("scripts/data.ts", script)]);
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert!(code == 1 && out.contains("^1.6"), "{out}");
    newer();
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert_eq!(code, 0, "{out}");
    let patches = fs::read_to_string(dir.join("build/patches/patches.json")).unwrap();
    assert!(patches.contains("\"fox\"") && patches.contains("made:run"), "{patches}");

    // One that is newer than the build is checked too, and does not wait for the next.
    let another = dir.join("liveries/another.toml");
    for (from, good) in [("Night run", true), ("schema", false)] {
        fs::write(&another, fs::read_to_string(dir.join("liveries/run.toml")).unwrap().replace(from, "Other")).unwrap();
        let (code, out) = run(&tmp.path, &["check", "night", "--json"]);
        assert_eq!((code == 0, out.contains("liveries/another.toml")), (good, !good), "{out}");
    }
    fs::remove_file(another).unwrap();
    // Nor does one that is gone.
    let run_toml = fs::read(dir.join("liveries/run.toml")).unwrap();
    fs::remove_file(dir.join("liveries/run.toml")).unwrap();
    let (code, out) = run(&tmp.path, &["check", "night", "--json"]);
    assert_eq!(code, 0, "{out}");
    fs::write(dir.join("liveries/run.toml"), run_toml).unwrap();

    // What was built is what is packed.
    livery("#ffffff");
    let (code, out) = run(&tmp.path, &["pack", "night", "--json"]);
    assert!(code != 0 && out.contains("liveries/run.toml was changed"), "{out}");
    livery("blue");
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert!(code == 1 && out.contains("liveries/run.toml: base"), "{out}");
    let modded = fs::read_to_string(dir.join("liveries/run.toml")).unwrap().replace("blue", "#ffffff").replace("integra_r_98", "fox-pack:fox");
    fs::write(dir.join("liveries/run.toml"), modded).unwrap();
    let manifest = fs::read_to_string(dir.join("mod.toml")).unwrap().replace("^1.6", "^1.7");
    fs::write(dir.join("mod.toml"), &manifest).unwrap();
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert!(code == 1 && out.contains("fox-pack") && out.contains("depends"), "{out}");
    // With the other mod in depends it is a car like that one's; a data script may say the same.
    let kit = script.replace("s2000_99", "fox-pack:fox");
    fs::write(dir.join("scripts/data.ts"), &kit).unwrap();
    fs::write(dir.join("mod.toml"), format!("depends = [\"fox-pack\"]\n{manifest}")).unwrap();
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert_eq!(code, 0, "{out}");
    let patches = fs::read_to_string(dir.join("build/patches/patches.json")).unwrap();
    assert_eq!(patches.matches("\"like\": \"fox-pack:fox\"").count(), 2, "{patches}");
    fs::remove_dir_all(dir.join("liveries")).unwrap();
    fs::write(dir.join("mod.toml"), &manifest).unwrap();
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert!(code == 1 && out.contains("depends"), "{out}");
    fs::write(dir.join("scripts/data.ts"), kit.replace("fox-pack:fox", "Fox Pack:fox")).unwrap();
    let (code, out) = run(&tmp.path, &["build", "night", "--json"]);
    assert!(code == 1 && out.contains("like must be"), "{out}");
}
