import { garageCars } from "gtts:cars";

export function run(): GttsExampleResult {
  const view = garageCars();
  if (!view.ok) {
    if (view.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + view.code };
    }
    return { ok: true, value: null };
  }
  if (view.value.count < 0) {
    return { ok: false, code: "assertion_failed", message: "garage count must not be negative" };
  }
  if (view.value.carIds.length !== view.value.count) {
    return { ok: false, code: "assertion_failed", message: "count must match carIds length" };
  }
  return { ok: true, value: null };
}
