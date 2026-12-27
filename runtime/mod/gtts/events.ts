// gtts:events inside the game's script VM (built with `--module gtts:events`). The loader's hooks call
// dispatch(); a mod subscribes with on(), once() and off() as declared in api/gtts.d.ts.

class Payload {
  kind: string = "";
  menuId: string = "";
  // menu_open: the language the game runs in: "en", "fr" or "es".
  language: string = "";
  courseId: string = "";
  // race_end: whether the race was run to its end, then the player's place (1 = first) and race
  // time as the result board shows it, and the credits the race paid.
  finished: boolean = false;
  position: int = 0;
  time: string = "";
  prize: int = 0;
  // tile_press: the tile, as its mod named it.
  tileId: string = "";
}

type Handler = (payload: Payload) => unknown;

// The game's page widget of a menu; only gtts:ui looks inside.
type Page = object;

class Result {
  ok: boolean = true;
  value: int = 0;
  code: string = "";
  message: string = "";
}

class Subscription {
  id: int = 0;
  event: string = "";
  handler: Handler | nil = null;
  once: boolean = false;
  live: boolean = true;
  mod: int = -1;
}

let subscriptions: Subscription[] = [];
let count: int = 0;
let page: Page | nil = null;
// From the opening of the race screen until it is left: one or more races, and each one that is
// finished shows a result board. Its prize is paid after the board, so `place` and `raceTime` wait
// for the next menu. `before` is the credits before the race being run, plus what mods added since:
// the difference to the credits now is the prize.
let inRace: boolean = false;
let boards: int = 0;
let place: int = 0;
let raceTime: string = "";
let before: int = 0;

// The mod whose main() or handler runs, by the first of its script slots (0..7); -1 for none.
let running: int = -1;
// The first slot of the mod in each slot.
let firstSlots: int[] = [0, 1, 2, 3, 4, 5, 6, 7];

export function racing(): boolean {
  return inRace;
}

// The script in slot `slot` belongs to the mod whose first script is in slot `first`.
export function share(slot: int, first: int): void {
  firstSlots[slot] = first;
}

// The script in slot `slot` runs from now on, -1 for none.
export function own(slot: int): void {
  running = slot < 0 ? -1 : firstSlots[slot];
}

export function owner(): int {
  return running;
}

class CarView {
  carId: string = "";
  name: string = "";
}

class CarSpec {
  carId: string = "";
  name: string = "";
  price: int = 0;
  sellPrice: int = 0;
  year: int = 0;
  countryCode: string = "";
  makerLabel: string = "";
  tunerLabel: string = "";
  category: int = 0;
  powerPs: int = 0;
  torque: string = "";
  massKg: int = 0;
  lengthMm: int = 0;
  widthMm: int = 0;
  heightMm: int = 0;
  drivetrain: string = "";
  displacement: string = "";
}

export function newCarView(carId: string, name: string): CarView {
  const v: CarView = new CarView();
  v.carId = carId;
  v.name = name;
  return v;
}

export function newCarSpec(carId: string, name: string): CarSpec {
  const s: CarSpec = new CarSpec();
  s.carId = carId;
  s.name = name;
  return s;
}

// The catalogue's text for a value it does not list.
export function catalogText(text: string): string {
  if (text == "-" || text == "- " || text == "---") {
    return "";
  }
  return text;
}

export function failure(code: string, message: string): Result {
  const r: Result = new Result();
  r.ok = false;
  r.code = code;
  r.message = message;
  return r;
}

// The answer while the game has no profile yet, at game_start.
export function unavailable(): Result {
  return failure("unavailable", "no career is loaded yet");
}

export function success(value: int): Result {
  const r: Result = new Result();
  r.value = value;
  return r;
}

function subscribe(event: string, handler: Handler, once: boolean): Result {
  if (event != "game_start" && event != "menu_open" && event != "race_start" && event != "race_end" &&
      event != "tile_press") {
    return failure("invalid_event", "no such event");
  }
  count = count + 1;
  const s: Subscription = new Subscription();
  s.id = count;
  s.event = event;
  s.handler = handler;
  s.once = once;
  s.mod = running;
  subscriptions.push(s);
  return success(count);
}

export function on(event: string, handler: Handler): Result {
  return subscribe(event, handler, false);
}

export function once(event: string, handler: Handler): Result {
  return subscribe(event, handler, true);
}

export function off(id: int): Result {
  let i: int = 0;
  while (i < subscriptions.length) {
    const s: Subscription = subscriptions[i];
    if (s.id == id && s.live) {
      s.live = false;
      return success(id);
    }
    i = i + 1;
  }
  return failure("invalid_subscription", "no such subscription");
}

// The page of the running menu_open event, nil outside one.
export function current(): Page | nil {
  return page;
}

// `to`: the mod whose handlers run, -1 for all.
function send(payload: Payload, to: int): void {
  const size: int = subscriptions.length;
  const outer: int = running;
  let i: int = 0;
  while (i < size) {
    const s: Subscription = subscriptions[i];
    if (s.live && s.event == payload.kind && (to < 0 || s.mod == to)) {
      if (s.once) {
        s.live = false;
      }
      const handler: Handler | nil = s.handler;
      if (handler != null) {
        running = s.mod;
        handler(payload);
      }
    }
    i = i + 1;
  }
  running = outer;
}

// The race screen is opening and the player has `cash` credits.
export function enter(cash: int): void {
  inRace = true;
  boards = 0;
  place = 0;
  before = cash;
}

// A mod added `delta` credits: they are not prize money.
export function paid(delta: int): void {
  before = before + delta;
}

// Sends the race_end of the race that ended at `position`, 0 for one given up. Returns the line for
// the game log.
function raceEnd(position: int, time: string, cash: int): string {
  const payload: Payload = new Payload();
  payload.kind = "race_end";
  payload.finished = position > 0;
  payload.position = position;
  payload.time = time;
  payload.prize = cash - before;
  before = cash;
  const line: string = "event race_end place=" + position + " time=" + time + " prize=" + payload.prize;
  send(payload, -1);
  return line;
}

// The result board is opening, so a race was finished: `order` lists the car slots by place and
// `slot` is the player's.
export function result(slot: int, order: int[], time: string): void {
  let i: int = 0;
  while (i < order.length) {
    if (order[i] == slot) {
      boards = boards + 1;
      place = i + 1;
      raceTime = time;
    }
    i = i + 1;
  }
}

// The menu `menuId` opened on the race screen and the player has `cash` credits. A finished race is
// reported at the first menu past its replay and prize, when the prize is paid. Returns the line for
// the game log, "" when there is nothing to report.
export function settle(menuId: string, cash: int): string {
  if (place == 0 || menuId == "OnboardMeterRoot" || menuId == "PrizeRoot") {
    return "";
  }
  const position: int = place;
  place = 0;
  return raceEnd(position, raceTime, cash);
}

// The race screen is closed. A finished race not yet reported is, and a visit without one ends a
// race given up. Returns the line for the game log, "" when every race was already reported.
export function leave(cash: int): string {
  inRace = false;
  if (boards == 0) {
    return raceEnd(0, "", cash);
  }
  return settle("", cash);
}

// Handlers run in registration order; `detail` is the menu or course of the event, `menu` the page
// a menu_open handler may draw on. A handler added while an event runs waits for the next.
export function dispatch(kind: string, detail: string, menu: Page | nil, locale: string): void {
  const payload: Payload = new Payload();
  payload.kind = kind;
  if (kind == "menu_open") {
    payload.menuId = detail;
    // The game's own code for its language: "GB", "FR", "ES" or another one.
    payload.language = locale == "FR" ? "fr" : locale == "ES" ? "es" : "en";
  } else {
    payload.courseId = detail;
  }
  page = menu;
  send(payload, -1);
  page = null;
}

// The player pressed the tile `tileId` of the mod `to` on the main menu `menu`.
export function press(to: int, tileId: string, menu: Page | nil): void {
  const payload: Payload = new Payload();
  payload.kind = "tile_press";
  payload.tileId = tileId;
  page = menu;
  send(payload, to);
  page = null;
}
