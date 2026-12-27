import { addMaker } from "gtts:data";

export function run(): GttsExampleResult {
  const good = addMaker("example", { name: "Example Motors", country: "IT", logo: "logo.png" });
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "addMaker failed: " + good.code };
  }
  return { ok: true, value: null };
}
