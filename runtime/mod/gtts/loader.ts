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
let s24!: AdhocVal;
let gtts_tick!: any;
let gtts_save_data!: any;
let gtts_load_data!: any;
let gtts_confirm!: any;
let gtts_exec!: any;
let gtts_bgm_play!: any;
let gtts_bgm_stop!: any;
let gtts_bgm_fade!: any;
let gtts_create_trial!: any;
let gtts_create_drift!: any;
let s41!: AdhocVal;
let s42!: AdhocVal;
let s100!: AdhocVal;
export {};
// The library's scripts, as tools/gtts/prelude.mjs lists them.
__static("gtts_slot");
__static("gtts_script");
__storeVarSymsPop(["gtts_slot", "gtts_slot"], 23, 0 as any);
__storeVarSymsPop(["gtts_script", "gtts_script"], 24, "" as any);
while ((__varSyms(["gtts_script", "gtts_script"], 24) as any) != null) {
  __storeVarSymsPop(["gtts_script", "gtts_script"], 24, __var("main::pdiext::MSystemPatch::pcHost", 25)("core.library", [(__varSyms(["gtts_slot", "gtts_slot"], 23) as any)] as any));
  if ((__varSyms(["gtts_script", "gtts_script"], 24) as any) != null) {
    __requireValue((__varSyms(["gtts_script", "gtts_script"], 24) as any));
  }
  __storeVarSymsPop(["gtts_slot", "gtts_slot"], 23, (__varSyms(["gtts_slot", "gtts_slot"], 23) as any) + (1 as int));
}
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
  __var("gtts:launch::menu", 3)(context, page.name);
  __var("gtts:hud::opened", 5)(context, page);
  __var("gtts:ui::trace", 2)(((("event menu_open " as unknown) as number) + (page.name as unknown as number)) as unknown as AdhocVal);
  (gtts_dispatch as unknown as (a: AdhocVal, b: AdhocVal, c: AdhocVal, d: AdhocVal) => AdhocVal)(("menu_open" as unknown) as AdhocVal, page.name, page, __var("main::pdistd::MLocale::getLanguage", 19)());
  // A handler may have changed the mod's tiles.
  __var("gtts:tiles::refresh", 23)();
  __var("gtts:championship::menu", 24)(page.name);
  __var("gtts:ui::stopped", 4)(page, __var("main::pdistd::MLocale::getLanguage", 19)());
  return;
});
// Once a frame, in the event loop of the page that is open.
__pushStmt(null);
__rawFunctionDefine("gtts_tick", (device: any) => {
  __var("gtts:events::frame", 0)();
  __var("gtts:tiles::frame", 1)();
  return;
});
// Runs once the project that opens `page` is loaded, just before the page opens.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("gtts_prepare", (context: any, page: any) => {
  __var("gtts:race_state::watch", 1)();
  __var("gtts:launch::page", 0)(page.name);
  return;
});
__pushStmt((null as unknown as AdhocVal));
__pushStmt((null as unknown as AdhocVal));
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("startPage", (context: AdhocVal, next_page: AdhocVal, extra_page: AdhocVal) => {
  let update!: any;
  __var("gtts:launch::menu", 1)(null as unknown as AdhocVal, null as unknown as AdhocVal);
  __var("gtts:events::closing", 3)();
  context.pushEvent(__var("main::menu::MFunctionEvent", 0)(__var("gtts:pages::gone", 4), context));
  if (__var("gtts:events::racing", 2)()) {
    context.pushEvent(__var("main::menu::MFunctionEvent", 0)(gtts_prepare, context, next_page));
  }
  (gtts_start_page as unknown as (a: AdhocVal, b: AdhocVal, c: AdhocVal) => AdhocVal)(context, next_page, extra_page);
  update = context.getUpdateContext();
  if (update.getCountOfTickCallback() == (0 as int)) {
    update.addTickCallback(gtts_tick);
  }
  context.pushEvent(__var("main::menu::MFunctionEvent", 0)(gtts_page, context, next_page));
  return;
});
__state(0);
__storeVarPop("main::SequenceUtil::gtts_dispatch", 2, __var("gtts:events::dispatch", 3));
// The game's music, so that a mod's can take its place and give it back (gtts:sound).
__module(["main", "SoundUtil", "main::SoundUtil"]);
__static("gtts_bgm_play");
__static("gtts_bgm_stop");
__static("gtts_bgm_fade");
__storeVarSymsPop(["gtts_bgm_play", "gtts_bgm_play"], 32, __var("main::SoundUtil::BGMPlayGroup", 33));
__storeVarSymsPop(["gtts_bgm_stop", "gtts_bgm_stop"], 34, __var("main::SoundUtil::BGMStop", 35));
__storeVarSymsPop(["gtts_bgm_fade", "gtts_bgm_fade"], 36, __var("main::SoundUtil::BGMFadeout", 37));
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("BGMPlayGroup", (scene: any, code: any, repeat: any, fadein_time: any, crossfade_time: any) => {
  if (__var("gtts:sound::gamePlays", 0)()) {
    gtts_bgm_play(scene, code, repeat, fadein_time, crossfade_time);
  }
  __var("gtts:sound::gameWants", 1)(scene, code, repeat);
  return;
});
__rawFunctionDefine("BGMStop", () => {
  if (__var("gtts:sound::gameStops", 0)()) {
    gtts_bgm_stop();
  }
  return;
});
__pushStmt(null);
__rawFunctionDefine("BGMFadeout", (time: any) => {
  if (__var("gtts:sound::gameStops", 0)()) {
    gtts_bgm_fade(time);
  }
  return;
});
__state(0);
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
// The game's dialogs run the menus' events until they close (gtts:events waits).
__static("gtts_confirm");
__storeVarSymsPop(["gtts_confirm", "gtts_confirm"], 28, __var("main::DialogUtil::openConfirmDialog", 38));
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("openConfirmDialog", (context: any, type: any, message: any, title: any, yes: any, no: any) => {
  let result!: any;
  __var("gtts:events::dialogOpens", 0)();
  result = gtts_confirm(context, type, message, title, yes, no);
  __var("gtts:events::dialogClosed", 1)();
  return result;
});
__static("gtts_exec");
__storeVarSymsPop(["gtts_exec", "gtts_exec"], 39, __var("main::DialogUtil::openConfirmExecDialog", 40));
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("openConfirmExecDialog", (context: any, begin: any, waiting: any, success: any, failed: any, func: any, arg: any, end_time: any, background: any) => {
  let result!: any;
  __var("gtts:events::dialogOpens", 0)();
  result = gtts_exec(context, begin, waiting, success, failed, func, arg, end_time, background);
  __var("gtts:events::dialogClosed", 1)();
  return result;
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
  race = gtts_create_single_race(course, entry_num, __var("gtts:launch::lapsOn", 1)(course, laps), ai_skill, enemy_lv, boost_lv, penalty_level, prize_table, one_make);
  __var("gtts:gameplay::change", 0)(race);
  return race;
});
// The trials, which begin and end otherwise on a road from A to B.
__static("gtts_create_trial");
__storeVarSymsPop(["gtts_create_trial", "gtts_create_trial"], 41, __var("main::GamePlan::createTimeAttack", 42));
__pushStmt(null);
__rawFunctionDefine("createTimeAttack", (course: any) => {
  let made!: any;
  made = gtts_create_trial(course);
  __var("gtts:launch::trial", 0)(made, course);
  return made;
});
__static("gtts_create_drift");
__storeVarSymsPop(["gtts_create_drift", "gtts_create_drift"], 43, __var("main::GamePlan::createDriftAttack", 44));
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("createDriftAttack", (course: any, layout: any, endless: any) => {
  return gtts_create_drift(course, layout, __var("gtts:launch::wholeLaps", 0)(course, endless));
});
__state(0);
// The career as the game writes it.
__module(["main", "GlobalStatus", "main::GlobalStatus"]);
__static("gtts_save_data");
__storeVarSymsPop(["gtts_save_data", "gtts_save_data"], 26, __var("main::GlobalStatus::getToBeSavedData", 27));
__pushStmt(null);
__rawFunctionDefine("getToBeSavedData", (status: any) => {
  let data!: any;
  __var("gtts:events::saving", 0)();
  __var("gtts:launch::lapsSaved", 1)();
  data = gtts_save_data(status);
  __var("gtts:launch::lapsSaved", 1)();
  return data;
});
// Another career takes the place of this one: at the start, or when the player loads his save from the menu.
__static("gtts_load_data");
__storeVarSymsPop(["gtts_load_data", "gtts_load_data"], 29, __var("main::GlobalStatus::setLoadedData", 30));
__pushStmt(null);
__rawFunctionDefine("setLoadedData", (loaded: any) => {
  let done!: any;
  __var("gtts:events::careerGoes", 0)();
  __var("gtts:launch::lapsGone", 1)();
  done = gtts_load_data(loaded);
  if (done) {
    __var("gtts:events::careerComes", 1)();
  }
  return done;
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
  __var("gtts:events::raceLeft", 5)();
  __var("gtts:race_state::raceLeft", 6)();
  __var("gtts:hud::left", 7)();
  __var("gtts:launch::finish", 4)();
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
__var("gtts:sound::start", 31)();
// Each mod's script, then its main().
__storeVarSymsPop(["gtts_slot", "gtts_slot"], 23, 0 as any);
while ((__varSyms(["gtts_slot", "gtts_slot"], 23) as any) < __var("gtts:events::slots", 4)()) {
  if (__var("gtts:events::enterSlot", 5)((__varSyms(["gtts_slot", "gtts_slot"], 23) as any))) {
    __requireValue("/scripts/gtmod/slot" + (__varSyms(["gtts_slot", "gtts_slot"], 23) as any));
    __var("gtts:run::run", 6)((__varSyms(["gtts_slot", "gtts_slot"], 23) as any));
  }
  __storeVarSymsPop(["gtts_slot", "gtts_slot"], 23, (__varSyms(["gtts_slot", "gtts_slot"], 23) as any) + (1 as int));
}
__var("gtts:events::own", 21)(-1 as int);
__var("gtts:events::dispatch", 3)(("game_start" as unknown) as AdhocVal, ("" as unknown) as AdhocVal, (null as unknown as AdhocVal), ("" as unknown) as AdhocVal);
__state(0);
