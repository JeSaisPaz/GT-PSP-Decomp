import { selectCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const good = selectCar("car_compact");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "selectCar failed: " + good.code };
  }
  const absent = selectCar("car_sport");
  if (absent.ok || absent.code !== "car_not_in_garage") {
    return { ok: false, code: "assertion_failed", message: "a car that is not in the garage must fail" };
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
