import { getInt, setInt } from "gtts:save";

export function run(): GttsExampleResult {
  const stored = setInt("championship.round", 2);
  if (!stored.ok) return { ok: false, code: stored.code, message: "setInt failed" };
  const read = getInt("championship.round");
  if (!read.ok) return { ok: false, code: read.code, message: "getInt failed" };
  if (read.value !== 2) return { ok: false, code: "invalid_value", message: "int round-trip mismatch" };
  const bad = getInt("missing.key");
  if (!bad.ok) {
    if (bad.code !== "key_not_found") return { ok: false, code: bad.code, message: "expected key_not_found" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "key_not_found", message: "missing key must fail" };
}
