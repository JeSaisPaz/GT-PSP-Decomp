import { keys } from "gtts:save";

export function run(): GttsExampleResult {
  const r = keys();
  if (!r.ok) return { ok: false, code: r.code, message: "keys failed" };
  return { ok: true, value: null };
}
