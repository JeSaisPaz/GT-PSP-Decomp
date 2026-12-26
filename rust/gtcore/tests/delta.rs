use gtcore::delta::{E_DELTA_FORMAT, E_DELTA_RESULT, E_DELTA_SOURCE, apply};
use gtcore::sha256_hex;

const SOURCE: &[u8] = b"The quick brown fox jumps over the lazy dog.";
const RESULT: &[u8] = b"The quick brown fox jumps over the lazy dog. Twice!";

fn hex(text: &str) -> Vec<u8> {
    (0..text.len())
        .step_by(2)
        .map(|i| u8::from_str_radix(&text[i..i + 2], 16).unwrap())
        .collect()
}

/// The bytes tools/pcoptions/delta.mjs makes (tools/pcoptions/tests/delta.test.mjs pins them too).
fn delta() -> Vec<u8> {
    hex(&[
        "475450440a01",
        &sha256_hex(SOURCE),
        &sha256_hex(RESULT),
        "33000000",
        "00000000002c000000",
        "010700000020547769636521",
    ]
    .concat())
}

#[test]
fn applies_to_the_file_it_was_made_from() {
    assert_eq!(apply(&delta(), SOURCE).unwrap(), RESULT);
}

#[test]
fn refuses_another_file() {
    let mut other = SOURCE.to_vec();
    other[0] ^= 1;
    assert_eq!(apply(&delta(), &other).unwrap_err().code, E_DELTA_SOURCE);
}

#[test]
fn refuses_damaged_deltas() {
    let good = delta();
    let code = |bytes: &[u8]| apply(bytes, SOURCE).unwrap_err().code;
    assert_eq!(code(b""), E_DELTA_FORMAT);
    assert_eq!(code(&good[..40]), E_DELTA_FORMAT);
    assert_eq!(code(&good[..good.len() - 1]), E_DELTA_FORMAT);
    let changed = |at: usize, with: &[u8]| {
        let mut bytes = good.clone();
        bytes[at..at + with.len()].copy_from_slice(with);
        bytes
    };
    assert_eq!(code(&changed(0, b"X")), E_DELTA_FORMAT);
    // A length no file has must not be allocated, whatever file it is applied to.
    assert_eq!(code(&changed(70, &[0xff; 4])), E_DELTA_FORMAT);
    assert_eq!(apply(&changed(70, &[0xff; 4]), b"another file").unwrap_err().code, E_DELTA_FORMAT);
    // Unknown operation; a copy past the source; a copy longer than the promised result.
    assert_eq!(code(&changed(74, &[7])), E_DELTA_FORMAT);
    assert_eq!(code(&changed(75, &[0xff; 4])), E_DELTA_FORMAT);
    assert_eq!(code(&changed(79, &[0xff; 4])), E_DELTA_FORMAT);
    // Well formed, but not the promised bytes.
    assert_eq!(code(&changed(good.len() - 1, b"?")), E_DELTA_RESULT);
}
