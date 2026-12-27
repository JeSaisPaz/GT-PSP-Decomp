// career.playerName: a name of at least a letter.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { playerName } from "gtts:career";

let done: boolean = false;

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    const name = playerName();
    if (name.ok) {
      log("name " + (name.value.length > 0));
    }
  });
}
