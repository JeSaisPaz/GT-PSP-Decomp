// career.history: a car bought through the game stands first in the diary, on this day.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { day, history } from "gtts:career";
import { buyCar } from "gtts:cars";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const bought = buyCar("ac_427_sc_66", 0, 0);
    const now = day();
    const last = history(1);
    const none = history(0);
    if (bought.ok && now.ok && last.ok && last.value.length == 1 && !none.ok) {
      log(last.value[0].kind + " today " + (last.value[0].day == now.value) + " " + (last.value[0].text.length > 10) + ", " + none.code);
    }
  });
}
