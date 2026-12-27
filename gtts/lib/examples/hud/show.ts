import { show } from "gtts:hud";
import { car } from "gtts:gameplay";
import type { Shape } from "gtts:hud";

// The player's speed in a box of its own. Call it in every frame: only what changed is drawn anew.
export function run(): GttsExampleResult {
  const me = car(0);
  if (!me.ok) {
    return { ok: false, code: me.code, message: me.message };
  }
  const speed: string = "" + me.value.speedKmh;
  const shapes: Shape[] = [
    { shape: "rect", x: 8, y: 180, width: 90, height: 22, colour: "#000000a0" },
    { shape: "text", x: 92, y: 182, text: speed + " km/h", size: 16, colour: "#ffcc00", align: "right" },
  ];
  const shown = show("speed", shapes);
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: shown.message };
  }
  const wrong = show("box", [{ shape: "rect", x: 0, y: 0, width: 10, height: 10, colour: "red" }]);
  if (wrong.ok || wrong.code != "invalid_shape") {
    return { ok: false, code: "assertion_failed", message: "a colour is written as #rrggbb" };
  }
  return { ok: true, value: null };
}
