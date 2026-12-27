// time.random: both ends come, nothing beyond them.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { random } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      let low: int = 9;
      let high: int = 0;
      let i: int = 0;
      while (i < 300) {
        const n: int = random(1, 6);
        low = n < low ? n : low;
        high = n > high ? n : high;
        i = i + 1;
      }
      log(low + " to " + high + ", " + random(7, 7));
    }
  });
}
