import { setPart } from "gtts:hud";

// No map, and the place in the running order further to the middle.
export function run(): GttsExampleResult {
  const hidden = setPart("map", { visible: false });
  if (!hidden.ok) {
    return { ok: false, code: hidden.code, message: hidden.message };
  }
  const moved = setPart("position", { x: 120, y: 20 });
  if (!moved.ok) {
    return { ok: false, code: moved.code, message: moved.message };
  }
  const wrong = setPart("all", { x: 10 });
  if (wrong.ok || wrong.code != "invalid_change") {
    return { ok: false, code: "assertion_failed", message: "all parts together have no place" };
  }
  return { ok: true, value: null };
}
