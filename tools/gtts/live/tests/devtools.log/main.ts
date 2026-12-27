// devtools.log: a line of any value, the launcher shows it beside the mod.
import { on } from "gtts:events";
import { log } from "gtts:devtools";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      log("text");
      log(5 as unknown as string);
      log([1, 2.5, true] as unknown as string);
    }
  });
}
