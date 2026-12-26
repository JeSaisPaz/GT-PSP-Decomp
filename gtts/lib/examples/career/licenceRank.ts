import { licenceRank } from "gtts:career";

export function run(): GttsExampleResult {
  const good = licenceRank("b");
  if (!good.ok) {
    return { ok: false, code: "assertion_failed", message: "licenceRank failed: " + good.code };
  }
  if (good.value !== "none" && good.value !== "bronze" && good.value !== "silver" && good.value !== "gold") {
    return { ok: false, code: "assertion_failed", message: "unknown licence rank: " + good.value };
  }
  const bad = licenceRank("");
  if (!bad.ok) {
    if (bad.code !== "invalid_licence") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_licence, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "empty licence id must fail" };
}
