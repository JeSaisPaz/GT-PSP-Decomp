import { drawSvg, registerSvg } from "gtts:ui";
import type { SvgPlacement } from "gtts:ui";

export function run(): GttsExampleResult {
  const reg = registerSvg({
    id: "cup_emblem",
    svg: "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 64 64\"><circle cx=\"32\" cy=\"32\" r=\"24\" fill=\"#f59e0b\"/></svg>",
    width: 64,
    height: 64,
  });
  if (!reg.ok) {
    return { ok: false, code: reg.code, message: "registerSvg failed" };
  }

  const place: SvgPlacement = {
    slotId: "banner_icon",
    iconId: "cup_emblem",
    x: 16,
    y: 16,
    width: 64,
    height: 64,
  };
  const drawn = drawSvg(place);
  if (!drawn.ok) {
    return { ok: false, code: drawn.code, message: "drawSvg failed" };
  }

  const bad = drawSvg({ slotId: "banner_icon", iconId: "missing", x: 16, y: 16, width: 64, height: 64 });
  if (!bad.ok) {
    if (bad.code !== "unknown_svg") {
      return { ok: false, code: bad.code, message: "expected unknown_svg" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_svg", message: "unknown svg draw must fail" };
}
