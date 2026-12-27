import { stringify } from "gtts:json";

export function run(): GttsExampleResult {
  const text = stringify({ course: "suzuka_east", laps: [83456, 82910], best: true });
  if (!text.ok) {
    return { ok: false, code: text.code, message: text.message };
  }

  const endless: float = 1.0 / 0.0;
  const bad = stringify(endless);
  if (!bad.ok && bad.code !== "invalid_value") {
    return { ok: false, code: bad.code, message: "expected invalid_value" };
  }
  return { ok: true, value: null };
}
