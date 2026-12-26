import { parse } from "gtts:unsafe/json";

export function main(): GttsExampleResult {
  const parsed = parse("{\"ok\": true}");
  if (!parsed.ok) {
    return { ok: false, code: parsed.code, message: "parse failed" };
  }
  return { ok: true, value: null };
}
