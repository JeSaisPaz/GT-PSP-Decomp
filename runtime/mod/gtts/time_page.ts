// Goes into the race project over the game's time trial page, only for a trial a mod launched.
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
let gtts_record!: any;
export {};
// A lap in a lent or changed car stays out of the player's records.
__module(["PluginModule"]);
__static("gtts_record");
__storeVarSymsPop(["gtts_record", "gtts_record"], 0, __var("PluginModule::recordFastestLapTime", 1));
__pushStmt(null);
__rawFunctionDefine("recordFastestLapTime", (context: any) => {
  if (__var("main::gtts:launch::recorded", 0)()) {
    gtts_record(context);
  }
  return;
});
__state(0);
// The details would copy the trial's car and assists into the player's options and garage.
__module(["QuickTimeAttackRoot"]);
__module(["Controller", "HBox", "Controller::HBox"]);
__module(["Opt", "CourseDetail", "Opt::CourseDetail"]);
__pushStmt(null);
__rawMethodDefine("onActivate", (context: any) => {
  __var("main::sound", 0).play("cancel");
  return 2 as int;
});
__state(0);
__module(["Opt", "CarDetail", "Opt::CarDetail"]);
__pushStmt(null);
__rawMethodDefine("onActivate", (context: any) => {
  __var("main::sound", 0).play("cancel");
  return 2 as int;
});
__state(0);
__state(0);
__state(0);
__state(0);
