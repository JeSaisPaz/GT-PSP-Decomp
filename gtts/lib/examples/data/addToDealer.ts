import { addToDealer } from "gtts:data";

export function run(): GttsExampleResult {
  const good = addToDealer("nissan", { cars: ["r34_gtr_v_99"], everyDays: 2 });
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "addToDealer failed: " + good.code };
  }
  return { ok: true, value: null };
}
