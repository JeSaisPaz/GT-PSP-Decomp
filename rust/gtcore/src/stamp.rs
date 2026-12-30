//! The mark of a file converted from a player's disc image. The launcher sets it on every such file it keeps;
//! packing, the Workshop and the Studio refuse what carries it.

const TEXT: &[u8; 16] = b"made from a disc";
/// A PNG's signature and IHDR, behind which the mark's chunk goes.
const PNG_HEAD: usize = 33;
const PNG_MAGIC: &[u8] = b"\x89PNG\r\n\x1a\n";

/// The picture with the mark in a `tEXt` chunk; `None` if it is no PNG.
pub fn png(picture: &[u8]) -> Option<Vec<u8>> {
    if picture.len() < PNG_HEAD || !picture.starts_with(PNG_MAGIC) || &picture[12..16] != b"IHDR" {
        return None;
    }
    let mut chunk = b"tEXtGTBeyond\0".to_vec();
    chunk.extend(TEXT);
    let mut out = picture[..PNG_HEAD].to_vec();
    out.extend((chunk.len() as u32 - 4).to_be_bytes());
    out.extend(&chunk);
    out.extend(crc32fast::hash(&chunk).to_be_bytes());
    out.extend(&picture[PNG_HEAD..]);
    Some(out)
}

/// The sound with the mark in a chunk of its own, the first one: whoever looks only at a file's start finds it, and
/// whatever stands at the sound's end stays in step. `None` if it is no WAV file.
pub fn wav(sound: &[u8]) -> Option<Vec<u8>> {
    if sound.get(..4) != Some(b"RIFF") || sound.get(8..12) != Some(b"WAVE") {
        return None;
    }
    // "gtbd", its length and the text.
    let added = 8 + TEXT.len();
    let size = u32::from_le_bytes(sound[4..8].try_into().expect("4 bytes")).checked_add(added as u32)?;
    let mut out = Vec::with_capacity(sound.len() + added);
    out.extend(b"RIFF");
    out.extend(size.to_le_bytes());
    out.extend(b"WAVEgtbd");
    out.extend((TEXT.len() as u32).to_le_bytes());
    out.extend(TEXT);
    out.extend(&sound[12..]);
    Some(out)
}

/// Whether `file` carries the mark: a picture, a sound, or a track (of which the first 28 bytes are enough).
pub fn marked(file: &[u8]) -> bool {
    if file.starts_with(b"gttrack\0") {
        return file.get(24).is_some_and(|flags| flags & 1 != 0);
    }
    let png = file.starts_with(PNG_MAGIC);
    let wav = file.get(..4) == Some(b"RIFF") && file.get(8..12) == Some(b"WAVE");
    if !png && !wav {
        return false;
    }
    let mut at = if png { 8 } else { 12 };
    while let Some(head) = file.get(at..at + 8) {
        let (name, size) = if png {
            (&head[4..8], &head[..4])
        } else {
            (&head[..4], &head[4..8])
        };
        let size: [u8; 4] = size.try_into().expect("4 bytes");
        let size = if png {
            u32::from_be_bytes(size)
        } else {
            u32::from_le_bytes(size)
        } as usize;
        let body = &file[at + 8..];
        let body = &body[..body.len().min(size)];
        let found = match name {
            b"tEXt" if png => body.strip_prefix(b"GTBeyond\0") == Some(TEXT),
            b"gtbd" if wav => body == TEXT,
            _ => false,
        };
        if found {
            return true;
        }
        // A PNG chunk ends with its checksum, a WAV chunk at an even place.
        at = match at.checked_add(8 + size + if png { 4 } else { size % 2 }) {
            Some(next) => next,
            None => break,
        };
    }
    false
}

#[cfg(test)]
mod tests {
    use super::*;

    /// Our reader takes a few stray bytes at a sound's end; the mark must not end up behind them.
    #[test]
    fn stray_bytes_at_a_sounds_end_do_not_hide_the_mark() {
        for stray in 0..12 {
            let mut sound = b"RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x40\x1f\0\0\x40\x1f\0\0\x01\0\x08\0data\x04\0\0\0\x80\x80\x80\x80".to_vec();
            sound.resize(sound.len() + stray, 0);
            let size = sound.len() as u32 - 8;
            sound[4..8].copy_from_slice(&size.to_le_bytes());
            if crate::sound::check("a.wav", &sound).is_err() {
                continue;
            }
            let made = wav(&sound).unwrap();
            assert!(marked(&made), "{stray}");
            crate::sound::check("a.wav", &made).unwrap_or_else(|why| panic!("{stray}: {why}"));
        }
    }

    #[test]
    fn a_marked_file_is_still_read_and_is_told_apart() {
        let mut picture = Vec::new();
        let mut encoder = png::Encoder::new(&mut picture, 2, 2);
        encoder.set_color(png::ColorType::Rgba);
        encoder.write_header().unwrap().write_image_data(&[7; 16]).unwrap();
        // 8-bit mono, 8000 Hz, three samples: an odd length.
        let mut sound =
            b"RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x40\x1f\0\0\x40\x1f\0\0\x01\0\x08\0data\x03\0\0\0\x80\x80\x80"
                .to_vec();
        let size = sound.len() as u32 - 8;
        sound[4..8].copy_from_slice(&size.to_le_bytes());
        for (plain, marked_one) in [(&picture, png(&picture).unwrap()), (&sound, wav(&sound).unwrap())] {
            assert!(!marked(plain) && marked(&marked_one));
            // Cut anywhere, it is answered.
            (0..marked_one.len()).for_each(|end| {
                marked(&marked_one[..end]);
            });
        }
        crate::picture::check("a", &png(&picture).unwrap()).unwrap();
        crate::sound::check("a.wav", &wav(&sound).unwrap()).unwrap();
        assert!(png(&sound).is_none() && wav(&picture).is_none());
        let mut track = [0; 56];
        track[..8].copy_from_slice(b"gttrack\0");
        assert!(!marked(&track));
        track[24] = 1;
        assert!(marked(&track));
    }
}
