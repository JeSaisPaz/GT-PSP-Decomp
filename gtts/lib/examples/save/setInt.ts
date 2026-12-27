import { setInt } from "gtts:save";

export function run(): GttsExampleResult {
  const r = setInt("races", 12);
  if (!r.ok) return { ok: false, code: r.code, message: "setInt failed" };
  return { ok: true, value: null };
}
