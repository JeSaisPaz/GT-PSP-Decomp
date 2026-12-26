//! Compiles the measured FPU/VFPU semantics the recompiler uses (runtime/vfpu) and stamps the
//! binary with a hash of everything that decides a verdict, reported as `harness_version`.
use sha2::{Digest, Sha256};
use std::path::PathBuf;

fn main() {
    let vfpu = PathBuf::from("../../runtime/vfpu");
    cc::Build::new()
        .cpp(true)
        .std("c++20")
        .opt_level(2)
        .include(&vfpu)
        .file("src/shim.cpp")
        .file(vfpu.join("vfpu.cpp"))
        .compile("r9_vfpu");

    let mut inputs: Vec<PathBuf> = std::fs::read_dir("src")
        .unwrap()
        .map(|e| e.unwrap().path())
        .collect();
    for f in ["fpu_c.h", "vfpu.cpp", "vfpu.hpp", "vfpu_tables.hpp"] {
        inputs.push(vfpu.join(f));
    }
    inputs.sort();
    let mut hash = Sha256::new();
    for p in &inputs {
        println!("cargo::rerun-if-changed={}", p.display());
        hash.update(std::fs::read(p).unwrap());
    }
    let digest = hash.finalize();
    let hex: String = digest.iter().take(5).map(|b| format!("{b:02x}")).collect();
    println!("cargo::rustc-env=R9_VERSION=gt-r9-{hex}");
}
