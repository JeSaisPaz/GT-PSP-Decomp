// mods.send: a message to itself arrives a frame later, one to nobody is refused.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { send } from "gtts:mods";

let done: boolean = false;

export function main(): void {
  on("mod_message", (payload) => {
    log("from " + payload.from + " " + payload.name + " " + payload.data);
  });
  on("menu_open", (payload) => {
    if (payload.menuId === "GTTopRoot" && !done) {
      done = true;
      const own = send("live-mods-send", "greeting", "hello");
      const others = send("*", "greeting", "all");
      const nobody = send("nobody", "greeting", "hello");
      const wrong = send("*", "", "hello");
      log((own.ok ? "sent" : own.code) + " " + (others.ok ? "sent" : others.code) + " " + (nobody.ok ? "sent" : nobody.code) + " " + (wrong.ok ? "sent" : wrong.code));
    }
  });
}
