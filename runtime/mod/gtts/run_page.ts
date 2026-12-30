// Goes into the race project over the race itself, only for a race or trial a mod launched
// (gtts:launch::page): it reads the run when it ends, and holds challenges to their goal.
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
let s2!: AdhocVal;
let s3!: AdhocVal;
let s4!: AdhocVal;
let s5!: AdhocVal;
let s6!: AdhocVal;
let launch_quit!: any;
let launch_time_limit!: any;
let launch_start!: any;
let launch_complete!: any;
let launch_disqualify!: any;
let launch_finish!: any;
let launch_start_race!: any;
let s7!: AdhocVal;
let s8!: AdhocVal;
let s9!: AdhocVal;
let RaceRoot!: any;
let OnboardMeterRoot!: any;
let gSequenceCondition!: any;
export {};
__static("launch_start_race");
__storeVarSymsPop(["launch_start_race", "launch_start_race"], 7, __var("__projects__::RaceProject::doStartRace", 8));
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("doStartRace", (context: any, remain_time: any) => {
  __var("main::gtts:launch::ready", 0)();
  return launch_start_race(context, remain_time);
});
__module(["RaceRoot"]);
__static("launch_quit");
__static("launch_time_limit");
__static("launch_start");
__static("launch_complete");
__static("launch_disqualify");
__static("launch_finish");
// Taken from the page, they keep their page as `self`.
__storeVarSymsPop(["launch_quit", "launch_quit"], 0, __var("__projects__::RaceProject::RaceRoot", 1).quit);
__storeVarSymsPop(["launch_time_limit", "launch_time_limit"], 2, __var("__projects__::RaceProject::RaceRoot", 1).onTimeLimit);
__storeVarSymsPop(["launch_start", "launch_start"], 3, __var("__projects__::RaceProject::RaceRoot", 1).onInitialize);
__storeVarSymsPop(["launch_complete", "launch_complete"], 4, __var("__projects__::RaceProject::RaceRoot", 1).onComplete);
__storeVarSymsPop(["launch_disqualify", "launch_disqualify"], 5, __var("__projects__::RaceProject::RaceRoot", 1).onDisqualify);
__storeVarSymsPop(["launch_finish", "launch_finish"], 6, __var("__projects__::RaceProject::RaceRoot", 1).onFinishRace);
__pushStmt(null);
__rawMethodDefine("onInitialize", (context: any) => {
  if (!gSequenceCondition.is_buffer_replay_mode) {
    __var("main::gtts:launch::begin", 0)();
  }
  return launch_start(context);
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onTimeLimit", (context: any, limit_frame: any, elapsed_frame: any) => {
  __var("main::gtts:launch::lost", 0)("time");
  return launch_time_limit(context, limit_frame, elapsed_frame);
});
// The end of a challenge: its own goal decides, there is no result board, and gtts:launch leaves the track.
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onComplete", (context: any, slot_id: any, result: any, is_forced: any, is_target: any) => {
  if (__var("main::gtts:launch::challenged", 0)() && !gSequenceCondition.is_buffer_replay_mode && !is_forced && is_target) {
    if (!__var("main::gtts:launch::completed", 1)()) {
      OnboardMeterRoot.disqualify();
      return;
    }
  }
  return launch_complete(context, slot_id, result, is_forced, is_target);
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onDisqualify", (context: any, slot_id: any, result: any, is_forced: any, is_target: any) => {
  if (__var("main::gtts:launch::challenged", 0)() && !gSequenceCondition.is_buffer_replay_mode && !is_forced && is_target) {
    __var("main::gtts:launch::disqualified", 1)();
    OnboardMeterRoot.disqualify();
  }
  return launch_disqualify(context, slot_id, result, is_forced, is_target);
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFinishRace", (context: any, condition_satisfied: any, buggy_result: any) => {
  if (__var("main::gtts:launch::challenged", 0)() && !gSequenceCondition.is_buffer_replay_mode) {
    return;
  }
  if (condition_satisfied && !gSequenceCondition.is_buffer_replay_mode && __var("main::gtts:launch::openTrial", 0)()) {
    __var("main::gtts:launch::trialHome", 1)();
    return;
  }
  return launch_finish(context, condition_satisfied, buggy_result);
});
// Every way off the track ends here, before the game forgets the run: the result board, the pause
// menu's exit, the time limit. The replay's end does, too.
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("quit", (context: any, is_force_finish: any) => {
  if (!gSequenceCondition.is_buffer_replay_mode && !RaceRoot.sAlreadyQuited) {
    __var("main::gtts:launch::measure", 0)(gSequenceCondition.finish_result, is_force_finish == true);
  }
  if (__var("main::gtts:launch::challenged", 0)()) {
    // Alone on the track he is always first: a challenge counts for no race won.
    gSequenceCondition.finish_result = __var("main::gtengine::FinishResult::NONE", 1);
  }
  return launch_quit(context, is_force_finish);
});
__state(0);
__state(0);
