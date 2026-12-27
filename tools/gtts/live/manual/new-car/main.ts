import { carSpec } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";

export function main(): void {
  on("menu_open", (event) => {
    const spec = carSpec("s2000_club");
    if (event.menuId == "GTTopRoot" && spec.ok) {
      log(`${spec.value.name} for ${spec.value.price}`);
    }
  });
}
