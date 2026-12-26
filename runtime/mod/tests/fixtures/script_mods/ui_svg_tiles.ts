import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { clearSvg, drawSvg, menuTiles, notify, registerMenuTile, registerSvg, removeMenuTile, removeSvg } from "gtts:ui";

export function main(): void {
  const svg: string = "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 64 64\"><circle cx=\"32\" cy=\"32\" r=\"28\" fill=\"#e11d48\"/></svg>";
  registerSvg({ id: "used_icon", svg: svg, width: 64, height: 64 });
  registerMenuTile({
    id: "used_car_dealer",
    page: 2,
    title: "Used Car Dealership",
    subtitle: "Daily rotating used cars.",
    iconId: "used_icon",
    targetMenuId: "used_lot_menu",
  });
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      drawSvg({ slotId: "dealer_badge", iconId: "used_icon", x: 16, y: 16, width: 64, height: 64 });
      const list = menuTiles(2);
      if (list.ok && list.value.length > 0) {
        notify(list.value[0].title + ": " + list.value[0].subtitle);
      }
      clearSvg("dealer_badge");
      removeMenuTile("used_car_dealer");
      removeSvg("used_icon");
    }
    return { ok: true, value: null };
  });
}
