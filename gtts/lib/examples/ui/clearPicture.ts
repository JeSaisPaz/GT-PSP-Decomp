import { clearPicture, drawPicture } from "gtts:ui";

export function run(): GttsExampleResult {
  const drawn = drawPicture({ id: "cup", picture: "trophy", x: 16, y: 60, width: 96, height: 96 });
  if (!drawn.ok) {
    return { ok: false, code: drawn.code, message: "drawPicture failed" };
  }
  const cleared = clearPicture("cup");
  if (!cleared.ok) {
    return { ok: false, code: cleared.code, message: "clearPicture failed" };
  }
  const again = clearPicture("cup");
  if (again.ok || again.code !== "unknown_drawing") {
    return { ok: false, code: "unknown_drawing", message: "a picture that is gone cannot be cleared" };
  }
  return { ok: true, value: null };
}
