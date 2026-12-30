use trackmake::names::{Meaning, meaning};
use trackmake::road::Surface;

#[test]
fn names_of_the_design_with_endings() {
    let ground = |surface| Meaning::Ground {
        surface,
        snow: false,
    };
    let snow = Meaning::Ground {
        surface: Surface::Dirt,
        snow: true,
    };
    for (name, want) in [
        ("road", ground(Surface::Tarmac)),
        ("road_main.002", ground(Surface::Tarmac)),
        ("ROAD.001", ground(Surface::Tarmac)),
        ("road_dirt", ground(Surface::Dirt)),
        ("Road-Dirt-3", ground(Surface::Dirt)),
        ("road_dirty", ground(Surface::Tarmac)),
        ("road_snow.014", snow),
        ("Kerb-left", ground(Surface::Kerb)),
        ("grass", ground(Surface::Grass)),
        ("Gravel_trap", ground(Surface::Gravel)),
        ("wall.001.002", Meaning::Wall),
        ("Start", Meaning::Start),
        ("Finish_line.001", Meaning::Finish),
        ("finishing_tower", Meaning::Scenery),
        ("pit_lane", Meaning::Pit),
        ("lamp_street.7", Meaning::Lamp),
        ("roadsign", Meaning::Scenery),
        ("wallpaper", Meaning::Scenery),
        ("pitch", Meaning::Scenery),
        ("road.old", Meaning::Scenery),
        ("my_road", Meaning::Scenery),
        ("", Meaning::Scenery),
        ("Straße", Meaning::Scenery),
    ] {
        assert_eq!(meaning(name), want, "{name:?}");
    }
}
