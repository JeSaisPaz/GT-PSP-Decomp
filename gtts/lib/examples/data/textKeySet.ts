import { textKeySet } from "gtts:data";

export function run(): GttsExampleResult {
  const good = textKeySet("UnistrDB", "4", "6400");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "textKeySet failed: " + good.code };
  }
  const bad = textKeySet("UnistrDB", "", "text");
  if (!bad.ok) {
    if (bad.code !== "invalid_key") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_key, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "empty key must fail" };
}
