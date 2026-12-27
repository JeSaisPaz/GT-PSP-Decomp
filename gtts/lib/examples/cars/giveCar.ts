import { giveCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const r = giveCar("ka_01", 0);
  if (!r.ok && !(false || r.code === "unavailable" || r.code === "garage_full")) return { ok: false, code: r.code, message: r.message };
  return { ok: true, value: null };
}
