import { selectCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const good = selectCar("car_compact");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "selectCar failed: " + good.code };
  }
  const bad = selectCar("missing_car");
  if (!bad.ok) {
    if (bad.code !== "unknown_car") {
      return { ok: false, code: "assertion_failed", message: "expected unknown_car, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "unknown car must fail" };
}
