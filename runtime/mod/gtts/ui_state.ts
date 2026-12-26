// State machine for gtts:ui SVG vector icons and GTTopRoot main-menu tile injection
// inside the game's Adhoc script VM (built with `--module gtts:ui_state`).

class UiResult {
  ok: boolean = true;
  value: unknown = null;
  code: string = "";
  message: string = "";
}

class SvgIcon {
  id: string = "";
  svg: string = "";
  width: int = 0;
  height: int = 0;
}

class SvgSlot {
  slotId: string = "";
  iconId: string = "";
  x: int = 0;
  y: int = 0;
  width: int = 0;
  height: int = 0;
}

class MenuTile {
  id: string = "";
  page: int = 1;
  title: string = "";
  subtitle: string = "";
  iconId: string = "";
  targetMenuId: string = "";
}

let svgs: SvgIcon[] = [];
let svgSlots: SvgSlot[] = [];
let tiles: MenuTile[] = [];

function ok(value: unknown): UiResult {
  const r: UiResult = new UiResult();
  r.value = value;
  return r;
}

function fail(code: string, message: string): UiResult {
  const r: UiResult = new UiResult();
  r.ok = false;
  r.code = code;
  r.message = message;
  return r;
}

function hasSvg(id: string): boolean {
  let i: int = 0;
  while (i < svgs.length) {
    if (svgs[i].id == id) {
      return true;
    }
    i = i + 1;
  }
  return false;
}

export function registerSvg(id: string, svg: string, width: int, height: int): UiResult {
  if (id == "") {
    return fail("invalid_id", "svg id must not be empty");
  }
  if (svg == "" || width < 1 || width > 1024 || height < 1 || height > 1024) {
    return fail("invalid_svg", "invalid svg spec");
  }
  if (hasSvg(id)) {
    return fail("duplicate_svg", "svg already registered: " + id);
  }
  if (svgs.length >= 256) {
    return fail("svg_limit", "at most 256 svg assets may be registered");
  }
  const icon: SvgIcon = new SvgIcon();
  icon.id = id;
  icon.svg = svg;
  icon.width = width;
  icon.height = height;
  svgs.push(icon);
  return ok(null);
}

export function removeSvg(id: string): UiResult {
  if (id == "") {
    return fail("invalid_id", "id must not be empty");
  }
  let found: boolean = false;
  const nextSvgs: SvgIcon[] = [];
  let i: int = 0;
  while (i < svgs.length) {
    if (svgs[i].id == id) {
      found = true;
    } else {
      nextSvgs.push(svgs[i]);
    }
    i = i + 1;
  }
  if (!found) {
    return fail("unknown_svg", "unknown svg: " + id);
  }
  svgs = nextSvgs;
  const nextSlots: SvgSlot[] = [];
  i = 0;
  while (i < svgSlots.length) {
    if (svgSlots[i].iconId != id) {
      nextSlots.push(svgSlots[i]);
    }
    i = i + 1;
  }
  svgSlots = nextSlots;
  return ok(null);
}

export function drawSvg(slotId: string, iconId: string, x: int, y: int, width: int, height: int): UiResult {
  if (slotId == "" || iconId == "") {
    return fail("invalid_id", "slotId and iconId must not be empty");
  }
  if (x < 0 || y < 0 || width < 1 || height < 1 || x + width > 480 || y + height > 272) {
    return fail("invalid_placement", "svg placement must fit inside 480x272 virtual canvas");
  }
  if (!hasSvg(iconId)) {
    return fail("unknown_svg", "unknown svg: " + iconId);
  }
  let i: int = 0;
  while (i < svgSlots.length) {
    if (svgSlots[i].slotId == slotId) {
      svgSlots[i].iconId = iconId;
      svgSlots[i].x = x;
      svgSlots[i].y = y;
      svgSlots[i].width = width;
      svgSlots[i].height = height;
      return ok(null);
    }
    i = i + 1;
  }
  const slot: SvgSlot = new SvgSlot();
  slot.slotId = slotId;
  slot.iconId = iconId;
  slot.x = x;
  slot.y = y;
  slot.width = width;
  slot.height = height;
  svgSlots.push(slot);
  return ok(null);
}

export function clearSvg(slotId: string): UiResult {
  if (slotId == "") {
    return fail("invalid_id", "slotId must not be empty");
  }
  let found: boolean = false;
  const next: SvgSlot[] = [];
  let i: int = 0;
  while (i < svgSlots.length) {
    if (svgSlots[i].slotId == slotId) {
      found = true;
    } else {
      next.push(svgSlots[i]);
    }
    i = i + 1;
  }
  if (!found) {
    return fail("unknown_svg_slot", "unknown svg slot: " + slotId);
  }
  svgSlots = next;
  return ok(null);
}

export function registerMenuTile(
  id: string,
  page: int,
  title: string,
  subtitle: string,
  iconId: string,
  targetMenuId: string,
): UiResult {
  if (id == "") {
    return fail("invalid_id", "tile id must not be empty");
  }
  if (page < 1 || page > 4) {
    return fail("invalid_tile", "tile page must be within 1..4");
  }
  if (title == "") {
    return fail("invalid_message", "tile title must not be empty");
  }
  let i: int = 0;
  while (i < tiles.length) {
    if (tiles[i].id == id) {
      return fail("duplicate_tile", "tile already registered: " + id);
    }
    i = i + 1;
  }
  if (iconId != "" && !hasSvg(iconId)) {
    return fail("unknown_svg", "unknown svg: " + iconId);
  }
  if (tiles.length >= 16) {
    return fail("tile_limit", "at most 16 custom menu tiles may be registered");
  }
  const tile: MenuTile = new MenuTile();
  tile.id = id;
  tile.page = page;
  tile.title = title;
  tile.subtitle = subtitle;
  tile.iconId = iconId;
  tile.targetMenuId = targetMenuId;
  tiles.push(tile);
  return ok(null);
}

export function removeMenuTile(id: string): UiResult {
  if (id == "") {
    return fail("invalid_id", "tile id must not be empty");
  }
  let found: boolean = false;
  const next: MenuTile[] = [];
  let i: int = 0;
  while (i < tiles.length) {
    if (tiles[i].id == id) {
      found = true;
    } else {
      next.push(tiles[i]);
    }
    i = i + 1;
  }
  if (!found) {
    return fail("unknown_tile", "unknown tile: " + id);
  }
  tiles = next;
  return ok(null);
}

export function menuTiles(page: int): UiResult {
  if (page < 0 || page > 4) {
    return fail("invalid_tile", "page filter must be within 0..4");
  }
  const out: MenuTile[] = [];
  let i: int = 0;
  while (i < tiles.length) {
    if (page == 0 || tiles[i].page == page) {
      out.push(tiles[i]);
    }
    i = i + 1;
  }
  return ok(out);
}
