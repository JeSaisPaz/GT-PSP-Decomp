// The tiles and pictures of gtts:ui (built with `--module gtts:ui_state`): what each mod registered, and
// the checks on it. gtts:ui passes values of the right type only and puts them on the screen. The limits
// are those of runtime/mod/api/gtts_ui.hpp. `owner` is the mod, as gtts:events counts them.

class Result {
  ok: boolean = true;
  value: unknown = null;
  code: string = "";
  message: string = "";
}

// What a mod gets back for its tile.
class MenuTile {
  id: string = "";
  title: string = "";
  subtitle: string = "";
  picture: string = "";
}

class Tile {
  owner: int = -1;
  tile: MenuTile = new MenuTile();
}

let tiles: Tile[] = [];
// Counts the changes of the list, so that the menu knows when to show it anew.
let changes: int = 0;

function success(value: unknown): Result {
  const r: Result = new Result();
  r.value = value;
  return r;
}

function failure(code: string, message: string): Result {
  const r: Result = new Result();
  r.ok = false;
  r.code = code;
  r.message = message;
  return r;
}

const LETTERS: string = "abcdefghijklmnopqrstuvwxyz0123456789";

function has(letters: string, letter: string): boolean {
  let i: int = 0;
  while (i < letters.length) {
    if (letters.substr(i, 1) == letter) {
      return true;
    }
    i = i + 1;
  }
  return false;
}

export function validId(id: string): boolean {
  if (id.length < 1 || id.length > 32 || !has(LETTERS, id.substr(0, 1))) {
    return false;
  }
  let i: int = 1;
  while (i < id.length) {
    const letter: string = id.substr(i, 1);
    if (letter != "_" && letter != "." && letter != "-" && !has(LETTERS, letter)) {
      return false;
    }
    i = i + 1;
  }
  return true;
}

function blank(text: string): boolean {
  let i: int = 0;
  while (i < text.length) {
    if (!has(" \t\n\r", text.substr(i, 1))) {
      return false;
    }
    i = i + 1;
  }
  return true;
}

function badId(field: string): Result {
  return failure("invalid_id", field + " must match [a-z0-9][a-z0-9_.-]{0,31}");
}

function find(owner: int, id: string): int {
  let i: int = 0;
  while (i < tiles.length) {
    if (tiles[i].owner == owner && tiles[i].tile.id == id) {
      return i;
    }
    i = i + 1;
  }
  return -1;
}

function copyOf(from: MenuTile): MenuTile {
  const to: MenuTile = new MenuTile();
  to.id = from.id;
  to.title = from.title;
  to.subtitle = from.subtitle;
  to.picture = from.picture;
  return to;
}

export function addTile(owner: int, id: string, title: string, subtitle: string, picture: string, known: boolean): Result {
  if (!validId(id)) {
    return badId("tile id");
  }
  if (blank(title)) {
    return failure("invalid_message", "tile title must not be empty");
  }
  // Both share the one line of the tooltip.
  if (title.length > 32 || subtitle.length > 40) {
    return failure("text_too_long", "a tile's title has at most 32 bytes and its subtitle 40");
  }
  // "@default" is our own picture for a tile that names none (tiles.ts); no picture of a mod can be called so.
  if (picture != "@default") {
    if (!validId(picture)) {
      return badId("picture");
    }
    if (!known) {
      return failure("unknown_picture", "the mod has no picture " + picture);
    }
  }
  if (find(owner, id) >= 0) {
    return failure("duplicate_tile", "tile already registered: " + id);
  }
  let own: int = 0;
  let i: int = 0;
  while (i < tiles.length) {
    if (tiles[i].owner == owner) {
      own = own + 1;
    }
    i = i + 1;
  }
  if (own >= 8) {
    return failure("tile_limit", "at most 8 tiles per mod");
  }
  const added: Tile = new Tile();
  const tile: MenuTile = new MenuTile();
  tile.id = id;
  tile.title = title;
  tile.subtitle = subtitle;
  tile.picture = picture;
  added.owner = owner;
  added.tile = tile;
  tiles.push(added);
  changes = changes + 1;
  return success(null);
}

export function removeTile(owner: int, id: string): Result {
  if (!validId(id)) {
    return badId("id");
  }
  const at: int = find(owner, id);
  if (at < 0) {
    return failure("unknown_tile", "unknown tile: " + id);
  }
  const left: Tile[] = [];
  let i: int = 0;
  while (i < tiles.length) {
    if (i != at) {
      left.push(tiles[i]);
    }
    i = i + 1;
  }
  tiles = left;
  changes = changes + 1;
  return success(null);
}

// The mod is off (gtts:events).
export function dropTiles(owner: int): void {
  const left: Tile[] = [];
  let i: int = 0;
  while (i < tiles.length) {
    if (tiles[i].owner != owner) {
      left.push(tiles[i]);
    }
    i = i + 1;
  }
  if (left.length != tiles.length) {
    tiles = left;
    changes = changes + 1;
  }
}

// Copies: a mod that changes one changes nothing here.
export function ownTiles(owner: int): Result {
  const own: MenuTile[] = [];
  let i: int = 0;
  while (i < tiles.length) {
    if (tiles[i].owner == owner) {
      own.push(copyOf(tiles[i].tile));
    }
    i = i + 1;
  }
  return success(own);
}

export function checkPicture(id: string, picture: string, known: boolean, x: int, y: int, width: int, height: int): Result {
  if (!validId(id)) {
    return badId("id");
  }
  if (!validId(picture)) {
    return badId("picture");
  }
  // Each side first: a sum of large numbers could come out small.
  if (x < 0 || y < 0 || x > 479 || y > 271 || width < 1 || height < 1 || width > 480 || height > 272 ||
      x + width > 480 || y + height > 272) {
    return failure("invalid_placement", "a picture must lie inside the screen of 480x272");
  }
  if (!known) {
    return failure("unknown_picture", "the mod has no picture " + picture);
  }
  return success(null);
}

// For the main menu (gtts:tiles).
export function count(): int {
  return tiles.length;
}

export function version(): int {
  return changes;
}

export function at(i: int): Tile {
  return tiles[i];
}
