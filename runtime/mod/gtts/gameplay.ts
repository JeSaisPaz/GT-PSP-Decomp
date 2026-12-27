// gtts:gameplay inside the game's script VM, written in the compiler's exact form because it builds
// the game's own race plans. A raw define takes one nil per parameter as its default.
//
// A race a mod describes (launchRace) and the changes mods make to the next single race (setLapLimit
// and the others) end in one plan, a map read again on the race screen: `race` is what the game
// drives, and race_page.ts, loaded into the race project, holds the game to it.
//
// A static is nil until it is set; at the top level only one name may use a slot.
__exactLayout();
let screen!: any;
let plan!: any;
let kept!: any;
let changes!: any;
let is!: any;
let amount!: any;
let car!: any;
let course!: any;
let assists!: any;
let roster!: any;
let prizes!: any;
let place!: any;
let owned!: any;
let able!: any;
let describe!: any;
let mine!: any;
let hold!: any;
let driver!: any;
let grid!: any;
let start!: any;
let menu!: any;
let page!: any;
let change!: any;
let finish!: any;
let running!: any;
let Opponent!: any;
let launchRace!: any;
let setLapLimit!: any;
let setTimeLimit!: any;
let setAssists!: any;
let setOpponents!: any;
let opponents!: any;
let clearOpponents!: any;
export {};
__module(["gtts:gameplay"]);
// The open menu as [context, page name], nil between menus.
__static("screen");
// The race being started or on the race screen, nil when no mod has a hand in it.
__static("plan");
// The player's own choices a race changes while its screen is open, to be put back: a map.
__static("kept");
// The changes each mod made to the next single race: a map by the mod's slot, 8 for no mod.
__static("changes");
__storeVarSymsPop(["changes", "changes"], 0, [null, null, null, null, null, null, null, null, null] as any);
// An opponent as opponents() hands it out.
__defineClass("Opponent", ["System", "Object", "System::Object"]);
__defineAttribute("carId", "");
__defineAttribute("aiSkill", 0 as int);
__defineAttribute("startDelaySeconds", 0 as int);
__state(0);

// ---- Reading what a mod passes: any value may arrive here.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("is", (value: any, type: any) => {
  return value != null && value.isInstanceOf(type);
});
// `value` as a whole number from `low` to `high`, or nil.
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("amount", (value: any, low: any, high: any) => {
  if (!is(value, __var("System::Int", 0)) && !is(value, __var("System::Long", 1))) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value.toInt();
});
// The game's code of a car, or nil.
__pushStmt(null);
__rawFunctionDefine("car", (carId: any) => {
  let found!: any;
  found = __var("gtts:cars::find", 0)(carId);
  if (found.ok) {
    return found.value;
  }
  return null;
});
// The game's code of a course the course menu offers, or nil. A reverse layout is `r_` and the
// label of a course that has one; the database also knows courses that cannot be raced.
__pushStmt(null);
__rawFunctionDefine("course", (courseId: any) => {
  let label!: any;
  let code!: any;
  let entry!: any;
  if (!is(courseId, __var("System::String", 0))) {
    return null;
  }
  label = courseId;
  if (courseId.beginWith("r_")) {
    label = courseId.substr(2 as int);
  }
  code = __var("main::gtengine::MSpecDB::getCourseCode", 1)(label);
  if (code == __var("main::gtengine::MSpecDB::NO_CODE64", 2)) {
    return null;
  }
  entry = __var("main::pdiapp::XmlUtil::loadCourseMap", 3)("/textdata/gt5m/courselist.xml", "CourseData", "course", "code");
  // Held first: the VM frees what only its stack holds as soon as a member of it is read.
  entry = entry.map;
  entry = entry[code];
  if (entry == null) {
    return null;
  }
  if (label != courseId) {
    if (entry["has_reverse"] == "false") {
      return null;
    }
    code = __var("main::gtengine::MSpecDB::getCourseCode", 1)(courseId);
    if (code == __var("main::gtengine::MSpecDB::NO_CODE64", 2)) {
      return null;
    }
  }
  return code;
});
// The assists of a race; one left out stays as the player set it.
__pushStmt(null);
__rawFunctionDefine("assists", (settings: any) => {
  let out!: any;
  out = {};
  if (settings == null) {
    return __var("gtts:events::success", 0)(out);
  }
  if (!is(settings, __var("System::Map", 1))) {
    return __var("gtts:events::failure", 2)("invalid_assists", "assists must be an object");
  }
  if (settings["tcs"] != null) {
    out["tcs"] = amount(settings["tcs"], 0 as int, 10 as int);
    if (out["tcs"] == null) {
      return __var("gtts:events::failure", 2)("invalid_assists", "tcs must be a whole number from 0 to 10");
    }
  }
  if (settings["asm"] != null) {
    if (!is(settings["asm"], __var("System::Bool", 3))) {
      return __var("gtts:events::failure", 2)("invalid_assists", "asm must be true or false");
    }
    out["asm"] = settings["asm"];
  }
  if (settings["steeringAssist"] != null) {
    out["steering"] = amount(settings["steeringAssist"], 0 as int, 2 as int);
    if (out["steering"] == null) {
      return __var("gtts:events::failure", 2)("invalid_assists", "steeringAssist must be a whole number from 0 to 2");
    }
  }
  return __var("gtts:events::success", 0)(out);
});
// The other cars of a race: the grid holds four with the player's.
__pushStmt(null);
__rawFunctionDefine("roster", (list: any) => {
  let out!: any;
  let i!: int;
  let given!: any;
  let entry!: any;
  if (!is(list, __var("System::Array", 0)) || list.size > (3 as int)) {
    return __var("gtts:events::failure", 1)("invalid_opponent", "opponents must be a list of at most 3");
  }
  out = [];
  i = 0 as int;
  while (i < list.size) {
    given = list[i];
    if (is(given, Opponent)) {
      given = { carId: given.carId, aiSkill: given.aiSkill, startDelaySeconds: given.startDelaySeconds };
    }
    if (!is(given, __var("System::Map", 2))) {
      return __var("gtts:events::failure", 1)("invalid_opponent", "an opponent must be an object");
    }
    entry = {};
    entry["code"] = car(given["carId"]);
    if (entry["code"] == null) {
      return __var("gtts:events::failure", 1)("invalid_opponent", "an opponent's carId is not a car of the game");
    }
    entry["carId"] = given["carId"];
    entry["skill"] = amount(given["aiSkill"], 0 as int, 100 as int);
    if (entry["skill"] == null) {
      return __var("gtts:events::failure", 1)("invalid_opponent", "aiSkill must be a whole number from 0 to 100");
    }
    entry["delay"] = 0 as int;
    if (given["startDelaySeconds"] != null) {
      entry["delay"] = amount(given["startDelaySeconds"], 0 as int, 120 as int);
      if (entry["delay"] == null) {
        return __var("gtts:events::failure", 1)("invalid_opponent", "startDelaySeconds must be a whole number from 0 to 120");
      }
    }
    out.push(entry);
    i = i + (1 as int);
  }
  return __var("gtts:events::success", 3)(out);
});
// The prize money of the four places.
__pushStmt(null);
__rawFunctionDefine("prizes", (list: any) => {
  let out!: any;
  let i!: int;
  out = [0 as int, 0 as int, 0 as int, 0 as int];
  if (list == null) {
    return __var("gtts:events::success", 0)(out);
  }
  if (!is(list, __var("System::Array", 1)) || list.size > (4 as int)) {
    return __var("gtts:events::failure", 2)("invalid_prize", "prizes must be a list of at most 4");
  }
  i = 0 as int;
  while (i < list.size) {
    out[i] = amount(list[i], 0 as int, 99000000 as int);
    if (out[i] == null) {
      return __var("gtts:events::failure", 2)("invalid_prize", "a prize must be a whole number from 0 to 99000000");
    }
    i = i + (1 as int);
  }
  return __var("gtts:events::success", 0)(out);
});
// Why no race can start from where the player is, "" when one can.
__rawFunctionDefine("place", () => {
  let name!: any;
  if (__var("gtts:events::racing", 0)() || plan != null) {
    return "race_in_progress";
  }
  if (screen == null || __var("gtts:career::profile", 1)() == null) {
    return "unavailable";
  }
  if (__var("main::GameSequence::getCurrentProject", 2)() != "arcade") {
    return "wrong_menu";
  }
  if ((__var("main::GlobalStatus::game_context", 3) as any).battle_phase > (0 as int) || __var("main::PDINetwork", 4).isAdHocMatchingRunning()) {
    return "wrong_menu";
  }
  name = screen[1 as int];
  if (name.beginWith("License") || name == "BranchRoot" || name == "OnlineRoot" || name == "SelectRoomRoot" || name == "ShareRoot" || name == "TradeRoot" || name == "TradeCarRoot") {
    return "wrong_menu";
  }
  return "";
});
// The car the player drives, or else the one he chose on the single player page; nil when neither is
// in the garage.
__rawFunctionDefine("owned", () => {
  let cars!: any;
  let chosen!: any;
  cars = __var("gtts:career::profile", 0)().garage;
  chosen = cars.getRidingCar();
  if (cars.hasCar(chosen.getCarCode(), chosen.color)) {
    return chosen;
  }
  chosen = __var("main::GlobalStatus::game_context", 1).getArcadeCar();
  if (cars.hasCar(chosen.getCarCode(), chosen.color)) {
    return chosen;
  }
  return null;
});
// The opponents of `list` whose cars may drive on `course`: some cars never go on dirt or snow.
__pushStmt(null);
__rawFunctionDefine("able", (list: any, course: any) => {
  let out!: any;
  let i!: int;
  out = [];
  i = 0 as int;
  while (i < list.size) {
    if (__var("main::gtengine::MSpecDB::canRun", 0)(list[i]["code"], course)) {
      out.push(list[i]);
    }
    i = i + (1 as int);
  }
  return out;
});
// The plan of the race `spec` describes.
__pushStmt(null);
__rawFunctionDefine("describe", (spec: any) => {
  let out!: any;
  let part!: any;
  let types!: any;
  if (!is(spec, __var("System::Map", 0))) {
    return __var("gtts:events::failure", 1)("invalid_race", "the race must be an object");
  }
  out = {};
  out["launched"] = true;
  out["loaded"] = false;
  out["course"] = course(spec["courseId"]);
  if (out["course"] == null) {
    return __var("gtts:events::failure", 1)("invalid_course", "courseId is not a course of the game");
  }
  out["laps"] = amount(spec["laps"], 1 as int, 99 as int);
  if (out["laps"] == null) {
    return __var("gtts:events::failure", 1)("invalid_laps", "laps must be a whole number from 1 to 99");
  }
  out["limit"] = 0 as int;
  if (spec["timeLimitSeconds"] != null) {
    out["limit"] = amount(spec["timeLimitSeconds"], 0 as int, 3600 as int);
    if (out["limit"] == null) {
      return __var("gtts:events::failure", 1)("invalid_time_limit", "timeLimitSeconds must be a whole number from 0 to 3600");
    }
  }
  // The game's StartType: GRID, and ROLLING2, whose clock starts at the line.
  types = { grid: 0 as int, rolling: 6 as int };
  out["start"] = 0 as int;
  if (spec["startType"] != null) {
    out["start"] = null;
    if (is(spec["startType"], __var("System::String", 2))) {
      out["start"] = types[spec["startType"]];
    }
    if (out["start"] == null) {
      return __var("gtts:events::failure", 1)("invalid_start_type", "startType must be grid or rolling");
    }
  }
  out["delay"] = 0 as int;
  if (spec["playerStartDelaySeconds"] != null) {
    out["delay"] = amount(spec["playerStartDelaySeconds"], 0 as int, 120 as int);
    if (out["delay"] == null) {
      return __var("gtts:events::failure", 1)("invalid_start_type", "playerStartDelaySeconds must be a whole number from 0 to 120");
    }
  }
  part = assists(spec["assists"]);
  if (!part.ok) {
    return part;
  }
  out["assists"] = part.value;
  part = roster(spec["opponents"]);
  if (!part.ok) {
    return part;
  }
  out["opponents"] = part.value;
  part = able(out["opponents"], out["course"]);
  if (part.size < out["opponents"].size) {
    return __var("gtts:events::failure", 1)("invalid_opponent", "an opponent's car cannot drive on this course");
  }
  part = prizes(spec["prizes"]);
  if (!part.ok) {
    return part;
  }
  out["prizes"] = part.value;
  out["car"] = null;
  if (spec["playerCarId"] != null) {
    out["car"] = car(spec["playerCarId"]);
    if (out["car"] == null) {
      return __var("gtts:events::failure", 1)("invalid_car", "playerCarId is not a car of the game");
    }
    if (!__var("main::gtengine::MSpecDB::canRun", 4)(out["car"], out["course"])) {
      return __var("gtts:events::failure", 1)("invalid_car", "the lent car cannot drive on this course");
    }
  }
  return __var("gtts:events::success", 3)(out);
});

// ---- Building the race.
// Puts `settings`, the assists of a race, in the player's options, from which the game makes the
// driver, and in the car `ride`. The options go back when the race screen closes: nothing saves the
// career before that.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("hold", (settings: any, ride: any) => {
  let chosen!: any;
  let options!: any;
  let extra!: any;
  options = __var("main::GlobalStatus::game_context", 0);
  extra = __var("gtts:career::profile", 1)().option;
  chosen = options.getCar();
  kept = { course: options.course, mode: options.game_mode, asm: options.assist_asm, tcs: options.assist_tcs, steering: extra.active_steering, level: chosen.quicktune_tcs };
  if (settings["asm"] != null) {
    options.assist_asm = settings["asm"];
  }
  if (settings["tcs"] != null) {
    options.assist_tcs = settings["tcs"];
    ride.quicktune_tcs = settings["tcs"];
  }
  if (settings["steering"] != null) {
    extra.active_steering = settings["steering"];
  }
  return;
});
// The driver of the player's car, as the single player page makes him.
__pushStmt(null);
__rawFunctionDefine("driver", (code: any) => {
  let out!: any;
  let options!: any;
  options = __var("main::GlobalStatus::game_context", 0);
  out = __var("main::gtengine::MCarDriverParameter", 1)();
  out.setDefault();
  out.setPlayer(0 as int);
  out.manual = options.manual;
  out.assist_asm = options.assist_asm;
  out.assist_tcs = options.assist_tcs;
  out.physics_pro = options.physics_pro;
  out.active_steering = __var("gtts:career::profile", 2)().option.active_steering;
  if (__var("main::gtengine::MSpecDB::isDirt", 3)(code)) {
    out.assist_asm = 0 as int;
  }
  return out;
});
// The grid: the opponents, then the player.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("grid", (list: any, delay: any) => {
  let out!: any;
  let i!: int;
  let entry!: any;
  out = [];
  i = 0 as int;
  while (i < list.size) {
    entry = __var("main::GamePlan::Entry", 0)();
    entry.car = __var("main::gtengine::MCarThin", 1)(list[i]["code"], 0 as int);
    entry.delay = list[i]["delay"];
    out.push(entry);
    i = i + (1 as int);
  }
  entry = __var("main::GamePlan::Entry", 0)();
  entry.player_no = 0 as int;
  entry.delay = delay;
  out.push(entry);
  return out;
});
// Starts the launched race, as the start button of the single player page does.
__pushStmt(null);
__rawFunctionDefine("start", (context: any) => {
  let options!: any;
  let race!: any;
  let event!: any;
  let ride!: any;
  options = __var("main::GlobalStatus::game_context", 0);
  ride = __var("main::gtengine::MCarParameter", 1)();
  if (plan["car"] == null) {
    ride.deepCopy(owned());
    // The game drives a tuned car of the garage at its standard power and weight in a single race,
    // and would write this copy back to the garage to undo that.
    ride.powerModifyRatio = 0 as int;
    ride.weightModifyRatio = 100 as int;
  } else {
    ride = __var("main::gtengine::MCarParameter", 1)(plan["car"]);
  }
  ride.quicktune_tcs = options.assist_tcs;
  hold(plan["assists"], ride);
  race = __var("main::GamePlan::createSingleRace", 2)(plan["course"], plan["opponents"].size + (1 as int), plan["laps"], 100 as int, 0 as int, 1 as int, 0 as int, plan["prizes"], false);
  event = race.events[0 as int];
  event.race.start_type = plan["start"];
  event.play_style.time_limit = plan["limit"];
  event.entry_set.entries = grid(plan["opponents"], plan["delay"]);
  options.game_mode = __var("main::gtengine::GameMode::SINGLE_RACE", 3);
  __var("main::sound", 4).play("start");
  __var("main::SoundUtil::BGMFadeout", 5)(1.0 as float);
  __var("main::ORG", 6).setDrivingLineDispFlag(0 as int, options.driving_line);
  race.execute(context, 0 as int, [ride], [driver(plan["course"])]);
  return;
});

// ---- The loader's hooks.
// The menu `name` is open, or nil: the player is on his way to the next one.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("menu", (context: any, name: any) => {
  screen = null;
  if (name != null) {
    screen = [context, name];
  }
  return;
});
// The page `name` of the race screen is about to open: the first time in a race of ours, the
// overrides of race_page.ts go in on top of the scripts the race project has just loaded.
__pushStmt(null);
__rawFunctionDefine("page", (name: any) => {
  if (plan != null && !plan["loaded"] && name == "QuickArcadeRoot") {
    plan["loaded"] = true;
    __var("__projects__::RaceProject", 0).load("/scripts/gtmod/race_page");
  }
  return;
});
// The player starts a single race by hand: the changes waiting for it go into its plan. Where two
// mods set the same thing, the later one in the list has it.
__pushStmt(null);
__rawFunctionDefine("change", (race: any) => {
  let next!: any;
  let keys!: any;
  let i!: int;
  let k!: int;
  let event!: any;
  if (plan != null) {
    return;
  }
  next = null;
  keys = ["laps", "limit", "assists", "opponents"];
  i = 0 as int;
  while (i < (9 as int)) {
    k = 0 as int;
    while (changes[i] != null && k < (4 as int)) {
      if (changes[i][keys[k]] != null) {
        if (next == null) {
          next = { launched: false, loaded: false };
        }
        next[keys[k]] = changes[i][keys[k]];
      }
      k = k + (1 as int);
    }
    changes[i] = null;
    i = i + (1 as int);
  }
  if (next == null) {
    return;
  }
  plan = next;
  event = race.events[0 as int];
  if (plan["laps"] != null) {
    event.race.race_limit_laps = plan["laps"];
  }
  if (plan["limit"] != null) {
    event.play_style.time_limit = plan["limit"];
  }
  if (plan["opponents"] != null) {
    plan["opponents"] = able(plan["opponents"], __var("main::GlobalStatus::game_context", 0).course);
    if (plan["opponents"].size == (0 as int)) {
      plan["opponents"] = null;
    }
  }
  if (plan["opponents"] != null) {
    event.race.racers_max = plan["opponents"].size + (1 as int);
    event.entry_set.entry_generate.entry_num = event.race.racers_max;
    event.entry_set.entries = grid(plan["opponents"], 0 as int);
  }
  if (plan["assists"] != null) {
    hold(plan["assists"], __var("main::GlobalStatus::game_context", 0).getCar());
  }
  __var("gtts:ui::trace", 1)("race changed");
  return;
});
// The race on the race screen when a mod has a hand in it, as race_page.ts asks for it.
__rawFunctionDefine("running", () => {
  return plan;
});
// The race screen is closed.
__rawFunctionDefine("finish", () => {
  let chosen!: any;
  let options!: any;
  if (kept != null) {
    options = __var("main::GlobalStatus::game_context", 0);
    options.course = kept["course"];
    options.game_mode = kept["mode"];
    options.assist_asm = kept["asm"];
    options.assist_tcs = kept["tcs"];
    chosen = options.getCar();
    chosen.quicktune_tcs = kept["level"];
    __var("gtts:career::profile", 1)().option.active_steering = kept["steering"];
  }
  kept = null;
  plan = null;
  return;
});

// ---- What mods call.
__pushStmt(null);
__rawFunctionDefine("launchRace", (spec: any) => {
  let why!: any;
  let next!: any;
  let ride!: any;
  why = place();
  if (why == "race_in_progress") {
    return __var("gtts:events::failure", 0)(why, "a race is starting or running");
  }
  if (why == "unavailable") {
    return __var("gtts:events::failure", 0)(why, "no career menu is open");
  }
  if (why != "") {
    return __var("gtts:events::failure", 0)(why, "no race starts from the challenges or an ad hoc session");
  }
  next = describe(spec);
  if (!next.ok) {
    return next;
  }
  ride = owned();
  if (next.value["car"] == null && ride == null) {
    return __var("gtts:events::failure", 0)("invalid_car", "the player has chosen no car: name one in playerCarId");
  }
  if (next.value["car"] == null && !__var("main::gtengine::MSpecDB::canRun", 4)(ride.getCarCode(), next.value["course"])) {
    return __var("gtts:events::failure", 0)("invalid_car", "the player's car cannot drive on this course");
  }
  plan = next.value;
  __var("gtts:ui::trace", 1)("race launch " + spec["courseId"]);
  screen[0 as int].pushEvent(__var("main::menu::MFunctionEvent", 2)(start, screen[0 as int]));
  return __var("gtts:events::success", 3)(null as any);
});
// What the calling mod changes in the next single race.
__rawFunctionDefine("mine", () => {
  let slot!: any;
  slot = __var("gtts:events::owner", 0)();
  if (slot < (0 as int)) {
    slot = 8 as int;
  }
  if (changes[slot] == null) {
    changes[slot] = {};
  }
  return changes[slot];
});
__pushStmt(null);
__rawFunctionDefine("setLapLimit", (laps: any) => {
  let slot!: any;
  let given!: any;
  given = amount(laps, 1 as int, 99 as int);
  if (given == null) {
    return __var("gtts:events::failure", 0)("invalid_laps", "laps must be a whole number from 1 to 99");
  }
  slot = mine();
  slot["laps"] = given;
  return __var("gtts:events::success", 1)(null as any);
});
__pushStmt(null);
__rawFunctionDefine("setTimeLimit", (seconds: any) => {
  let slot!: any;
  let given!: any;
  given = amount(seconds, 0 as int, 3600 as int);
  if (given == null) {
    return __var("gtts:events::failure", 0)("invalid_time_limit", "the time limit must be a whole number from 0 to 3600");
  }
  if (given == (0 as int)) {
    given = null;
  }
  slot = mine();
  slot["limit"] = given;
  return __var("gtts:events::success", 1)(null as any);
});
__pushStmt(null);
__rawFunctionDefine("setAssists", (settings: any) => {
  let slot!: any;
  let given!: any;
  if (settings == null) {
    return __var("gtts:events::failure", 0)("invalid_assists", "assists must be an object");
  }
  given = assists(settings);
  if (!given.ok) {
    return given;
  }
  slot = mine();
  slot["assists"] = given.value;
  return __var("gtts:events::success", 1)(null as any);
});
__pushStmt(null);
__rawFunctionDefine("setOpponents", (list: any) => {
  let slot!: any;
  let given!: any;
  given = roster(list);
  if (!given.ok) {
    return given;
  }
  if (given.value.size == (0 as int)) {
    return __var("gtts:events::failure", 0)("invalid_opponent", "opponents must be a list of 1 to 3");
  }
  slot = mine();
  slot["opponents"] = given.value;
  return __var("gtts:events::success", 1)(null as any);
});
__rawFunctionDefine("opponents", () => {
  let out!: any;
  let i!: int;
  let list!: any;
  let copy!: any;
  out = [];
  list = mine()["opponents"];
  if (list != null) {
    i = 0 as int;
    while (i < list.size) {
      copy = Opponent();
      copy.carId = list[i]["carId"];
      copy.aiSkill = list[i]["skill"];
      copy.startDelaySeconds = list[i]["delay"];
      out.push(copy);
      i = i + (1 as int);
    }
  }
  return __var("gtts:events::success", 0)(out);
});
__rawFunctionDefine("clearOpponents", () => {
  let slot!: any;
  slot = mine();
  slot["opponents"] = null;
  return __var("gtts:events::success", 0)(null as any);
});
__state(0);
__state(0);
