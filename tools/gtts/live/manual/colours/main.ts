import { colours } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";

export function main(): void {
  on("menu_open", (event) => {
    const paint = colours("s2000_sunset");
    if (event.menuId == "GTTopRoot" && paint.ok) {
      for (const colour of paint.value) {
        log(`${colour.index}: ${colour.name}`);
      }
    }
  });
}
