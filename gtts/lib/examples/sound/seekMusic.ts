import { playMusic, seekMusic } from "gtts:sound";

export function run(): GttsExampleResult {
  playMusic("racing:0");
  const r = seekMusic(30.0);
  if (!r.ok) return { ok: false, code: r.code, message: "seekMusic failed" };
  return { ok: true, value: null };
}
