import { log } from "gtts:devtools";
import { on } from "gtts:events";

const cups: string[] = ["Autumn", "Winter"];

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      log("before");
      log(cups[2].toUpperCase()); // there is no third cup: the mod ends here
      log("never written");
    }
  });
}
