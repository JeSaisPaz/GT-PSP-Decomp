import { currentCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const car = currentCar();
  if (!car.ok) {
    if (car.code !== "unavailable") {
      return { ok: false, code: "assertion_failed", message: "unexpected error: " + car.code };
    }
    return { ok: true, value: null };
  }
  if (car.value.carId.length === 0) {
    return { ok: false, code: "assertion_failed", message: "current car id must be non-empty" };
  }
  return { ok: true, value: null };
}
