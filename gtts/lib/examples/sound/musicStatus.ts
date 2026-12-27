import { musicStatus } from "gtts:sound";

export function run(): GttsExampleResult {
  const r = musicStatus();
  if (!r.ok) return { ok: false, code: r.code, message: "no music" };
  return { ok: true, value: null };
}
