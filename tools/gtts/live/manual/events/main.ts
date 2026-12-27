import { log } from "gtts:devtools";
import { off, on, once } from "gtts:events";

let visits: int = 0;

export function main(): void {
  once("game_start", () => log("the game has started"));

  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      visits = visits + 1;
      log(`main menu, visit ${visits}`);
    }
  });

  // Only the first time a menu is left.
  const first = on("menu_close", (event) => {
    log(`left ${event.menuId}`);
    if (first.ok) {
      off(first.value);
    }
  });
}
