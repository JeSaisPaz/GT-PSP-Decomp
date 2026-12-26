import { day } from "gtts:career";

export function run(): GttsExampleResult {
  const result = day();
  if (!result.ok && result.code !== "unavailable") {
    return { ok: false, code: "assertion_failed", message: "unexpected error: " + result.code };
  }
  return { ok: true, value: null };
}
