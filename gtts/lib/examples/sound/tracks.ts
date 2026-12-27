import { tracks } from "gtts:sound";

export function run(): GttsExampleResult {
  const r = tracks();
  if (!r.ok) return { ok: false, code: r.code, message: "tracks failed" };
  return { ok: true, value: null };
}
