import { setObject } from "gtts:save";

export function run(): GttsExampleResult {
  const r = setObject("team", { name: "Grav", points: [25, 18] });
  if (!r.ok) return { ok: false, code: r.code, message: "setObject failed" };
  return { ok: true, value: null };
}
