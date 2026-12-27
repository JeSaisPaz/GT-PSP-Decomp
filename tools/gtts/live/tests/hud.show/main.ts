// hud.show: 32 shapes and no more, in a race only.
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { log } from "gtts:devtools";
import { show } from "gtts:hud";
import type { Shape } from "gtts:hud";

let frames: int = 0;
let done: boolean = false;

export function main(): void {
  const early = show("a", []);
  if (!early.ok) {
    log("start " + early.code);
  }
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place != "race" || done) {
      return;
    }
    frames = frames + 1;
    if (frames < 600) {
      return;
    }
    done = true;
    const shapes: Shape[] = [];
    for (let i = 0; i < 32; i++) {
      shapes.push({ shape: "rect", x: 10.0 * i, y: 100, width: 8, height: 8, colour: "#ff8800" });
    }
    const all = show("bars", shapes);
    const more = show("more", [{ shape: "text", x: 240, y: 60, text: "a", align: "centre" }]);
    const red = show("bars", [{ shape: "rect", x: 0, y: 0, width: 1, height: 1, colour: "red" }]);
    const again = show("bars", [{ shape: "text", x: 240, y: 60, text: "live test", align: "centre" }]);
    log("show " + all.ok + " " + (more.ok ? "" : more.code) + " " + (red.ok ? "" : red.code) + " " + again.ok);
  });
}
