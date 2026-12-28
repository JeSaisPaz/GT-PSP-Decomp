// gtts:gameplay as mods call it, written in the compiler's exact form: a raw define takes one nil per
// parameter as its default, so a call without its argument is refused like any other wrong one.
// Launching is launch.ts; here are the changes to the player's next single race.
//
// A static is nil until it is set; at the top level only one name may use a slot.
__exactLayout();
let changes!: any;
let Opponent!: any;
let mine!: any;
let change!: any;
let launchRace!: any;
let launchTimeTrial!: any;
let launchDriftTrial!: any;
let launchChallenge!: any;
let endRace!: any;
let restartRace!: any;
let pauseRace!: any;
let setLapLimit!: any;
let setTimeLimit!: any;
let setAssists!: any;
let setOpponents!: any;
let opponents!: any;
let clearOpponents!: any;
let race!: any;
let car!: any;
let courses!: any;
export {};
__module(["gtts:gameplay"]);
// The changes each mod made to the next single race: a plan by the mod's number, the last for no mod.
__static("changes");
__storeVarSymsPop(["changes", "changes"], 0, {} as any);
// An opponent as opponents() hands it out.
__defineClass("Opponent", ["System", "Object", "System::Object"]);
__defineAttribute("carId", "");
__defineAttribute("aiSkill", 0 as int);
__defineAttribute("startDelaySeconds", 0 as int);
__state(0);
// The plan of the calling mod's changes.
__rawFunctionDefine("mine", () => {
  let mod!: any;
  mod = __var("gtts:events::owner", 0)();
  if (mod < (0 as int)) {
    mod = __var("gtts:events::host", 2)("core.most", [] as any);
  }
  if (changes[mod] == null) {
    changes[mod] = __var("gtts:launch::fresh", 1)();
  }
  return changes[mod];
});
// The player starts a single race by hand: the changes waiting for it go into its plan. Where two
// mods set the same thing, the later one in the list has it.
__pushStmt(null);
__rawFunctionDefine("change", (race: any) => {
  let next!: any;
  let one!: any;
  let i!: int;
  let last!: int;
  if (__var("gtts:launch::running", 0)() != null) {
    return;
  }
  next = null;
  i = 0 as int;
  last = __var("gtts:events::host", 3)("core.most", [] as any);
  while (i <= last) {
    one = changes[i];
    if (one != null) {
      if (next == null) {
        next = __var("gtts:launch::fresh", 1)();
      }
      if (one.laps != null) {
        next.laps = one.laps;
      }
      if (one.limit != null) {
        next.limit = one.limit;
      }
      if (one.assists != null) {
        next.assists = one.assists;
      }
      if (one.opponents != null) {
        next.opponents = one.opponents;
      }
    }
    i = i + (1 as int);
  }
  changes = {};
  if (next != null) {
    if (next.laps != null || next.limit != null || next.assists != null || next.opponents != null) {
      __var("gtts:launch::change", 2)(race, next);
    }
  }
  return;
});

// ---- What mods call.
__pushStmt(null);
__rawFunctionDefine("launchRace", (spec: any) => {
  return __var("gtts:launch::race", 0)(spec);
});
__pushStmt(null);
__rawFunctionDefine("launchTimeTrial", (spec: any) => {
  return __var("gtts:launch::timeTrial", 0)(spec);
});
__pushStmt(null);
__rawFunctionDefine("launchDriftTrial", (spec: any) => {
  return __var("gtts:launch::driftTrial", 0)(spec);
});
__pushStmt(null);
__rawFunctionDefine("launchChallenge", (spec: any) => {
  return __var("gtts:launch::challenge", 0)(spec);
});
__rawFunctionDefine("endRace", () => {
  return __var("gtts:launch::endRace", 0)();
});
__rawFunctionDefine("restartRace", () => {
  return __var("gtts:launch::restartRace", 0)();
});
__pushStmt(null);
__rawFunctionDefine("pauseRace", (paused: any) => {
  return __var("gtts:launch::pauseRace", 0)(paused);
});
__pushStmt(null);
__rawFunctionDefine("setLapLimit", (laps: any) => {
  let plan!: any;
  let given!: any;
  given = __var("gtts:launch::amount", 0)(laps, 1 as int, 99 as int);
  if (given == null) {
    return __var("gtts:events::failure", 1)("invalid_laps", "laps must be a whole number from 1 to 99");
  }
  plan = mine();
  plan.laps = given;
  return __var("gtts:events::success", 2)(null as any);
});
__pushStmt(null);
__rawFunctionDefine("setTimeLimit", (seconds: any) => {
  let plan!: any;
  let given!: any;
  given = __var("gtts:launch::amount", 0)(seconds, 0 as int, 3600 as int);
  if (given == null) {
    return __var("gtts:events::failure", 1)("invalid_time_limit", "seconds must be a whole number from 0 to 3600");
  }
  plan = mine();
  plan.limit = given;
  return __var("gtts:events::success", 2)(null as any);
});
__pushStmt(null);
__rawFunctionDefine("setAssists", (settings: any) => {
  let plan!: any;
  let given!: any;
  if (settings == null) {
    return __var("gtts:events::failure", 0)("invalid_assists", "assists must be an object");
  }
  given = __var("gtts:launch::assists", 1)(settings);
  if (!given.ok) {
    return given;
  }
  plan = mine();
  plan.assists = given.value;
  return __var("gtts:events::success", 2)(null as any);
});
__pushStmt(null);
__rawFunctionDefine("setOpponents", (list: any) => {
  let plan!: any;
  let given!: any;
  given = __var("gtts:launch::roster", 0)(list);
  if (!given.ok) {
    return given;
  }
  if (given.value.size == (0 as int)) {
    return __var("gtts:events::failure", 1)("invalid_opponent", "opponents must be a list of 1 to 3");
  }
  plan = mine();
  plan.opponents = given.value;
  return __var("gtts:events::success", 2)(null as any);
});
__rawFunctionDefine("opponents", () => {
  let out!: any;
  let i!: int;
  let plan!: any;
  let copy!: any;
  out = [];
  plan = mine();
  if (plan.opponents != null) {
    i = 0 as int;
    while (i < plan.opponents.size) {
      copy = Opponent();
      copy.carId = plan.opponents[i].carId;
      copy.aiSkill = plan.opponents[i].skill;
      copy.startDelaySeconds = plan.opponents[i].delay == null ? (0 as int) : plan.opponents[i].delay;
      out.push(copy);
      i = i + (1 as int);
    }
  }
  return __var("gtts:events::success", 0)(out);
});
__rawFunctionDefine("clearOpponents", () => {
  let plan!: any;
  plan = mine();
  plan.opponents = null;
  return __var("gtts:events::success", 0)(null as any);
});
// The race and its cars at this moment, and the courses: race_state.ts.
__rawFunctionDefine("race", () => {
  return __var("gtts:race_state::race", 0)();
});
__pushStmt(null);
__rawFunctionDefine("car", (index: any) => {
  return __var("gtts:race_state::car", 0)(index);
});
__rawFunctionDefine("courses", () => {
  return __var("gtts:race_state::courses", 0)();
});
__state(0);
__state(0);
