// Stands in for projects/gt5m/config/gt5m.adc (empty on the disc), which the game requires at boot
// after its menu scripts and before its main loop. It loads the gtts prelude, hooks the game's page
// changes, then runs the mods in their slots.
//
// Exact form: every by-name reference at this file's top level needs a slot of its own below the
// number of `let`s here.
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
let s2!: AdhocVal;
let s3!: AdhocVal;
let s4!: AdhocVal;
let s5!: AdhocVal;
let s6!: AdhocVal;
let s7!: AdhocVal;
let s8!: AdhocVal;
let s9!: AdhocVal;
let s10!: AdhocVal;
let s11!: AdhocVal;
let s12!: AdhocVal;
let s13!: AdhocVal;
let s14!: AdhocVal;
let s15!: AdhocVal;
let s16!: AdhocVal;
let s17!: AdhocVal;
let s18!: AdhocVal;
let s19!: AdhocVal;
let s20!: AdhocVal;
let s21!: AdhocVal;
let s22!: AdhocVal;
let s23!: AdhocVal;
let gtts_dispatch!: AdhocVal;
let gtts_start_page!: AdhocVal;
let gtts_page!: AdhocVal;
let gtts_execute_race!: AdhocVal;
let gtts_leave!: AdhocVal;
let gtts_cancel_dialog!: AdhocVal;
let gtts_create_single_race!: any;
let gtts_prepare!: any;
export {};
__requireValue("/scripts/gtmod/events");
__requireValue("/scripts/gtmod/ui");
__requireValue("/scripts/gtmod/ui_state");
__requireValue("/scripts/gtmod/mods");
__requireValue("/scripts/gtmod/tiles");
__requireValue("/scripts/gtmod/career");
__requireValue("/scripts/gtmod/run");
__requireValue("/scripts/gtmod/cars");
__requireValue("/scripts/gtmod/gameplay");
__module(["main", "SequenceUtil", "main::SequenceUtil"]);
__static("gtts_dispatch");
__static("gtts_start_page");
__storeVarSymsPop(["gtts_start_page", "gtts_start_page"], 0, __var("main::SequenceUtil::startPage", 1));
__pushStmt((null as unknown as AdhocVal));
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("gtts_page", (context: AdhocVal, page: AdhocVal) => {
  let line!: AdhocVal;
  // The page fills its widgets while it moves in.
  context.sync((1.0 as float));
  if (((__var("gtts:events::racing", 20)()) as unknown as boolean)) {
    line = __var("gtts:events::settle", 21)(page.name, __var("main::GlobalStatus::checkout", 22)().user_profile.cash);
    if (((((line) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
      __var("gtts:ui::trace", 2)(line);
    }
  }
  __var("gtts:gameplay::menu", 3)(context, page.name);
  __var("gtts:ui::trace", 2)(((("event menu_open " as unknown) as number) + (page.name as unknown as number)) as unknown as AdhocVal);
  (gtts_dispatch as unknown as (a: AdhocVal, b: AdhocVal, c: AdhocVal, d: AdhocVal) => AdhocVal)(("menu_open" as unknown) as AdhocVal, page.name, page, __var("main::pdistd::MLocale::getLanguage", 19)());
  // A handler may have changed the mod's tiles.
  __var("gtts:tiles::refresh", 23)();
  __var("gtts:ui::stopped", 4)(page, __var("main::pdistd::MLocale::getLanguage", 19)());
  return;
});
// Runs once the project that opens `page` is loaded, just before the page opens.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("gtts_prepare", (context: any, page: any) => {
  __var("gtts:gameplay::page", 0)(page.name);
  return;
});
__pushStmt((null as unknown as AdhocVal));
__pushStmt((null as unknown as AdhocVal));
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("startPage", (context: AdhocVal, next_page: AdhocVal, extra_page: AdhocVal) => {
  __var("gtts:gameplay::menu", 1)(null as unknown as AdhocVal, null as unknown as AdhocVal);
  if (__var("gtts:gameplay::running", 2)() != null) {
    context.pushEvent(__var("main::menu::MFunctionEvent", 0)(gtts_prepare, context, next_page));
  }
  (gtts_start_page as unknown as (a: AdhocVal, b: AdhocVal, c: AdhocVal) => AdhocVal)(context, next_page, extra_page);
  context.pushEvent(__var("main::menu::MFunctionEvent", 0)(gtts_page, context, next_page));
  return;
});
__state(0);
__storeVarPop("main::SequenceUtil::gtts_dispatch", 2, __var("gtts:events::dispatch", 3));
// The result board: the race's script cancels any open dialog as it brings the board up, and only
// there do the order and the race times still stand.
__module(["main", "DialogUtil", "main::DialogUtil"]);
__static("gtts_cancel_dialog");
__storeVarSymsPop(["gtts_cancel_dialog", "gtts_cancel_dialog"], 17, __var("main::DialogUtil::cancelConfirmDialog", 18));
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("cancelConfirmDialog", (context: AdhocVal) => {
  let slot!: AdhocVal;
  let total!: AdhocVal;
  if (((__var("gtts:events::racing", 0)()) as unknown as boolean)) {
    __var("main::ORG", 1).fetchRaceDisplay();
    slot = __var("main::RaceOperator", 2).getTargetSlot((0 as int));
    total = __var("main::ORG", 1).getRaceDisplayReport(true, __var("main::ORG", 1).getCurrentRaceParameter().entry_max, (0 as int)).total_time[((slot) as unknown as string)];
    if (((((total) as unknown) != (((null as unknown as AdhocVal)) as unknown)) as unknown as boolean)) {
      __var("gtts:events::result", 3)(slot, __var("main::ORG", 1).getCarOrderList(), (((total as unknown as AdhocObject).toString) as unknown as AdhocCallable)());
    }
  }
  return (gtts_cancel_dialog as unknown as (a: AdhocVal) => AdhocVal)(context);
});
__state(0);
// The plan of a single race the player starts from the single player page.
__module(["main", "GamePlan", "main::GamePlan"]);
__static("gtts_create_single_race");
__storeVarSymsPop(["gtts_create_single_race", "gtts_create_single_race"], 19, __var("main::GamePlan::createSingleRace", 20));
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("createSingleRace", (course: any, entry_num: any, laps: any, ai_skill: any, enemy_lv: any, boost_lv: any, penalty_level: any, prize_table: any, one_make: any) => {
  let race!: any;
  race = gtts_create_single_race(course, entry_num, laps, ai_skill, enemy_lv, boost_lv, penalty_level, prize_table, one_make);
  __var("gtts:gameplay::change", 0)(race);
  return race;
});
__state(0);
// The race screen: the game's script runs it through GameSequence::executeRace and leaves nothing
// of the results behind but the player's credits.
__module(["main", "GameSequence", "main::GameSequence"]);
__static("gtts_dispatch");
__static("gtts_leave");
__static("gtts_execute_race");
__storeVarSymsPop(["gtts_execute_race", "gtts_execute_race"], 12, __var("main::GameSequence::executeRace", 13));
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("executeRace", (arg: AdhocVal) => {
  let result!: AdhocVal;
  let line!: AdhocVal;
  __var("gtts:events::enter", 3)(__var("main::GlobalStatus::checkout", 0)().user_profile.cash);
  __var("gtts:ui::trace", 2)(("event race_start" as unknown) as AdhocVal);
  (gtts_dispatch as unknown as (a: AdhocVal, b: AdhocVal, c: AdhocVal, d: AdhocVal) => AdhocVal)(("race_start" as unknown) as AdhocVal, ("" as unknown) as AdhocVal, (null as unknown as AdhocVal), ("" as unknown) as AdhocVal);
  result = (gtts_execute_race as unknown as (a: AdhocVal) => AdhocVal)(arg);
  __var("gtts:gameplay::finish", 4)();
  line = (gtts_leave as unknown as (a: AdhocVal) => AdhocVal)(__var("main::GlobalStatus::checkout", 0)().user_profile.cash);
  if (((((line) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
    __var("gtts:ui::trace", 1)(line);
  }
  return result;
});
__state(0);
__storeVarPop("main::GameSequence::gtts_dispatch", 14, __var("gtts:events::dispatch", 3));
__storeVarPop("main::GameSequence::gtts_leave", 15, __var("gtts:events::leave", 16));
__var("gtts:tiles::start", 22)();
__requireValue("/scripts/gtmod/slot0");
__var("gtts:events::own", 21)(0 as int);
__var("gtts:run::main0", 4)();
__requireValue("/scripts/gtmod/slot1");
__var("gtts:events::own", 21)(1 as int);
__var("gtts:run::main1", 5)();
__requireValue("/scripts/gtmod/slot2");
__var("gtts:events::own", 21)(2 as int);
__var("gtts:run::main2", 6)();
__requireValue("/scripts/gtmod/slot3");
__var("gtts:events::own", 21)(3 as int);
__var("gtts:run::main3", 7)();
__requireValue("/scripts/gtmod/slot4");
__var("gtts:events::own", 21)(4 as int);
__var("gtts:run::main4", 8)();
__requireValue("/scripts/gtmod/slot5");
__var("gtts:events::own", 21)(5 as int);
__var("gtts:run::main5", 9)();
__requireValue("/scripts/gtmod/slot6");
__var("gtts:events::own", 21)(6 as int);
__var("gtts:run::main6", 10)();
__requireValue("/scripts/gtmod/slot7");
__var("gtts:events::own", 21)(7 as int);
__var("gtts:run::main7", 11)();
__var("gtts:events::own", 21)(-1 as int);
__var("gtts:events::dispatch", 3)(("game_start" as unknown) as AdhocVal, ("" as unknown) as AdhocVal, (null as unknown as AdhocVal), ("" as unknown) as AdhocVal);
__state(0);
