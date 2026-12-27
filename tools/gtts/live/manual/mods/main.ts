import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { info, mods, send } from "gtts:mods";

export function main(): void {
  const me = info();
  if (me.ok) {
    log(`I am ${me.value.id} ${me.value.version}, library ${me.value.apiVersion}`);
  }
  const all = mods();
  if (all.ok) {
    log(`running: ${all.value.map((mod) => mod.id).join(", ")}`);
  }
  on("mod_message", (message) => log(`${message.from} says ${message.name}: ${message.data}`));
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      // To every other mod; it arrives there in the next frame.
      send("*", "hello", "from the main menu");
    }
  });
}
