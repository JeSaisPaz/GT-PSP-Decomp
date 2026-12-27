import { set } from "gtts:save";

export function run(): GttsExampleResult {
  const r = set("driver", "Club Driver");
  if (!r.ok) return { ok: false, code: r.code, message: "set failed" };
  return { ok: true, value: null };
}
