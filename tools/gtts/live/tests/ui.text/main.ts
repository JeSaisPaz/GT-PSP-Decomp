// ui.text: the mod's own texts in the game's language, which the runner sets to English; French ones stay unused, a
// file that is no list of texts is left out.
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { notify, text } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      notify(text("hello", ["Ada", "Suzuka"]));
      notify(text("no.such.key"));
    }
  });
}
