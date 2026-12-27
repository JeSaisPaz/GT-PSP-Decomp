import { setup } from "gtts:cars";

export function run(): GttsExampleResult {
  const r = setup("r34_gtr_v_99", 0);
  if (!r.ok && !(false || r.code === "unavailable" || r.code === "car_not_in_garage")) return { ok: false, code: r.code, message: r.message };
  return { ok: true, value: null };
}
