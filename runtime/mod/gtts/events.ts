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
  // race_end: whether the mod that gets this launched the race.
  owner: boolean = false;
  // tile_press: the tile, as its mod named it.
  tileId: string = "";
}

type Any = any;
type Handler = (payload: Any) => unknown;

// The game's page widget of a menu; only gtts:ui looks inside.
type Page = object;

class Result {
  ok: boolean = true;
  value: int = 0;
  code: string = "";
  message: string = "";
}

// Whether the career in the game's memory is the one the player plays. The game makes a new one at the start and puts
// the player's save in its place while its first page is open: what a mod did before that would be lost.
let career: boolean = false;

export function careerStands(): boolean {
  return career;
}

// The game is about to put a loaded career in the place of the one there is (loader.ts).
export function careerGoes(): void {
  career = false;
}

function mended(place: string, code: Any): Any {
  const label: Any = host("courses.mend", [place, __var("main::gtengine::MSpecDB::getCourseLabel")(code)] as Any);
  if (label == "") {
    return code;
  }
  if (place == "course") {
    __var("main::GlobalStatus::game_context").course_id = host("courses.menu_id", [label] as Any);
  }
  return __var("main::gtengine::MSpecDB::getCourseCode")(label);
}

// It is there now (loader.ts). A course it names may be a track that is gone, or one that has come back.
export function careerComes(): void {
  const context: Any = __var("main::GlobalStatus::game_context");
  context.course = mended("course", context.course);
  context.arcade_course = mended("arcade", context.arcade_course);
  const player: Any = __var("main::GlobalStatus::checkout")().user_profile;
  const favourites: Any = player.option.favorite_courses;
  let i: int = 0;
  while (i < favourites.size) {
    favourites[i] = mended("favourite." + i, favourites[i]);
    i = i + 1;
  }
  host("courses.mend_calendar", [player.calendar] as Any);
}

// Whether no race can be run on this course; the player is then told why. For the game's own ways into one (tiles.ts).
export function refuses(context: Any, code: Any): boolean {
  const why: Any = host("courses.refusal", [__var("main::gtengine::MSpecDB::getCourseLabel")(code),
    __var("main::pdistd::MLocale::getLanguage")()] as Any);
  if (why == "") {
    return false;
  }
  __var("main::DialogUtil::openConfirmDialog")(context, 0, why, null, null, null);
  return true;
}

class Ready {
  kind: string = "career_ready";
}

class Subscription {
  id: int = 0;
  event: string = "";
  handler: Handler | nil = null;
  once: boolean = false;
  live: boolean = true;
  mod: int = -1;
}

let names: string[] = ["game_start", "menu_open", "race_start", "race_end", "frame", "tile_press", "menu_close", "race_grid", "race_go",
  "race_pause", "lap", "sector", "overtake", "penalty", "race_finish", "day_change", "car_change", "before_save",
  "mod_message", "career_ready", "settings_open"];
let subscriptions: Subscription[] = [];
// Those to "frame", apart: they are gone through for every frame.
let frames: Subscription[] = [];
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
// The mod whose race is on the race screen, -1 for one of the player's own.
let launcher: int = -1;
// The page that is open, for its menu_close.
let opened: string = "";
// Subscriptions that are over and still in their lists.
let dead: int = 0;

// The mod the library last said it works for, -1 for none, to go back to after another's function. Whose code really
// runs is the host's to say: owner().
let running: int = -1;

// A function of C++ by its name (runtime/mod/api/gtts_host.hpp); nil when there is none.
export function host(name: string, args: Any): Any {
  return __var("main::pdiext::MSystemPatch::pcHost")(name, args);
}

// The code of mod `mod` runs from here on, -1 for none. False when that mod is off: it must not be called.
export function own(mod: int): boolean {
  running = mod;
  return host("core.own", [mod]);
}

// How many scripts the mods have.
export function slots(): int {
  return host("core.slots", []);
}

// The script `slot` is about to run, as its mod. False when an earlier one of that mod has ended it.
export function enterSlot(slot: int): boolean {
  return own(host("core.mod_of", [slot]));
}

// Calls a function a mod gave the library, as that mod. Every call into a mod goes this way.
export function call(mod: int, handler: Handler, payload: Any): void {
  const outer: int = running;
  if (own(mod)) {
    handler(payload);
  }
  own(outer);
}

export function racing(): boolean {
  return inRace;
}

// The number of the mod whose main() or handler is running, -1 for none.
export function owner(): int {
  return host("core.mod", []);
}

class CarView {
  carId: string = "";
  name: string = "";
  colour: int = 0;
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

export function newCarView(carId: string, name: string, colour: int): CarView {
  const v: CarView = new CarView();
  v.carId = carId;
  v.name = name;
  v.colour = colour;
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

// The Result of what a host function answered.
export function answer(told: Any): Result {
  const r: Result = new Result();
  if (told == null) {
    return failure("unavailable", "not available here");
  }
  r.ok = told["ok"];
  r.value = told["value"];
  if (!r.ok) {
    r.code = told["code"];
    r.message = told["message"];
  }
  return r;
}

// A comparison of two different kinds of value is nil in this VM, which ends the mod: so what a mod gives is looked
// at first.
export function isText(value: Any): boolean {
  return value != null && value.isInstanceOf(__var("System::String"));
}

// A whole number; the game counts credits and days in its long ones.
export function isInt(value: Any): boolean {
  return value != null && (value.isInstanceOf(__var("System::Int")) || value.isInstanceOf(__var("System::Long")));
}

export function isNumber(value: Any): boolean {
  return isInt(value) || (value != null && (value.isInstanceOf(__var("System::Float")) || value.isInstanceOf(__var("System::Double"))));
}

export function isMap(value: Any): boolean {
  return value != null && value.isInstanceOf(__var("System::Map"));
}

function subscribe(event: string, handler: Handler, once: boolean): Result {
  if (!host("core.callable", [handler])) {
    return failure("invalid_handler", "the handler is no function");
  }
  let i: int = 0;
  while (isText(event) && i < names.length && names[i] != event) {
    i = i + 1;
  }
  if (i == names.length || !isText(event)) {
    return failure("invalid_event", "no such event");
  }
  if (event == "day_change" || event == "car_change") {
    if (lookers == 0 && career) {
      look(true);
    }
    lookers = lookers + 1;
  }
  count = count + 1;
  const s: Subscription = new Subscription();
  s.id = count;
  s.event = event;
  s.handler = handler;
  s.once = once;
  s.mod = owner();
  if (event == "frame") {
    frames.push(s);
  } else {
    subscriptions.push(s);
  }
  return success(count);
}

export function on(event: string, handler: Handler): Result {
  return subscribe(event, handler, false);
}

export function once(event: string, handler: Handler): Result {
  return subscribe(event, handler, true);
}

function end(list: Subscription[], id: int): boolean {
  const mod: int = owner();
  let i: int = 0;
  while (i < list.length) {
    const s: Subscription = list[i];
    if (s.id == id && s.live && (s.mod == mod || mod < 0)) {
      s.live = false;
      dead = dead + 1;
      return true;
    }
    i = i + 1;
  }
  return false;
}

export function off(id: int): Result {
  if (isInt(id) && (end(subscriptions, id) || end(frames, id))) {
    return success(id);
  }
  return failure("invalid_subscription", "no such subscription");
}

// The page of the running menu_open event, nil outside one.
export function current(): Page | nil {
  return page;
}

// The main menu while it is open, nil elsewhere; its language is the game's own code.
let mainMenu: Page | nil = null;
let language: string = "";
// The page of the menu that is open, for a mod that is read again meanwhile.
let openPage: Page | nil = null;

export function home(): Page | nil {
  return opened == "GTTopRoot" ? mainMenu : null;
}

// Makes an event for the mod `mod`: each handler gets its own, so that nothing a mod writes into one reaches another.
type Make = (mod: int) => Any;

// Sends the event `kind` to all who subscribed to it; `to`: to that mod only.
function send(kind: string, make: Make, to: int): void {
  const size: int = subscriptions.length;
  const outer: int = running;
  let i: int = 0;
  while (i < size) {
    const s: Subscription = subscriptions[i];
    if (s.live && s.event == kind && (to < 0 || s.mod == to)) {
      if (s.once) {
        s.live = false;
        dead = dead + 1;
      }
      const handler: Handler | nil = s.handler;
      if (handler != null && own(s.mod)) {
        handler(make(s.mod));
      }
    }
    i = i + 1;
  }
  own(outer);
}

// An event of the library's other modules, for all who subscribed to it.
export function emit(kind: string, make: Make): void {
  send(kind, make, -1);
}

export function emitTo(kind: string, make: Make, mod: int): void {
  send(kind, make, mod);
}

class Frame {
  kind: string = "frame";
  // The length of the last frame in the game's time.
  deltaMs: float = 0.0;
  place: string = "menu";
}

// Where the race on the race screen is run; what the game has chosen there changes with the next race of an event.
let courseId: string = "";

function course(): string {
  const label: Any = __var("main::gtengine::MSpecDB::getCourseLabel")(__var("main::GlobalStatus::game_context").course);
  return label == null ? "" : host("courses.id", [label] as Any);
}

// The cars are on the course, as a race or as its replay.
let driving: boolean = false;
let replay: boolean = false;
let pausing: boolean = false;
// The arguments of a host function that takes none.
let nothing: Any = [];
let everyFrame: ((deltaMs: float) => void)[] = [];

// The library's own work of each frame, before the mods' handlers.
export function onFrame(work: (deltaMs: float) => void): void {
  everyFrame.push(work);
}

// What the library's modules take away of a mod that was stopped: tiles, pages, changes.
let everyStop: ((mod: int) => void)[] = [];

export function onStop(work: (mod: int) => void): void {
  everyStop.push(work);
}

function endAll(list: Subscription[], mod: int): void {
  let i: int = 0;
  while (i < list.length) {
    if (list[i].mod == mod && list[i].live) {
      list[i].live = false;
      dead = dead + 1;
    }
    i = i + 1;
  }
}

function ended(): void {
  const mods: Any = host("core.ended", []);
  let i: int = 0;
  while (i < mods.size) {
    endAll(subscriptions, mods[i]);
    endAll(frames, mods[i]);
    let k: int = 0;
    while (k < everyStop.length) {
      everyStop[k](mods[i]);
      k = k + 1;
    }
    forget(mods[i]);
    i = i + 1;
  }
  (__var("gtts:tiles::refresh") as Any)();
  if (home() != null) {
    __var("gtts:ui::stopped")(mainMenu, language);
  }
  again(host("core.reload", nothing));
}

// What other modules hold of a mod that is off: its tiles, its pictures on the open page and its changes to races.
function forget(mod: int): void {
  (__var("gtts:ui_state::dropTiles") as Any)(mod);
  const drawn: Any = __var("gtts:tiles::drawn");
  let i: int = drawn.size - 1;
  while (i >= 0) {
    if (drawn[i][0] == mod) {
      (__var("gtts:tiles::clear") as Any)(mod, drawn[i][1]);
    }
    i = i - 1;
  }
  (__var("gtts:gameplay::changes") as Any)[mod] = null;
  (__var("gtts:launch::forget") as Any)(mod);
}

// A mod the test connection has read again (core.reload): its scripts run as at the start of the game, and it hears
// what it has missed since then.
function again(what: Any): void {
  if (what.size == 0) {
    return;
  }
  const mod: int = what[0];
  let i: int = 1;
  while (i < what.size) {
    // Off once one of them has failed.
    if (own(mod)) {
      (__var("gtts:tiles::loadScript") as Any)("/scripts/gtmod/slot" + what[i]);
      (__var("gtts:run::run") as Any)(what[i]);
    }
    i = i + 1;
  }
  own(-1);
  send("game_start", (to: int): Any => {
    const payload: Payload = new Payload();
    payload.kind = "game_start";
    return payload;
  }, mod);
  if (career) {
    send("career_ready", (to: int): Any => new Ready(), mod);
  }
  // The menu that is open, so that what the mod puts on it is seen at once.
  if (opened != "" && openPage != null) {
    page = openPage;
    send("menu_open", (to: int): Any => {
      const payload: Payload = new Payload();
      payload.kind = "menu_open";
      payload.menuId = opened;
      payload.language = language == "FR" ? "fr" : language == "ES" ? "es" : "en";
      return payload;
    }, mod);
    page = null;
  }
  (__var("gtts:tiles::refresh") as Any)();
  host("core.reloaded", [mod]);
}

class Grid {
  kind: string = "race_grid";
  cars: int = 0;
  laps: int = 0;
  replay: boolean = false;
}

class Go {
  kind: string = "race_go";
  replay: boolean = false;
}

class Pause {
  kind: string = "race_pause";
  paused: boolean = false;
}

export function where(): int {
  return driving ? (replay ? 2 : 1) : 0;
}

// What race_watch.ts sees on the race page. The cars stand on the grid of a race or its replay.
export function raceGrid(cars: int, laps: int, again: boolean): void {
  driving = true;
  courseId = course();
  replay = again ? true : false;  // the game's `==` gives 1 or 0
  pausing = false;
  host("core.place", [where()]);
  const shown: boolean = replay;
  emit("race_grid", (mod: int): Any => {
    const g: Grid = new Grid();
    g.cars = cars;
    g.laps = laps;
    g.replay = shown;
    return g;
  });
}

export function raceGo(): void {
  const shown: boolean = replay;
  emit("race_go", (mod: int): Any => {
    const g: Go = new Go();
    g.replay = shown;
    return g;
  });
}

export function racePaused(paused: boolean): void {
  if (paused == pausing) {
    return;
  }
  pausing = paused;
  emit("race_pause", (mod: int): Any => {
    const p: Pause = new Pause();
    p.paused = paused;
    return p;
  });
}

// The race page is gone: a menu, the prizes or the replay follow.
export function raceOver(): void {
  driving = false;
  pausing = false;
  host("core.place", [where()]);
}

// The race stands still in the game's pause menu.
export function held(): boolean {
  return pausing;
}

export function replaying(): boolean {
  return replay;
}


// The race screen has closed, whichever way: what mods changed for the race is put back.
export function raceLeft(): void {
  raceOver();
  host("core.race_left", []);
}

function living(list: Subscription[]): Subscription[] {
  const left: Subscription[] = [];
  let i: int = 0;
  while (i < list.length) {
    if (list[i].live) {
      left.push(list[i]);
    }
    i = i + 1;
  }
  return left;
}

class DayChange {
  kind: string = "day_change";
  day: int = 0;
}

class CarChange {
  kind: string = "car_change";
  carId: string = "";
  colour: int = 0;
}

class BeforeSave {
  kind: string = "before_save";
}

// The career's day and car as they were last seen; -1 while nobody waits for a change.
let lastDay: int = -1;
let lastCar: string = "";
let lastColour: int = 0;
// Whether the career had no car then.
let walking: boolean = false;
let frameCount: int = 0;
// How many subscriptions to day_change and car_change there have been.
let lookers: int = 0;

// Looks whether the day or the car is another one. `first`: only remembers them.
function look(first: boolean): void {
  if (!first && lastDay < 0) {
    return;
  }
  const profile: Any = __var("gtts:career::profile")();
  if (profile == null) {
    return;
  }
  const day: int = profile.calendar.getGameDay() + 1;
  const riding: Any = profile.garage.getRidingCar();
  let label: string = riding == null ? "" : riding.getCarLabel();
  let colour: int = riding == null ? 0 : riding.color;
  // Between two menus the player may sit in none for a moment; that and the first one after the start are no change.
  if (label == "no such car" || label == "") {
    label = lastCar;
    colour = lastColour;
  }
  const newDay: boolean = day != lastDay;
  const newCar: boolean = (label != lastCar || colour != lastColour) && (lastCar != "" || walking);
  lastDay = day;
  lastCar = label;
  lastColour = colour;
  if (first) {
    walking = profile.garage.getCarCount() == 0;
    return;
  }
  if (newDay) {
    emit("day_change", (mod: int): Any => {
      const d: DayChange = new DayChange();
      d.day = day;
      return d;
    });
  }
  if (newCar) {
    const carId: string = label;
    const paint: int = colour;
    emit("car_change", (mod: int): Any => {
      const c: CarChange = new CarChange();
      c.carId = carId;
      c.colour = paint;
      return c;
    });
  }
}

// ---- The game's own dialogs, the one while it saves among them. They run the menus' events themselves: a page that
// goes or a race that starts in there takes away what the game's script goes on with.
let dialogs: int = 0;
let waiting: Any = [];

class Waiting {
  context: Any = null;
  work: Any = null;
}

// Whether `work`, an event of the menu `context`, has to wait for a dialog of the game; it is called again after it.
export function waits(context: Any, work: Any): boolean {
  if (dialogs == 0) {
    return false;
  }
  const w: Waiting = new Waiting();
  w.context = context;
  w.work = work;
  waiting.push(w);
  return true;
}

// A dialog of the game opens or has closed (loader.ts).
export function dialogOpens(): void {
  dialogs = dialogs + 1;
}

export function dialogClosed(): void {
  dialogs = dialogs - 1;
  if (dialogs > 0) {
    return;
  }
  const ready: Any = waiting;
  waiting = [];
  let i: int = 0;
  while (i < ready.size) {
    const w: Waiting = ready[i];
    w.context.pushEvent(__var("main::menu::MFunctionEvent")(w.work, w.context));
    i = i + 1;
  }
}

// The game is about to write the career (loader.ts).
export function saving(): void {
  emit("before_save", (mod: int): Any => new BeforeSave());
}

// Once for every frame the game shows, after its own scripts (loader.ts).
export function frame(): void {
  let deltaMs: float = __var("main::pdiext::MSystemPatch::pcHost")("core.frame", nothing);
  if (deltaMs < 0.0) {
    deltaMs = -1.0 - deltaMs;
    ended();
  }
  let i: int = 0;
  while (i < everyFrame.length) {
    everyFrame[i](deltaMs);
    i = i + 1;
  }
  if (dead > 16) {
    subscriptions = living(subscriptions);
    frames = living(frames);
    dead = 0;
  }
  frameCount = frameCount + 1;
  if (lookers > 0 && !inRace && frameCount % 15 == 0) {
    look(false);
  }
  if (frames.length == 0) {
    return;
  }
  const place: string = replay ? "replay" : "race";
  const size: int = frames.length;
  i = 0;
  while (i < size) {
    const s: Subscription = frames[i];
    // own() written out: this runs for every mod and frame.
    running = s.mod;
    if (s.live && __var("main::pdiext::MSystemPatch::pcHost")("core.own", [s.mod])) {
      if (s.once) {
        s.live = false;
        dead = dead + 1;
      }
      // Its own event, as in send(): a frame costs half as much again for each handler, which one event for all would save.
      const f: Frame = new Frame();
      f.deltaMs = deltaMs;
      if (driving) {
        f.place = place;
      }
      const handler: Any = s.handler;
      handler(f);
    }
    i = i + 1;
  }
  own(-1);
}

// The running mod starts the race that opens next.
export function launched(): void {
  launcher = owner();
}

// The launched race does not come after all.
export function launchOver(): void {
  launcher = -1;
}

// The open page is left, for another one or the race (loader.ts).
export function closing(): void {
  if (opened == "") {
    return;
  }
  const menuId: string = opened;
  send("menu_close", (mod: int): Any => {
    const payload: Payload = new Payload();
    payload.kind = "menu_close";
    payload.menuId = menuId;
    return payload;
  }, -1);
  opened = "";
  openPage = null;
  mainMenu = null;
}

// The race screen is opening and the player has `cash` credits.
export function enter(cash: int): void {
  closing();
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
  const course: string = courseId;
  const prize: int = cash - before;
  const by: int = launcher;
  before = cash;
  send("race_end", (mod: int): Any => {
    const payload: Payload = new Payload();
    payload.kind = "race_end";
    payload.courseId = course;
    payload.finished = position > 0;
    payload.position = position;
    payload.time = time;
    payload.prize = prize;
    payload.owner = mod == by;
    return payload;
  }, -1);
  return "event race_end place=" + position + " time=" + time + " prize=" + prize;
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
      courseId = course();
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
  const line: string = boards == 0 ? raceEnd(0, "", cash) : settle("", cash);
  launcher = -1;
  return line;
}

// Handlers run in registration order; `detail` is the menu or course of the event, `menu` the page
// a menu_open handler may draw on. A handler added while an event runs waits for the next.
export function dispatch(kind: string, detail: string, menu: Page | nil, locale: string): void {
  if (kind == "menu_open" && !career && detail != "BootRoot") {
    career = true;
    if (lookers > 0) {
      look(true);
    }
    emit("career_ready", (mod: int): Any => new Ready());
  }
  const opens: boolean = kind == "menu_open";
  if (opens) {
    opened = detail;
    openPage = menu;
    if (detail == "GTTopRoot") {
      mainMenu = menu;
      language = locale;
    }
  } else if (kind == "race_start") {
    courseId = course();
    // Put a mod's track on the card while the race page is open, before the race reads the course.
    host("tracks.prepare", [courseId] as Any);
  }
  const raced: string = courseId;
  page = menu;
  send(kind, (mod: int): Any => {
    const payload: Payload = new Payload();
    payload.kind = kind;
    if (opens) {
      payload.menuId = detail;
      // The game's own code for its language: "GB", "FR", "ES" or another one.
      payload.language = locale == "FR" ? "fr" : locale == "ES" ? "es" : "en";
    } else if (kind == "race_start") {
      payload.courseId = raced;
    }
    return payload;
  }, -1);
  page = null;
}

// Whether the mod has a page of settings: it waits for settings_open.
export function hasSettings(mod: int): boolean {
  let i: int = 0;
  while (i < subscriptions.length) {
    const s: Subscription = subscriptions[i];
    if (s.live && s.mod == mod && s.event == "settings_open") {
      return true;
    }
    i = i + 1;
  }
  return false;
}

// The player asked for the settings of the mod `to` on the Mods page.
export function openSettings(to: int): void {
  send("settings_open", (mod: int): Any => {
    const payload: Payload = new Payload();
    payload.kind = "settings_open";
    return payload;
  }, to);
}

// The player pressed the tile `tileId` of the mod `to` on the main menu `menu`.
export function press(to: int, tileId: string, menu: Page | nil): void {
  page = menu;
  send("tile_press", (mod: int): Any => {
    const payload: Payload = new Payload();
    payload.kind = "tile_press";
    payload.tileId = tileId;
    return payload;
  }, to);
  page = null;
}
