import { setSetup } from "gtts:cars";

export function run(): GttsExampleResult {
  const r = setSetup("r34_gtr_v_99", 0, { traction: 3 });
  if (!r.ok && !(false || r.code === "unavailable" || r.code === "car_not_in_garage" || r.code === "favourites_full")) return { ok: false, code: r.code, message: r.message };
  return { ok: true, value: null };
}
