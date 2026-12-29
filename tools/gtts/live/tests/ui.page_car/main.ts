// A car on a map's page: painted, exchanged for another in a box of its own, taken away and brought back.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { openPage, updatePage } from "gtts:ui";
import type { MapEvent, PageCar } from "gtts:ui";

let done: boolean = false;
let page: string = "";
let step: int = 0;

function show(what: string, car: PageCar): void {
  const told = updatePage(page, { car: car });
  log(what + (told.ok ? " ok" : " " + told.code));
}

function next(event: MapEvent): void {
  step = step + 1;
  if (step == 1) {
    show("paint", { colour: 1 });
  } else if (step == 2) {
    show("other", { carId: "integra_r_98", x: 20, y: 44, width: 216, height: 112 });
  } else if (step == 3) {
    show("none", { carId: "" });
  } else {
    show("unknown", { carId: "no_such_car" });
    show("again", { carId: "s2000_99", text: "250 PS" });
  }
}

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const opened = openPage({ title: "Car", car: { carId: "s2000_99", text: "250 PS" }, items: [{ kind: "map", id: "m", picture: "p", onPress: next, places: [
        { id: "buy", label: "Buy", x: 338, y: 194, width: 36, height: 36 }
      ] }] });
      log("open" + (opened.ok ? " ok" : " " + opened.code));
      if (opened.ok) {
        page = opened.value;
      }
    }
  });
}
