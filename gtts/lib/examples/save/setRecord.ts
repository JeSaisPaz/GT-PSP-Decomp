import { getRecord, setRecord } from "gtts:save";

export function run(): GttsExampleResult {
  const stored = setRecord("best_lap", { lap: 42, seconds: 83, clean: true });
  if (!stored.ok) return { ok: false, code: stored.code, message: "setRecord failed" };
  const read = getRecord("best_lap");
  if (!read.ok) return { ok: false, code: read.code, message: "getRecord failed" };
  if (read.value.seconds !== 83 || read.value.clean !== true) {
    return { ok: false, code: "invalid_value", message: "record value mismatch" };
  }
  const bad = setRecord("bad_record", { "bad field": 1 });
  if (!bad.ok) {
    if (bad.code !== "invalid_value") return { ok: false, code: bad.code, message: "expected invalid_value" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_value", message: "invalid field name must fail" };
}
