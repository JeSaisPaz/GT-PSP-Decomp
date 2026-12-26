//! Applies the binary differences `tools/pcoptions/delta.mjs` makes (format described there) to the
//! player's own game files.

use crate::{CoreError, Result, sha256_hex};

pub const E_DELTA_FORMAT: &str = "E_DELTA_FORMAT";
/// The file is not the one the difference was made from.
pub const E_DELTA_SOURCE: &str = "E_DELTA_SOURCE";
pub const E_DELTA_RESULT: &str = "E_DELTA_RESULT";

/// Larger than any file a difference is made for.
const MAX_RESULT: usize = 16 << 20;

fn damaged() -> CoreError {
    CoreError::new(E_DELTA_FORMAT, "the difference file is damaged")
}

fn take<'a>(rest: &mut &'a [u8], len: usize) -> Result<&'a [u8]> {
    let (head, tail) = rest.split_at_checked(len).ok_or_else(damaged)?;
    *rest = tail;
    Ok(head)
}

fn number(rest: &mut &[u8]) -> Result<usize> {
    let bytes = take(rest, 4)?.try_into().map_err(|_| damaged())?;
    Ok(u32::from_le_bytes(bytes) as usize)
}

fn hex(bytes: &[u8]) -> String {
    bytes.iter().map(|b| format!("{b:02x}")).collect()
}

/// The result of `delta` on `source`, only if both SHA-256 sums match.
pub fn apply(delta: &[u8], source: &[u8]) -> Result<Vec<u8>> {
    let mut rest = delta;
    if take(&mut rest, 6)? != b"GTPD\n\x01" {
        return Err(damaged());
    }
    let source_sha = hex(take(&mut rest, 32)?);
    let result_sha = hex(take(&mut rest, 32)?);
    let size = number(&mut rest)?;
    if size > MAX_RESULT {
        return Err(damaged());
    }
    if sha256_hex(source) != source_sha {
        return Err(CoreError::new(
            E_DELTA_SOURCE,
            "the game file differs from the supported disc",
        ));
    }
    let mut result = Vec::with_capacity(size);
    while !rest.is_empty() {
        let piece = match take(&mut rest, 1)?[0] {
            0 => {
                let offset = number(&mut rest)?;
                let len = number(&mut rest)?;
                source
                    .get(offset..)
                    .and_then(|from| from.get(..len))
                    .ok_or_else(damaged)?
            }
            1 => {
                let len = number(&mut rest)?;
                take(&mut rest, len)?
            }
            _ => return Err(damaged()),
        };
        if piece.len() > size - result.len() {
            return Err(damaged());
        }
        result.extend_from_slice(piece);
    }
    if result.len() != size {
        return Err(damaged());
    }
    if sha256_hex(&result) != result_sha {
        return Err(CoreError::new(
            E_DELTA_RESULT,
            "the difference file does not give the expected result",
        ));
    }
    Ok(result)
}
