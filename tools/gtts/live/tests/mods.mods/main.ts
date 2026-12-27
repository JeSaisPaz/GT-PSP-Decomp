// mods.mods: the two mods of the run, in their order.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { mods } from "gtts:mods";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const r = mods();
      if (r.ok) {
        log(r.value.length + " " + r.value[0].id + " " + r.value[1].id + " " + r.value[1].version);
      }
    }
  });
}
