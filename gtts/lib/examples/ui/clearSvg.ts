import { clearSvg, drawSvg, registerSvg } from "gtts:ui";

export function run(): GttsExampleResult {
  const reg = registerSvg({
    id: "hud_emblem",
    svg: "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 32 32\"><rect width=\"32\" height=\"32\" fill=\"#10b981\"/></svg>",
    width: 32,
    height: 32,
  });
  if (!reg.ok) {
    return { ok: false, code: reg.code, message: "registerSvg failed" };
  }

  const drawn = drawSvg({ slotId: "hud_slot", iconId: "hud_emblem", x: 8, y: 8, width: 32, height: 32 });
  if (!drawn.ok) {
    return { ok: false, code: drawn.code, message: "drawSvg failed" };
  }

  const cleared = clearSvg("hud_slot");
  if (!cleared.ok) {
    return { ok: false, code: cleared.code, message: "clearSvg failed" };
  }

  const missing = clearSvg("hud_slot");
  if (!missing.ok) {
    if (missing.code !== "unknown_svg_slot") {
      return { ok: false, code: missing.code, message: "expected unknown_svg_slot" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_svg_slot", message: "clearing twice must fail" };
}
