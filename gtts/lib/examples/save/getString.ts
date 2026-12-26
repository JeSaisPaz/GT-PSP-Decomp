import { getString, setString } from "gtts:save";

export function run(): GttsExampleResult {
  const stored = setString("profile.name", "Club Driver");
  if (!stored.ok) return { ok: false, code: stored.code, message: "setString failed" };
  const read = getString("profile.name");
  if (!read.ok) return { ok: false, code: read.code, message: "getString failed" };
  if (read.value !== "Club Driver") return { ok: false, code: "invalid_value", message: "string round-trip mismatch" };
  const bad = getString("");
  if (!bad.ok) {
    if (bad.code !== "invalid_key") return { ok: false, code: bad.code, message: "expected invalid_key" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_key", message: "empty key must fail" };
}
