import { registerMenuTile, registerSvg } from "gtts:ui";
import type { MenuTileSpec } from "gtts:ui";

export function run(): GttsExampleResult {
  const icon = registerSvg({
    id: "used_cars_icon",
    svg: "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 64 64\"><rect width=\"64\" height=\"64\" fill=\"#3b82f6\"/></svg>",
    width: 64,
    height: 64,
  });
  if (!icon.ok) {
    return { ok: false, code: icon.code, message: "registerSvg failed" };
  }

  const tile: MenuTileSpec = {
    id: "used_car_dealer",
    page: 2,
    title: "Used Car Dealership",
    subtitle: "Daily rotating used cars and wanted requests.",
    iconId: "used_cars_icon",
    targetMenuId: "used_lot_menu",
  };
  const added = registerMenuTile(tile);
  if (!added.ok) {
    return { ok: false, code: added.code, message: "registerMenuTile failed" };
  }

  const badPage = registerMenuTile({
    id: "bad_tile",
    page: 0,
    title: "Invalid Page",
    subtitle: "",
    iconId: "",
    targetMenuId: "",
  });
  if (!badPage.ok) {
    if (badPage.code !== "invalid_tile") {
      return { ok: false, code: badPage.code, message: "expected invalid_tile" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_tile", message: "page 0 tile must fail" };
}
