import { assert } from "gtts:devtools";

export function run(): GttsExampleResult {
  const held = assert(2 + 2 === 4, "arithmetic holds");
  if (!held.ok) {
    return { ok: false, code: held.code, message: "passing assertion must succeed" };
  }

  const failed = assert(false, "expected failure");
  if (!failed.ok) {
    if (failed.code !== "assertion_failed") {
      return { ok: false, code: failed.code, message: "expected assertion_failed" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "false condition must fail" };
}
