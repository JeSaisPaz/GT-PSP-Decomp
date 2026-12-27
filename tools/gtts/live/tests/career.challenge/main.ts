// career.challenge: every challenge answers, and a time goes with a medal; a row the game does not have is refused.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { challenge } from "gtts:career";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    let count: int = 0;
    for (let row = 0; row < 17; row++) {
      for (let n = 1; n <= 6; n++) {
        const one = challenge("ABCDEFGHIJKLMNOPQ".charAt(row) + "-" + n);
        if (one.ok && (one.value.medal != "none" || one.value.bestTimeMs == 0)) {
          count++;
        }
      }
    }
    const none = challenge("R-1");
    log("challenges " + count + ", " + (none.ok ? "R-1" : none.code));
  });
}
