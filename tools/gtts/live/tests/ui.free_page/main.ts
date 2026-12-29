// A page all of the mod's own: no bars, words drawn on it, and each choice told. Back on the pad closes it.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { openPage, updatePage } from "gtts:ui";
import type { MapEvent, Shape } from "gtts:ui";

let done: boolean = false;
let page: string = "";

function words(text: string): Shape[] {
  return [{ shape: "text", x: 40.0, y: 60.0, text: text, width: 200.0 }];
}

function chosen(event: MapEvent): void {
  log("chosen " + event.place);
  updatePage(page, { items: [{ id: "all", draw: words("Now " + event.place) }] });
}

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const opened = openPage({ title: "Free", onClose: () => { log("closed"); }, items: [{ kind: "map", id: "all", picture: "p", frame: false, draw: words("Day 214"),
        onChoose: chosen, onPress: (event: MapEvent): void => { log("press " + event.place); }, places: [
          { id: "one", x: 60, y: 120, width: 60, height: 40, draw: [{ shape: "rect", x: 60.0, y: 120.0, width: 60.0, height: 40.0, colour: "#3da5d9" }] },
          { id: "two", x: 300, y: 120, width: 60, height: 40 }
        ] }] });
      if (opened.ok) {
        page = opened.value;
      }
    }
  });
}
