// input.pressed: true in one frame of each press; the run presses left twice in the main menu.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { pressed } from "gtts:input";


export function main(): void {
  on("frame", () => {
    if (pressed("left")) {
      log("left");
    }
  });
}
