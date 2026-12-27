// devtools.assert: says when something is wrong, and the mod goes on.
import { on } from "gtts:events";
import { assert, log } from "gtts:devtools";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      assert(1 + 1 == 2, "never seen");
      assert(1 + 1 == 3, "sums");
      log("goes on");
    }
  });
}
