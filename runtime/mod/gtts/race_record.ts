// Goes into the race project once a mod has a hand in how a race drives (gtts:physics): such a race writes no
// record, no ghost and no rank, and cannot be saved as a replay, which would drive wrong without its mod. The race
// screen stays for the next races, so each asks again.
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
let s2!: AdhocVal;
let gtts_best_lap!: any;
let gtts_drift!: any;
let gtts_replay!: any;
let gtts_ghost!: any;
let gtts_rank_kept!: any;
let s3!: AdhocVal;
let s4!: AdhocVal;
let s5!: AdhocVal;
let s6!: AdhocVal;
let s7!: AdhocVal;
let s8!: AdhocVal;
export {};
__module(["PluginModule"]);
__static("gtts_best_lap");
__static("gtts_drift");
__static("gtts_replay");
__static("gtts_ghost");
// What the kind of race has no function for stays without one.
if ((__var("__projects__::RaceProject::PluginModule", 10) as any).defined("recordFastestLapTime")) {
  __storeVarSymsPop(["gtts_best_lap", "gtts_best_lap"], 0, __var("PluginModule::recordFastestLapTime", 1));
  __pushStmt(null);
  __rawFunctionDefine("recordFastestLapTime", (context: any) => {
    if (!__var("main::gtts:physics::changed", 0)()) {
      gtts_best_lap(context);
    }
    return;
  });
}
if ((__var("__projects__::RaceProject::PluginModule", 10) as any).defined("recordDriftScore")) {
  __storeVarSymsPop(["gtts_drift", "gtts_drift"], 2, __var("PluginModule::recordDriftScore", 3));
  __pushStmt(null);
  __rawFunctionDefine("recordDriftScore", (context: any) => {
    if (!__var("main::gtts:physics::changed", 0)()) {
      gtts_drift(context);
    }
    return;
  });
}
if ((__var("__projects__::RaceProject::PluginModule", 10) as any).defined("canSaveReplay")) {
  __storeVarSymsPop(["gtts_replay", "gtts_replay"], 4, __var("PluginModule::canSaveReplay", 5));
  __rawFunctionDefine("canSaveReplay", () => {
    return !__var("main::gtts:physics::changed", 0)() && gtts_replay();
  });
}
if ((__var("__projects__::RaceProject::PluginModule", 10) as any).defined("canSaveGhost")) {
  __storeVarSymsPop(["gtts_ghost", "gtts_ghost"], 6, __var("PluginModule::canSaveGhost", 7));
  __rawFunctionDefine("canSaveGhost", () => {
    return !__var("main::gtts:physics::changed", 0)() && gtts_ghost();
  });
}
__state(0);
__module(["PrizeRoot"]);
__static("gtts_rank_kept");
// Only a race has a prize page.
if ((__var("__projects__::RaceProject::PrizeRoot", 11) as any).defined("UpdateCourseRank")) {
  __storeVarSymsPop(["gtts_rank_kept", "gtts_rank_kept"], 8, __var("PrizeRoot::UpdateCourseRank", 9));
  __pushStmt(null);
  __pushStmt(null);
  __rawFunctionDefine("UpdateCourseRank", (context: any, order: any) => {
    if (__var("main::gtts:physics::changed", 0)()) {
      return -1 as int;
    }
    return gtts_rank_kept(context, order);
  });
}
__state(0);
__state(0);
