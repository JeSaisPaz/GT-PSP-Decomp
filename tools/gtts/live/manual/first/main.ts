import { on } from "gtts:events";
import { addCredits } from "gtts:career";
import { notify } from "gtts:ui";

let thanked: boolean = false;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && !thanked) {
      thanked = true;
      const paid = addCredits(1000);
      if (paid.ok) {
        notify(`A gift: 1000 credits. You have ${paid.value} now.`);
      }
    }
  });
}
