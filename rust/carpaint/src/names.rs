//! What the names of materials say.

use crate::car::Finish;

/// What a material is, going by its name.
pub fn named_finish(name: &str) -> Option<Finish> {
    named_hint(name).or_else(|| normalised(name).contains("paint").then_some(Finish::Paint))
}

/// The letters and digits of a name, small.
pub fn normalised(name: &str) -> String {
    name.chars().filter(|c| c.is_ascii_alphanumeric()).flat_map(char::to_lowercase).collect()
}

/// [`named_finish`] without what is only called paint.
pub fn named_hint(name: &str) -> Option<Finish> {
    let normalized = normalised(name);
    if normalized.is_empty() {
        None
    } else if normalized.contains("tire") || normalized.contains("tyre") || normalized.contains("rubber") {
        Some(Finish::Rubber)
    } else if normalized.contains("glass") || normalized.contains("window") || normalized.contains("windscreen") || normalized.contains("windshield") {
        Some(Finish::Glass)
    } else if normalized.contains("chrome") || normalized.contains("mirror") {
        Some(Finish::Chrome)
    } else if normalized.contains("light") || normalized.contains("lamp") || normalized.contains("led") || normalized.contains("signal") {
        Some(Finish::Light)
    } else if normalized.contains("metal")
        || normalized.contains("steel")
        || normalized.contains("alloy")
        || normalized.contains("aluminium")
        || normalized.contains("aluminum")
        || normalized.contains("disc")
        || normalized.contains("rim")
        || normalized.contains("mechanical")
        || normalized.contains("hardware")
    {
        Some(Finish::Metal)
    } else if normalized.contains("plastic")
        || normalized.contains("trim")
        || normalized.contains("vinyl")
        || normalized.contains("floormat")
        || normalized.contains("interior")
        || normalized.contains("dashboard")
        || normalized.contains("dash")
        || normalized.contains("seat")
        || normalized.contains("panel")
        || normalized.contains("leather")
        || normalized.contains("carpet")
        || normalized.contains("floor")
        || normalized.contains("grille")
        || normalized.contains("bumper")
    {
        Some(Finish::Plastic)
    } else {
        None
    }
}
