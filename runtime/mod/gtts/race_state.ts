// race(), car() and courses() of gtts:gameplay, and what the race page tells the library (race_watch.ts): built with
// `--module gtts:race_state`. gameplay.ts passes the calls of mods on. The values come from the game's own world
// (api/host_race.cpp).

type Any = any;

class CarState {
  carId: string = "";
  name: string = "";
  position: int = 0;
  lap: int = 0;
  lapTimeMs: int = 0;
  bestLapMs: int = 0;
  gapAheadMs: int = 0;
  speedKmh: float = 0.0;
  rpm: int = 0;
  gear: int = 0;
  boost: float = 0.0;
  throttle: float = 0.0;
  brake: float = 0.0;
  steering: float = 0.0;
  x: float = 0.0;
  y: float = 0.0;
  z: float = 0.0;
  heading: float = 0.0;
  distance: float = 0.0;
  offTrack: boolean = false;
  slip: float[] = [];
}

class RaceState {
  courseId: string = "";
  laps: int = 0;
  lap: int = 0;
  cars: int = 0;
  timeMs: int = 0;
  phase: string = "grid";
  replay: boolean = false;
  owner: string = "";
}

class TimeOfDay {
  id: string = "";
  name: string = "";
}

class Course {
  courseId: string = "";
  name: string = "";
  reverse: boolean = false;
  lengthMetres: int = 0;
  surface: string = "tarmac";
  timesOfDay: TimeOfDay[] = [];
}

class Lap {
  kind: string = "lap";
  car: int = 0;
  lap: int = 0;
  timeMs: int = 0;
  best: boolean = false;
  valid: boolean = true;
  replay: boolean = false;
}

class Sector {
  kind: string = "sector";
  car: int = 0;
  lap: int = 0;
  sector: int = 0;
  timeMs: int = 0;
  replay: boolean = false;
}

class Overtake {
  kind: string = "overtake";
  car: int = 0;
  from: int = 0;
  to: int = 0;
  replay: boolean = false;
}

class Penalty {
  kind: string = "penalty";
  car: int = 0;
  reason: string = "other";
  replay: boolean = false;
}

class Finish {
  kind: string = "race_finish";
  car: int = 0;
  position: int = 0;
  timeMs: int = 0;
  replay: boolean = false;
}

// Whether the race page of the running race screen already tells the library what happens.
let watched: boolean = false;
let listening: boolean = false;
// The slot of the player's car, and the car id and name of each slot.
let player: int = 0;
let labels: string[] = [];
let carNames: string[] = [];
let courseLabel: string = "";
// The player's car has finished.
let home: boolean = false;
let paused: boolean = false;

function ask(name: string, index: int): Any {
  return (__var("gtts:events::host") as Any)(name, [__var("main::ORG"), index]);
}

// Cars stand behind the menus of the race screen too; for mods there are some while the race page is open.
function onCourse(name: string, index: int): Any {
  if ((__var("gtts:events::where") as Any)() == 0) {
    return { ok: false, code: "unavailable", message: "no cars are on a course" };
  }
  return ask(name, index);
}

function replaying(): boolean {
  return (__var("gtts:events::replaying") as Any)();
}

// `make` makes the event anew for each handler (gtts:events send).
function emit(kind: string, make: (mod: int) => Any): void {
  (__var("gtts:events::emit") as Any)(kind, make);
}

function carOf(slot: int): int {
  if (slot == player) {
    return 0;
  }
  return slot < player ? slot + 1 : slot;
}

function slotOf(car: int): int {
  if (car == 0) {
    return player;
  }
  return car <= player ? car - 1 : car;
}

export function raceLeft(): void {
  watched = false;
}

// The race page of the game, to race_watch.ts.
export function racePage(): Any {
  return __var("__projects__::RaceProject::RaceRoot");
}

// The start of this race or replay is told.
let gone: boolean = false;

// The cars stand on the grid.
export function grid(again: boolean): void {
  const org: Any = __var("main::ORG");
  const cars: int = org.getEntryMaxAtCurrentRace();
  const shown: int = (__var("main::RaceOperator") as Any).getTargetSlot(0);
  player = -1;
  labels = [];
  carNames = [];
  let i: int = 0;
  while (i < cars) {
    const driver: Any = org.getEntriedDriverParameter(i);
    const ride: Any = org.getEntriedCarParameter(i);
    // The ghost of a time trial counts as a human too: then it is the car the game shows.
    if (driver != null && driver.isHuman() && (player < 0 || i == shown)) {
      player = i;
    }
    let label: string = "";
    let name: string = "";
    if (ride != null) {
      label = ride.getCarLabel();
      name = (__var("main::gtengine::MSpecDB::getCarName") as Any)(label);
    }
    labels.push(label);
    carNames.push(name);
    i = i + 1;
  }
  courseLabel = (__var("gtts:events::host") as Any)("courses.id",
    [(__var("main::gtengine::MSpecDB::getCourseLabel") as Any)(__var("main::GlobalStatus::game_context").course)] as Any);
  home = false;
  paused = false;
  gone = false;
  if (player < 0) {
    player = 0;
  }
  (__var("gtts:events::host") as Any)("race.begin", [player]);
  (__var("gtts:events::raceGrid") as Any)(cars, ask("race.laps", 0), again);
}

export function go(): void {
  if (!gone) {
    gone = true;
    (__var("gtts:events::raceGo") as Any)();
  }
}

// The game tells only a start from the grid (go); a trial or a start from a place on the course begins with
// the player's car.
export function started(slot: int): void {
  if (slot == player) {
    go();
  }
}

function sector(car: int, lap: int, number: int, timeMs: int): void {
  const replay: boolean = replaying();
  emit("sector", (mod: int): Any => {
    const e: Sector = new Sector();
    e.car = car;
    e.lap = lap;
    e.sector = number;
    e.timeMs = timeMs;
    e.replay = replay;
    return e;
  });
}

// Where the cars are, for the gaps, and the sectors that ended since the last call.
function follow(): void {
  const ended: Any = ask("race.frame", 0);
  let i: int = 0;
  while (i < ended.size) {
    // Lap 0 is the way to the line of a rolling start.
    if (ended[i + 1] > 0) {
      sector(ended[i], ended[i + 1], ended[i + 2], ended[i + 3]);
    }
    i = i + 4;
  }
}

export function pause(now: boolean): void {
  if (now != paused) {
    paused = now ? true : false;  // the game's `==` gives 1 or 0
    (__var("gtts:events::racePaused") as Any)(now);
  }
}

export function lap(slot: int, started: int, timeMs: int, penalty: boolean): void {
  // The first time over the line starts lap 1.
  if (started < 2) {
    return;
  }
  const told: Any = ask("race.lap", slot);
  const taken: int = told["last"] > 0 ? told["last"] : timeMs;
  const car: int = carOf(slot);
  if (told["single"]) {
    sector(car, started - 1, 1, taken);
  } else {
    follow();
  }
  const valid: boolean = !penalty && !told["invalid"];
  const best: boolean = taken <= told["best"];
  const replay: boolean = replaying();
  emit("lap", (mod: int): Any => {
    const e: Lap = new Lap();
    e.car = car;
    e.lap = started - 1;
    e.timeMs = taken;
    e.valid = valid;
    e.best = best;
    e.replay = replay;
    return e;
  });
}

export function overtake(slot: int, from: int, to: int): void {
  // In a time trial the only other car is the ghost.
  if ((__var("main::ORG") as Any).getCurrentRaceParameter().with_ghost == true) {
    return;
  }
  const car: int = carOf(slot);
  const replay: boolean = replaying();
  emit("overtake", (mod: int): Any => {
    const e: Overtake = new Overtake();
    e.car = car;
    // The game counts places from 0.
    e.from = from + 1;
    e.to = to + 1;
    e.replay = replay;
    return e;
  });
}

// The game's numbers of what a penalty is for.
export function penalty(slot: int, reason: int): void {
  const car: int = carOf(slot);
  const replay: boolean = replaying();
  emit("penalty", (mod: int): Any => {
    const e: Penalty = new Penalty();
    e.car = car;
    if (reason == 1 || reason == 2) {
      e.reason = "car";
    } else if (reason == 3 || reason == 4) {
      e.reason = "wall";
    } else if (reason == 5) {
      e.reason = "shortcut";
    }
    e.replay = replay;
    return e;
  });
}

export function finished(slot: int, place: int, forced: boolean): void {
  if (slot == player) {
    home = true;
  }
  if (forced) {
    return;
  }
  const car: int = carOf(slot);
  const timeMs: int = ask("race.lap", slot)["total"];
  const replay: boolean = replaying();
  emit("race_finish", (mod: int): Any => {
    const e: Finish = new Finish();
    e.car = car;
    e.position = place + 1;
    e.timeMs = timeMs;
    e.replay = replay;
    return e;
  });
}

// Each frame, while cars are on a course.
export function raceFrame(deltaMs: float): void {
  // The game tells its page of a pause, but not of every way out of it.
  if (paused && !(__var("main::ORG") as Any).pauseRace) {
    pause(false);
  }
  if ((__var("gtts:events::where") as Any)() != 0) {
    follow();
  }
}

// Before a page of the race screen opens: its project is loaded then.
export function watch(): void {
  if (!listening) {
    listening = true;
    (__var("gtts:events::onFrame") as Any)(raceFrame);
    (__var("gtts:events::onFrame") as Any)(__var("gtts:hud::hudFrame"));
  }
  if (!watched) {
    watched = true;
    (__var("__projects__::RaceProject") as Any).load("/scripts/gtmod/race_watch");
  }
}

export function car(index: int): Any {
  const told: Any = onCourse("race.car", index);
  const result: Any = (__var("gtts:events::answer") as Any)(told);
  if (!result.ok) {
    return result;
  }
  const v: Any = told["value"];
  const s: CarState = new CarState();
  const slot: int = v["slot"];
  if (slot < labels.length) {
    s.carId = labels[slot];
    s.name = carNames[slot];
  }
  s.position = v["position"];
  s.lap = v["lap"];
  s.lapTimeMs = v["lapTimeMs"];
  s.bestLapMs = v["bestLapMs"];
  s.gapAheadMs = v["gapAheadMs"];
  s.speedKmh = v["speedKmh"];
  s.rpm = v["rpm"];
  s.gear = v["gear"];
  s.boost = v["boost"];
  s.throttle = v["throttle"];
  s.brake = v["brake"];
  s.steering = v["steering"];
  s.x = v["x"];
  s.y = v["y"];
  s.z = v["z"];
  s.heading = v["heading"];
  s.distance = v["distance"];
  s.offTrack = v["offTrack"];
  s.slip = v["slip"];
  result.value = s;
  return result;
}

export function race(): Any {
  const told: Any = onCourse("race.state", 0);
  const result: Any = (__var("gtts:events::answer") as Any)(told);
  if (!result.ok) {
    return result;
  }
  const v: Any = told["value"];
  const s: RaceState = new RaceState();
  s.courseId = courseLabel;
  s.laps = v["laps"];
  s.lap = v["lap"];
  s.cars = v["cars"];
  s.timeMs = v["timeMs"];
  s.replay = replaying();
  s.owner = (__var("gtts:launch::holder") as Any)();
  if (home) {
    s.phase = "finished";
  } else if (v["started"]) {
    s.phase = "racing";
  } else if (v["counting"]) {
    s.phase = "countdown";
  }
  result.value = s;
  return result;
}

// A course's name on the course menu. The disc has "Côte d'Azur" encoded to UTF-8 twice.
export function menuName(entry: Any): string {
  return (__var("gtts:std::text_replace") as Any)(entry["menu_name"], "Ã´", "ô");
}

function addCourse(list: Course[], label: string, entry: Any): void {
  const code: Any = (__var("main::gtengine::MSpecDB::getCourseCode") as Any)(label);
  if (code == __var("main::gtengine::MSpecDB::NO_CODE64")) {
    return;
  }
  const c: Course = new Course();
  c.courseId = (__var("gtts:events::host") as Any)("courses.id", [label] as Any);
  c.name = menuName(entry);
  c.reverse = label.substr(0, 2) == "r_";
  c.lengthMetres = entry["length"].toFloat().toInt();
  const condition: Any = (__var("main::gtengine::MSpecDB::getCourseCondition") as Any)(code);
  if (condition == __var("main::gtengine::CourseCondition::DIRT")) {
    c.surface = "dirt";
  } else if (condition == __var("main::gtengine::CourseCondition::SNOW")) {
    c.surface = "snow";
  }
  const times: Any = (__var("gtts:events::host") as Any)("tracks.times", [label, __var("main::pdistd::MLocale::getLanguage")()] as Any);
  let i: int = 0;
  while (i < times.size) {
    const t: TimeOfDay = new TimeOfDay();
    t.id = times[i]["id"];
    t.name = times[i]["name"];
    c.timesOfDay.push(t);
    i = i + 1;
  }
  list.push(c);
}

// The courses of the game's course menu, in its order; one that has a reverse layout is followed by it.
export function courses(): Any {
  const data: Any = (__var("main::pdiapp::XmlUtil::loadCourseMap") as Any)("/textdata/gt5m/courselist.xml", "CourseData", "course", "code");
  const all: Any = data.array;
  const entries: Any = data.map;
  const list: Course[] = [];
  let i: int = 0;
  while (i < all.size) {
    const code: Any = all[i];
    const entry: Any = entries[code];
    // A track of a mod that is not installed has a row, so that the save stays good, and no place here.
    if (entry["category"] != "gone") {
      const label: string = (__var("main::gtengine::MSpecDB::getCourseLabel") as Any)(code);
      addCourse(list, label, entry);
      if (entry["has_reverse"] == "true") {
        addCourse(list, "r_" + label, entry);
      }
    }
    i = i + 1;
  }
  return (__var("gtts:events::success") as Any)(list);
}
