import { statistics } from "gtts:career";

export function run(): GttsExampleResult {
  const totals = statistics();
  if (!totals.ok && totals.code != "unavailable") {
    return { ok: false, code: totals.code, message: totals.message };
  }
  if (totals.ok && totals.value.cars < 0) {
    return { ok: false, code: "assertion_failed", message: "a garage of less than no car" };
  }
  return { ok: true, value: null };
}
