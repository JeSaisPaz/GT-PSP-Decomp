import { setCamera } from "gtts:camera";
import type { CameraShot } from "gtts:camera";

export function run(): GttsExampleResult {
  // From 60 m above the start of Suzuka straight down, with a narrow picture.
  const above: CameraShot = { x: 320, y: 56, z: -518, lookX: 320, lookY: -4, lookZ: -518, fov: 25 };
  const seen = setCamera(above);
  if (!seen.ok) {
    return { ok: false, code: seen.code, message: seen.message };
  }
  const wrong = setCamera({ x: 0, y: 1, z: 0, lookX: 1, lookY: 1, lookZ: 1, fov: 500 });
  if (wrong.ok || wrong.code !== "invalid_value") {
    return { ok: false, code: "assertion_failed", message: "a fov of 500 must be refused" };
  }
  return { ok: true, value: null };
}
