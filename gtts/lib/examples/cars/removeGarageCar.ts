import { removeGarageCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const good = removeGarageCar("car_compact");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "removeGarageCar failed: " + good.code };
  }
  const bad = removeGarageCar("car_compact");
  if (!bad.ok) {
    if (bad.code !== "car_not_in_garage") {
      return { ok: false, code: "assertion_failed", message: "expected car_not_in_garage, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "removing a missing car must fail" };
}
