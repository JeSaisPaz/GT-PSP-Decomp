// hud.hide: what was shown goes, once.
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { log } from "gtts:devtools";
import { hide, show } from "gtts:hud";

let frames: int = 0;
let done: boolean = false;

export function main(): void {
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place != "race" || done) {
      return;
    }
    frames = frames + 1;
    if (frames < 600) {
      return;
    }
    done = true;
    show("a", [{ shape: "text", x: 240, y: 60, text: "live test" }]);
    const gone = hide("a");
    const again = hide("a");
    log("hide " + gone.ok + " " + (again.ok ? "" : again.code));
  });
}
