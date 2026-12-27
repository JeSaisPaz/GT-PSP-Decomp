import { race } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const now = race();
  if (!now.ok) {
    // "unavailable": no race is on a course.
    return { ok: false, code: now.code, message: now.message };
  }
  if (now.value.lap < 1) {
    return { ok: false, code: "assertion_failed", message: "laps count from 1" };
  }
  return { ok: true, value: null };
}
