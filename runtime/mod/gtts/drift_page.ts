// Goes into the race project over the game's drift trial page, only for a trial a mod launched.
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
let gtts_record!: any;
let gSequenceCondition!: any;
export {};
// Points in a lent or changed car stay out of the player's records.
__module(["PluginModule"]);
__static("gtts_record");
__storeVarSymsPop(["gtts_record", "gtts_record"], 0, __var("PluginModule::recordDriftScore", 1));
__pushStmt(null);
__rawFunctionDefine("recordDriftScore", (context: any) => {
  if (__var("main::gtts:launch::recorded", 0)()) {
    gtts_record(context);
  }
  return;
});
// The game pays drift points in credits; what a mod's trial pays is the mod's business.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("onGoToNextSequence", (context: any, is_force_finish: any) => {
  if (!gSequenceCondition.is_buffer_replay_mode) {
    __var("PluginModule::recordDriftScore", 0)(context);
  }
  gSequenceCondition.quick_root.open(context);
  return;
});
__state(0);
// The details would copy the trial's car and assists into the player's options and garage.
__module(["QuickDriftAttackRoot"]);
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
