import { drawPicture } from "gtts:ui";
import type { PicturePlacement } from "gtts:ui";

// "trophy" is pictures/trophy.png or pictures/trophy.svg of the mod. Call this from a handler of
// menu_open or tile_press.
export function run(): GttsExampleResult {
  const place: PicturePlacement = { id: "cup", picture: "trophy", x: 16, y: 60, width: 96, height: 96 };
  const drawn = drawPicture(place);
  if (!drawn.ok) {
    return { ok: false, code: drawn.code, message: "drawPicture failed" };
  }

  const outside = drawPicture({ id: "cup", picture: "trophy", x: 400, y: 60, width: 96, height: 96 });
  if (outside.ok || outside.code !== "invalid_placement") {
    return { ok: false, code: "invalid_placement", message: "a picture past the right edge must fail" };
  }
  return { ok: true, value: null };
}
