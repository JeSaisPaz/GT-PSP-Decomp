import { challenge } from "gtts:career";

export function run(): GttsExampleResult {
  const first = challenge("A-1");
  const none = challenge("Z-9");
  if (none.ok || none.code != "invalid_challenge") {
    return { ok: false, code: "assertion_failed", message: "Z-9 is no challenge" };
  }
  if (first.ok && first.value.medal == "gold" && first.value.bestTimeMs < 0) {
    return { ok: false, code: "assertion_failed", message: "a time below 0" };
  }
  return { ok: true, value: null };
}
