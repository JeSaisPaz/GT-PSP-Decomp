import { addCredits } from "gtts:career";

export function run(): GttsExampleResult {
  const good = addCredits(100);
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "addCredits failed: " + good.code };
  }
  if (good.value < 0) {
    return { ok: false, code: "assertion_failed", message: "balance must not be negative" };
  }
  const bad = addCredits(-999999);
  if (!bad.ok) {
    if (bad.code !== "invalid_credits") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_credits, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "spending below zero must fail" };
}
