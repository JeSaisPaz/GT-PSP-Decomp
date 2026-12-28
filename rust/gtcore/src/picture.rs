//! The pictures of a mod: `pictures/<name>.png`, which its scripts show on the game's menus. The
//! game decodes them on the player's PC (`runtime/mod/pictures.cpp`), so what it refuses is
//! refused here first.

use png::{BitDepth, ColorType, Compression, Decoder, Encoder, Limits, Transformations};

pub const FOLDER: &str = "pictures/";
/// The same numbers as in `runtime/mod/pictures.hpp`.
pub const MAX_BYTES: usize = 2 << 20;
pub const MAX_SIDE: u32 = 2048;
pub const MAX_PICTURES: usize = 256;
/// All of one mod's together.
pub const MAX_TOTAL_BYTES: usize = 128 << 20;
/// The chunk that marks a PNG `gtmod build` made from the SVG beside it.
const MADE_BY: (&str, &str) = ("Software", "gtmod build");

/// `<name>` of a file the game reads as a picture, `None` for every other path.
pub fn stem(path: &str) -> Option<&str> {
    path.strip_prefix(FOLDER)?.strip_suffix(".png").filter(|name| !name.contains('/'))
}

/// 1 to 32 of `[a-z0-9_.-]`, the first one a letter or a digit.
pub fn valid_name(name: &str) -> bool {
    let word = |b: u8| b.is_ascii_lowercase() || b.is_ascii_digit();
    name.len() <= 32
        && name.bytes().next().is_some_and(word)
        && name.bytes().all(|b| word(b) || matches!(b, b'_' | b'.' | b'-'))
}

fn reader(bytes: &[u8]) -> Result<png::Reader<std::io::Cursor<&[u8]>>, String> {
    // The largest picture has 16 bits for each of four channels.
    let limits = Limits { bytes: MAX_SIDE as usize * MAX_SIDE as usize * 8 + (1 << 20) };
    let mut decoder = Decoder::new_with_limits(std::io::Cursor::new(bytes), limits);
    decoder.set_transformations(Transformations::IDENTITY);
    decoder.read_info().map_err(|e| format!("it is no PNG file the game can read: {e}"))
}

/// Whether the game takes the picture; the reason when it does not.
pub fn check(name: &str, bytes: &[u8]) -> Result<(), String> {
    if !valid_name(name) {
        return Err("its name must match [a-z0-9][a-z0-9_.-]{0,31}".to_string());
    }
    if bytes.len() > MAX_BYTES {
        return Err(format!("it is larger than {} MiB", MAX_BYTES >> 20));
    }
    let mut reader = reader(bytes)?;
    let info = reader.info();
    if info.width > MAX_SIDE || info.height > MAX_SIDE {
        return Err(format!("it is larger than {MAX_SIDE}x{MAX_SIDE} pixels"));
    }
    if info.interlaced {
        return Err("it is interlaced; save it without".to_string());
    }
    while reader.next_row().map_err(|e| format!("it is damaged: {e}"))?.is_some() {}
    Ok(())
}

/// Whether `gtmod build` made this PNG and may write it anew.
pub fn made_from_svg(bytes: &[u8]) -> bool {
    reader(bytes).is_ok_and(|r| {
        r.info().uncompressed_latin1_text.iter().any(|t| (t.keyword.as_str(), t.text.as_str()) == MADE_BY)
    })
}

/// A PNG from RGBA pixels whose colour is multiplied by alpha, marked as made from an SVG.
pub fn encode(premultiplied: &[u8], width: u32, height: u32) -> Result<Vec<u8>, String> {
    let mut pixels = premultiplied.to_vec();
    for p in pixels.chunks_exact_mut(4) {
        let alpha = u32::from(p[3]);
        for c in &mut p[..3] {
            *c = if alpha == 0 { 0 } else { ((u32::from(*c) * 255 + alpha / 2) / alpha).min(255) as u8 };
        }
    }
    let mut out = Vec::new();
    let mut encoder = Encoder::new(&mut out, width, height);
    encoder.set_color(ColorType::Rgba);
    encoder.set_depth(BitDepth::Eight);
    encoder.set_compression(Compression::High);
    let text = encoder.add_text_chunk(MADE_BY.0.to_string(), MADE_BY.1.to_string());
    text.and_then(|()| encoder.write_header())
        .and_then(|mut w| w.write_image_data(&pixels))
        .map_err(|e| e.to_string())?;
    Ok(out)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn names_are_what_a_script_can_ask_for() {
        for good in ["a", "used_cars", "0.logo-2", &"a".repeat(32)] {
            assert!(valid_name(good), "{good}");
        }
        for bad in ["", "Logo", "_a", "a b", "a/b", "é", &"a".repeat(33)] {
            assert!(!valid_name(bad), "{bad}");
        }
        assert_eq!(stem("pictures/logo.png"), Some("logo"));
        assert_eq!(stem("pictures/old/logo.png"), None);
        assert_eq!(stem("logo.png"), None);
    }

    #[test]
    fn a_made_picture_passes_and_is_known_again() {
        let png = encode(&[128, 0, 0, 128, 0, 0, 0, 0], 2, 1).unwrap();
        assert_eq!(check("logo", &png), Ok(()));
        assert!(made_from_svg(&png));
        let mut reader = reader(&png).unwrap();
        assert_eq!(reader.next_row().unwrap().unwrap().data(), [255, 0, 0, 128, 0, 0, 0, 0]);
    }

    #[test]
    fn what_the_game_refuses_is_refused() {
        let plain = |width, height, interlaced: bool| {
            let mut out = Vec::new();
            let mut encoder = Encoder::new(&mut out, width, height);
            encoder.set_color(ColorType::Grayscale);
            encoder.write_header().unwrap().write_image_data(&vec![0; (width * height) as usize]).unwrap();
            if interlaced {
                out[28] = 1; // IHDR's last byte, and its checksum
                let mut crc = flate2::Crc::new();
                crc.update(&out[12..29]);
                out.splice(29..33, crc.sum().to_be_bytes());
            }
            out
        };
        assert_eq!(check("a", &plain(2048, 1, false)), Ok(()));
        assert!(!made_from_svg(&plain(1, 1, false)));
        assert!(check("a", &plain(2049, 1, false)).unwrap_err().contains("2048"));
        assert!(check("a", &plain(8, 8, true)).unwrap_err().contains("interlaced"));
        let whole = plain(64, 64, false);
        assert!(check("a", &whole[..whole.len() - 30]).is_err(), "cut short");
        assert!(check("a", b"<svg xmlns='http://www.w3.org/2000/svg'/>").is_err());
        assert!(check("A", &whole).unwrap_err().contains("name"));
        assert!(check("a", &vec![0; MAX_BYTES + 1]).unwrap_err().contains("MiB"));
    }
}
