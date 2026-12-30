//! The pictures of a mod: `pictures/<name>.png`, which its scripts show on the game's menus, and
//! `pictures/replace/<key>.png`, which the game shows in place of its own picture of that key. The
//! game decodes them on the player's PC (`runtime/mod/pictures.cpp`, `runtime/ge/hdtex.cpp`), so
//! what it refuses is refused here first.

use flate2::{Decompress, FlushDecompress, Status};
use png::{BitDepth, ColorType, Compression, Decoder, Encoder, Limits, Transformations};

pub const FOLDER: &str = "pictures/";
/// The same numbers as in `runtime/mod/pictures.hpp`.
pub const MAX_BYTES: usize = 2 << 20;
pub const MAX_SIDE: u32 = 2048;
/// Own pictures a mod may have, and as many replacements.
pub const MAX_PICTURES: usize = 1000;
/// As `kReplacePictureBytes` in `runtime/mod/replace.hpp`.
pub const MAX_REPLACE_BYTES: usize = 8 << 20;
pub const MAX_STICKER_BYTES: usize = 4 << 20;
pub const REPLACE_FOLDER: &str = "pictures/replace/";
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

/// `<key>` of a file the game reads in place of a picture of its own, `None` for every other path.
pub fn replace_stem(path: &str) -> Option<&str> {
    path.strip_prefix(REPLACE_FOLDER)?.strip_suffix(".png").filter(|key| !key.contains('/'))
}

/// A name the game gives its pictures: `<W>x<H>-<16 hex>`, or with a palette `p-<16 hex>-<6 hex>-<W>x<H>`, whose size
/// may be left off for every size drawn with it (`texture_key`, `palette_key` and `find` in `runtime/ge/hdtex.cpp`).
pub fn valid_key(key: &str) -> bool {
    let hex = |s: &str, n: usize| s.len() == n && s.bytes().all(|b| matches!(b, b'0'..=b'9' | b'a'..=b'f'));
    // The game's textures are at most 512 pixels a side, powers of two.
    let size = |s: &str| {
        s.split_once('x').is_some_and(|(w, h)| {
            [w, h].iter().all(|n| n.parse::<u32>().is_ok_and(|n| n.is_power_of_two() && n <= 512))
        })
    };
    match key.split('-').collect::<Vec<_>>()[..] {
        [s, hash] => size(s) && hex(hash, 16),
        ["p", hash, word] => hex(hash, 16) && hex(word, 6),
        ["p", hash, word, s] => hex(hash, 16) && hex(word, 6) && size(s),
        _ => false,
    }
}

/// Whether the game takes the picture; the reason when it does not.
pub fn check(name: &str, bytes: &[u8]) -> Result<(), String> {
    if !valid_name(name) {
        return Err("its name must match [a-z0-9][a-z0-9_.-]{0,31}".to_string());
    }
    check_file(bytes)
}

/// The same of a PNG a script does not name, such as a picture of a new car.
pub fn check_file(bytes: &[u8]) -> Result<(), String> {
    decodes(bytes, MAX_BYTES).map(drop)
}

/// The same of a sticker of a livery, which the launcher paints with.
pub fn check_sticker(bytes: &[u8]) -> Result<(), String> {
    decodes(bytes, MAX_STICKER_BYTES).map(drop)
}

/// Whether the game takes the picture in place of its own picture `key`; the reason when it does not.
pub fn check_replacement(key: &str, bytes: &[u8]) -> Result<(), String> {
    if !valid_key(key) {
        return Err("its name is no name of a picture of the game (see `gtmod pictures`)".to_string());
    }
    let (width, height) = decodes(bytes, MAX_REPLACE_BYTES)?;
    if !width.is_power_of_two() || !height.is_power_of_two() {
        return Err("its sides must be powers of two (64, 128, 256 ...)".to_string());
    }
    Ok(())
}

/// The sides of a picture the game can decode, of at most `most` bytes.
fn decodes(bytes: &[u8], most: usize) -> Result<(u32, u32), String> {
    if bytes.len() > most {
        return Err(format!("it is larger than {} MiB", most >> 20));
    }
    let mut reader = reader(bytes)?;
    let info = reader.info();
    if info.width > MAX_SIDE || info.height > MAX_SIDE {
        return Err(format!("it is larger than {MAX_SIDE}x{MAX_SIDE} pixels"));
    }
    if info.interlaced {
        return Err("it is interlaced; save it without".to_string());
    }
    let sides = (info.width, info.height);
    let palette = info.color_type == ColorType::Indexed;
    let depth = info.bit_depth as usize;
    // Each row with the byte that names its filter.
    let raw = info.raw_row_length() as u64 * u64::from(info.height);
    let (colours, data) = chunks(bytes).ok_or("it is damaged: a part of it is cut off or wrong")?;
    if palette && colours == 0 {
        return Err("it is damaged: its palette is missing".to_string());
    }
    while let Some(row) = reader.next_row().map_err(|e| format!("it is damaged: {e}"))? {
        let beyond = |x: usize| {
            let at = x * depth;
            (usize::from(row.data()[at / 8]) >> (8 - depth - at % 8)) & ((1 << depth) - 1) >= colours
        };
        if palette && colours < 1 << depth && (0..sides.0 as usize).any(beyond) {
            return Err("it is damaged: a pixel has a colour its palette does not".to_string());
        }
    }
    if !ends_after(&data, raw) {
        return Err("it is damaged: its data does not end with its last row".to_string());
    }
    Ok(sides)
}

/// The colours of the palette and the data of a PNG whose chunks are whole up to its end, as the game reads them
/// (`decode_png` in `runtime/ge/hdtex.cpp`, which asks more than the `png` crate does).
fn chunks(bytes: &[u8]) -> Option<(usize, Vec<&[u8]>)> {
    let (mut rest, mut colours, mut data) = (bytes.get(8..)?, 0, Vec::new());
    loop {
        let n = u32::from_be_bytes(rest.get(..4)?.try_into().ok()?) as usize;
        let body = rest.get(8..)?.get(..n)?;
        match &rest[4..8] {
            b"PLTE" if n % 3 != 0 || n > 768 => return None,
            b"PLTE" => colours = n / 3,
            b"IDAT" => data.push(body),
            _ => {}
        }
        let after = rest.get(12 + n..)?;
        if &rest[4..8] == b"IEND" {
            return Some((colours, data));
        }
        rest = after;
    }
}

/// Whether a PNG is one still picture and nothing else: only the chunks that say its pixels and their colours, and
/// nothing behind its end. A browser would play an animation whose first frame is all that others saw, and draws the
/// colours by a profile or an odd gamma that other programs pass over.
pub fn check_only_pixels(bytes: &[u8]) -> Result<(), String> {
    const PIXELS: [&[u8; 4]; 11] =
        [b"IHDR", b"PLTE", b"tRNS", b"IDAT", b"IEND", b"gAMA", b"cHRM", b"sRGB", b"sBIT", b"bKGD", b"pHYs"];
    /// Of sRGB, as every program writes them.
    const GAMMA: [u32; 1] = [45455];
    const CHROMA: [u32; 8] = [31270, 32900, 64000, 33000, 30000, 60000, 15000, 6000];
    let damaged = || "it is damaged: a part of it is cut off".to_string();
    let mut rest = bytes.get(8..).ok_or_else(damaged)?;
    loop {
        let (length, name) = rest.get(..8).and_then(|head| head.split_first_chunk::<4>()).ok_or_else(damaged)?;
        if !PIXELS.iter().any(|known| name == *known) {
            return Err(format!("it holds more than a picture ({}); save it without", name.escape_ascii()));
        }
        let end = name == b"IEND";
        let length = u32::from_be_bytes(*length) as usize;
        let body = rest[8..].get(..length).ok_or_else(damaged)?;
        let colours: Option<&[u32]> = match name {
            b"gAMA" => Some(&GAMMA),
            b"cHRM" => Some(&CHROMA),
            _ => None,
        };
        if colours.is_some_and(|colours| !body.iter().copied().eq(colours.iter().flat_map(|n| n.to_be_bytes()))) {
            return Err("its colours are not those of sRGB; save it without".to_string());
        }
        rest = rest.get(12 + length..).ok_or_else(damaged)?;
        if end {
            return if rest.is_empty() { Ok(()) } else { Err("something stands behind its end".to_string()) };
        }
    }
}

/// Whether the zlib stream of `data` ends, whole, after exactly `length` bytes.
fn ends_after(data: &[&[u8]], length: u64) -> bool {
    let mut zlib = Decompress::new(true);
    let mut out = [0; 1 << 15];
    for mut part in data.iter().copied() {
        loop {
            let (read, made) = (zlib.total_in(), zlib.total_out());
            let Ok(status) = zlib.decompress(part, &mut out, FlushDecompress::None) else { return false };
            part = &part[(zlib.total_in() - read) as usize..];
            if zlib.total_out() > length {
                return false;
            }
            if status == Status::StreamEnd {
                return zlib.total_out() == length;
            }
            if zlib.total_in() == read && zlib.total_out() == made {
                break;
            }
        }
    }
    false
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
    fn replacements_are_named_and_sized_as_the_games_pictures() {
        let png = encode(&[1; 4 * 8 * 4], 8, 4).unwrap();
        for good in ["64x32-0123456789abcdef", "p-0123456789abcdef-00ff03-8x512", "p-0123456789abcdef-00ff03"] {
            assert_eq!(check_replacement(good, &png), Ok(()), "{good}");
        }
        for bad in ["logo", "64x33-0123456789abcdef", "1024x8-0123456789abcdef", "64x32-0123456789ABCDEF",
                    "p-0123456789abcdef", "64x32-0123456789abcde"] {
            assert!(check_replacement(bad, &png).unwrap_err().contains("name"), "{bad}");
        }
        let odd = encode(&[1; 3 * 4 * 4], 3, 4).unwrap();
        assert!(check_replacement("64x32-0123456789abcdef", &odd).unwrap_err().contains("powers of two"));
        assert_eq!(replace_stem("pictures/replace/a.png"), Some("a"));
        assert_eq!(stem("pictures/replace/a.png"), None);
    }

    /// The game counts and limits as this crate does (the numbers are written once in each language).
    #[test]
    fn the_game_has_the_same_limits() {
        let pictures = include_str!("../../../runtime/mod/pictures.hpp");
        let replace = include_str!("../../../runtime/mod/replace.hpp");
        assert!(pictures.contains(&format!("kModPictures = {MAX_PICTURES};")));
        assert!(pictures.contains(&format!("kPictureBytes = std::size_t{{{}}} << 20;", MAX_BYTES >> 20)));
        assert!(replace.contains(&format!("kReplacePictureBytes = std::size_t{{{}}} << 20;", MAX_REPLACE_BYTES >> 20)));
    }

    #[test]
    fn damaged_pictures_the_game_refuses_are_refused() {
        // Chunks of an 8 bit picture of 2x2, joined with right checksums.
        let png = |kind: u8, chunks: &[(&[u8; 4], &[u8])]| {
            let head = [0, 0, 0, 2, 0, 0, 0, 2, 8, kind, 0, 0, 0];
            let mut out = b"\x89PNG\r\n\x1a\n".to_vec();
            for &(name, body) in [(b"IHDR", &head[..])].iter().chain(chunks) {
                let mut crc = flate2::Crc::new();
                crc.update(name);
                crc.update(body);
                out.extend((body.len() as u32).to_be_bytes());
                out.extend([&name[..], body, &crc.sum().to_be_bytes()].concat());
            }
            out
        };
        let zlib = |raw: &[u8]| {
            let mut out = flate2::write::ZlibEncoder::new(Vec::new(), flate2::Compression::default());
            std::io::Write::write_all(&mut out, raw).unwrap();
            out.finish().unwrap()
        };
        let end: (&[u8; 4], &[u8]) = (b"IEND", b"");
        let grey = zlib(&[0; 6]);
        let (first, second) = grey.split_at(3);
        assert_eq!(check("a", &png(0, &[(b"IDAT", first), (b"IDAT", second), end])), Ok(()));
        let indices = zlib(&[0, 0, 1, 0, 1, 0]);
        assert_eq!(check("a", &png(3, &[(b"PLTE", &[9; 6]), (b"IDAT", &indices), end])), Ok(()));
        let long = zlib(&[0; 16]);
        let cut_off = {
            let mut bytes = png(0, &[(b"IDAT", &grey)]);
            bytes.extend(b"\0\0\x03\xe8tEXtabc");
            bytes
        };
        for (what, bytes) in [
            ("data too long", png(0, &[(b"IDAT", &long), end])),
            ("data without an end", png(0, &[(b"IDAT", &grey[..grey.len() - 4]), end])),
            ("palette of 4 bytes", png(0, &[(b"PLTE", b"abcd"), (b"IDAT", &grey), end])),
            ("palette missing", png(3, &[(b"IDAT", &indices), end])),
            ("colour beyond the palette", png(3, &[(b"PLTE", &[9; 3]), (b"IDAT", &indices), end])),
            ("chunk cut off", cut_off),
        ] {
            assert!(check("a", &bytes).unwrap_err().contains("damaged"), "{what}");
        }
    }

    #[test]
    fn a_picture_for_a_browser_is_pixels_only() {
        let made = encode(&[9; 4], 1, 1).unwrap();
        assert!(check_only_pixels(&made).unwrap_err().contains("tEXt"), "gtmod's mark");
        let mut plain = Vec::new();
        Encoder::new(&mut plain, 1, 1).write_header().unwrap().write_image_data(&[7]).unwrap();
        assert_eq!(check_only_pixels(&plain), Ok(()));
        assert!(check_only_pixels(&[&plain[..], b"x"].concat()).unwrap_err().contains("behind its end"));
        for end in 0..plain.len() {
            assert!(check_only_pixels(&plain[..end]).unwrap_err().contains("damaged"), "{end}");
        }
        // Colours that a browser would draw otherwise than the one who looked at it.
        let with = |name: &[u8; 4], data: &[u8]| {
            let length = (data.len() as u32).to_be_bytes();
            [&plain[..33], &length, name.as_slice(), data, &[0; 4], &plain[33..]].concat()
        };
        assert_eq!(check_only_pixels(&with(b"gAMA", &45455u32.to_be_bytes())), Ok(()));
        let chroma = |red: u32| {
            [31270, 32900, red, 33000, 30000, 60000, 15000, 6000].map(u32::to_be_bytes).concat()
        };
        assert_eq!(check_only_pixels(&with(b"cHRM", &chroma(64000))), Ok(()));
        for (name, data) in [
            (b"gAMA", 1u32.to_be_bytes().to_vec()),
            (b"gAMA", 45456u32.to_be_bytes().to_vec()),
            (b"cHRM", chroma(30000)),
            (b"cHRM", chroma(64000)[..28].to_vec()),
            (b"iCCP", vec![0; 4]),
        ] {
            assert!(check_only_pixels(&with(name, &data)).is_err(), "{name:?}");
        }
        let long = [&plain[..8], &[255, 255, 255, 255], b"IDAT"].concat();
        assert!(check_only_pixels(&long).is_err());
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
