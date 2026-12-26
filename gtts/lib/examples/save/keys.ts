import { keys, setString } from "gtts:save";

export function run(): GttsExampleResult {
  const a = setString("b.key", "two");
  if (!a.ok) return { ok: false, code: a.code, message: "setString failed" };
  const b = setString("a.key", "one");
  if (!b.ok) return { ok: false, code: b.code, message: "setString failed" };
  const listed = keys();
  if (!listed.ok) {
    if (listed.code !== "save_unavailable") return { ok: false, code: listed.code, message: "unexpected error" };
    return { ok: true, value: null };
  }
  if (listed.value.length !== 2 || listed.value[0] !== "a.key" || listed.value[1] !== "b.key") {
    return { ok: false, code: "invalid_value", message: "keys must be sorted" };
  }
  return { ok: true, value: null };
}
