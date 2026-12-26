import { readInt } from "gtts:unsafe/mem";

export function run(): GttsExampleResult {
  const read = readInt("test_block", 0);
  if (!read.ok) {
    return { ok: false, code: read.code, message: "readInt failed" };
  }

  const bad = readInt("missing_range", 0);
  if (!bad.ok) {
    if (bad.code !== "unknown_range") {
      return { ok: false, code: bad.code, message: "expected unknown_range" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_range", message: "undeclared range must fail" };
}
