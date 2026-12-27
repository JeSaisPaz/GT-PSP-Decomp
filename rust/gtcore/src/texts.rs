//! The texts of a mod in each language: `texts/<language>.json`, `{"key": "text"}`, which its scripts look up with
//! `text()` of gtts:ui. The game reads them at its start (`runtime/mod/mod_texts.cpp`) and leaves out what is refused here.

pub const FOLDER: &str = "texts/";
/// The languages the game can run in.
pub const LANGUAGES: [&str; 10] = ["en", "fr", "es", "de", "it", "nl", "pt", "ru", "ja", "ko"];
/// The same numbers as in `runtime/mod/mod_texts.hpp`.
pub const MAX_BYTES: usize = 256 << 10;
pub const MAX_TEXTS: usize = 2000;
pub const MAX_TEXT_BYTES: usize = 1000;

/// `<name>` of a file in `texts/` the game reads, `None` for every other path.
pub fn stem(path: &str) -> Option<&str> {
    path.strip_prefix(FOLDER)?.strip_suffix(".json").filter(|name| !name.contains('/'))
}

/// Whether the game takes the file; the reason when it does not.
pub fn check(name: &str, bytes: &[u8]) -> Result<(), String> {
    if !LANGUAGES.contains(&name) {
        return Err(format!("the game has no language {name}; it has {}", LANGUAGES.join(", ")));
    }
    if bytes.len() > MAX_BYTES {
        return Err(format!("it is larger than {} KiB", MAX_BYTES >> 10));
    }
    let texts: serde_json::Value = serde_json::from_slice(bytes).map_err(|e| format!("it is no JSON: {e}"))?;
    let texts = texts.as_object().ok_or("it must be an object of texts")?;
    if texts.len() > MAX_TEXTS {
        return Err(format!("it has more than {MAX_TEXTS} texts"));
    }
    for (key, text) in texts {
        if !text.as_str().is_some_and(|text| text.len() <= MAX_TEXT_BYTES) {
            return Err(format!("\"{key:.100}\" must be a text of at most {MAX_TEXT_BYTES} bytes"));
        }
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn takes_what_the_game_takes() {
        assert_eq!(stem("texts/en.json"), Some("en"));
        assert_eq!(stem("texts/old/en.json"), None);
        assert!(check("en", br#"{"hello": "Hello {1}"}"#).is_ok());
        assert!(check("zh", b"{}").unwrap_err().contains("no language zh"));
        assert!(check("en", b"[]").unwrap_err().contains("an object"));
        assert!(check("en", br#"{"a": 5}"#).unwrap_err().contains("\"a\" must be a text"));
        assert!(check("en", format!("{{\"a\": \"{}\"}}", "x".repeat(1001)).as_bytes()).is_err());
        assert!(check("en", &vec![b' '; MAX_BYTES + 1]).unwrap_err().contains("256 KiB"));
    }
}
