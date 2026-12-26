import { registerSvg } from "gtts:ui";
import type { SvgIconSpec } from "gtts:ui";

export function run(): GttsExampleResult {
  const icon: SvgIconSpec = {
    id: "sunday_cup",
    svg: "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 64 64\"><circle cx=\"32\" cy=\"32\" r=\"28\" fill=\"#e11d48\"/></svg>",
    width: 64,
    height: 64,
  };
  const added = registerSvg(icon);
  if (!added.ok) {
    return { ok: false, code: added.code, message: "registerSvg failed" };
  }

  const dup = registerSvg(icon);
  if (!dup.ok) {
    if (dup.code !== "duplicate_svg") {
      return { ok: false, code: dup.code, message: "expected duplicate_svg" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "duplicate_svg", message: "duplicate svg must fail" };
}
