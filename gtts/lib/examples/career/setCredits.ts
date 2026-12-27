import { setCredits } from "gtts:career";

export function run(): GttsExampleResult {
  const set = setCredits(250000);
  if (!set.ok && set.code != "unavailable") {
    return { ok: false, code: "assertion_failed", message: "unexpected error: " + set.code };
  }
  return { ok: true, value: null };
}
