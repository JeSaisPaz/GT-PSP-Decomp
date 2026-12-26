import { writeInt } from "gtts:unsafe/mem";

export function run(): GttsExampleResult {
  const written = writeInt("test_block", 0, 42);
  if (!written.ok) {
    return { ok: false, code: written.code, message: "writeInt failed" };
  }

  const bad = writeInt("missing_range", 0, 1);
  if (!bad.ok) {
    if (bad.code !== "unknown_range") {
      return { ok: false, code: bad.code, message: "expected unknown_range" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_range", message: "undeclared range must fail" };
}
