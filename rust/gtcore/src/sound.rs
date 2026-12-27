//! The sounds of a mod: `sounds/<name>.wav` and `sounds/<name>.ogg`, which its scripts play over the
//! game's own sound. The game decodes them on the player's PC (`runtime/mod/sound_mixer.cpp`), so
//! what it refuses is refused here first.

pub const FOLDER: &str = "sounds/";
/// The same number as in `runtime/mod/sound_mixer.hpp`.
pub const MAX_BYTES: usize = 16 << 20;
pub const MAX_SOUNDS: usize = 64;

/// `<name>.wav` or `<name>.ogg` of a file the game reads as a sound, `None` for every other path.
pub fn file_name(path: &str) -> Option<&str> {
    path.strip_prefix(FOLDER).filter(|name| !name.contains('/') && (name.ends_with(".wav") || name.ends_with(".ogg")))
}

/// Up to 100 of `[A-Za-z0-9_.-]`, the first one no dot.
pub fn valid_name(name: &str) -> bool {
    name.len() <= 100 && !name.starts_with('.') && name.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'.' | b'-'))
}

fn u16_at(bytes: &[u8], at: usize) -> Option<u16> {
    Some(u16::from_le_bytes(bytes.get(at..at + 2)?.try_into().ok()?))
}

fn u32_at(bytes: &[u8], at: usize) -> Option<u32> {
    Some(u32::from_le_bytes(bytes.get(at..at + 4)?.try_into().ok()?))
}

/// Channels and sample rate of a WAV file of plain (PCM) samples. The game's own sound is a WAV file
/// too, ATRAC3plus, which is not this.
fn wav(bytes: &[u8]) -> Option<(u16, u32)> {
    /// The rest of the GUID of a plain format in an extensible header; its first two bytes are the format.
    const PLAIN: [u8; 14] = [0, 0, 0, 0, 16, 0, 128, 0, 0, 170, 0, 56, 155, 113];
    if bytes.get(..4) != Some(b"RIFF") || bytes.get(8..12) != Some(b"WAVE") {
        return None;
    }
    let (mut at, mut format, mut data) = (12, None, false);
    while let (Some(id), Some(size)) = (bytes.get(at..at + 4), u32_at(bytes, at + 4)) {
        let body = bytes.get(at + 8..).map(|rest| &rest[..rest.len().min(size as usize)])?;
        if id == b"fmt " {
            let mut tag = u16_at(body, 0)?;
            if tag == 0xFFFE && body.get(26..40) == Some(&PLAIN[..]) {
                tag = u16_at(body, 24)?;
            }
            let bits = u16_at(body, 14)?;
            if !matches!((tag, bits), (1, 8 | 16 | 24 | 32) | (3, 32)) {
                return None;
            }
            format = Some((u16_at(body, 2)?, u32_at(body, 4)?));
        }
        data |= id == b"data";
        // Cut short.
        if body.len() < size as usize {
            return None;
        }
        at = at.checked_add(8 + size as usize + (size as usize & 1))?;
    }
    format.filter(|_| data)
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

/// Whether the file is whole Ogg pages and nothing else, each as it was written.
fn ogg_whole(mut rest: &[u8]) -> bool {
    while !rest.is_empty() {
        let Some(&segments) = rest.get(26).filter(|_| rest.starts_with(b"OggS")) else { return false };
        let head = 27 + usize::from(segments);
        let Some(table) = rest.get(27..head) else { return false };
        let length = head + table.iter().map(|&n| usize::from(n)).sum::<usize>();
        let Some((page, after)) = rest.split_at_checked(length) else { return false };
        if u32_at(page, 22) != Some(ogg_crc(page)) {
            return false;
        }
        rest = after;
    }
    true
}

/// Channels and sample rate from the first page of an Ogg Vorbis file.
fn vorbis(bytes: &[u8]) -> Option<(u16, u32)> {
    if bytes.get(..4) != Some(b"OggS") {
        return None;
    }
    let first = 27 + usize::from(*bytes.get(26)?);
    if bytes.get(first..first + 7) != Some(b"\x01vorbis") {
        return None;
    }
    Some((u16::from(*bytes.get(first + 11)?), u32_at(bytes, first + 12)?))
}

/// Whether the game takes the sound; the reason when it does not.
pub fn check(name: &str, bytes: &[u8]) -> Result<(), String> {
    if !valid_name(name) {
        return Err("its name may hold letters, digits, '_', '.' and '-'".to_string());
    }
    if bytes.len() > MAX_BYTES {
        return Err(format!("it is larger than {} MiB", MAX_BYTES >> 20));
    }
    let ogg = name.ends_with(".ogg");
    let found = if ogg { vorbis(bytes) } else { wav(bytes) };
    let Some((channels, rate)) = found else {
        return Err("it is no WAV file of plain (PCM) samples and no Ogg Vorbis file, or it is cut short".to_string());
    };
    if ogg && !ogg_whole(bytes) {
        return Err("it is damaged or cut short".to_string());
    }
    if !(1..=2).contains(&channels) {
        return Err("it must be mono or stereo".to_string());
    }
    if !(8000..=96000).contains(&rate) {
        return Err("its sample rate must be 8000 to 96000 Hz".to_string());
    }
    Ok(())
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
    }
}
