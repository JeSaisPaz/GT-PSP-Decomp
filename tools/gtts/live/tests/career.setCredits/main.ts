// career.setCredits: the balance the game holds afterwards; more than the game knows is refused. The number is one the other functions take.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { credits, setCredits } from "gtts:career";
import { formatCredits } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const most = setCredits(99000001);
    const set = setCredits(1234567);
    const now = credits();
    if (set.ok && !most.ok && now.ok) {
      log("set " + formatCredits(set.value) + ", " + formatCredits(now.value) + ", " + most.code);
    }
  });
}
