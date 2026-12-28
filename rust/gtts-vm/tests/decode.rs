use std::fs;
use std::io::Write;
use std::path::PathBuf;

use gtts_vm::decode_module;

fn repo_root() -> PathBuf {
    let manifest = PathBuf::from(env!("CARGO_MANIFEST_DIR"));
    manifest.parent().unwrap().parent().unwrap().to_path_buf()
}

/// The list of the disc's modules (tools/adhoc/adc_dump.py); `None`, and a line saying so, without the disc.
fn disc_audit(root: &std::path::Path) -> Option<String> {
    let path = root.join("work/adhoc/adc_audit.tsv");
    if !path.exists() {
        // Not eprintln!: the test harness would swallow it, and a skip must be seen.
        let _ = writeln!(std::io::stderr(), "SKIPPED: no {} (needs the disc)", path.display());
        return None;
    }
    Some(fs::read_to_string(path).expect("audit tsv"))
}

#[test]
fn all_71_shipped_modules_decode_with_zero_diffs() {
    let root = repo_root();
    let Some(audit) = disc_audit(&root) else { return };
    let mut rows = 0usize;
    for (line_no, line) in audit.lines().enumerate() {
        if line_no == 0 || line.trim().is_empty() {
            continue;
        }
        let cols: Vec<&str> = line.split('\t').collect();
        assert_eq!(cols.len(), 8, "audit row columns: {}", line);
        let rel = cols[0];
        let bytes: usize = cols[1].parse().unwrap();
        let symbols: usize = cols[2].parse().unwrap();
        let frames: usize = cols[3].parse().unwrap();
        let instructions: usize = cols[4].parse().unwrap();
        let gaps: usize = cols[5].parse().unwrap();
        let overlaps: usize = cols[6].parse().unwrap();
        let status = cols[7];
        assert_eq!(status, "OK");
        let data = fs::read(root.join(rel)).unwrap_or_else(|e| panic!("read {}: {}", rel, e));
        let module = decode_module(&data).unwrap_or_else(|e| panic!("decode {}: {}", rel, e));
        assert_eq!(module.byte_length, bytes, "{} bytes", rel);
        assert_eq!(module.symbols.len(), symbols, "{} symbols", rel);
        assert_eq!(module.frame_count(), frames, "{} frames", rel);
        assert_eq!(module.instruction_count(), instructions, "{} instructions", rel);
        assert_eq!(module.gaps, gaps, "{} gaps", rel);
        assert_eq!(module.overlaps, overlaps, "{} overlaps", rel);
        assert_eq!(module.version, 12, "{} version", rel);
        assert_eq!(module.version_text, "012", "{} version text", rel);
        // Every instruction opcode must decode to one of the 67 known opcodes.
        assert!(module.instruction_count() > 0, "{} empty", rel);
        rows += 1;
    }
    assert_eq!(rows, 71, "expected all 71 shipped modules");
}

#[test]
fn shipped_opcode_usage_matches_note_16() {
    use gtts_vm::FrameDef;
    use std::collections::BTreeSet;
    fn walk(frame: &FrameDef, used: &mut BTreeSet<u8>) {
        for ins in &frame.instructions {
            used.insert(ins.op as u8);
            if let Some(child) = &ins.child {
                walk(child, used);
            }
        }
    }
    let root = repo_root();
    let Some(audit) = disc_audit(&root) else { return };
    let mut used = BTreeSet::new();
    for (i, line) in audit.lines().enumerate() {
        if i == 0 || line.trim().is_empty() {
            continue;
        }
        let rel = line.split('\t').next().unwrap();
        let data = fs::read(root.join(rel)).unwrap();
        let module = decode_module(&data).unwrap();
        walk(&module.root, &mut used);
    }
    assert_eq!(used.len(), 51, "51 opcodes used by shipped scripts");
    let unused: BTreeSet<u8> = (0u8..67).filter(|op| !used.contains(op)).collect();
    let expected: BTreeSet<u8> = [0x00, 0x01, 0x10, 0x11, 0x12, 0x13, 0x17, 0x18, 0x1b, 0x1f, 0x23, 0x2a, 0x2e, 0x3a, 0x3c, 0x42]
        .into_iter()
        .collect();
    assert_eq!(unused, expected, "16 unused opcodes must match note 16");
}

#[test]
fn malformed_inputs_are_typed_errors_not_panics() {
    assert!(decode_module(b"").is_err());
    assert!(decode_module(b"NOPE012\0").is_err());
    assert!(decode_module(b"ADCHxyz\0").is_err());
    let mut truncated = b"ADCH012\0".to_vec();
    truncated.extend_from_slice(&[0x00]);
    assert!(decode_module(&truncated).is_err());
    // Unknown opcode byte in a minimal frame (has_debug=0, version=12, source-less, has_rest=1 byte,
    // 0 params, 0 captured, unknown, stack/local/static, 1 instruction, opcode 0xff).
    let mut bad = b"ADCH012\0".to_vec();
    bad.push(0); // symbol table count = 0 (v12)
    bad.push(0); // has_debug
    bad.push(12); // frame version
    bad.push(0); // has_rest
    bad.extend_from_slice(&0u32.to_le_bytes()); // params
    bad.extend_from_slice(&0u32.to_le_bytes()); // captured
    bad.extend_from_slice(&0u32.to_le_bytes()); // unknown
    bad.extend_from_slice(&0u32.to_le_bytes()); // stack
    bad.extend_from_slice(&1u32.to_le_bytes()); // local
    bad.extend_from_slice(&0u32.to_le_bytes()); // static
    bad.extend_from_slice(&1u32.to_le_bytes()); // instructions
    bad.push(0xff);
    let err = decode_module(&bad).expect_err("unknown opcode must fail");
    assert_eq!(err.code(), "UNKNOWN_OPCODE");
}
