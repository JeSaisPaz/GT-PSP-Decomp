// Stands in for projects/gt5m/config/gt5m.adc (empty on the disc), which the game requires at boot
// after its menu scripts and before its main loop. It loads the gtts prelude, hooks the game's page
// changes, then loads the mods in their slots and calls each main().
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
let gtts_dispatch!: AdhocVal;
let gtts_start_page!: AdhocVal;
let gtts_page!: AdhocVal;
let gtts_execute_race!: AdhocVal;
let gtts_leave!: AdhocVal;
let gtts_cancel_dialog!: AdhocVal;
export {};
__requireValue("/scripts/gtmod/events");
__requireValue("/scripts/gtmod/ui");
__requireValue("/scripts/gtmod/career");
__requireValue("/scripts/gtmod/gameplay_state");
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
  __var("gtts:ui::trace", 2)(((("event menu_open " as unknown) as number) + (page.name as unknown as number)) as unknown as AdhocVal);
  (gtts_dispatch as unknown as (a: AdhocVal, b: AdhocVal, c: AdhocVal, d: AdhocVal) => AdhocVal)(("menu_open" as unknown) as AdhocVal, page.name, page, __var("main::pdistd::MLocale::getLanguage", 19)());
  return;
});
__pushStmt((null as unknown as AdhocVal));
__pushStmt((null as unknown as AdhocVal));
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("startPage", (context: AdhocVal, next_page: AdhocVal, extra_page: AdhocVal) => {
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
  __var("gtts:gameplay_state::setPhase", 4)(("racing" as unknown) as AdhocVal);
  __var("gtts:ui::trace", 2)(("event race_start" as unknown) as AdhocVal);
  (gtts_dispatch as unknown as (a: AdhocVal, b: AdhocVal, c: AdhocVal, d: AdhocVal) => AdhocVal)(("race_start" as unknown) as AdhocVal, ("" as unknown) as AdhocVal, (null as unknown as AdhocVal), ("" as unknown) as AdhocVal);
  result = (gtts_execute_race as unknown as (a: AdhocVal) => AdhocVal)(arg);
  __var("gtts:gameplay_state::setPhase", 4)(("results" as unknown) as AdhocVal);
  line = (gtts_leave as unknown as (a: AdhocVal) => AdhocVal)(__var("main::GlobalStatus::checkout", 0)().user_profile.cash);
  if (((((line) as unknown) != (("" as unknown) as AdhocVal)) as unknown as boolean)) {
    __var("gtts:ui::trace", 1)(line);
  }
  return result;
});
__state(0);
__storeVarPop("main::GameSequence::gtts_dispatch", 14, __var("gtts:events::dispatch", 3));
__storeVarPop("main::GameSequence::gtts_leave", 15, __var("gtts:events::leave", 16));
__requireValue("/scripts/gtmod/slot0");
__var("gtmod0::main", 4)();
__requireValue("/scripts/gtmod/slot1");
__var("gtmod1::main", 5)();
__requireValue("/scripts/gtmod/slot2");
__var("gtmod2::main", 6)();
__requireValue("/scripts/gtmod/slot3");
__var("gtmod3::main", 7)();
__requireValue("/scripts/gtmod/slot4");
__var("gtmod4::main", 8)();
__requireValue("/scripts/gtmod/slot5");
__var("gtmod5::main", 9)();
__requireValue("/scripts/gtmod/slot6");
__var("gtmod6::main", 10)();
__requireValue("/scripts/gtmod/slot7");
__var("gtmod7::main", 11)();
__var("gtts:events::dispatch", 3)(("game_start" as unknown) as AdhocVal, ("" as unknown) as AdhocVal, (null as unknown as AdhocVal), ("" as unknown) as AdhocVal);
__state(0);
