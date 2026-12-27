// mods.info: the mod itself, the library and the game.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { info } from "gtts:mods";

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const r = info();
      if (r.ok) {
        log(r.value.id + " " + r.value.name + " " + r.value.version + " library " + r.value.apiVersion);
      }
    }
  });
}
