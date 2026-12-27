// input.key: no key is down in a run without a window.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { key } from "gtts:input";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      log(key("f5") + " " + key("no such key"));
    }
  });
}
