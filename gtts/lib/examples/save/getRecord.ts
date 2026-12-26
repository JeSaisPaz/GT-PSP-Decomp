import { getRecord, setRecord } from "gtts:save";

export function run(): GttsExampleResult {
  const stored = setRecord("season", { round: 2, wins: 3, active: true, name: "Club Cup" });
  if (!stored.ok) return { ok: false, code: stored.code, message: "setRecord failed" };
  const read = getRecord("season");
  if (!read.ok) return { ok: false, code: read.code, message: "getRecord failed" };
  if (read.value.round !== 2 || read.value.active !== true || read.value.name !== "Club Cup") {
    return { ok: false, code: "invalid_value", message: "record round-trip mismatch" };
  }
  const bad = getRecord("missing.record");
  if (!bad.ok) {
    if (bad.code !== "key_not_found") return { ok: false, code: bad.code, message: "expected key_not_found" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "key_not_found", message: "missing record must fail" };
}
