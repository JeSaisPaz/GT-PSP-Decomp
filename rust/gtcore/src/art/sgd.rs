//! `SGXD` sound banks (`sound_gt/se/*.sgd`): mono PS-ADPCM waves, played by named sequences.

use std::collections::BTreeSet;

use super::{bad, c_str, le32};
use crate::Result;

/// One sound of a bank, mono.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Wave {
    pub name: String,
    pub rate: u32,
    pub pcm: Vec<i16>,
}

/// The bank's sounds under the names the game plays them by. A sound of two waves (left and
/// right) is mixed to mono. A bank whose sequences do not account for every wave gives the
/// waves themselves, named by number.
pub fn sgd_waves(bytes: &[u8]) -> Result<Vec<Wave>> {
    if !bytes.starts_with(b"SGXD") {
        return Err(bad("not an SGXD bank"));
    }
    let data = le32(bytes, 8)? as usize;
    let (mut waves, mut sequences) = (None, None);
    let mut at = 0x10;
    // Chunks: tag, size, body.
    while let Some(tag) = bytes.get(at..at + 4) {
        match tag {
            b"WAVE" => waves = Some(at),
            b"SEQD" => sequences = Some(at),
            b"RGND" | b"BUSS" => {}
            _ => break,
        }
        at += 8 + le32(bytes, at + 4)? as usize;
    }
    let waves = waves.ok_or_else(|| bad("SGXD without a WAVE chunk"))?;

    let count = le32(bytes, waves + 12)? as usize;
    if count > bytes.len() / 56 {
        return Err(bad("SGXD wave count out of bounds"));
    }
    let mut decoded = Vec::with_capacity(count);
    for i in 0..count {
        let entry = waves + 16 + 56 * i;
        let kind = bytes.get(entry + 8..entry + 10).ok_or_else(|| bad("SGXD truncated"))?;
        if kind != [3, 1] {
            return Err(bad("SGXD wave is not mono PS-ADPCM"));
        }
        let rate = le32(bytes, entry + 12)?;
        let samples = le32(bytes, entry + 32)? as usize;
        let size = le32(bytes, entry + 44)? as usize;
        let start = data + le32(bytes, entry + 48)? as usize;
        let blocks = bytes.get(start..start + size).ok_or_else(|| bad("SGXD wave data out of bounds"))?;
        let mut pcm = adpcm(blocks);
        pcm.truncate(samples);
        decoded.push(Wave { name: i.to_string(), rate, pcm });
    }

    let Some(named) = sequences.and_then(|at| sequence_voices(bytes, at).ok()) else {
        return Ok(decoded);
    };
    // Voice numbers run through the bank in wave order.
    let voices: Vec<u8> = named.iter().flat_map(|(_, v)| v.iter().copied()).collect::<BTreeSet<_>>().into_iter().collect();
    if voices.len() != decoded.len() {
        return Ok(decoded);
    }
    Ok(named
        .into_iter()
        .filter(|(_, v)| !v.is_empty())
        .map(|(name, used)| {
            let parts: Vec<&Wave> = used.iter().map(|n| &decoded[voices.binary_search(n).expect("collected above")]).collect();
            let length = parts.iter().map(|w| w.pcm.len()).max().unwrap_or(0);
            let pcm = (0..length)
                .map(|i| {
                    let sum: i32 = parts.iter().map(|w| i32::from(w.pcm.get(i).copied().unwrap_or(0))).sum();
                    (sum / parts.len() as i32) as i16
                })
                .collect();
            Wave { name, rate: parts[0].rate, pcm }
        })
        .collect())
}

/// `(name, voice numbers)` of every sequence of a `SEQD` chunk.
fn sequence_voices(bytes: &[u8], chunk: usize) -> Result<Vec<(String, BTreeSet<u8>)>> {
    let count = le32(bytes, chunk + 12)? as usize;
    if count > bytes.len() / 4 {
        return Err(bad("SGXD sequence count out of bounds"));
    }
    (0..count)
        .map(|i| {
            let record = le32(bytes, chunk + 16 + 4 * i)? as usize;
            let sequence = le32(bytes, record + 8)? as usize;
            let name = c_str(bytes, le32(bytes, sequence + 4)? as usize)?;
            let length = le32(bytes, sequence + 16)? as usize;
            let commands = bytes.get(sequence + 20..sequence + 20 + length).ok_or_else(|| bad("SGXD sequence out of bounds"))?;
            // `D0 01 n` starts voice n.
            let voices = commands.windows(3).filter(|w| w[0] == 0xD0 && w[1] == 1).map(|w| w[2]).collect();
            Ok((name.to_string(), voices))
        })
        .collect()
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
