import { specdbUpsert } from "gtts:data";

export function run(): GttsExampleResult {
  const good = specdbUpsert("GENERIC_CAR", "ka_01", { "price": 38900 });
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "specdbUpsert failed: " + good.code };
  }
  if (good.value !== null) {
    return { ok: false, code: "assertion_failed", message: "specdbUpsert must return nil on success" };
  }
  const empty = specdbUpsert("GENERIC_CAR", "ka_01", {});
  if (!empty.ok) {
    if (empty.code !== "empty_fields") {
      return { ok: false, code: "assertion_failed", message: "expected empty_fields, got " + empty.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "empty fields must fail" };
}
