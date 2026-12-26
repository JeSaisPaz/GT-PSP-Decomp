import { setCredits } from "gtts:career";

export function run(): GttsExampleResult {
  const good = setCredits(2500);
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "setCredits failed: " + good.code };
  }
  const bad = setCredits(-1);
  if (!bad.ok) {
    if (bad.code !== "invalid_credits") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_credits, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "negative credits must fail" };
}
