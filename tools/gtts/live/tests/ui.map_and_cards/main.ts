// A map and a card row: the arrows jump, a change moves the choice, a locked card stays shut, page up reaches the first
// card, and the way back from the row leads to the place it was opened from.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { openPage, updatePage } from "gtts:ui";
import type { MapEvent } from "gtts:ui";

let done: boolean = false;
let world: string = "";

function place(event: MapEvent): void {
  log("place " + event.place);
  if (event.place == "west") {
    updatePage(world, { items: [{ id: "world", chosen: "south" }] });
    return;
  }
  openPage({ title: "Row", items: [{ kind: "cards", onPress: (e) => { log("card " + e.card); }, cards: [
    { id: "first", picture: "p", title: "First", badge: "p" },
    { id: "locked", picture: "p", disabled: true },
    { id: "third", picture: "p" }
  ] }] });
}

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const page = openPage({ title: "Map", items: [{ kind: "map", id: "world", picture: "p", chosen: "east", onPress: place, places: [
        { id: "west", label: "West", x: 40, y: 80, width: 60, height: 50, picture: "p" },
        { id: "east", label: "East", x: 380, y: 80, width: 60, height: 50, picture: "p" },
        { id: "south", label: "South", x: 210, y: 180, width: 60, height: 50, picture: "p" }
      ] }] });
      if (page.ok) {
        world = page.value;
      }
    }
  });
}
