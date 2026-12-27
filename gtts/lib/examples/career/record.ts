import { record } from "gtts:career";

export function run(): GttsExampleResult {
  const best = record("suzuka_east_ps2");
  if (!best.ok && best.code != "unavailable") {
    return { ok: false, code: "assertion_failed", message: "unexpected error: " + best.code };
  }
  return { ok: true, value: null };
}
