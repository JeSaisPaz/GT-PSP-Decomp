import { getString, remove, setString } from "gtts:save";

export function run(): GttsExampleResult {
  const stored = setString("temp.value", "remove me");
  if (!stored.ok) return { ok: false, code: stored.code, message: "setString failed" };
  const removed = remove("temp.value");
  if (!removed.ok) return { ok: false, code: removed.code, message: "remove failed" };
  const missing = getString("temp.value");
  if (!missing.ok) {
    if (missing.code !== "key_not_found") return { ok: false, code: missing.code, message: "expected key_not_found" };
    const again = remove("temp.value");
    if (!again.ok) {
      if (again.code !== "key_not_found") return { ok: false, code: again.code, message: "expected key_not_found" };
      return { ok: true, value: null };
    }
    return { ok: false, code: "key_not_found", message: "second remove must fail" };
  }
  return { ok: false, code: "key_not_found", message: "removed key must be missing" };
}
