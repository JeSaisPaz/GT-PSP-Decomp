//! Writes runtime/mod/tests/data/ring.gttrack, the track the game's reader is tested with.
#[path = "../tests/common/mod.rs"]
mod common;

fn main() {
    let dir = std::env::temp_dir().join(format!("gttrack-ring-{}", std::process::id()));
    std::fs::create_dir_all(&dir).unwrap();
    let to = concat!(
        env!("CARGO_MANIFEST_DIR"),
        "/../../runtime/mod/tests/data/ring.gttrack"
    );
    std::fs::write(to, common::written(&common::ring(&dir))).unwrap();
    std::fs::remove_dir_all(dir).unwrap();
    println!("wrote {to}");
}
