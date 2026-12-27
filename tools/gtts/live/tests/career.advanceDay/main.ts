// career.advanceDay: the day the game holds afterwards.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { advanceDay } from "gtts:career";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const none = advanceDay(0);
    const later = advanceDay(3);
    if (later.ok && !none.ok) {
      log("day " + later.value + ", " + none.code);
    }
  });
}
