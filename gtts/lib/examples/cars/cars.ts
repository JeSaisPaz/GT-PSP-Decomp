import { cars } from "gtts:cars";

export function run(): GttsExampleResult {
  const r = cars({ maker: "nissan", minPowerPs: 300 });
  if (!r.ok && !(false || r.code === "unavailable")) return { ok: false, code: r.code, message: r.message };
  return { ok: true, value: null };
}
