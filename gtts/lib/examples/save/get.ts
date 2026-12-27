import { get, set } from "gtts:save";

export function run(): GttsExampleResult {
  set("driver", "Club Driver");
  const r = get("driver");
  if (!r.ok) return { ok: false, code: r.code, message: "get failed" };
  return { ok: true, value: null };
}
