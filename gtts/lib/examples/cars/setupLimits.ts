import { setupLimits } from "gtts:cars";

export function run(): GttsExampleResult {
  const r = setupLimits("r34_gtr_v_99");
  if (!r.ok && !(false || r.code === "unavailable")) return { ok: false, code: r.code, message: r.message };
  return { ok: true, value: null };
}
