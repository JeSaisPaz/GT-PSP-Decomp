//! `SGXD` sound banks (`sound_gt/se/*.sgd`): mono PS-ADPCM waves, tuned by the tones of a `RGND`
//! chunk and played by the named sequences of a `SEQD` chunk. What the fields mean is read from the
//! game's own player (`sgxseq.c` at 002e0bb0, `sgxport.c` at 002e38e8, the voice volume at 002eb1d0).

use super::{bad, c_str, le16, le32};
use crate::Result;

/// One sound of a bank as the game plays it: at its pitch, at its loudness, left and right.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Wave {
    pub name: String,
    pub rate: u32,
    pub pcm: Vec<[i16; 2]>,
}

/// The named sounds of a bank whose sequences only start voices, all at once, and set their
/// volume and pan, like the menu's (`gtpspsys.sgd`).
pub fn sgd_waves(bytes: &[u8]) -> Result<Vec<Wave>> {
    if !bytes.starts_with(b"SGXD") {
        return Err(bad("not an SGXD bank"));
    }
    let bank = Bank {
        bytes,
        data: le32(bytes, 8)? as usize,
        tones: chunk(bytes, b"RGND")?,
        sequences: chunk(bytes, b"SEQD")?,
        waves: chunk(bytes, b"WAVE")?,
    };
    let count = le32(bytes, bank.sequences + 12)? as usize;
    if count > bytes.len() / 4 {
        return Err(bad("SGXD sequence count out of bounds"));
    }
    (0..count).map(|i| bank.sound(i)).collect()
}

/// Where the chunk `tag` starts. Chunks are tag, size, body.
fn chunk(bytes: &[u8], tag: &[u8; 4]) -> Result<usize> {
    let mut at = 0x10;
    while let Some(found) = bytes.get(at..at + 4).filter(|t| [b"RGND", b"SEQD", b"WAVE", b"BUSS"].iter().any(|k| *k == t)) {
        if found == tag {
            return Ok(at);
        }
        at += 8 + le32(bytes, at + 4)? as usize;
    }
    Err(bad(format!("SGXD without a {} chunk", tag.escape_ascii())))
}

/// A voice a sequence starts; volumes are 4096 for full.
struct Voice {
    id: i32,
    program: i32,
    key: i32,
    velocity: i32,
    volume: i32,
    /// -1024 hard left, 0 the middle, 1024 hard right.
    pan: i32,
}

struct Bank<'a> {
    bytes: &'a [u8],
    data: usize,
    tones: usize,
    sequences: usize,
    waves: usize,
}

impl Bank<'_> {
    fn sound(&self, index: usize) -> Result<Wave> {
        let word = |at: usize| le32(self.bytes, at).map(|v| v as usize);
        let sequence = word(word(self.sequences + 16 + 4 * index)? + 8)?;
        let name = c_str(self.bytes, word(sequence + 4)?)?;
        let commands = self.bytes.get(sequence + 20..).and_then(|b| b.get(..word(sequence + 16).ok()?));
        let mut sound = Wave { name: name.to_string(), rate: 0, pcm: Vec::new() };
        for voice in voices(commands.ok_or_else(|| bad("SGXD sequence out of bounds"))?)? {
            self.mix(&voice, &mut sound)?;
        }
        Ok(sound)
    }

    /// Adds the tones of the voice's program that have its key.
    fn mix(&self, voice: &Voice, sound: &mut Wave) -> Result<()> {
        // A program is {count, offset of its tones}.
        let program = usize::try_from(voice.program).map_err(|_| bad("SGXD program out of bounds"))?;
        if program >= le32(self.bytes, self.tones + 12)? as usize {
            return Err(bad("SGXD program out of bounds"));
        }
        let mut tone = le32(self.bytes, self.tones + 20 + 8 * program)? as usize;
        for _ in 0..le32(self.bytes, self.tones + 16 + 8 * program)? {
            let record = self.bytes.get(tone..tone + 0x38).ok_or_else(|| bad("SGXD tone out of bounds"))?;
            tone += (le32(record, 8)? as usize).max(record.len());
            if !(i32::from(record[0x18])..=i32::from(record[0x19])).contains(&voice.key) {
                continue;
            }
            // Bit 0: one volume for a mono wave; bit 1: no tuning; bit 2: a wave the player makes itself.
            if le32(record, 0)? & 7 != 1 {
                return Err(bad("unsupported SGXD tone"));
            }
            let (rate, pcm) = self.wave(le32(record, 0x34)? as usize)?;
            // The wave has its own pitch at the root key; the fine tuning is in 1/128 of a semitone.
            let semitones = f64::from(voice.key - i32::from(record[0x1C])) + f64::from(record[0x1D] as i8) / 128.0;
            let factor = f64::from(le16(record, 0x1E)?) / 4096.0;
            let rate = (f64::from(rate) * factor * 2f64.powf(semitones / 12.0)).round() as u32;
            if sound.rate != 0 && sound.rate != rate {
                return Err(bad("SGXD sound with waves of two rates"));
            }
            sound.rate = rate;

            let volume = [voice.velocity, i32::from(le16(record, 0x20)? as i16), voice.volume]
                .iter()
                .map(|&v| f64::from(v) / 4096.0)
                .product::<f64>();
            let angle = f64::from(voice.pan + i32::from(le16(record, 0x22)? as i16)) / 4096.0 * std::f64::consts::PI;
            let (left, right) = ((std::f64::consts::FRAC_PI_4 + angle).cos(), (std::f64::consts::FRAC_PI_4 + angle).sin());
            if sound.pcm.len() < pcm.len() {
                sound.pcm.resize(pcm.len(), [0; 2]);
            }
            for (out, sample) in sound.pcm.iter_mut().zip(pcm) {
                for (out, side) in out.iter_mut().zip([left, right]) {
                    *out = out.saturating_add((f64::from(sample) * volume * side).round() as i16);
                }
            }
        }
        Ok(())
    }

    /// The rate and samples of a wave.
    fn wave(&self, index: usize) -> Result<(u32, Vec<i16>)> {
        if index >= le32(self.bytes, self.waves + 12)? as usize {
            return Err(bad("SGXD wave out of bounds"));
        }
        let entry = self.waves + 16 + 56 * index;
        let kind = self.bytes.get(entry + 8..entry + 10).ok_or_else(|| bad("SGXD truncated"))?;
        if kind != [3, 1] {
            return Err(bad("SGXD wave is not mono PS-ADPCM"));
        }
        let size = le32(self.bytes, entry + 44)? as usize;
        let start = self.data + le32(self.bytes, entry + 48)? as usize;
        let blocks = self.bytes.get(start..start + size).ok_or_else(|| bad("SGXD wave data out of bounds"))?;
        let mut pcm = adpcm(blocks);
        pcm.truncate(le32(self.bytes, entry + 32)? as usize);
        Ok((le32(self.bytes, entry + 12)?, pcm))
    }
}

/// The voices of a sequence: commands of one byte from 0xA0 on, each with its numbers.
fn voices(commands: &[u8]) -> Result<Vec<Voice>> {
    let mut voices: Vec<Voice> = Vec::new();
    let mut at = 0;
    while let Some(&command) = commands.get(at) {
        at += 1;
        let mut numbers = Vec::new();
        while let Some(&kind) = commands.get(at).filter(|&&b| b < 0xA0) {
            // `0n` and `1n` (negative): n bytes of two decimal digits each. The others are made at play time.
            let digits = commands.get(at + 1..at + 1 + usize::from(kind & 0xF)).ok_or_else(|| bad("SGXD sequence truncated"))?;
            if kind >= 0x20 || digits.len() > 4 {
                return Err(bad("unsupported number in an SGXD sequence"));
            }
            let value = digits.iter().fold(0, |sum, &b| sum * 100 + i32::from(b >> 4) * 10 + i32::from(b & 0xF));
            numbers.push(if kind >= 0x10 { -value } else { value });
            at += 1 + digits.len();
        }
        let number = |i: usize| numbers.get(i).copied().unwrap_or(0);
        match command {
            0xD0 => voices.push(Voice {
                id: number(0),
                program: number(1),
                key: number(2),
                velocity: numbers.get(3).copied().unwrap_or(4096),
                volume: 4096,
                pan: 0,
            }),
            0xC0 => {
                for voice in voices.iter_mut().filter(|v| v.id == number(0)) {
                    match number(1) {
                        0 => voice.volume = number(2),
                        1 => voice.pan = number(2),
                        _ => return Err(bad("unsupported SGXD voice setting")),
                    }
                }
            }
            0xFF => break,
            _ => return Err(bad(format!("unsupported SGXD sequence command {command:02X}"))),
        }
    }
    Ok(voices)
}

/// PS-ADPCM: 16-byte blocks of a shift/filter byte, a flag byte and 28 four-bit samples.
fn adpcm(blocks: &[u8]) -> Vec<i16> {
    const FILTERS: [(i32, i32); 5] = [(0, 0), (60, 0), (115, -52), (98, -55), (122, -60)];
    let (mut h1, mut h2) = (0i32, 0i32);
    let mut pcm = Vec::with_capacity(blocks.len() / 16 * 28);
    for block in blocks.chunks_exact(16) {
        let shift = block[0] & 0xF;
        let (a, b) = FILTERS[usize::from(block[0] >> 4).min(4)];
        for &pair in &block[2..] {
            for nibble in [pair & 0xF, pair >> 4] {
                let raw = i32::from((u16::from(nibble) << 12) as i16) >> shift;
                let sample = (raw + ((h1 * a + h2 * b + 32) >> 6)).clamp(-32768, 32767);
                (h2, h1) = (h1, sample);
                pcm.push(sample as i16);
            }
        }
    }
    pcm
}
