//! The sounds of a mod: `sounds/<name>.wav` and `sounds/<name>.ogg`, which its scripts play over the
//! game's own sound, and `sounds/replace/<name>.ogg|wav`, which the game plays in place of its menu
//! sounds and music. The game decodes them on the player's PC (`runtime/mod/sound_mixer.cpp`), so what
//! it refuses is refused here first.

pub const FOLDER: &str = "sounds/";
pub const REPLACE_FOLDER: &str = "sounds/replace/";
/// The game's sounds a mod may replace: those `gtts:sound` plays by name (`runtime/mod/replace.cpp`; the game's
/// "return" makes no sound, so there is nothing to replace) ...
pub const EFFECTS: [&str; 7] = ["ok", "cancel", "cursor", "start", "coin", "count_s", "count_d"];
/// ... and its music: the groups of the disc's library of music and how many pieces each has. The track
/// `menu:0` of `gtts:sound` is the file name `menu-0`.
const GROUPS: [(&str, u32); 46] = [
    ("racing", 28), ("menu", 1), ("license_bronze", 1), ("license_silver", 1), ("license_gold", 1),
    ("quick_before", 1), ("start", 2), ("quick_after", 1), ("before_race", 1), ("license_failed", 1),
    ("prize", 1), ("finish_1", 1), ("finish_2", 1), ("finish_3", 1), ("finish_4", 1), ("finish_5", 1),
    ("finish_6", 1), ("finish_drift_1", 1), ("finish_other", 1), ("mission", 1), ("dealer", 1),
    ("arcade", 1), ("license_start", 1), ("online", 1), ("title", 1), ("theater", 1), ("event_0", 1),
    ("event_1", 1), ("event_2", 1), ("event_3", 1), ("event_4", 1), ("event_5", 1), ("event_6", 1),
    ("event_7", 1), ("event_8", 1), ("event_9", 1), ("event_10", 1), ("event_11", 1), ("event_12", 1),
    ("event_13", 1), ("event_14", 1), ("event_15", 1), ("event_16", 1), ("option", 1), ("manual", 1), ("jackpot", 1),
];
/// The same number as in `runtime/mod/sound_mixer.hpp`.
pub const MAX_BYTES: usize = 16 << 20;
pub const MAX_SOUNDS: usize = 64;

/// The recordings of cars' engines, `sounds/engine/<name>` or one folder deeper. They have limits of their own: an engine
/// needs a file for each engine speed, with and without gas and perhaps for each gear, and the game holds only those of
/// the cars on the course. The same numbers as in `runtime/mod/engine_sound.cpp`.
pub const ENGINE_FOLDER: &str = "sounds/engine/";
pub const MAX_ENGINE_SOUNDS: usize = 1024;
pub const MAX_ENGINE_BYTES: usize = 4 << 20;
/// Of one recording, and of all of one engine.
pub const MAX_LOOP_SECONDS: f64 = 10.0;
pub const MAX_ENGINE_SECONDS: f64 = 300.0;

/// `<name>.wav` or `<name>.ogg` of a file the game reads as a sound, `None` for every other path.
pub fn file_name(path: &str) -> Option<&str> {
    path.strip_prefix(FOLDER).filter(|name| !name.contains('/') && (name.ends_with(".wav") || name.ends_with(".ogg")))
}

/// `<name>.wav`, `<name>.ogg` or `<folder>/<name>` of a path that is a recording of an engine.
pub fn engine_name(path: &str) -> Option<&str> {
    path.strip_prefix(ENGINE_FOLDER).filter(|name| name.matches('/').count() <= 1 && (name.ends_with(".wav") || name.ends_with(".ogg")))
}

/// `<name>.wav` or `<name>.ogg` of a file the game reads in place of a sound of its own.
pub fn replace_file_name(path: &str) -> Option<&str> {
    path.strip_prefix(REPLACE_FOLDER).filter(|name| !name.contains('/') && (name.ends_with(".wav") || name.ends_with(".ogg")))
}

/// Whether the game has a sound or a piece of music of the name `name` has before its ending.
fn replaces(name: &str) -> bool {
    let stem = name.rsplit_once('.').map_or(name, |(stem, _)| stem);
    let track = stem.rsplit_once('-').is_some_and(|(group, number)| {
        let count = GROUPS.iter().find(|(g, _)| *g == group).map_or(0, |(_, n)| *n);
        number.parse::<u32>().is_ok_and(|k| k < count && k.to_string() == number)
    });
    track || EFFECTS.contains(&stem)
}

/// Whether the game takes the file in place of its own sound or music of that name.
pub fn check_replacement(name: &str, bytes: &[u8]) -> Result<(), String> {
    if !replaces(name) {
        return Err("the game has no sound or music of this name (\"ok\", \"cursor\", \"menu-0\", \"racing-3\" ...)".to_string());
    }
    check(name, bytes)
}

/// Up to 100 of `[A-Za-z0-9_.-]`, the first one no dot.
pub fn valid_name(name: &str) -> bool {
    name.len() <= 100 && !name.starts_with('.') && name.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'.' | b'-'))
}

/// The limits of the game's reader (`prescan` in `runtime/mod/sound_mixer.cpp`): a tag or a format header larger than
/// these, or more chunks, pages or streams, are not read.
const MAX_TAG_BYTES: usize = 8 << 20;
const MAX_FORMAT_BYTES: usize = 64 << 10;
const MAX_WAV_CHUNKS: usize = 4096;
const MAX_OGG_PAGES: usize = 65536;
const MAX_OGG_STREAMS: usize = 16;

fn u16_at(bytes: &[u8], at: usize) -> Option<u16> {
    Some(u16::from_le_bytes(bytes.get(at..at + 2)?.try_into().ok()?))
}

fn u32_at(bytes: &[u8], at: usize) -> Option<u32> {
    Some(u32::from_le_bytes(bytes.get(at..at + 4)?.try_into().ok()?))
}

/// Channels, sample rate and seconds of a WAV file of plain (PCM) samples. The game's own sound is a WAV file
/// too, ATRAC3plus, which is not this.
fn wav(bytes: &[u8]) -> Option<(u16, u32, f64)> {
    /// The rest of the GUID of a plain format in an extensible header; its first two bytes are the format.
    const PLAIN: [u8; 14] = [0, 0, 0, 0, 16, 0, 128, 0, 0, 170, 0, 56, 155, 113];
    if bytes.get(..4) != Some(b"RIFF") || bytes.get(8..12) != Some(b"WAVE") {
        return None;
    }
    let (mut at, mut format, mut data) = (12, None, None);
    let (mut chunks, mut tags) = (0, 0);
    while let (Some(id), Some(size)) = (bytes.get(at..at + 4), u32_at(bytes, at + 4)) {
        let body = bytes.get(at + 8..).map(|rest| &rest[..rest.len().min(size as usize)])?;
        chunks += 1;
        if chunks > MAX_WAV_CHUNKS {
            return None;
        }
        if matches!(id, b"LIST" | b"list" | b"bext" | b"ID3 " | b"id3 ") {
            tags += size as usize;
            // An ID3 tag says its own length, in four bytes of 7 bits.
            let inner = matches!(id, b"ID3 " | b"id3 ")
                && matches!(body, [b'I', b'D', b'3', 2..=4, _, _, a, b, c, d, ..]
                    if (a | b | c | d) < 128 && [a, b, c, d].iter().fold(0, |n, &&x| n << 7 | usize::from(x)) > MAX_TAG_BYTES);
            if tags > MAX_TAG_BYTES || inner {
                return None;
            }
        }
        if id == b"fmt " {
            if size as usize > MAX_FORMAT_BYTES {
                return None;
            }
            let mut tag = u16_at(body, 0)?;
            let mut bits = u16_at(body, 14)?;
            // An extensible header may name the bits of a sample apart from their place, and those choose the decoder.
            let extensible = tag == 0xFFFE && u16_at(body, 16)? >= 22 && body.get(26..40) == Some(&PLAIN[..]);
            if extensible {
                tag = u16_at(body, 24)?;
                let valid = u16_at(body, 18)?;
                if valid != 0 {
                    bits = valid;
                }
            }
            if !(matches!((tag, bits), (1, 8 | 16 | 24 | 32) | (3, 32)) || extensible && tag == 1 && (1..=32).contains(&bits)) {
                return None;
            }
            format = Some((u16_at(body, 2)?, u32_at(body, 4)?, bits));
        }
        if id == b"data" {
            data = Some(size);
        }
        // Cut short.
        if body.len() < size as usize {
            return None;
        }
        at = at.checked_add(8 + size as usize + (size as usize & 1))?;
    }
    let ((channels, rate, bits), size) = (format?, data?);
    // Whole samples of every channel: part of one is no sound.
    let frames = size.checked_div(u32::from(channels) * u32::from(bits.div_ceil(8))).unwrap_or(0);
    Some((channels, rate, f64::from(frames) / f64::from(rate)))
}

/// The checksum of an Ogg page: CRC-32 with its own polynomial, over the page with this field as zeros.
fn ogg_crc(page: &[u8]) -> u32 {
    page.iter().enumerate().fold(0, |crc, (at, &byte)| {
        let byte = if (22..26).contains(&at) { 0 } else { byte };
        (0..8).fold(crc ^ (u32::from(byte) << 24), |crc, _| {
            (crc << 1) ^ if crc & 0x8000_0000 != 0 { 0x04c1_1db7 } else { 0 }
        })
    })
}

/// Whether the file is whole Ogg pages and nothing else, each as it was written, within the limits of the game's reader,
/// and its first stream begins with the three headers of Vorbis.
fn ogg_whole(mut rest: &[u8]) -> Result<(), &'static str> {
    const DAMAGED: &str = "it is damaged or cut short";
    // Each stream's serial number, the packets it has ended and the length of the one it has begun.
    let mut streams: Vec<(u32, usize, usize)> = Vec::new();
    // The first bytes of the first stream's headers.
    let mut heads: [Vec<u8>; 3] = Default::default();
    let mut pages = 0;
    while !rest.is_empty() {
        let segments = *rest.get(26).filter(|_| rest.starts_with(b"OggS")).ok_or(DAMAGED)?;
        let head = 27 + usize::from(segments);
        let table = rest.get(27..head).ok_or(DAMAGED)?;
        let length = head + table.iter().map(|&n| usize::from(n)).sum::<usize>();
        let (page, after) = rest.split_at_checked(length).ok_or(DAMAGED)?;
        if u32_at(page, 22) != Some(ogg_crc(page)) {
            return Err(DAMAGED);
        }
        rest = after;
        pages += 1;
        if pages > MAX_OGG_PAGES {
            return Err("it has too many pages");
        }
        let serial = u32_at(page, 14).ok_or(DAMAGED)?;
        let at = match streams.iter().position(|s| s.0 == serial) {
            Some(at) => at,
            None if streams.len() < MAX_OGG_STREAMS => {
                streams.push((serial, 0, 0));
                streams.len() - 1
            }
            None => return Err("it has too many streams"),
        };
        let (_, packet, long) = &mut streams[at];
        let mut body = &page[head..];
        for &n in table {
            let (part, left) = body.split_at(usize::from(n));
            body = left;
            *long += part.len();
            if *packet < 3 {
                if *long > MAX_TAG_BYTES {
                    return Err("its tags are too large");
                }
                if at == 0 {
                    let kept = &mut heads[*packet];
                    kept.extend(&part[..part.len().min(30 - kept.len())]);
                }
            }
            if n < 255 {
                *packet += 1;
                *long = 0;
            }
        }
    }
    let [id, comment, setup] = heads;
    // Version 0, two block sizes of 64 to 8192 samples, the smaller first, and the bit that ends the header.
    let id = id.starts_with(b"\x01vorbis")
        && id.len() == 30
        && id[7..11] == [0; 4]
        && (6..=13).contains(&(id[28] & 15))
        && (id[28] & 15..=13).contains(&(id[28] >> 4))
        && id[29] & 1 == 1;
    // shortcut: of the setup header only the mark of its first codebook is looked at; the game's decoder reads all of
    // it and refuses what is wrong further on. Only a file made so on purpose gets there, its pages' checksums right.
    if id && comment.starts_with(b"\x03vorbis") && setup.starts_with(b"\x05vorbis") && setup.get(8..11) == Some(b"BCV") {
        Ok(())
    } else {
        Err(DAMAGED)
    }
}

/// Channels and sample rate from the first page of an Ogg Vorbis file, and its seconds from the last one.
fn vorbis(bytes: &[u8]) -> Option<(u16, u32, f64)> {
    if bytes.get(..4) != Some(b"OggS") {
        return None;
    }
    let first = 27 + usize::from(*bytes.get(26)?);
    if bytes.get(first..first + 7) != Some(b"\x01vorbis") {
        return None;
    }
    let last = bytes.windows(4).rposition(|w| w == b"OggS")?;
    let samples = u64::from(u32_at(bytes, last + 6)?) | u64::from(u32_at(bytes, last + 10)?) << 32;
    let rate = u32_at(bytes, first + 12)?;
    Some((u16::from(*bytes.get(first + 11)?), rate, samples as f64 / f64::from(rate)))
}

/// Whether the game takes the sound; the reason when it does not.
pub fn check(name: &str, bytes: &[u8]) -> Result<(), String> {
    seconds(name, bytes).map(|_| ())
}

/// The same for a recording of an engine, by its path. How long it is.
pub fn check_engine(path: &str, bytes: &[u8]) -> Result<f64, String> {
    let name = engine_name(path).ok_or("it is no recording in sounds/engine/")?;
    let (folder, name) = name.split_once('/').unwrap_or(("engine", name));
    if !valid_name(folder) {
        return Err("its folder's name may hold letters, digits, '_', '.' and '-'".to_string());
    }
    if bytes.len() > MAX_ENGINE_BYTES {
        return Err(format!("it is larger than {} MiB", MAX_ENGINE_BYTES >> 20));
    }
    let long = seconds(name, bytes)?;
    if !(long <= MAX_LOOP_SECONDS) {
        return Err(format!("it is {long:.1} seconds long; a recording of an engine may be {MAX_LOOP_SECONDS} seconds"));
    }
    Ok(long)
}

fn seconds(name: &str, bytes: &[u8]) -> Result<f64, String> {
    if !valid_name(name) {
        return Err("its name may hold letters, digits, '_', '.' and '-'".to_string());
    }
    if bytes.len() > MAX_BYTES {
        return Err(format!("it is larger than {} MiB", MAX_BYTES >> 20));
    }
    let ogg = name.ends_with(".ogg");
    let found = if ogg { vorbis(bytes) } else { wav(bytes) };
    let Some((channels, rate, long)) = found else {
        return Err("it is no WAV file of plain (PCM) samples and no Ogg Vorbis file, or it is cut short or damaged".to_string());
    };
    if ogg {
        ogg_whole(bytes)?;
    }
    if !(1..=2).contains(&channels) {
        return Err("it must be mono or stereo".to_string());
    }
    if !(8000..=96000).contains(&rate) {
        return Err("its sample rate must be 8000 to 96000 Hz".to_string());
    }
    if !(long > 0.0) {
        return Err("it holds no sound".to_string());
    }
    Ok(long)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn wave(tag: u16, channels: u16, rate: u32) -> Vec<u8> {
        let mut out = b"RIFF\x28\0\0\0WAVEfmt \x10\0\0\0".to_vec();
        out.extend([tag.to_le_bytes(), channels.to_le_bytes()].concat());
        out.extend([rate.to_le_bytes(), (rate * 2).to_le_bytes()].concat());
        out.extend([2u16.to_le_bytes(), 16u16.to_le_bytes()].concat());
        out.extend(b"data\x04\0\0\0\0\0\0\0");
        out
    }

    #[test]
    fn damaged_sounds_the_game_refuses_are_refused() {
        // A WAV of one channel at 22050 Hz: its format header, sound and whatever follows.
        let wav = |format: &[u8], data: &[u8], more: &[u8]| {
            let chunk = |id: &[u8; 4], body: &[u8]| [&id[..], &(body.len() as u32).to_le_bytes(), body, &[0][..body.len() & 1]].concat();
            let body = [&b"WAVE"[..], &chunk(b"fmt ", format), &chunk(b"data", data), more].concat();
            [&b"RIFF"[..], &(body.len() as u32).to_le_bytes(), &body].concat()
        };
        let plain = &wave(1, 1, 22050)[20..36];
        let extensible = |valid: u16| {
            let mut format = [&wave(0xFFFE, 1, 22050)[20..36], &22u16.to_le_bytes(), &valid.to_le_bytes(), &[4, 0, 0, 0]].concat();
            format.extend([1, 0, 0, 0, 0, 0, 16, 0, 128, 0, 0, 170, 0, 56, 155, 113]);
            format
        };
        assert_eq!(check("a.wav", &wav(plain, &[0; 8], b"")), Ok(()));
        assert_eq!(check("a.wav", &wav(&extensible(16), &[0; 8], b"")), Ok(()));
        let tags = [&b"LIST"[..], &(9u32 << 20).to_le_bytes(), &vec![0; 9 << 20]].concat();
        for (what, bytes) in [
            ("no sound", wav(plain, b"", b"")),
            ("half a sample", wav(plain, b"\x01", b"")),
            ("format header of 70000 bytes", wav(&[plain, &[0; 70000]].concat(), &[0; 8], b"")),
            ("64 bits of a sample", wav(&extensible(64), &[0; 8], b"")),
            ("tags of 9 MiB", wav(plain, &[0; 8], &tags)),
        ] {
            assert!(check("a.wav", &bytes).is_err(), "{what}");
        }

        // The pages of a real file, changed and given right checksums again.
        let mut pages = Vec::new();
        let mut rest = &include_bytes!("../../../runtime/mod/tests/data/tone440.ogg")[..];
        while !rest.is_empty() {
            let head = 27 + usize::from(rest[26]);
            let length = head + rest[27..head].iter().map(|&n| usize::from(n)).sum::<usize>();
            pages.push(rest[..length].to_vec());
            rest = &rest[length..];
        }
        let join = |pages: &[Vec<u8>]| {
            let sealed = |page: &Vec<u8>| {
                let mut page = page.clone();
                let crc = ogg_crc(&page).to_le_bytes();
                page[22..26].copy_from_slice(&crc);
                page
            };
            pages.iter().flat_map(sealed).collect::<Vec<u8>>()
        };
        assert_eq!(check("a.ogg", &join(&pages)), Ok(()));
        let body = |page: &[u8]| 27 + usize::from(page[26]);
        let mut block_sizes = pages.clone();
        let at = body(&block_sizes[0]) + 28;
        block_sizes[0][at] = 0;
        let mut setup = pages.clone();
        let at = setup[1].windows(7).position(|w| w == b"\x05vorbis").unwrap() + 7;
        setup[1][at..at + 33].fill(0);
        let mut streams = pages.clone();
        for serial in 0..17u32 {
            let mut other = pages[0].clone();
            other[14..18].copy_from_slice(&(5000 + serial).to_le_bytes());
            streams.insert(1, other);
        }
        for (what, pages) in [
            ("block sizes of zero", block_sizes),
            ("setup header damaged", setup),
            ("18 streams", streams),
            ("first page only", pages[..1].to_vec()),
            ("headers without sound", pages[..2].to_vec()),
        ] {
            assert!(check("a.ogg", &join(&pages)).is_err(), "{what}");
        }
    }

    #[test]
    fn sounds_the_game_plays_pass_and_others_do_not() {
        assert_eq!(check("beep.wav", &wave(1, 1, 44100)), Ok(()));
        assert_eq!(check("tone.ogg", include_bytes!("../../../runtime/mod/tests/data/tone440.ogg")), Ok(()));
        // ATRAC3plus, as the game's own sounds are.
        assert!(check("a.wav", &wave(0xFFFE, 2, 44100)).is_err());
        assert!(check("a.wav", &wave(1, 6, 44100)).unwrap_err().contains("stereo"));
        assert!(check("a.wav", &wave(1, 1, 192_000)).unwrap_err().contains("rate"));
        assert!(check("a.ogg", &wave(1, 1, 44100)).is_err());
        assert!(check("a.wav", b"RIFF").is_err());
        assert!(check("a.ogg", b"OggS").is_err());
        let tone = include_bytes!("../../../runtime/mod/tests/data/tone440.ogg");
        assert!(check("a.ogg", &tone[..tone.len() - 1]).unwrap_err().contains("damaged"), "cut short");
        let mut flipped = tone.to_vec();
        flipped[tone.len() / 2] ^= 1;
        assert!(check("a.ogg", &flipped).unwrap_err().contains("damaged"));
        assert!(check("a.ogg", &[tone, &b"MZ and more"[..]].concat()).is_err(), "something behind it");
        let whole = wave(1, 1, 44100);
        assert!(check("a.wav", &whole[..whole.len() - 1]).unwrap_err().contains("cut short"));
        assert!(check("a b.wav", &wave(1, 1, 44100)).unwrap_err().contains("name"));
        assert!(check("a.wav", &vec![0; MAX_BYTES + 1]).unwrap_err().contains("MiB"));
        assert_eq!(file_name("sounds/a.ogg"), Some("a.ogg"));
        assert_eq!(file_name("sounds/old/a.ogg"), None);
        assert_eq!(file_name("sounds/a.mp3"), None);
        assert_eq!(engine_name("sounds/engine/v8/a.ogg"), Some("v8/a.ogg"));
        assert_eq!(engine_name("sounds/a.ogg"), None);
        assert_eq!(engine_name("sounds/engine/a/b/c.ogg"), None);
        let long = check_engine("sounds/engine/tone.ogg", tone).unwrap();
        assert!((0.1..10.0).contains(&long), "{long}");
        for good in ["ok.ogg", "count_d.ogg", "menu-0.ogg", "racing-27.ogg", "finish_drift_1-0.ogg"] {
            assert_eq!(check_replacement(good, tone), Ok(()), "{good}");
        }
        for bad in ["horn.ogg", "return.ogg", "menu.ogg", "menu:0.ogg", "menu-1.ogg", "racing-28.ogg", "goal-0.ogg", "racing-03.ogg"] {
            assert!(check_replacement(bad, tone).unwrap_err().contains("no sound"), "{bad}");
        }
        assert!(check_replacement("ok.wav", tone).is_err(), "an Ogg file named .wav");
        assert_eq!(replace_file_name("sounds/replace/ok.ogg"), Some("ok.ogg"));
        assert_eq!(file_name("sounds/replace/ok.ogg"), None);
    }
}
