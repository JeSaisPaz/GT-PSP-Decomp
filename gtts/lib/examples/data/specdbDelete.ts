import { specdbDelete } from "gtts:data";

export function run(): GttsExampleResult {
  const good = specdbDelete("GENERIC_CAR", "ka_01");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "specdbDelete failed: " + good.code };
  }
  const bad = specdbDelete("GENERIC_CAR", "");
  if (!bad.ok) {
    if (bad.code !== "invalid_row") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_row, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "empty row id must fail" };
}
