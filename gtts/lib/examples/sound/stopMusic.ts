import { stopMusic } from "gtts:sound";

export function run(): GttsExampleResult {
  const r = stopMusic(500);
  if (!r.ok) return { ok: false, code: r.code, message: "stopMusic failed" };
  return { ok: true, value: null };
}
