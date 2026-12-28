//! The smallest car with everything in it: `cargo run -p gtcar --example box_car -- FOLDER` writes `box.gtcar` and the
//! paint design of its second colour, `box.1.gtpaint`. The tests of the game's reader use the same two files.
#[path = "../tests/common/mod.rs"]
mod common;

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let folder = std::path::PathBuf::from(std::env::args().nth(1).ok_or("give a folder")?);
    std::fs::write(folder.join("box.gtcar"), gtcar::write(&common::box_car())?)?;
    std::fs::write(folder.join(gtcar::design_file("box.gtcar", 1)), gtcar::write_design(&common::box_design())?)?;
    Ok(())
}
