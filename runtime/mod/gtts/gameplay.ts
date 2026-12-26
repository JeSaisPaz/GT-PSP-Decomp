// gtts:gameplay inside the game's script VM, written in the compiler's exact form because it
// validates course and car labels against live MSpecDB and logs gameplay actions via gtts:ui::trace.
// A raw define takes one nil per parameter as its default.
__exactLayout();
let racePhase!: AdhocVal;
let rules!: AdhocVal;
let setLapLimit!: AdhocVal;
let setTimeLimit!: AdhocVal;
let setAiDifficulty!: AdhocVal;
let assists!: AdhocVal;
let setAssists!: AdhocVal;
let setOpponents!: AdhocVal;
let opponents!: AdhocVal;
let clearOpponents!: AdhocVal;
let launchRace!: AdhocVal;
let lastLaunch!: AdhocVal;
export {};
__module(["gtts:gameplay"]);
__rawFunctionDefine("racePhase", () => {
  return __var("gtts:gameplay_state::racePhase", 0)();
});
__rawFunctionDefine("rules", () => {
  return __var("gtts:gameplay_state::rules", 0)();
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("setLapLimit", (laps: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:gameplay_state::setLapLimit", 0)(laps);
  if ((res.ok as unknown as boolean)) {
    __var("gtts:ui::trace", 1)(((("gameplay laps " as unknown) as number) + (laps as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("setTimeLimit", (seconds: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:gameplay_state::setTimeLimit", 0)(seconds);
  if ((res.ok as unknown as boolean)) {
    __var("gtts:ui::trace", 1)(((("gameplay time_limit " as unknown) as number) + (seconds as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("setAiDifficulty", (level: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:gameplay_state::setAiDifficulty", 0)(level);
  if ((res.ok as unknown as boolean)) {
    __var("gtts:ui::trace", 1)(((("gameplay difficulty " as unknown) as number) + (level as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__rawFunctionDefine("assists", () => {
  return __var("gtts:gameplay_state::assists", 0)();
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("setAssists", (settings: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:gameplay_state::setAssists", 0)(settings);
  if ((res.ok as unknown as boolean)) {
    __var("gtts:ui::trace", 1)(("gameplay assists updated" as unknown) as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("setOpponents", (roster: AdhocVal) => {
  let res!: AdhocVal;
  let list!: AdhocVal;
  let i!: AdhocVal;
  let opp!: AdhocVal;
  let out!: AdhocVal;
  res = __var("gtts:gameplay_state::validateOpponents", 0)(roster, (false as unknown) as AdhocVal);
  if ((!(res.ok as unknown as boolean))) {
    return res;
  }
  list = res.value;
  i = (0 as int) as unknown as AdhocVal;
  while (((i as unknown as number) < (list.size as unknown as number))) {
    opp = list[(i as unknown as string)];
    if ((((__var("main::gtengine::MSpecDB::getCarCode", 1)(opp.carId) as unknown) == (__var("main::gtengine::MSpecDB::NO_CODE64", 2) as unknown)) as unknown as boolean)) {
      return __var("gtts:gameplay_state::fail", 3)(("invalid_opponent" as unknown) as AdhocVal, ("unknown carId" as unknown) as AdhocVal);
    }
    i = ((i as unknown as number) + ((1 as int) as unknown as number)) as unknown as AdhocVal;
  }
  out = __var("gtts:gameplay_state::commitOpponents", 4)(list);
  __var("gtts:ui::trace", 5)(((("gameplay opponents " as unknown) as number) + (list.size as unknown as number)) as unknown as AdhocVal);
  return out;
});
__rawFunctionDefine("opponents", () => {
  return __var("gtts:gameplay_state::opponents", 0)();
});
__rawFunctionDefine("clearOpponents", () => {
  let out!: AdhocVal;
  out = __var("gtts:gameplay_state::clearOpponents", 0)();
  __var("gtts:ui::trace", 1)(("gameplay opponents cleared" as unknown) as AdhocVal);
  return out;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("launchRace", (spec: AdhocVal) => {
  let res!: AdhocVal;
  let launch!: AdhocVal;
  let list!: AdhocVal;
  let i!: AdhocVal;
  let opp!: AdhocVal;
  let out!: AdhocVal;
  res = __var("gtts:gameplay_state::validateLaunch", 0)(spec);
  if ((!(res.ok as unknown as boolean))) {
    return res;
  }
  launch = res.value;
  if ((((__var("main::gtengine::MSpecDB::getCourseCode", 1)(launch.courseId) as unknown) == (__var("main::gtengine::MSpecDB::NO_CODE64", 2) as unknown)) as unknown as boolean)) {
    return __var("gtts:gameplay_state::fail", 3)(("invalid_course" as unknown) as AdhocVal, ("unknown courseId" as unknown) as AdhocVal);
  }
  list = launch.opponents;
  i = (0 as int) as unknown as AdhocVal;
  while (((i as unknown as number) < (list.size as unknown as number))) {
    opp = list[(i as unknown as string)];
    if ((((__var("main::gtengine::MSpecDB::getCarCode", 4)(opp.carId) as unknown) == (__var("main::gtengine::MSpecDB::NO_CODE64", 2) as unknown)) as unknown as boolean)) {
      return __var("gtts:gameplay_state::fail", 3)(("invalid_opponent" as unknown) as AdhocVal, ("unknown carId" as unknown) as AdhocVal);
    }
    i = ((i as unknown as number) + ((1 as int) as unknown as number)) as unknown as AdhocVal;
  }
  out = __var("gtts:gameplay_state::commitLaunch", 5)(launch);
  __var("gtts:ui::trace", 6)(((("gameplay launch " as unknown) as number) + (launch.courseId as unknown as number)) as unknown as AdhocVal);
  return out;
});
__rawFunctionDefine("lastLaunch", () => {
  return __var("gtts:gameplay_state::lastLaunch", 0)();
});
__state(0);
__state(0);
