// ui.language: the runner starts the game in English.
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { language, notify } from "gtts:ui";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      notify("language " + language());
    }
  });
}
