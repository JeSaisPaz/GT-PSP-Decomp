import { assert, log } from "gtts:devtools";
import { on } from "gtts:events";

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      log(`menu ${event.menuId}`);
      assert(event.language == "en", "this mod has only English texts");
      assert(1 + 1 == 3, "arithmetic is broken");
    }
  });
}
