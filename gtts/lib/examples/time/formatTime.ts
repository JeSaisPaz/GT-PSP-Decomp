import { formatTime } from "gtts:time";

export function run(): GttsExampleResult {
  const text: string = formatTime(83456);
  return text === "1'23.456" ? { ok: true, value: null } : { ok: false, code: "assertion_failed", message: text };
}
