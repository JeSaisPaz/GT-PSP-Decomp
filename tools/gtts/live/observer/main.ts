// What the game itself holds, read from its own status and not through gtts: a function that answers
// but does nothing is caught by this line. It is logged when the main menu (GTTopRoot) opens and when
// Single Player (TopRoot) does, where the player's car is set; the race page (QuickArcadeRoot) logs
// the race the game is about to start instead. An unsafe mod in the compiler's exact
// form, because a mod may not reach the game. It loads before the mod under test, so its line shows
// the state before that mod's handler of the same menu.
//
// The line ends with what the catalogue says of the AC 427, the car the tests use. Exact form adds no
// return of its own: a function without one runs off its end and the game crashes.
__exactLayout();
let main!: AdhocVal;
let observe!: AdhocVal;
export {};
__module(["gtmod"]);
__pushStmt(null);
__rawFunctionDefine("observe", (payload: AdhocVal) => {
  let profile!: AdhocVal;
  let code!: AdhocVal;
  let race!: AdhocVal;
  let cars!: AdhocVal;
  let waits!: AdhocVal;
  let i!: int;
  let entry!: AdhocVal;
  let driver!: AdhocVal;
  let limit!: AdhocVal;
  if (payload.menuId == "GTTopRoot" || payload.menuId == "TopRoot") {
    profile = __var("main::GlobalStatus::checkout", 0)().user_profile;
    code = __var("main::gtengine::MSpecDB::getCarCode", 1)("ac_427_sc_66");
    __var("main::pdiext::MSystemPatch::pcText", 2)("gtts:observed cash=" + profile.cash + " day=" + ((profile.calendar.getGameDay() as number) + (1 as int)) + " ac427=" + profile.garage.getCarCount(code) + " riding=[" + profile.garage.getRidingCar().getCarLabel() + "] name=[" + __var("main::gtengine::MSpecDB::getCarName", 3)("ac_427_sc_66") + "] price=" + __var("main::gtengine::MSpecDB::getCarPrice", 4)(code) + " sell=" + __var("main::gtengine::MSpecDB::getCarSellPrice", 5)(code) + " year=" + __var("main::gtengine::MSpecDB::getCarYear", 6)(code));
  }
  if (payload.menuId == "QuickArcadeRoot") {
    race = __var("main::RaceOperator", 0).race_parameter;
    cars = "";
    waits = "";
    i = 0 as int;
    while (i < (race.entry_max as int)) {
      entry = __var("main::ORG", 1).getEntriedCarParameter(i);
      cars = cars + " " + entry.getCarLabel();
      waits = waits + " " + race.getDelayStartSecond(i);
      i = i + (1 as int);
    }
    limit = __var("__projects__::RaceProject::gSequenceCondition", 4).event.play_style.time_limit;
    if (limit == null) {
      limit = 0 as int;
    }
    entry = __var("main::RaceOperator", 0).getTargetCarParameter(0 as int);
    driver = __var("main::RaceOperator", 0).getTargetDriverParameter(0 as int, 0 as int);
    __var("main::pdiext::MSystemPatch::pcText", 2)("gtts:observed race course=" + __var("main::gtengine::MSpecDB::getCourseLabel", 3)(race.course_code) + " laps=" + race.race_limit_laps + " start=" + race.start_type + " cars=[" + cars + " ] waits=[" + waits + " ] tcs=" + entry.quicktune_tcs + " asm=" + driver.assist_asm + " steer=" + driver.active_steering + " limit=" + limit);
  }
  return;
});
__pushStmt(null);
__rawFunctionDefine("main", () => {
  __var("gtts:events::on", 7)("menu_open", observe);
  return;
});
__state(0);
__state(0);
