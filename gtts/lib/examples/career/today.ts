import { today } from "gtts:career";

export function run(): GttsExampleResult {
  const date = today();
  if (!date.ok && date.code != "unavailable") {
    return { ok: false, code: date.code, message: date.message };
  }
  if (date.ok && (date.value.month < 1 || date.value.month > 12)) {
    return { ok: false, code: "assertion_failed", message: "no such month" };
  }
  return { ok: true, value: null };
}
