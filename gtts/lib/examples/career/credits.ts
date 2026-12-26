import { credits } from "gtts:career";

export function run(): GttsExampleResult {
  const result = credits();
  if (!result.ok) {
    if (result.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + result.code };
    }
    return { ok: true, value: null };
  }
  if (result.value < 0 || result.value > 999999999) {
    return { ok: false, code: "assertion_failed", message: "credit balance out of range" };
  }
  return { ok: true, value: null };
}
