import { getString, setString } from "gtts:save";

export function run(): GttsExampleResult {
  const stored = setString("championship.title", "Club Cup");
  if (!stored.ok) return { ok: false, code: stored.code, message: "setString failed" };
  const read = getString("championship.title");
  if (!read.ok) return { ok: false, code: read.code, message: "getString failed" };
  if (read.value !== "Club Cup") return { ok: false, code: "invalid_value", message: "stored value mismatch" };
  const bad = setString("", "value");
  if (!bad.ok) {
    if (bad.code !== "invalid_key") return { ok: false, code: bad.code, message: "expected invalid_key" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_key", message: "empty key must fail" };
}
