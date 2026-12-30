// The races and trials mods describe: launchRace, launchTimeTrial, launchDriftTrial and
// launchChallenge of gtts:gameplay, checked here, built from the game's own race plans and started as
// the start button of the single player page does. The changes mods make to the player's next single
// race (setLapLimit and the others, gameplay.ts) end in the same plan. race_page.ts, trial_page.ts
// and drift_page.ts, loaded into the race project, read it and hold the game to it.
type Any = any;

const TYPE_GRID: int = 0;
const TYPE_ROLLING: int = 6;  // ROLLING2: the clock starts at the line
const TYPE_STANDING: int = 10; // where the challenge puts the cars, standing
const TYPE_PLACED: int = 11;   // the same, rolling at its speed until the lights are through

export class Assists {
  tcs: Any = null;
  asm: Any = null;
  steering: Any = null;
}

export class Rival {
  carId: string = "";
  code: Any = null;
  skill: int = 0;
  delay: Any = null;
  colour: int = 0;
  braking: Any = null;
  cornering: Any = null;
  setup: Any = null;
  at: Any = null;
  speed: int = 0;
}

export class Plan {
  // Described by a mod, or a race of the player's own with changes.
  launched: boolean = false;
  kind: string = "race";
  loaded: boolean = false;
  course: Any = null;
  laps: Any = null;
  limit: Any = null;
  start: int = TYPE_GRID;
  delay: int = 0;
  assists: Any = null;
  opponents: Any = null;
  prizes: Any = null;
  car: Any = null;
  code: Any = null;
  setup: Any = null;
  physics: Any = null;
  collisions: boolean = true;
  boost: int = 0;
  ghost: boolean = true;
  fullLap: boolean = false;
  // Its times and points may enter the player's records.
  records: boolean = false;
  // The road goes from A to B: one lap, from the grid to the finish.
  open: boolean = false;
  // The number of its time of day.
  time: int = 0;
  // The best time of a trial's runs so far: on a road from A to B each run is a race of its own to the game.
  best: int = 0;
  goal: string = "";
  value: float = 0.0;
  startAt: Any = null;
  startSpeed: int = 0;
  finishAt: Any = null;
  failOn: string[] = [];
  text: string = "";
  mod: int = -1;
  // The championship this race is a round of (championship.ts), until it has counted.
  cup: Any = null;
  onEnd: Any = null;
  // The run on the track: why it failed, "" so far; and the result not yet told.
  failed: string = "";
  reached: Any = null;
  // A challenge that is decided leaves the track after so many ms; 0 while it runs.
  over: float = 0.0;
  // When it was decided, in ms since the start.
  after: int = 0;
  // The player's place at the start, 0 before it.
  from: int = 0;
  result: Any = null;
  told: boolean = false;
}

export function fresh(): Plan {
  return new Plan();
}

export class RaceResult {
  finished: boolean = false;
  position: int = 0;
  timeMs: int = 0;
  bestLapMs: int = 0;
  order: int[] = [];
  value: float = 0.0;
  reason: string = "";
}

class Kept {
  course: Any = null;
  mode: Any = null;
  asm: Any = null;
  tcs: Any = null;
  steering: Any = null;
  level: Any = null;
  licence: Any = null;
}

// The open menu's context and name, "" between menus.
let context: Any = null;
let menuName: string = "";
// The race being started or on the race screen, nil when no mod has a hand in it.
let plan: Any = null;
// The player's own choices a race changes while its screen is open, to be put back.
let kept: Any = null;
// The context of the race itself, or of its replay, while it is on.
let track: Any = null;

function fail(code: string, words: string): Any {
  return __var("gtts:events::failure")(code, words);
}

function ok(value: Any): Any {
  return __var("gtts:events::success")(value);
}

// ---- Reading what a mod passes: any value may arrive here.
export function is(value: Any, type: Any): boolean {
  return value != null && value.isInstanceOf(type);
}

// `value` as a whole number from `low` to `high`, or nil.
export function amount(value: Any, low: int, high: int): Any {
  if (!__var("gtts:events::isInt")(value)) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value.toInt();
}

// `value` as a number from `low` to `high`, or nil.
function number(value: Any, low: float, high: float): Any {
  if (!__var("gtts:events::isNumber")(value)) {
    return null;
  }
  const given: Any = value.toFloat();
  if (!(given >= low && given <= high)) {
    return null;
  }
  return given;
}

function callable(value: Any): boolean {
  return __var("gtts:events::host")("core.callable", [value] as Any);
}

function carCode(carId: Any): Any {
  const found: Any = __var("gtts:cars::find")(carId);
  return found.ok ? found.value : null;
}

// The game's code of a course the course menu offers, or nil. A reverse layout is `r_` and the
// label of a course that has one; the database also knows courses that cannot be raced.
export function courseCode(courseId: Any): Any {
  if (!is(courseId, __var("System::String"))) {
    return null;
  }
  const none: Any = __var("main::gtengine::MSpecDB::NO_CODE64");
  // A mod's track ("<mod>:<track>") has a label of ours; one that is not there names nothing.
  const wanted: Any = __var("gtts:events::host")("courses.label", [courseId] as Any);
  let label: Any = wanted;
  if (wanted.beginWith("r_")) {
    label = wanted.substr(2);
  }
  let code: Any = __var("main::gtengine::MSpecDB::getCourseCode")(label);
  if (code == none) {
    return null;
  }
  const list: Any = __var("main::pdiapp::XmlUtil::loadCourseMap")("/textdata/gt5m/courselist.xml", "CourseData", "course", "code");
  const entry: Any = list.map[code];
  if (entry == null) {
    return null;
  }
  if (label != wanted) {
    if (entry["has_reverse"] == "false") {
      return null;
    }
    code = __var("main::gtengine::MSpecDB::getCourseCode")(wanted);
    if (code == none) {
      return null;
    }
  }
  return code;
}

// The length of a course in metres, 0 when the course list has none.
export function courseLength(code: Any): int {
  let label: Any = __var("main::gtengine::MSpecDB::getCourseLabel")(code);
  if (label.beginWith("r_")) {
    label = label.substr(2);
  }
  const plain: Any = __var("main::gtengine::MSpecDB::getCourseCode")(label);
  const list: Any = __var("main::pdiapp::XmlUtil::loadCourseMap")("/textdata/gt5m/courselist.xml", "CourseData", "course", "code");
  const entry: Any = list.map[plain];
  if (entry == null || entry["length"] == null) {
    return 0;
  }
  return entry["length"].toInt();
}

// ---- Roads from A to B, and times of day: both are of mods' tracks only.
function told(name: string, code: Any, more: Any): Any {
  return __var("gtts:events::host")(name, [__var("main::gtengine::MSpecDB::getCourseLabel")(code), more] as Any);
}

export function openRoad(code: Any): boolean {
  return told("tracks.open", code, null);
}

// The laps of a race on `course` that the player starts by hand.
export function lapsOn(course: Any, laps: Any): Any {
  return openRoad(course) ? 1 : laps;
}

// The course the player has chosen, which is that of the race, too, while one is open.
export function onOpenRoad(): boolean {
  return openRoad(__var("main::GlobalStatus::game_context").course);
}

// The game times a flying lap, for which the car comes over the line of a ring. On a road from A to B that is the
// finish: the trial is a race alone, from the grid.
export function trial(made: Any, course: Any): void {
  if (!openRoad(course)) {
    return;
  }
  const race: Any = made.events[0].race;
  race.race_type = __var("main::gtengine::RaceType::COMPETITION");
  race.start_type = __var("main::gtengine::StartType::GRID");
  race.complete_type = __var("main::gtengine::CompleteType::BYLAPS");
  race.finish_type = __var("main::gtengine::FinishType::TARGET");
  race.race_limit_laps = 1;
}

// Whole laps of a drift trial need a ring, too.
export function wholeLaps(course: Any, endless: Any): Any {
  return openRoad(course) ? 0 : endless;
}

// The player's own number of laps while the chosen course is a road from A to B: the menus show and pay 1 then.
let ownLaps: Any = null;
function holdLaps(): void {
  const profile: Any = __var("gtts:career::profile")();
  if (profile == null) {
    return;
  }
  if (onOpenRoad()) {
    if (ownLaps == null) {
      ownLaps = profile.option.arcade_laps;
    }
    profile.option.arcade_laps = 1;
  } else if (ownLaps != null) {
    profile.option.arcade_laps = ownLaps;
    ownLaps = null;
  }
}

// Around each save (loader.ts): it keeps the player's own number.
export function lapsSaved(): void {
  if (ownLaps == null) {
    return;
  }
  const option: Any = __var("gtts:career::profile")().option;
  const now: Any = option.arcade_laps;
  option.arcade_laps = ownLaps;
  ownLaps = now;
}

// Another career takes the place of this one.
export function lapsGone(): void {
  ownLaps = null;
}

function timesOf(course: Any): Any {
  return told("tracks.times", course, __var("main::pdistd::MLocale::getLanguage")());
}

// The time the player last chose for each track, by its label.
let picked: Any = {};
let answered: boolean = false;

// The start button of the single player page (start_page.ts): true when the player is first asked for the time of day.
export function asksTime(): boolean {
  if (answered) {
    answered = false;
    return false;
  }
  const course: Any = __var("main::GlobalStatus::game_context").course;
  const times: Any = timesOf(course);
  if (times.size < 2 || context == null) {
    return false;
  }
  const label: Any = __var("main::gtengine::MSpecDB::getCourseLabel")(course);
  const words: Any = { GB: "Time of day", FR: "Moment de la journée", ES: "Momento del día", DE: "Tageszeit", IT: "Momento della giornata",
    NL: "Tijdstip", PT: "Hora do dia", RU: "Время суток" };
  const title: Any = words[__var("main::pdistd::MLocale::getLanguage")()];
  const items: Any = [];
  let page: Any = null;
  let i: int = 0;
  while (i < times.size) {
    const time: int = i;
    const press: Any = (e: Any): void => {
      picked[label] = time;
      told("tracks.choose", course, time);
      __var("gtts:pages::closePage")(page);
      context.pushEvent(__var("main::menu::MFunctionEvent")(goOn as Any, context));
    };
    items.push({ kind: "button", id: times[i]["id"], text: times[i]["name"], onPress: press });
    i = i + 1;
  }
  const last: int = picked[label] == null ? 0 : picked[label];
  const opened: Any = __var("gtts:pages::openPage")({ title: title == null ? words["GB"] : title, background: "menu", items: items,
    subtitle: context.translate(__var("__projects__::ArcadeProject::TopRoot"), "CourseName", label.beginWith("r_") ? label.substr(2) : label),
    focus: times[last < times.size ? last : 0]["id"] });
  page = opened.value;
  return opened.ok;
}

// The time is chosen and its page closed: the start button once more.
function goOn(c: Any): void {
  if (context == null || __var("gtts:events::waits")(c, goOn as Any)) {
    return;
  }
  answered = true;
  __var("__projects__::ArcadeProject::TopRoot::Start").onActivate(c);
}

// The assists of a race; one left out stays as the player set it.
export function assists(settings: Any): Any {
  const out: Assists = new Assists();
  if (settings == null) {
    return ok(out);
  }
  if (!is(settings, __var("System::Map"))) {
    return fail("invalid_assists", "assists must be an object");
  }
  if (settings["tcs"] != null) {
    out.tcs = amount(settings["tcs"], 0, 10);
    if (out.tcs == null) {
      return fail("invalid_assists", "tcs must be a whole number from 0 to 10");
    }
  }
  if (settings["asm"] != null) {
    if (!is(settings["asm"], __var("System::Bool"))) {
      return fail("invalid_assists", "asm must be true or false");
    }
    out.asm = settings["asm"];
  }
  if (settings["steeringAssist"] != null) {
    out.steering = amount(settings["steeringAssist"], 0, 2);
    if (out.steering == null) {
      return fail("invalid_assists", "steeringAssist must be a whole number from 0 to 2");
    }
  }
  return ok(out);
}

// The course has tarmac: on dirt and snow the game puts its own tyres on every car.
function paved(course: Any): boolean {
  const condition: Any = __var("main::gtengine::MSpecDB::getCourseCondition")(course);
  return condition != __var("main::gtengine::CourseCondition::DIRT") && condition != __var("main::gtengine::CourseCondition::SNOW");
}

// Checks a car's setup on a car of that kind that is thrown away.
function fits(code: Any, setup: Any, course: Any): Any {
  if (setup == null) {
    return ok(null);
  }
  return __var("gtts:setup::apply")(__var("main::gtengine::MCarParameter")(code), setup, paved(course));
}

// `setup`, which was checked, on `cp`.
function tune(cp: Any, setup: Any, course: Any): void {
  __var("gtts:setup::apply")(cp, setup, paved(course));
}

// One of the other cars, a map as a mod writes it or an Opponent that opponents() gave out.
function rival(given: Any): Any {
  const r: Rival = new Rival();
  if (is(given, __var("gtts:gameplay::Opponent"))) {
    r.carId = given.carId;
    r.code = carCode(given.carId);
    r.skill = given.aiSkill;
    r.delay = given.startDelaySeconds;
    return r.code == null ? fail("invalid_opponent", "an opponent's carId is not a car of the game") : ok(r);
  }
  if (!is(given, __var("System::Map"))) {
    return fail("invalid_opponent", "an opponent must be an object");
  }
  r.code = carCode(given["carId"]);
  if (r.code == null) {
    return fail("invalid_opponent", "an opponent's carId is not a car of the game");
  }
  r.carId = given["carId"];
  const skill: Any = amount(given["aiSkill"], 0, 100);
  if (skill == null) {
    return fail("invalid_opponent", "aiSkill must be a whole number from 0 to 100");
  }
  r.skill = skill;
  if (given["startDelaySeconds"] != null) {
    r.delay = amount(given["startDelaySeconds"], 0, 120);
    if (r.delay == null) {
      return fail("invalid_opponent", "startDelaySeconds must be a whole number from 0 to 120");
    }
  }
  if (given["colour"] != null) {
    const colour: Any = amount(given["colour"], 0, (__var("main::gtengine::MSpecDB::getCarVariation") as Any)(r.code) - 1);
    if (colour == null) {
      return fail("invalid_opponent", "colour must be a colour of the car, 0 for its first");
    }
    r.colour = colour;
  }
  if (given["braking"] != null) {
    r.braking = amount(given["braking"], 0, 100);
    if (r.braking == null) {
      return fail("invalid_opponent", "braking must be a whole number from 0 to 100");
    }
  }
  if (given["cornering"] != null) {
    r.cornering = amount(given["cornering"], 0, 100);
    if (r.cornering == null) {
      return fail("invalid_opponent", "cornering must be a whole number from 0 to 100");
    }
  }
  if (given["setup"] != null) {
    const fitting: Any = __var("gtts:setup::apply")(__var("main::gtengine::MCarParameter")(r.code), given["setup"], true);
    if (!fitting.ok) {
      return fitting;
    }
    r.setup = given["setup"];
  }
  if (given["startAt"] != null) {
    r.at = number(given["startAt"], 0.0, 100000.0);
    if (r.at == null) {
      return fail("invalid_opponent", "startAt must be the metres from the line");
    }
  }
  if (given["startSpeedKmh"] != null) {
    const speed: Any = amount(given["startSpeedKmh"], 0, 300);
    if (speed == null) {
      return fail("invalid_opponent", "startSpeedKmh must be a whole number from 0 to 300");
    }
    r.speed = speed;
  }
  return ok(r);
}

// The other cars of a race: the grid holds four with the player's.
export function roster(list: Any): Any {
  if (!is(list, __var("System::Array")) || list.size > 3) {
    return fail("invalid_opponent", "opponents must be a list of at most 3");
  }
  const out: Any = [];
  let i: int = 0;
  while (i < list.size) {
    const one: Any = rival(list[i]);
    if (!one.ok) {
      return one;
    }
    out.push(one.value);
    i = i + 1;
  }
  return ok(out);
}

// The prize money of the four places.
function prizes(list: Any): Any {
  const out: Any = [0, 0, 0, 0];
  if (list == null) {
    return ok(out);
  }
  if (!is(list, __var("System::Array")) || list.size > 4) {
    return fail("invalid_prize", "prizes must be a list of at most 4");
  }
  let i: int = 0;
  while (i < list.size) {
    out[i] = amount(list[i], 0, 99000000);
    if (out[i] == null) {
      return fail("invalid_prize", "a prize must be a whole number from 0 to 99000000");
    }
    i = i + 1;
  }
  return ok(out);
}

// The opponents of `list` whose cars may drive on `course`: some cars never go on dirt or snow.
function able(list: Any, course: Any): Any {
  const out: Any = [];
  let i: int = 0;
  while (i < list.size) {
    if (__var("main::gtengine::MSpecDB::canRun")(list[i].code, course)) {
      out.push(list[i]);
    }
    i = i + 1;
  }
  return out;
}

// Why no race can start now, as a failure, or nil.
export function refused(): Any {
  if (plan != null || __var("gtts:events::racing")()) {
    return fail("race_in_progress", "a race is starting or running");
  }
  if (context == null || __var("gtts:career::profile")() == null) {
    return fail("unavailable", "no career menu is open");
  }
  const n: Any = menuName;
  if (__var("main::GameSequence::getCurrentProject")() != "arcade" ||
      (__var("main::GlobalStatus::game_context") as Any).battle_phase > 0 || __var("main::PDINetwork").isAdHocMatchingRunning() ||
      n.beginWith("License") || n == "BranchRoot" || n == "OnlineRoot" || n == "SelectRoomRoot" || n == "ShareRoot" ||
      n == "TradeRoot" || n == "TradeCarRoot") {
    return fail("wrong_menu", "no race starts from the challenges or an ad hoc session");
  }
  return null;
}

// The car the player drives, or else the one he chose on the single player page; nil when neither is
// in the garage.
export function owned(): Any {
  const profile: Any = __var("gtts:career::profile")();
  const cars: Any = profile.garage;
  let chosen: Any = cars.getRidingCar();
  if (cars.hasCar(chosen.getCarCode(), chosen.color)) {
    return chosen;
  }
  chosen = __var("main::GlobalStatus::game_context").getArcadeCar();
  if (cars.hasCar(chosen.getCarCode(), chosen.color)) {
    return chosen;
  }
  return null;
}

// ---- Building and starting.
// The assists go through the player's own options while the race screen is open.
function hold(ride: Any): void {
  const options: Any = __var("main::GlobalStatus::game_context");
  const profile: Any = __var("gtts:career::profile")();
  const extra: Any = profile.option;
  const chosen: Any = options.getCar();
  const k: Kept = new Kept();
  k.course = options.course;
  k.mode = options.game_mode;
  k.asm = options.assist_asm;
  k.tcs = options.assist_tcs;
  k.steering = extra.active_steering;
  k.level = chosen.quicktune_tcs;
  k.licence = options.license_id;
  kept = k;
  const given: Any = plan.assists;
  if (given == null) {
    return;
  }
  if (given.asm != null) {
    options.assist_asm = given.asm;
  }
  if (given.tcs != null) {
    options.assist_tcs = given.tcs;
    ride.quicktune_tcs = given.tcs;
  }
  if (given.steering != null) {
    extra.active_steering = given.steering;
  }
}

// The driver of the player's car, as the single player page makes him.
function driver(course: Any): Any {
  const options: Any = __var("main::GlobalStatus::game_context");
  const profile: Any = __var("gtts:career::profile")();
  const out: Any = __var("main::gtengine::MCarDriverParameter")();
  out.setDefault();
  out.setPlayer(0);
  out.manual = options.manual;
  out.assist_asm = options.assist_asm;
  out.assist_tcs = options.assist_tcs;
  out.physics_pro = options.physics_pro;
  out.active_steering = profile.option.active_steering;
  if (__var("main::gtengine::MSpecDB::isDirt")(course)) {
    out.assist_asm = 0;
  }
  return out;
}

// The grid: the opponents, then the player.
function grid(list: Any, delay: int): Any {
  const out: Any = [];
  let i: int = 0;
  while (i < list.size) {
    const r: Rival = list[i];
    const entry: Any = __var("main::GamePlan::Entry")();
    entry.car = __var("main::gtengine::MCarThin")(r.code, r.colour);
    entry.delay = r.delay == null ? 0 : r.delay;
    if (r.at != null) {
      entry.initial_position = r.at;
      entry.initial_velocity = r.speed;
    }
    out.push(entry);
    i = i + 1;
  }
  const player: Any = __var("main::GamePlan::Entry")();
  player.player_no = 0;
  player.delay = delay;
  out.push(player);
  return out;
}

// The conditions of a challenge the game itself watches; watch() sees to the others.
function conditions(event: Any): void {
  const eval_condition: Any = __var("main::GamePlan::EvalCondition")();
  const achieve: Any = __var("main::GamePlan::AchieveCondition")();
  const player: Any = event.entry_set.entries[plan.opponents.size];
  const track: Any = event.track;
  if (plan.startAt != null || plan.startSpeed > 0) {
    event.race.start_type = plan.startSpeed > 0 ? TYPE_PLACED : TYPE_STANDING;
    player.initial_position = plan.startAt == null ? 0.0 : plan.startAt;
    player.initial_velocity = plan.startSpeed;
  }
  if (plan.goal == "time") {
    const ms: int = (plan.value * 1000.0).toInt();
    eval_condition.type = __var("main::gtengine::EvalType::TIME");
    eval_condition.data = [ms, ms, ms];
    event.eval_condition = eval_condition;
  } else if (plan.goal == "position") {
    const last: int = plan.value.toInt();
    eval_condition.type = __var("main::gtengine::EvalType::ORDER");
    eval_condition.data = [last, last, last];
    event.eval_condition = eval_condition;
  }
  if (plan.finishAt != null) {
    track.goal_position = plan.finishAt.toInt();
    track.goal_width = 0;
    achieve.type = __var("main::gtengine::AchieveType::GOAL_V");
    achieve.data = [0];
    if (plan.goal == "stop_in_zone") {
      track.goal_width = plan.value.toInt();
      achieve.type = __var("main::gtengine::AchieveType::STOP");
    }
    event.achieve_condition = achieve;
    event.race.race_limit_laps = 0;
  }
  const types: Any = [];
  let i: int = 0;
  while (i < plan.failOn.size) {
    const name: string = plan.failOn[i];
    if (name == "off_track") {
      types.push(__var("main::gtengine::FailureType::COURSE_OUT"));
    } else if (name == "wall") {
      types.push(__var("main::gtengine::FailureType::HIT_WALL"));
    }
    i = i + 1;
  }
  if (types.size > 0) {
    const failure: Any = __var("main::GamePlan::FailureCondition")();
    failure.type = types;
    failure.data = [0];
    event.failure_condition = failure;
  }
}

// Starts the launched race, as the start button of the single player page does.
function start(c: Any): void {
  if (plan == null || __var("gtts:events::waits")(c, start as Any)) {
    return;
  }
  if (plan.car == null && owned() == null) {  // sold or given away since the launch
    finish();
    __var("gtts:events::launchOver")();
    return;
  }
  __var("gtts:pages::gone")(c);
  const options: Any = __var("main::GlobalStatus::game_context");
  const profile: Any = __var("gtts:career::profile")();
  let ride: Any = __var("main::gtengine::MCarParameter")();
  if (plan.car == null) {
    ride.deepCopy(owned());
    // The game drives a tuned car of the garage at its standard power and weight in a race or time
    // trial, and would write this copy back to the garage to undo that.
    ride.powerModifyRatio = 0;
    ride.weightModifyRatio = 100;
  } else {
    ride = __var("main::gtengine::MCarParameter")(plan.car);
  }
  ride.quicktune_tcs = options.assist_tcs;
  hold(ride);
  told("tracks.choose", plan.course, plan.time);
  options.license_id = -1;
  let made: Any = null;
  if (plan.kind == "time") {
    made = __var("main::GamePlan::createTimeAttack")(plan.course);
    made.events[0].race.with_ghost = plan.ghost;
    options.game_mode = __var("main::gtengine::GameMode::TIME_ATTACK");
  } else if (plan.kind == "drift" || plan.goal == "drift_points") {
    // The game counts drift points in its drift trial only.
    made = __var("main::GamePlan::createDriftAttack")(plan.course, 0, plan.fullLap || plan.goal != "" ? 1 : 0);
    options.game_mode = __var("main::gtengine::GameMode::DRIFT_ATTACK");
    if (plan.goal != "") {
      conditions(made.events[0]);
    }
  } else {
    made = __var("main::GamePlan::createSingleRace")(plan.course, plan.opponents.size + 1, plan.laps, 100, 0, plan.boost, 0, plan.prizes, false);
    options.game_mode = __var("main::gtengine::GameMode::SINGLE_RACE");
    const event: Any = made.events[0];
    event.race.start_type = plan.start;
    if (!plan.collisions) {
      event.race.disable_collision = true;
    }
    event.entry_set.entries = grid(plan.opponents, plan.delay);
    if (plan.kind == "challenge") {
      conditions(event);
    }
  }
  const style: Any = made.events[0].play_style;
  style.time_limit = plan.limit;
  if (profile.option.play_leave_limit > 0) {
    style.leave_limit = profile.option.play_leave_limit;
  }
  __var("main::sound").play("start");
  __var("main::SoundUtil::BGMFadeout")(1.0);
  __var("main::ORG").setDrivingLineDispFlag(0, options.driving_line);
  made.execute(c, 0, [ride], [driver(plan.course)]);
}

// What every launch has: the course, the car under the field name `carField`, its setup, assists,
// physics, time limit and onEnd. `early`: the race is only looked at, maybe before the player has a car.
function common(spec: Any, kind: string, carField: string, early: boolean): Any {
  if (!is(spec, __var("System::Map"))) {
    return fail("invalid_race", "the race must be an object");
  }
  const out: Plan = new Plan();
  out.launched = true;
  out.kind = kind;
  out.opponents = [];
  out.prizes = [0, 0, 0, 0];
  out.course = courseCode(spec["courseId"]);
  if (out.course == null) {
    return fail("invalid_course", "courseId is not a course of the game");
  }
  if (!early) {
    // A mod's track may need a graphics setting or card the player does not have.
    const refused: Any = __var("gtts:events::host")("courses.refusal", [__var("main::gtengine::MSpecDB::getCourseLabel")(out.course),
      __var("main::pdistd::MLocale::getLanguage")()] as Any);
    if (refused != "") {
      return fail("invalid_course", refused);
    }
  }
  out.open = openRoad(out.course);
  if (spec["timeOfDay"] != null) {
    const times: Any = timesOf(out.course);
    let i: int = 0;
    while (i < times.size && !(is(spec["timeOfDay"], __var("System::String")) && times[i]["id"] == spec["timeOfDay"])) {
      i = i + 1;
    }
    if (i == times.size) {
      return fail("invalid_argument", "timeOfDay must be the id of one of the course's timesOfDay, as courses() gives them");
    }
    out.time = i;
  }
  out.limit = 0;
  if (spec["timeLimitSeconds"] != null) {
    out.limit = amount(spec["timeLimitSeconds"], 0, 3600);
    if (out.limit == null) {
      return fail("invalid_time_limit", "timeLimitSeconds must be a whole number from 0 to 3600");
    }
  }
  const helped: Any = assists(spec["assists"]);
  if (!helped.ok) {
    return helped;
  }
  out.assists = helped.value;
  let code: Any = null;
  if (spec[carField] != null) {
    out.car = carCode(spec[carField]);
    if (out.car == null) {
      return fail("invalid_car", carField + " is not a car of the game");
    }
    code = out.car;
  } else if (!early) {
    const ride: Any = owned();
    if (ride == null) {
      return fail("invalid_car", "the player has chosen no car: name one in " + carField);
    }
    code = ride.getCarCode();
  }
  if (code != null && !__var("main::gtengine::MSpecDB::canRun")(code, out.course)) {
    return fail("invalid_car", "the player's car cannot drive on this course");
  }
  out.code = code;
  const fitting: Any = code == null ? ok(null) : fits(code, spec["playerSetup"], out.course);
  if (!fitting.ok) {
    return fitting;
  }
  out.setup = spec["playerSetup"];
  if (spec["physics"] != null) {
    const taken: Any = __var("gtts:physics::checkPhysics")(spec["physics"]);
    if (!taken.ok) {
      return taken;
    }
    out.physics = spec["physics"];
  }
  if (spec["onEnd"] != null && !callable(spec["onEnd"])) {
    return fail("invalid_handler", "onEnd must be a function");
  }
  out.onEnd = spec["onEnd"];
  out.records = out.car == null && out.setup == null && out.physics == null;
  return ok(out);
}

// Puts the opponents `list` of a mod in the plan.
function against(out: Plan, list: Any): Any {
  const others: Any = roster(list);
  if (!others.ok) {
    return others;
  }
  out.opponents = others.value;
  const fit: Any = able(out.opponents, out.course);
  if (fit.size < out.opponents.size) {
    return fail("invalid_opponent", "an opponent's car cannot drive on this course");
  }
  let i: int = 0;
  while (i < out.opponents.size) {
    const fitting: Any = fits(out.opponents[i].code, out.opponents[i].setup, out.course);
    if (!fitting.ok) {
      return fitting;
    }
    i = i + 1;
  }
  return ok(null);
}

function laps(spec: Any, out: Plan): Any {
  const count: Any = amount(spec["laps"], 1, 99);
  if (count == null) {
    return fail("invalid_laps", "laps must be a whole number from 1 to 99");
  }
  return count > 1 && out.open ? fail("invalid_argument", "this track goes from A to B: laps must be 1") : ok(count);
}

// One of a few words.
function known(name: Any, names: Any): boolean {
  let i: int = 0;
  while (i < names.size) {
    if (is(name, __var("System::String")) && name == names[i]) {
      return true;
    }
    i = i + 1;
  }
  return false;
}

function rules(out: Plan, given: Any): Any {
  if (given == null) {
    return ok(null);
  }
  if (!is(given, __var("System::Map"))) {
    return fail("invalid_rules", "rules must be an object");
  }
  if (given["collisions"] != null) {
    if (!is(given["collisions"], __var("System::Bool"))) {
      return fail("invalid_rules", "collisions must be true or false");
    }
    out.collisions = given["collisions"];
  }
  if (given["boost"] != null) {
    const boost: Any = amount(given["boost"], 0, 5);
    if (boost == null) {
      return fail("invalid_rules", "boost must be a whole number from 0 to 5");
    }
    out.boost = boost;
  }
  return ok(null);
}

// Checks done: the race starts once the mod's handler has returned.
function go(next: Plan, courseId: Any): Any {
  next.mod = (__var("gtts:events::owner") as Any)();
  plan = next;
  __var("gtts:events::launched")();
  __var("gtts:ui::trace")("race launch " + courseId + (next.kind == "race" ? "" : " " + next.kind));
  context.pushEvent(__var("main::menu::MFunctionEvent")(start as Any, context));
  return ok(null);
}

// The plan of the race `spec`, or what is wrong with it.
export function plan_of(spec: Any, early: boolean): Any {
  const next: Any = common(spec, "race", "playerCarId", early);
  if (!next.ok) {
    return next;
  }
  const out: Plan = next.value;
  const count: Any = laps(spec, out);
  if (!count.ok) {
    return count;
  }
  out.laps = count.value;
  const type: Any = spec["startType"];
  if (type != null && !known(type, ["grid", "rolling", "delayed"])) {
    return fail("invalid_start_type", "startType must be grid, rolling or delayed");
  }
  if (type == "rolling") {
    out.start = TYPE_ROLLING;
  }
  const others: Any = against(out, spec["opponents"]);
  if (!others.ok) {
    return others;
  }
  let wait: Any = null;
  if (spec["playerStartDelaySeconds"] != null) {
    wait = amount(spec["playerStartDelaySeconds"], 0, 120);
    if (wait == null) {
      return fail("invalid_start_type", "playerStartDelaySeconds must be a whole number from 0 to 120");
    }
  }
  // One after the other, the front car first, where the mod names no delay itself.
  const step: int = type == "delayed" ? 5 : 0;
  let i: int = 0;
  while (i < out.opponents.size) {
    if (out.opponents[i].delay == null) {
      out.opponents[i].delay = i * step;
    }
    i = i + 1;
  }
  out.delay = wait == null ? i * step : wait;
  const paid: Any = prizes(spec["prizes"]);
  if (!paid.ok) {
    return paid;
  }
  out.prizes = paid.value;
  const held: Any = rules(out, spec["rules"]);
  if (!held.ok) {
    return held;
  }
  return ok(out);
}

export function race(spec: Any): Any {
  const why: Any = refused();
  if (why != null) {
    return why;
  }
  const made: Any = plan_of(spec, false);
  if (!made.ok) {
    return made;
  }
  return go(made.value, spec["courseId"]);
}

export function timeTrial(spec: Any): Any {
  const why: Any = refused();
  if (why != null) {
    return why;
  }
  const next: Any = common(spec, "time", "carId", false);
  if (!next.ok) {
    return next;
  }
  const out: Plan = next.value;
  if (spec["ghost"] != null) {
    if (!is(spec["ghost"], __var("System::Bool"))) {
      return fail("invalid_race", "ghost must be true or false");
    }
    out.ghost = spec["ghost"];
  }
  return go(out, spec["courseId"]);
}

export function driftTrial(spec: Any): Any {
  const why: Any = refused();
  if (why != null) {
    return why;
  }
  const next: Any = common(spec, "drift", "carId", false);
  if (!next.ok) {
    return next;
  }
  const out: Plan = next.value;
  if (spec["fullLap"] != null) {
    if (!is(spec["fullLap"], __var("System::Bool"))) {
      return fail("invalid_race", "fullLap must be true or false");
    }
    if (spec["fullLap"] && out.open) {
      return fail("invalid_argument", "this track goes from A to B: it has no full lap");
    }
    out.fullLap = spec["fullLap"];
  }
  return go(out, spec["courseId"]);
}

export function challenge(spec: Any): Any {
  const why: Any = refused();
  if (why != null) {
    return why;
  }
  const next: Any = common(spec, "challenge", "carId", false);
  if (!next.ok) {
    return next;
  }
  const out: Plan = next.value;
  const far: float = courseLength(out.course).toFloat();
  out.laps = 1;
  if (spec["laps"] != null) {
    const count: Any = laps(spec, out);
    if (!count.ok) {
      return count;
    }
    out.laps = count.value;
  }
  if (spec["startAt"] != null) {
    out.startAt = number(spec["startAt"], 0.0, far);
    if (out.startAt == null) {
      return fail("invalid_place", "startAt must be the metres from the line, on this course");
    }
  }
  if (spec["startSpeedKmh"] != null) {
    const speed: Any = amount(spec["startSpeedKmh"], 0, 300);
    if (speed == null) {
      return fail("invalid_place", "startSpeedKmh must be a whole number from 0 to 300");
    }
    out.startSpeed = speed;
  }
  if (spec["finishAt"] != null) {
    out.finishAt = number(spec["finishAt"], 0.0, far);
    if (out.finishAt == null) {
      return fail("invalid_place", "finishAt must be the metres from the line, on this course");
    }
  }
  if (spec["opponents"] != null) {
    const others: Any = against(out, spec["opponents"]);
    if (!others.ok) {
      return others;
    }
  }
  const goal: Any = spec["goal"];
  if (!is(goal, __var("System::Map")) ||
      !known(goal["kind"], ["time", "position", "speed", "stop_in_zone", "drift_points", "overtakes"])) {
    return fail("invalid_goal", "goal needs a kind: time, position, speed, stop_in_zone, drift_points or overtakes");
  }
  out.goal = goal["kind"];
  let low: float = 1.0;
  let high: float = 1000000.0;
  if (out.goal == "time") {
    low = 0.1;
    high = 3600.0;
  } else if (out.goal == "position") {
    high = 4.0;
  } else if (out.goal == "speed") {
    high = 1000.0;
  } else if (out.goal == "stop_in_zone") {
    high = 1000.0;
  } else if (out.goal == "overtakes") {
    high = 3.0;
  }
  const wanted: Any = number(goal["value"], low, high);
  if (wanted == null) {
    return fail("invalid_goal", "goal's value must be a number from " + low + " to " + high);
  }
  out.value = wanted;
  if ((out.goal == "position" || out.goal == "overtakes") && out.opponents.size == 0) {
    return fail("invalid_goal", "this goal needs opponents");
  }
  if (out.goal == "stop_in_zone" && out.finishAt == null) {
    return fail("invalid_goal", "stop_in_zone needs finishAt, where the zone begins");
  }
  if (spec["failOn"] != null) {
    const list: Any = spec["failOn"];
    if (!is(list, __var("System::Array"))) {
      return fail("invalid_fail_on", "failOn must be a list");
    }
    let i: int = 0;
    while (i < list.size) {
      if (!known(list[i], ["off_track", "wall", "car", "spin"])) {
        return fail("invalid_fail_on", "failOn knows off_track, wall, car and spin");
      }
      out.failOn.push(list[i]);
      i = i + 1;
    }
  }
  if (spec["text"] != null) {
    if (!is(spec["text"], __var("System::String")) || __var("gtts:std::text_length")(spec["text"]) > 200) {
      return fail("invalid_race", "text must be a text of at most 200 characters");
    }
    out.text = spec["text"];
  }
  return go(out, spec["courseId"]);
}

// ---- What the loader and the race project's pages call.
// Tells the mod of a run that is over, once its replay and prize are through.
function tell(): void {
  if (plan == null || plan.result == null) {
    return;
  }
  const r: RaceResult = plan.result;
  plan.result = null;
  plan.told = true;
  if (plan.cup != null && r.finished) {
    const cup: Any = plan.cup;
    plan.cup = null;
    __var("gtts:championship::raced")(cup, r);
    if (menuName == "QuickArcadeRoot") {
      // The round is over: the page still shows its replay, and leads on.
      const page: Any = __var("__projects__::RaceProject::QuickArcadeRoot");
      const buttons: Any = page["Controller"]["HBox"];
      buttons["Start"].active = false;
      page.setFocus(buttons["Exit"]);
    }
  }
  if (plan.onEnd != null) {
    __var("gtts:events::call")(plan.mod, plan.onEnd, r as Any);
  }
}

// The menu `name` is open, or nil: the player is on his way to the next one.
export function menu(c: Any, name: Any): void {
  holdLaps();
  context = null;
  track = null;
  menuName = "";
  if (name != null) {
    context = c;
    menuName = name;
    if (name == "OnboardMeterRoot") {
      ending = 0.0;
      track = c;
    }
    if (name == "TopRoot") {
      __var("gtts:start_page::install")();
      __var("gtts:laps_page::install")();
    }
    if (name == "DrivingModeRoot") {
      __var("gtts:laps_page::install")();
    }
    if (name == "QuickArcadeRoot" || name == "QuickTimeAttackRoot" || name == "QuickDriftAttackRoot") {
      tell();
    }
  }
}

const LEAVE_MS: float = 3000.0;

function carNow(index: int): Any {
  const seen: Any = __var("gtts:events::host")("race.car", [__var("main::ORG"), index] as Any);
  return seen["ok"] ? seen["value"] : null;
}

// The player's time so far, "total", or of his best lap, "best"; 0 for none.
function lapTime(which: string): int {
  const slot: int = (__var("main::RaceOperator") as Any).getTargetSlot(0);
  if (which == "best") {
    // The game keeps the time trial's best lap for the display board apart from the race's lanes.
    const shown: int = __var("main::ORG").getDisplayBestLapTime(slot);
    return shown > 0 && shown < 0x481907ff ? shown : 0;
  }
  const times: Any = __var("gtts:events::host")("race.lap", [__var("main::ORG"), slot] as Any);
  const ms: int = times[which];
  return ms > 0 && ms < 0x481907ff ? ms : 0;
}

// The run is over by `why`, the first reason counts.
export function lost(why: string): void {
  if (plan != null && plan.failed == "" && plan.reached == null) {
    plan.failed = why;
  }
}

// The goal is reached, with `value`.
export function won(value: float): void {
  if (plan.failed == "" && plan.reached == null) {
    const total: int = lapTime("total");
    const car: Any = carNow(0);
    plan.after = total > 0 || car == null ? total : car["lapTimeMs"];
    plan.reached = value;
  }
}

// The open menu, "" between menus and before the first.
export function openMenu(): string {
  return menuName;
}

// The place of the player's car now, 1 the first.
function placeNow(): int {
  const organizer: Any = __var("main::ORG");
  organizer.fetchRaceDisplay();
  const order: Any = organizer.getCarOrderList();
  const slot: int = (__var("main::RaceOperator") as Any).getTargetSlot(0);
  let i: int = 0;
  while (i < order.size) {
    if (order[i] == slot) {
      return i + 1;
    }
    i = i + 1;
  }
  return 0;
}

// The game ended the challenge at its goal place, or after its laps. True when it is reached.
export function completed(): boolean {
  if (plan.over <= 0.0) {
    plan.over = LEAVE_MS;
  }
  if (plan.failed != "" || plan.reached != null) {
    return plan.reached != null;
  }
  let met: boolean = false;
  let value: float = 0.0;
  if (plan.goal == "time") {
    value = lapTime("total").toFloat() / 1000.0;
    met = value > 0.0 && value <= plan.value ? true : false;
  } else if (plan.goal == "position") {
    const place: int = placeNow();
    value = place.toFloat();
    met = place > 0 && value <= plan.value ? true : false;
  } else if (plan.goal == "stop_in_zone") {
    const car: Any = carNow(0);
    value = car == null ? 0.0 : car["distance"] - plan.finishAt;
    met = true;
  }
  if (met) {
    won(value);
  } else {
    lost("missed");
  }
  return met;
}

// The game broke the challenge off: by which of the ways to fail, it does not say.
export function disqualified(): void {
  if (plan.over <= 0.0) {
    plan.over = LEAVE_MS;
  }
  if (plan.failed != "" || plan.reached != null) {
    return;
  }
  const car: Any = carNow(0);
  if (car != null && plan.goal == "stop_in_zone" && car["distance"] >= plan.finishAt + plan.value) {
    lost("missed");
    return;
  }
  const off: boolean = known("off_track", plan.failOn as Any);
  const wall: boolean = known("wall", plan.failOn as Any);
  if (off && (!wall || (car != null && car["offTrack"]))) {
    lost("off_track");
  } else if (wall) {
    lost("wall");
  } else {
    lost("missed");
  }
}

// The sine of an angle from a quarter turn below 0 to three quarters above.
function sine(angle: float): float {
  const a: float = angle > 1.5707963 ? 3.1415927 - angle : angle;
  const q: float = a * a;
  return a * (1.0 - q / 6.0 * (1.0 - q / 20.0 * (1.0 - q / 42.0 * (1.0 - q / 72.0))));
}

// Where a car's nose points, as a step of one metre in x and z.
function noseOf(car: Any): Any {
  let turn: float = car["heading"];
  while (turn > 3.1415927) {
    turn = turn - 6.2831853;
  }
  while (turn < -1.5707963) {
    turn = turn + 6.2831853;
  }
  return [0.0 - sine(turn), 0.0 - sine(turn > 1.5707963 ? turn - 4.7123890 : turn + 1.5707963)] as Any;
}

function size(value: float): float {
  return value < 0.0 ? 0.0 - value : value;
}

// Half the length and width of a car of the game, in metres.
function halves(code: Any): Any {
  const long: int = __var("gtts:cars::amount")(__var("main::gtengine::MSpecDB::getCarCatalogLength")(code, 0));
  const wide: int = __var("gtts:cars::amount")(__var("main::gtengine::MSpecDB::getCarCatalogWidth")(code, 0));
  return [long > 0 ? long.toFloat() / 2000.0 : 2.1, wide > 0 ? wide.toFloat() / 2000.0 : 0.85] as Any;
}

// The bodies of two cars touch: no line parallel to a side of either parts them.
const TOUCH: float = 0.15;
function touching(a: Any, half: Any, b: Any, other: Any): boolean {
  const dx: float = b["x"] - a["x"];
  const dz: float = b["z"] - a["z"];
  if (dx * dx + dz * dz > 64.0) {
    return false;
  }
  const n: Any = noseOf(a);
  const m: Any = noseOf(b);
  const lines: Any = [n, [0.0 - n[1], n[0]], m, [0.0 - m[1], m[0]]];
  let i: int = 0;
  while (i < 4) {
    const line: Any = lines[i];
    const u: float = line[0];
    const v: float = line[1];
    const reach: float = half[0] * size(u * n[0] + v * n[1]) + half[1] * size(v * n[0] - u * n[1]) +
      other[0] * size(u * m[0] + v * m[1]) + other[1] * size(v * m[0] - u * m[1]);
    if (size(u * dx + v * dz) > reach + TOUCH) {
      return false;
    }
    i = i + 1;
  }
  return true;
}

// What the game does not watch in a challenge: speed, drift points and spins; and the way off the
// track once it is decided.
let lastX: float = 0.0;
let lastZ: float = 0.0;
// A trial on a road from A to B is at its finish; after so many ms more the player may begin again or leave.
let ending: float = 0.0;
// It is one the player started by hand, and run_page.ts is loaded for it.
let byHand: boolean = false;
// The game writes a trial's time down only when the player leaves.
function trialRestart(context: Any): void {
  __var("__projects__::RaceProject::PluginModule::recordFastestLapTime")(context);
  __var("__projects__::RaceProject::RaceRoot").onRestart(context);
}

// The trial is over the finish: the pause menu's "Restart" and "Exit" only, not the game's Continue.
function trialMenu(): void {
  const page: Any = __var("__projects__::RaceProject::RaceRoot");
  __var("RaceMenuUtil::remove")(track);
  const icons: Any = [];
  icons.push(__var("RaceMenuUtil::Icon")("RESTART", "icon_Q_restart.png", trialRestart as Any));
  icons.push(__var("RaceMenuUtil::Icon")("EXIT", "icon_Q_exit.png", page.onExit));
  __var("RaceMenuUtil::create")(track, page, __var("__projects__::RaceProject::Template::RaceMenu"), icons, "QuickMenu");
  __var("RaceMenuUtil::setClosed")();
  page.activatePauseMenu(track);
  __var("main::ORG").pauseHandleAvailable = true;
  __var("main::ORG").pauseRace = true;
}

function watch(deltaMs: float): void {
  if (ending > 0.0 && track != null && !__var("main::ORG").pauseRace) {
    ending = ending - deltaMs;
    if (ending <= 0.0) {
      ending = 0.0;
      trialMenu();
    }
  }
  if (plan == null || track == null || plan.kind != "challenge" || deltaMs <= 0.0 ||
      __var("gtts:events::replaying")() || __var("main::ORG").pauseRace) {
    return;
  }
  const page: Any = __var("__projects__::RaceProject::RaceRoot");
  if (plan.over > 0.0) {
    plan.over = plan.over - deltaMs;
    if (plan.over <= 0.0) {
      plan.over = 0.0;
      page.quit(track, true);
    }
    return;
  }
  const car: Any = carNow(0);
  if (car == null || car["lapTimeMs"] <= 0) {
    return;  // the seconds before START, in which the game drives, are not judged
  }
  const slot: int = (__var("main::RaceOperator") as Any).getTargetSlot(0);
  const organizer: Any = __var("main::ORG");
  const speed: float = car["speedKmh"];
  if (plan.goal == "speed" && speed >= plan.value) {
    won(speed);
  } else if (plan.goal == "drift_points") {
    organizer.fetchRaceDisplay();
    const points: float = organizer.getRaceDisplayState(0).drift_total_score.toFloat();
    if (points >= plan.value) {
      won(points);
    }
  }
  if (plan.goal == "overtakes") {
    const place: int = placeNow();
    if (plan.from == 0) {
      plan.from = place;
    } else if (plan.from - place >= plan.value) {
      won((plan.from - place).toFloat());
    }
  }
  if (plan.reached != null) {
    page.onComplete(track, slot, 0, false, true);
    return;
  }
  if (plan.opponents.size > 0 && known("car", plan.failOn as Any)) {
    let i: int = 0;
    while (i < plan.opponents.size) {
      const other: Any = carNow(i + 1);
      if (other != null && touching(car, halves(plan.code), other, halves(plan.opponents[i].code))) {
        lost("car");
        page.onDisqualify(track, slot, 0, false, true);
        return;
      }
      i = i + 1;
    }
  }
  // A car that travels against its own nose has spun, unless it is in reverse gear.
  const x: float = car["x"];
  const z: float = car["z"];
  const dx: float = x - lastX;
  const dz: float = z - lastZ;
  lastX = x;
  lastZ = z;
  if (known("spin", plan.failOn as Any) && speed > 15.0 && car["gear"] > 0) {
    const nose: Any = noseOf(car);
    const along: float = dx * nose[0] + dz * nose[1];
    const way: float = dx * dx + dz * dz;
    if (along < 0.0 && along * along > way * 0.25 && way < 100.0) {
      lost("spin");
      page.onDisqualify(track, slot, 0, false, true);
    }
  }
}
let watching: boolean = false;

// The page `name` of the race screen is about to open: the first time in a race of ours, the
// overrides go in on top of the scripts the race project has just loaded.
export function page(name: Any): void {
  const project: Any = __var("__projects__::RaceProject");
  if (!watching) {
    watching = true;
    __var("gtts:events::onFrame")(watch as Any);
  }
  overrides(name, project);
  if (plan == null && !byHand && name == "QuickTimeAttackRoot" && onOpenRoad()) {
    byHand = true;
    project.load("/scripts/gtmod/run_page");
  }
}

function overrides(name: Any, project: Any): void {
  if (plan == null || plan.loaded) {
    return;
  }
  if (name == "QuickArcadeRoot") {
    plan.loaded = true;
    project.load("/scripts/gtmod/race_page");
  } else if (name == "QuickTimeAttackRoot") {
    plan.loaded = true;
    project.load("/scripts/gtmod/time_page");
  } else if (name == "QuickDriftAttackRoot") {
    plan.loaded = true;
    project.load("/scripts/gtmod/drift_page");
  }
  if (plan.kind == "challenge") {
    // The race display shows the goal as it does for the game's own challenges, and needs their scripts.
    project.load("/scripts/gt5m/util/LicenseUtil");
    project.load("/scripts/gt5m/util/OrdinalUtil");
  }
  if (plan.loaded && plan.launched && plan.physics != null) {
    __var("gtts:physics::startPhysics")(plan.physics, plan.mod);
  }
  if (plan.loaded && plan.launched) {
    project.load("/scripts/gtmod/run_page");
  }
}

// The trial's car is over the finish (run_page.ts).
export function trialHome(): void {
  ending = 2500.0;
  __var("main::ORG").pauseHandleAvailable = false;  // its pause menu could begin again without writing the time down
  if (plan != null) {
    const best: int = lapTime("best");
    plan.best = plan.best == 0 || (best > 0 && best < plan.best) ? best : plan.best;
  }
}

// The trial is on a road from A to B, alone on the track: it ends at the finish.
export function openTrial(): boolean {
  return byHand || (plan != null && plan.kind == "time" && plan.open) ? true : false;
}

// ---- The race that is on.
const NO_RACE: string = "no race is on";

// Done once the calling handler has returned, which may be the race's own.
function later(work: Any): Any {
  track.pushEvent(__var("main::menu::MFunctionEvent")(work, track));
  return ok(null);
}

// The race page or the run on the track, whichever is open, straight back to the menu.
function away(c: Any): void {
  if (track == null) {
    return;
  }
  __var("__projects__::RaceProject::RaceRoot").quit_race(c);
}

export function endRace(): Any {
  if (track == null) {
    return fail("wrong_place", NO_RACE);
  }
  return later(away);
}

function again(c: Any): void {
  if (track == null) {
    return;
  }
  __var("main::ORG").pauseHandleAvailable = false;
  __var("main::SoundUtil::BGMStop")();
  __var("main::ORG").pauseRace = false;
  __var("__projects__::RaceProject::RaceRoot").restart(c);
}

export function restartRace(): Any {
  if (track == null) {
    return fail("wrong_place", NO_RACE);
  }
  return later(again);
}

export function pauseRace(paused: Any): Any {
  if (!is(paused, __var("System::Bool"))) {
    return fail("invalid_value", "paused must be true or false");
  }
  if (track == null) {
    return fail("wrong_place", NO_RACE);
  }
  __var("main::ORG").pauseRace = paused;
  return ok(null);
}

// The id of the mod whose race this is, "" for one of the player's own.
export function holder(): string {
  if (plan == null || !plan.launched || plan.mod < 0) {
    return "";
  }
  return __var("gtts:events::host")("launch.owner", [plan.mod] as Any);
}

// The mod `mod` is off (gtts:events): a race of its own that is still on ends without telling it.
export function forget(mod: int): void {
  if (plan != null && plan.mod == mod) {
    plan.onEnd = null;
  }
}

// The race on the race screen when a mod has a hand in it.
export function running(): Any {
  return plan;
}

// The player starts a single race by hand, and `next` holds the changes waiting for it.
export function change(made: Any, next: Plan): void {
  plan = next;
  const event: Any = made.events[0];
  if (next.laps != null) {
    event.race.race_limit_laps = lapsOn(event.track.course_code, next.laps);
  }
  if (next.limit != null) {
    event.play_style.time_limit = next.limit;
  }
  if (next.opponents != null) {
    next.opponents = able(next.opponents, __var("main::GlobalStatus::game_context").course);
    if (next.opponents.size == 0) {
      next.opponents = null;
    } else {
      event.race.racers_max = next.opponents.size + 1;
      event.entry_set.entry_generate.entry_num = event.race.racers_max;
      event.entry_set.entries = grid(next.opponents, 0);
    }
  }
  if (next.assists != null) {
    hold(__var("main::GlobalStatus::game_context").getCar());
  }
  __var("gtts:ui::trace")("race changed");
}

// The times and points of this visit may enter the player's records.
export function recorded(): boolean {
  return plan == null || !plan.launched || plan.records;
}

// A run starts, after the race page or by "restart".
export function begin(): void {
  if (plan == null) {
    return;  // the player's own trial on a road from A to B
  }
  plan.failed = "";
  plan.reached = null;
  plan.over = 0.0;
  plan.from = 0;
}

export function challenged(): boolean {
  return plan != null && plan.kind == "challenge" ? true : false;
}

// How close the game keeps the others to the player, 0 not at all to 5, as the game's plans know it.
function regulate(): void {
  const operator: Any = __var("main::RaceOperator");
  const parameter: Any = operator.race_parameter;
  const table: Any = [[0, 0, 100, 100, 100, 100], [0, 8, 30, 30, 5, 5], [5, 6, 50, 50, 10, 10], [6, 5, 50, 50, 10, 10],
    [8, 5, 30, 30, 10, 10], [10, 8, 20, 20, 10, 10]];
  const p: Any = table[plan.boost];
  parameter.setBoostParams(p[0], p[1], p[2], p[3], p[4], p[5]);
  operator.race_parameter = parameter;
}

// Each time the race starts, once the game has given every other driver the skill of the player's class: what the mod
// says of them, and of their cars.
export function rivals(): void {
  const organizer: Any = __var("main::ORG");
  let i: int = 0;
  while (plan.opponents != null && i < plan.opponents.size) {
    const r: Rival = plan.opponents[i];
    const driver: Any = organizer.getEntriedDriverParameter(i);
    driver.setAILevel(r.skill);
    if (r.braking != null || r.cornering != null) {
      driver.setAISkill(r.braking == null ? r.skill : r.braking, r.cornering == null ? r.skill : r.cornering);
    }
    organizer.setChangeableDriverParameterAtBeginningOfSession(i, null, driver);
    if (r.setup != null) {
      const car: Any = organizer.getEntriedCarParameter(i);
      tune(car, r.setup, organizer.getCurrentRaceParameter().course_code);
      organizer.setChangeableCarParameterAtBeginningOfSession(i, car);
    }
    i = i + 1;
  }
  if (plan.launched) {
    // The class sets that, too; the mod's rules do here.
    regulate();
  }
}

// The player goes onto the track, from the page or by "restart": the car the game takes there gets the mod's setup.
// It was given its own power and weight for the race before, which would go back to the garage with the setup.
export function ready(): void {
  if (plan == null || plan.setup == null) {
    return;
  }
  const operator: Any = __var("main::RaceOperator");
  const car: Any = operator.getTargetCarParameter(0);
  tune(car, plan.setup, plan.course);
  operator.setTargetCarParameter(0, car);
}

// The run on the track ends: what it brought is read while it still stands there. `place` is the
// player's as the game has it, 0 the first, below 0 none; `forced` when the run was broken off.
export function measure(place: Any, forced: boolean): void {
  if (plan == null) {
    return;
  }
  const organizer: Any = __var("main::ORG");
  const slot: int = (__var("main::RaceOperator") as Any).getTargetSlot(0);
  const r: RaceResult = new RaceResult();
  organizer.fetchRaceDisplay();
  r.timeMs = lapTime("total");
  r.bestLapMs = lapTime("best");
  const order: Any = organizer.getCarOrderList();
  let i: int = 0;
  while (i < order.size) {
    // The player is 0, the others follow in the order of the grid; a ghost takes a place, too.
    if (order[i] <= plan.opponents.size) {
      r.order.push(order[i] == slot ? 0 : order[i] < slot ? order[i] + 1 : order[i]);
      if (order[i] == slot) {
        r.position = r.order.length;
      }
    }
    i = i + 1;
  }
  if (plan.kind == "time") {
    if (plan.best > 0) {
      r.bestLapMs = plan.best;
    }
    r.finished = r.bestLapMs > 0 ? true : false;
  } else if (plan.kind == "drift") {
    const state: Any = organizer.getRaceDisplayState(0);
    r.value = state.drift_best_score.toFloat();
    r.finished = r.value > 0.0 ? true : false;
  } else if (plan.kind == "challenge") {
    r.finished = plan.reached != null ? true : false;
    if (plan.reached != null) {
      r.timeMs = plan.after;
      r.value = plan.reached;
    }
  } else {
    r.finished = !forced && place != null && place >= 0 ? true : false;
  }
  if (!r.finished) {
    r.position = 0;
    r.reason = plan.failed == "" ? "left" : plan.failed;
  }
  plan.result = r;
}

// The race screen is closed.
export function finish(): void {
  if (plan != null && plan.launched && plan.result == null && !plan.told) {
    const r: RaceResult = new RaceResult();
    r.reason = "left";
    if (plan.kind == "time" && plan.best > 0) {
      r.bestLapMs = plan.best;
      r.finished = true;
    }
    plan.result = r;
  }
  if (plan != null && plan.launched) {
    tell();
  }
  if (kept != null) {
    const options: Any = __var("main::GlobalStatus::game_context");
    const profile: Any = __var("gtts:career::profile")();
    options.course = kept.course;
    options.game_mode = kept.mode;
    options.license_id = kept.licence;
    options.assist_asm = kept.asm;
    options.assist_tcs = kept.tcs;
    const chosen: Any = options.getCar();
    chosen.quicktune_tcs = kept.level;
    profile.option.active_steering = kept.steering;
  }
  kept = null;
  plan = null;
  byHand = false;
  ending = 0.0;
}
