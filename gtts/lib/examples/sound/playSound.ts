import { playSound } from "gtts:sound";

export function run(): GttsExampleResult {
  const r = playSound("coin", 0.5);
  if (!r.ok) return { ok: false, code: r.code, message: "playSound failed" };
  return { ok: true, value: null };
}
