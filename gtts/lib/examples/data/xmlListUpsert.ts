import { xmlListUpsert } from "gtts:data";

export function run(): GttsExampleResult {
  const good = xmlListUpsert("makerlist", "ac", { "car_count": 1 });
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "xmlListUpsert failed: " + good.code };
  }
  const bad = xmlListUpsert("makerlist", "", { "car_count": 1 });
  if (!bad.ok) {
    if (bad.code !== "invalid_key") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_key, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "empty key must fail" };
}
