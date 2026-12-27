import { milliseconds } from "gtts:time";

let begun: int = 0;

export function run(): GttsExampleResult {
  begun = milliseconds();
  const passed: int = milliseconds() - begun;
  return passed >= 0 ? { ok: true, value: null } : { ok: false, code: "assertion_failed", message: "time runs backwards" };
}
