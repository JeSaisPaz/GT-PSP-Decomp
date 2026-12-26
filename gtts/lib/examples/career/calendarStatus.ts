import { calendarStatus } from "gtts:career";

export function run(): GttsExampleResult {
  const good = calendarStatus("event_1");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "calendarStatus failed: " + good.code };
  }
  if (good.value !== "locked" && good.value !== "available" && good.value !== "completed") {
    return { ok: false, code: "assertion_failed", message: "unknown calendar status: " + good.value };
  }
  const bad = calendarStatus("");
  if (!bad.ok) {
    if (bad.code !== "invalid_event") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_event, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "empty event id must fail" };
}
