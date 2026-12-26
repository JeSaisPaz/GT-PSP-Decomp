import { xmlListDelete } from "gtts:data";

export function run(): GttsExampleResult {
  const good = xmlListDelete("makerlist", "ac");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "xmlListDelete failed: " + good.code };
  }
  const bad = xmlListDelete("", "ac");
  if (!bad.ok) {
    if (bad.code !== "invalid_table") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_table, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "empty table must fail" };
}
