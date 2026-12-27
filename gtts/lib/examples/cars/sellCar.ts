import { sellCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const r = sellCar("ka_01", 0);
  if (!r.ok && !(false || r.code === "unavailable" || r.code === "car_not_in_garage" || r.code === "last_car")) return { ok: false, code: r.code, message: r.message };
  return { ok: true, value: null };
}
