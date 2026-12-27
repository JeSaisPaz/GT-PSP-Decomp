import { getInt, setInt } from "gtts:save";

export function run(): GttsExampleResult {
  setInt("races", 12);
  const r = getInt("races");
  if (!r.ok) return { ok: false, code: r.code, message: "getInt failed" };
  return { ok: true, value: null };
}
