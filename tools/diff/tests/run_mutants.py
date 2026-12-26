#!/usr/bin/env python3
"""Negative-control mutation gate.

Generates deliberately broken rewrites under tools/diff/tests/mutants/ from
currently PASSing functions and asserts every mutant FAILs the differential
gate. Any mutant that PASSes (or errors) is a harness bug.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
MUT_DIR = ROOT / "tools/diff/tests/mutants"

# (id, rewrite path, [(old, new), ...])
MUTANTS = [
    ("v0_garage_add_owned", "rewrite/garage/car_collection_add_owned.c",
     [("\n    return 1;\n", "\n    return 2;\n")]),
    ("v0_volume_make_install_record", "rewrite/io/volume_make_install_record.c",
     [("\n    return 1;\n", "\n    return 2;\n")]),
    ("v0_volume_get_serial_low", "rewrite/io/volume_get_serial.c",
     [("| vol->serial_lo", "| (vol->serial_lo ^ 1u)")]),
    ("v1_volume_get_serial_high", "rewrite/io/volume_get_serial.c",
     [("vol->serial_hi << 32", "(vol->serial_hi ^ 1u) << 32")]),
    ("f0_r3_float_cell", "rewrite/r3_misc/misc_001731f4_float_cell_94.c",
     [("return self->cells_94[row * 22u + col];", "return self->cells_94[row * 22u + col] + 1.0f;")]),
    ("f0_r3_halved", "rewrite/r3_misc/misc_001735d8_halved_over_60.c",
     [("return gt_fpu_div(as_float, 60.0f);", "return gt_fpu_add(gt_fpu_div(as_float, 60.0f), 1.0f);")]),
    ("u64_a2a3_call_garage", "rewrite/garage/car_collection_add_owned.c",
     [("total = car_collection_car_total_code64(c, 0, (u32) code, (u32) (code >> 32));",
       "total = car_collection_car_total_code64(c, 0, (u32) code, (u32) (code >> 32) ^ 1u);")]),
    ("t0_arg_garage_count", "rewrite/garage/car_collection_add_owned.c",
     [("count = car_collection_record_count_at(c, unused, code_low, code_high, colour_index);",
       "count = car_collection_record_count_at(c, unused, code_low, code_high, colour_index + 1u);")]),
    ("t0_arg_garage_newly", "rewrite/garage/car_collection_add_newly.c",
     [("volatile u32 r = car_collection_list_add(c, c->newly_gained, code_low, code_high, (u8)colour);",
       "volatile u32 r = car_collection_list_add(c, c->newly_gained, code_low, code_high, (u8)(colour + 1u));")]),
    ("f12_arg_save_read", "rewrite/save/save_container_read.c",
     [("save_header_word_swap(buf, length, buf, 4, scale2);",
       "save_header_word_swap(buf, length, buf, 4, scale2 + 1.0f);")]),
    ("f12_arg_save_write", "rewrite/save/save_container_write.c",
     [("save_header_word_swap(buf + 4, payload_len + 4, buf + 4, 4, scale1);",
       "save_header_word_swap(buf + 4, payload_len + 4, buf + 4, 4, scale1 + 1.0f);")]),
    ("skip_store_volume_ctor", "rewrite/io/volume_ctor.c",
     [("    vol->limit = limit;\n", "")]),
    ("skip_store_mt_seed", "rewrite/save/save_mt_seed.c",
     [("    st->seed = seed;\n", "")]),
    ("skip_store_garage_record", "rewrite/garage/car_collection_add_owned.c",
     [("    record->car_id = (u16)code_low;\n", "")]),
    ("skip_store_save_write", "rewrite/save/save_container_write.c",
     [("    w[0] = GT_BSWAP32(time);\n", "")]),
    ("import_path_record", "rewrite/io/volume_make_install_record.c",
     [("gt_path_append(volume_install_dir(&path_a8), \"CONTENTS.DAT\");",
       "gt_path_append(volume_install_dir(&path_a8), \"CONTENTS.DAX\");")]),
    ("import_pointee_byte_record", "rewrite/io/volume_make_install_record.c",
     [("    if (sceIoGetstat(GT_LOAD_P(char, path_a8.buf), &st_100) < 0)",
       "    GT_LOAD_P(char, path_a8.buf)[0] = 'X';\n"
       "    if (sceIoGetstat(GT_LOAD_P(char, path_a8.buf), &st_100) < 0)")]),
    ("import_path_dir_size", "rewrite/io/volume_dir_size.c",
     [("sceIoDopen(path)", "sceIoDopen(\"MUTANT\")")]),
    ("wrong_ptr_arg_save_read", "rewrite/save/save_container_read.c",
     [("save_header_word_swap(buf + 4, length - 4, buf + 4, 4, scale1);",
       "save_header_word_swap(buf + 4, length - 4, buf + 4, 4, scale1);\n    (void)0;"),
      ("save_header_word_swap(buf, length, buf, 4, scale2);",
       "save_header_word_swap(buf + 4, length, buf, 4, scale2);")]),
    ("wrong_a3_rep_clone", "rewrite/garage/car_collection_add_owned.c",
     [("code = ((u64)code_high << 32) | code_low;",
       "code = ((u64)(code_high ^ 1u) << 32) | code_low;")]),
    # Shipped for weeks as a PASS: every capture has 0 as the depth to clear to.
    ("globals_clear_depth", "rewrite/p2r9g_b13_00/p2r9g_p2r9g_b13_00_00354218.c",
     [("gen_data_00568ec4 * gen_data_00568ec8",
       "GenBitsF32((u32) (gt_fpu_bits(gen_data_00568ec4) * gt_fpu_bits(gen_data_00568ec8)))")]),
    # Shipped as a PASS too: every capture has a one-element array, whose second element the byte step would miss.
    ("fields_array_step", "rewrite/r2_leaf_ptr/r2_leafp_00111db4_op.c",
     [("object = ((void *) object) + 4;", "object = ((void *) object) + 1;")]),
]


def build_mutant(mid, src_rel, edits):
    src = ROOT / src_rel
    text = src.read_text()
    for old, new in edits:
        if old not in text:
            raise RuntimeError(f"{mid}: pattern not found in {src_rel}: {old!r}")
        text = text.replace(old, new, 1)
    # Resolve quoted subsystem headers relative to the mutant directory.
    def include_sub(m):
        hdr = m.group(1)
        for cand in sorted((ROOT / "rewrite").glob(f"*/{hdr}")):
            return f'#include "../../../../{cand.relative_to(ROOT).as_posix()}"'
        return m.group(0)
    text = re.sub(r'#include\s+"([^"]+)"', include_sub, text)
    path = MUT_DIR / f"{mid}.c"
    path.write_text(text)
    return path


def main():
    MUT_DIR.mkdir(parents=True, exist_ok=True)
    paths = [build_mutant(mid, src, edits) for mid, src, edits in MUTANTS]
    stale = set(MUT_DIR.glob("*.c")) - set(paths)
    if stale:
        sys.exit(f"mutants not in the list: {sorted(p.name for p in stale)}")
    names = "\n".join(str(p.relative_to(ROOT)) for p in paths)
    work = ROOT / "work/diff/lists"
    work.mkdir(parents=True, exist_ok=True)
    listed = work / "r9_mutants.txt"
    listed.write_text(names + "\n")
    subprocess.run(["bash", "tools/diff/batch.sh", str(listed)], cwd=ROOT,
                   check=True, stdout=subprocess.DEVNULL)
    rows = [json.loads(line) for line in (ROOT / "work/diff/results/r9_mutants.jsonl").open()]
    results = []
    for (mid, src, _), r in zip(MUTANTS, rows):
        detail = (r["details"] or [{"detail": ""}])[0]["detail"][:180]
        results.append({"id": mid, "src": src, "status": r["status"], "detail": [r["failed_clauses"], detail]})
        print(f"{'KILL' if r['status'] == 'FAIL' else 'MISS'} {mid} {r['status']} {','.join(r['failed_clauses'])}")
    kills = sum(r["status"] == "FAIL" for r in results)
    print(f"mutant kill rate: {kills}/{len(MUTANTS)}")
    (MUT_DIR / "RESULTS.json").write_text(json.dumps(results, indent=2) + "\n")
    sys.exit(kills != len(MUTANTS))


if __name__ == "__main__":
    main()
