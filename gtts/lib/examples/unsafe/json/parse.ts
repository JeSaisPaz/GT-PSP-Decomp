import { parse } from "gtts:unsafe/json";

export function run(): GttsExampleResult {
  const parsed = parse("{\"answer\": 42, \"ok\": true}");
  if (!parsed.ok) {
    return { ok: false, code: parsed.code, message: "parse failed" };
  }

  const bad = parse("{");
  if (!bad.ok) {
    if (bad.code !== "invalid_json") {
      return { ok: false, code: bad.code, message: "expected invalid_json" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_json", message: "malformed JSON must fail" };
}
