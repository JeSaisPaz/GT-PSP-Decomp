import { remove, set } from "gtts:save";

export function run(): GttsExampleResult {
  set("note", "x");
  const r = remove("note");
  if (!r.ok) return { ok: false, code: r.code, message: "remove failed" };
  return { ok: true, value: null };
}
