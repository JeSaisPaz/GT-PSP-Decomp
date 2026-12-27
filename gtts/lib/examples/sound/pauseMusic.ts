import { playMusic, pauseMusic } from "gtts:sound";

export function run(): GttsExampleResult {
  playMusic("racing:0");
  const r = pauseMusic(true);
  if (!r.ok) return { ok: false, code: r.code, message: "pauseMusic failed" };
  pauseMusic(false);
  return { ok: true, value: null };
}
