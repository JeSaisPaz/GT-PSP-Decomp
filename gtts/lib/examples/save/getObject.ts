import { getObject, setObject } from "gtts:save";

export function run(): GttsExampleResult {
  setObject("team", { name: "Grav", points: [25, 18] });
  const r = getObject("team");
  if (!r.ok) return { ok: false, code: r.code, message: "getObject failed" };
  return { ok: true, value: null };
}
