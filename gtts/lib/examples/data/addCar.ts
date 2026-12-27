import { addCar } from "gtts:data";

export function run(): GttsExampleResult {
  const good = addCar("example_coupe", "r34_gtr_v_99", { name: "Example Coupe", price: 30000, tables: { CHASSIS: { mass: 900 } } });
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "addCar failed: " + good.code };
  }
  const bad = addCar("Bad Id", "r34_gtr_v_99", { name: "x" });
  if (bad.ok || bad.code !== "invalid_row") {
    return { ok: false, code: "assertion_failed", message: "a bad id must be refused" };
  }
  return { ok: true, value: null };
}
