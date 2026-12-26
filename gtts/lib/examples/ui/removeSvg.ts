import { registerSvg, removeSvg } from "gtts:ui";

export function run(): GttsExampleResult {
  const reg = registerSvg({
    id: "badge_tmp",
    svg: "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 32 32\"><rect width=\"32\" height=\"32\" fill=\"#2563eb\"/></svg>",
    width: 32,
    height: 32,
  });
  if (!reg.ok) {
    return { ok: false, code: reg.code, message: "registerSvg failed" };
  }

  const removed = removeSvg("badge_tmp");
  if (!removed.ok) {
    return { ok: false, code: removed.code, message: "removeSvg failed" };
  }

  const missing = removeSvg("badge_tmp");
  if (!missing.ok) {
    if (missing.code !== "unknown_svg") {
      return { ok: false, code: missing.code, message: "expected unknown_svg" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_svg", message: "removing twice must fail" };
}
