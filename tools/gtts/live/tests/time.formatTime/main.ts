// time.formatTime: as the game writes a lap time.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { formatTime } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      log(formatTime(83456) + " " + formatTime(5) + " " + formatTime(-1));
    }
  });
}
