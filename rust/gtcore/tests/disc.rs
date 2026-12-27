mod common {
    pub mod iso;
}

use std::fs;
use std::path::PathBuf;
use std::sync::LazyLock;
use std::sync::atomic::AtomicBool;

use common::iso;
use gtcore::disc::{Content, DiscCheck, DiscFile, DiscInfo, check_disc};
use gtcore::job::E_CANCELLED;
use gtcore::sha256_hex;

const EBOOT: &str = "PSP_GAME/SYSDIR/EBOOT.BIN";

/// A disc with the given identity, and the file list the right disc is checked against.
struct Disc {
    files: Vec<(&'static str, Vec<u8>)>,
}

impl Disc {
    fn new(id: &str, version: &str) -> Self {
        let sfo = iso::param_sfo(&[("DISC_ID", id), ("DISC_VERSION", version), ("TITLE", "Gran Turismo")]);
        let eboot: Vec<u8> = (0..5000u32).map(|i| (i * 7) as u8).collect();
        let vol: Vec<u8> = (0..3_000_000u32).map(|i| (i % 251) as u8).collect();
        Self {
            files: vec![("PSP_GAME/PARAM.SFO", sfo), (EBOOT, eboot), ("PSP_GAME/USRDIR/GT.VOL", vol)],
        }
    }

    fn image(&self) -> Vec<u8> {
        let files: Vec<(&str, &[u8])> = self.files.iter().map(|(p, d)| (*p, d.as_slice())).collect();
        iso::image(&files)
    }
}

/// What the right disc is checked against (a `DiscFile` borrows its strings for `'static`).
fn expected() -> Vec<DiscFile> {
    static RIGHT: LazyLock<Vec<(&'static str, u64, String)>> = LazyLock::new(|| {
        Disc::new("UCES01245", "2.00")
            .files
            .iter()
            .map(|(path, data)| (path.strip_prefix("PSP_GAME/").unwrap(), data.len() as u64, sha256_hex(data)))
            .collect()
    });
    RIGHT.iter().map(|(path, size, sha256)| DiscFile {
        path,
        size: *size,
        content: if *path == "PARAM.SFO" { Content::Any } else { Content::Exact(sha256) },
    }).collect()
}

struct Temp(PathBuf);

impl Temp {
    fn with(name: &str, bytes: &[u8]) -> (Self, PathBuf) {
        let dir = std::env::temp_dir().join(format!("gt-beyond-disc-{}-{name}", std::process::id()));
        let _ = fs::remove_dir_all(&dir);
        fs::create_dir_all(&dir).unwrap();
        let iso = dir.join("game.iso");
        fs::write(&iso, bytes).unwrap();
        (Self(dir), iso)
    }

    fn assert_only_the_image(&self) {
        let names: Vec<_> = fs::read_dir(&self.0).unwrap().map(|e| e.unwrap().file_name()).collect();
        assert_eq!(names, ["game.iso"], "the check created something");
    }
}

impl Drop for Temp {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.0);
    }
}

fn check(name: &str, image: &[u8], expected: &[DiscFile]) -> DiscCheck {
    let (temp, iso) = Temp::with(name, image);
    let result = check_disc(&iso, expected, &mut |_, _| {}, &AtomicBool::new(false)).unwrap();
    temp.assert_only_the_image();
    result
}

fn info(id: &str, version: &str) -> DiscInfo {
    DiscInfo { disc_id: id.into(), version: version.into(), title: "Gran Turismo".into() }
}

#[test]
fn the_right_disc_is_accepted_and_progress_reaches_the_total() {
    let disc = Disc::new("UCES01245", "2.00");
    let (temp, iso) = Temp::with("ok", &disc.image());
    let mut seen = Vec::new();
    let result = check_disc(&iso, &expected(), &mut |done, total| seen.push((done, total)), &AtomicBool::new(false));
    assert_eq!(result.unwrap(), DiscCheck::Ok(info("UCES01245", "2.00")));
    let total: u64 = disc.files.iter().map(|(_, d)| d.len() as u64).sum();
    assert_eq!(seen.last(), Some(&(total, total)));
    assert!(seen.windows(2).all(|w| w[0].0 <= w[1].0), "progress went backwards");
    temp.assert_only_the_image();
}

#[test]
fn another_region_or_version_is_named() {
    for (name, id, version) in [("region", "UCUS00000", "2.00"), ("version", "UCES01245", "1.00")] {
        let other = Disc::new(id, version);
        assert_eq!(check(name, &other.image(), &expected()), DiscCheck::WrongDisc(info(id, version)));
    }
}

/// The UMD's PARAM.SFO asks for firmware 5.55, the one of the PlayStation Store for 5.50.
#[test]
fn a_release_with_another_param_sfo_is_the_right_disc() {
    let mut disc = Disc::new("UCES01245", "2.00");
    disc.files[0].1 = iso::param_sfo(&[
        ("DISC_ID", "UCES01245"),
        ("DISC_VERSION", "2.00"),
        ("PSP_SYSTEM_VER", "5.55"),
        ("TITLE", "Gran Turismo"),
    ]);
    assert_eq!(check("umd", &disc.image(), &expected()), DiscCheck::Ok(info("UCES01245", "2.00")));
}

#[test]
fn one_flipped_byte_names_the_damaged_file() {
    let mut disc = Disc::new("UCES01245", "2.00");
    disc.files[1].1[4321] ^= 1;
    assert_eq!(check("flip", &disc.image(), &expected()), DiscCheck::Damaged { file: "SYSDIR/EBOOT.BIN".into() });
}

#[test]
fn a_half_copied_image_is_damaged_not_an_error() {
    let image = Disc::new("UCES01245", "2.00").image();
    let cut = &image[..image.len() - 1_000_000];
    assert_eq!(check("cut", cut, &expected()), DiscCheck::Damaged { file: "USRDIR/GT.VOL".into() });
}

#[test]
fn a_file_that_is_no_psp_disc_is_refused() {
    assert_eq!(check("text", b"not a disc at all\n", &expected()), DiscCheck::NotPsp);
    // A valid ISO9660 image without PSP_GAME.
    assert_eq!(check("other-iso", &iso::image(&[("README.TXT", b"hello")]), &expected()), DiscCheck::NotPsp);
}

#[test]
fn cancel_stops_the_check() {
    let disc = Disc::new("UCES01245", "2.00");
    let (temp, iso) = Temp::with("cancel", &disc.image());
    let error = check_disc(&iso, &expected(), &mut |_, _| {}, &AtomicBool::new(true)).unwrap_err();
    assert_eq!(error.code, E_CANCELLED);
    temp.assert_only_the_image();
}
