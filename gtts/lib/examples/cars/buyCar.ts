import { buyCar } from "gtts:cars";

export function run(): GttsExampleResult {
  const r = buyCar("ka_01");
  if (!r.ok && !(false || r.code === "unavailable" || r.code === "garage_full" || r.code === "not_enough_credits")) return { ok: false, code: r.code, message: r.message };
  return { ok: true, value: null };
}
