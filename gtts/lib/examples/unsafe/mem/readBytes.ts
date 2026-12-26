import { readBytes } from "gtts:unsafe/mem";

export function run(): GttsExampleResult {
  const read = readBytes("test_block", 0, 4);
  if (!read.ok) {
    return { ok: false, code: read.code, message: "readBytes failed" };
  }
  if (read.value.length !== 8) {
    return { ok: false, code: "out_of_range", message: "4 bytes must encode as 8 hex characters" };
  }

  const bad = readBytes("missing_range", 0, 1);
  if (!bad.ok) {
    if (bad.code !== "unknown_range") {
      return { ok: false, code: bad.code, message: "expected unknown_range" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_range", message: "undeclared range must fail" };
}
