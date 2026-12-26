import { carPrice } from "gtts:cars";

export function run(): GttsExampleResult {
  const price = carPrice("car_compact");
  if (!price.ok) {
    if (price.code === "unavailable") return { ok: true, value: null };
    return { ok: false, code: price.code, message: "carPrice failed" };
  }
  if (price.value < 0) return { ok: false, code: "assertion_failed", message: "price must be non-negative" };
  const bad = carPrice("missing_car");
  if (!bad.ok) {
    if (bad.code !== "unknown_car") return { ok: false, code: "assertion_failed", message: "expected unknown_car, got " + bad.code };
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "unknown car must fail" };
}
