import { advanceDay } from "gtts:career";

export function run(): GttsExampleResult {
  const later = advanceDay(2);
  if (!later.ok && later.code != "unavailable" && later.code != "wrong_place") {
    return { ok: false, code: "assertion_failed", message: "unexpected error: " + later.code };
  }
  return { ok: true, value: null };
}
