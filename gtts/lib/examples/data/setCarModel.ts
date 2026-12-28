import { setCarModel } from "gtts:data";

export function run(): GttsExampleResult {
  const good = setCarModel("s2000_99", { engine: { like: "viper_gts_99", pitch: 1.1, exhaust: 1.5 } });
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "setCarModel failed: " + good.code };
  }
  const model = setCarModel("s2000_99", { model: "models/s2000.gtcar" });
  if (model.ok || model.code !== "invalid_fields") {
    return { ok: false, code: "assertion_failed", message: "a model outside cars/ must be refused" };
  }
  const own = setCarModel("s2000_99", { engine: { on: [{ rpm: 1000, file: "engine.mp3" }] } });
  if (own.ok || own.code !== "invalid_fields") {
    return { ok: false, code: "assertion_failed", message: "a recording outside sounds/engine/ must be refused" };
  }
  return { ok: true, value: null };
}
