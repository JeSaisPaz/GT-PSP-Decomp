import { getInt, setInt } from "gtts:save";

export function run(): GttsExampleResult {
  const stored = setInt("stats.wins", 7);
  if (!stored.ok) return { ok: false, code: stored.code, message: "setInt failed" };
  const read = getInt("stats.wins");
  if (!read.ok) return { ok: false, code: read.code, message: "getInt failed" };
  if (read.value !== 7) return { ok: false, code: "invalid_value", message: "stored int mismatch" };
  const bad = setInt("Bad Key", 1);
  if (!bad.ok) {
    if (bad.code !== "invalid_key") return { ok: false, code: bad.code, message: "expected invalid_key" };
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_key", message: "invalid key must fail" };
}
