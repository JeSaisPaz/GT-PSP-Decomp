// time.milliseconds: counts in the game's time.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { after, milliseconds } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const from: int = milliseconds();
      after(1000, () => {
        log("later " + (milliseconds() - from >= 980));
      });
    }
  });
}
