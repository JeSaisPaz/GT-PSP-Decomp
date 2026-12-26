import { menuTiles, registerMenuTile } from "gtts:ui";

export function run(): GttsExampleResult {
  const added = registerMenuTile({
    id: "used_lot",
    page: 2,
    title: "Used Car Dealership",
    subtitle: "Discounted daily stock.",
    iconId: "",
    targetMenuId: "",
  });
  if (!added.ok) {
    return { ok: false, code: added.code, message: "registerMenuTile failed" };
  }

  const pageTwo = menuTiles(2);
  if (!pageTwo.ok) {
    return { ok: false, code: pageTwo.code, message: "menuTiles failed" };
  }
  if (pageTwo.value.length !== 1 || pageTwo.value[0].id !== "used_lot") {
    return { ok: false, code: "invalid_tile", message: "expected used_lot tile on page 2" };
  }

  const bad = menuTiles(5);
  if (!bad.ok) {
    if (bad.code !== "invalid_tile") {
      return { ok: false, code: bad.code, message: "expected invalid_tile" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_tile", message: "page 5 query must fail" };
}
