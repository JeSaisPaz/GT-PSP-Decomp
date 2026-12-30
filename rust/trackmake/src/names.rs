//! What the author's names in Blender mean.

use crate::road::Surface;

/// What a thing of the model is.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Meaning {
    /// `snow`: dirt of a course of snow.
    Ground {
        surface: Surface,
        snow: bool,
    },
    Wall,
    Start,
    /// The finish line of a track from A to B.
    Finish,
    Pit,
    Lamp,
    Scenery,
}

/// What an object or material named `name` is. Case does not matter; Blender's `.001` and the author's own endings
/// after `_` or `-` do not count, so `Kerb-left` is a kerb and `roadsign` is scenery.
pub fn meaning(name: &str) -> Meaning {
    let mut name = name.to_ascii_lowercase().replace('-', "_");
    while let Some((rest, number)) = name.rsplit_once('.') {
        if number.is_empty() || !number.bytes().all(|b| b.is_ascii_digit()) {
            break;
        }
        name.truncate(rest.len());
    }
    let ground = |surface| Meaning::Ground {
        surface,
        snow: false,
    };
    // The longer names first: `road_dirt` is not a `road` with an ending.
    let snow = Meaning::Ground {
        surface: Surface::Dirt,
        snow: true,
    };
    [
        ("road_dirt", ground(Surface::Dirt)),
        ("road_snow", snow),
        ("road", ground(Surface::Tarmac)),
        ("kerb", ground(Surface::Kerb)),
        ("grass", ground(Surface::Grass)),
        ("gravel", ground(Surface::Gravel)),
        ("wall", Meaning::Wall),
        ("start", Meaning::Start),
        ("finish", Meaning::Finish),
        ("pit", Meaning::Pit),
        ("lamp", Meaning::Lamp),
    ]
    .into_iter()
    .find(|(key, _)| {
        name.strip_prefix(key)
            .is_some_and(|end| end.is_empty() || end.starts_with('_'))
    })
    .map_or(Meaning::Scenery, |(_, meaning)| meaning)
}
