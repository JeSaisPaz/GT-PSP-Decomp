// A broken version: main() fails half way, after it has subscribed.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { registerMenuTile } from "gtts:ui";

let names: string[] = [];

export function main(): void {
  log("broken: main");
  on("menu_open", () => {
    log("broken: never");
  });
  registerMenuTile({ id: "one", title: "Broken", picture: "badge" });
  log("broken: " + names[3].length);
  log("broken: not reached");
}
