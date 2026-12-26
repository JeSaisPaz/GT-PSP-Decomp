import { carSpec } from "gtts:cars";

export function run(): GttsExampleResult {
  const spec = carSpec("car_compact");
  if (!spec.ok) {
    if (spec.code === "unavailable") return { ok: true, value: null };
    return { ok: false, code: spec.code, message: "carSpec failed" };
  }
  if (spec.value.carId !== "car_compact") return { ok: false, code: "assertion_failed", message: "wrong carId" };
  if (spec.value.price < 0) return { ok: false, code: "assertion_failed", message: "price must be non-negative" };
  if (spec.value.sellPrice < 0) return { ok: false, code: "assertion_failed", message: "sellPrice must be non-negative" };
  if (spec.value.year < 0) return { ok: false, code: "assertion_failed", message: "year must be non-negative" };
  if (spec.value.powerPs < 0) return { ok: false, code: "assertion_failed", message: "powerPs must be non-negative" };
  if (spec.value.massKg < 0) return { ok: false, code: "assertion_failed", message: "massKg must be non-negative" };
  if (spec.value.lengthMm < 0) return { ok: false, code: "assertion_failed", message: "lengthMm must be non-negative" };
  if (spec.value.drivetrain.length === 0) return { ok: false, code: "assertion_failed", message: "drivetrain must be populated" };
  const bad = carSpec("missing_car");
  if (!bad.ok) {
    if (bad.code !== "unknown_car") return { ok: false, code: "assertion_failed", message: "expected unknown_car, got " + bad.code };
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "unknown car must fail" };
}
