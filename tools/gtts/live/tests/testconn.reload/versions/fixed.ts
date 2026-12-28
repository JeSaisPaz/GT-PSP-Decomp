// The repaired version runs again, with the saved data.
import { log } from "gtts:devtools";
import { get } from "gtts:save";
import { registerMenuTile } from "gtts:ui";

export function main(): void {
  log("fixed: main, saved " + (get("kept") as any).value);
  const tile = registerMenuTile({ id: "one", title: "Fixed", picture: "badge" });
  log("fixed: tile " + tile.ok);
}
