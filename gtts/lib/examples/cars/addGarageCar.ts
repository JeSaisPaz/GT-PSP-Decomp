import { addGarageCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const good = addGarageCar("car_sport");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "addGarageCar failed: " + good.code };
  }
  const bad = addGarageCar("car_sport");
  if (!bad.ok) {
    if (bad.code !== "car_already_in_garage") {
      return { ok: false, code: "assertion_failed", message: "expected car_already_in_garage, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "duplicate garage add must fail" };
}
