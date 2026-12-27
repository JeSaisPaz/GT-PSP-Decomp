// time.formatCredits: with commas between the thousands.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { formatCredits } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      log(formatCredits(1250000) + ", " + formatCredits(999) + ", " + formatCredits(-1234));
    }
  });
}
