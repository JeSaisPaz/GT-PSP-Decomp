import { formatCredits } from "gtts:time";

export function run(): GttsExampleResult {
  const text: string = formatCredits(1250000);
  return text === "Cr. 1,250,000" ? { ok: true, value: null } : { ok: false, code: "assertion_failed", message: text };
}
