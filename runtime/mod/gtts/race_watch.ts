// Goes into the race project over the game's race page each time the race screen opens: what the race tells
// the game's script, the gtts library hears too. The game's own function always runs first. A race and its
// replay both come through here.
__exactLayout();
// Every name used outside a function has a slot of its own below the number of names declared here.
let s0!: AdhocVal;
let s1!: AdhocVal;
let gSequenceCondition!: any;
let gtts_start_session!: any;
let gtts_start_race!: any;
let gtts_game_pause!: any;
let gtts_finalize!: any;
let gtts_lap_count!: any;
let gtts_overtake!: any;
let gtts_limit_speed!: any;
let gtts_lap_invalid!: any;
let gtts_complete!: any;
let gtts_start_vehicle!: any;
export {};
__module(["RaceRoot"]);
__static("gtts_start_session");
__static("gtts_start_race");
__static("gtts_game_pause");
__static("gtts_finalize");
__static("gtts_lap_count");
__static("gtts_overtake");
__static("gtts_limit_speed");
__static("gtts_lap_invalid");
__static("gtts_complete");
__static("gtts_start_vehicle");
__storeVarSymsPop(["gtts_start_session", "gtts_start_session"], 1, __var("main::gtts:race_state::racePage", 6)().onStartSession);
__storeVarSymsPop(["gtts_start_race", "gtts_start_race"], 2, __var("main::gtts:race_state::racePage", 6)().onStartRace);
__storeVarSymsPop(["gtts_game_pause", "gtts_game_pause"], 3, __var("main::gtts:race_state::racePage", 6)().onGamePause);
__storeVarSymsPop(["gtts_finalize", "gtts_finalize"], 4, __var("main::gtts:race_state::racePage", 6)().onFinalize);
__storeVarSymsPop(["gtts_lap_count", "gtts_lap_count"], 5, __var("main::gtts:race_state::racePage", 6)().onLapCount);
__storeVarSymsPop(["gtts_overtake", "gtts_overtake"], 7, __var("main::gtts:race_state::racePage", 6)().onOvertake);
__storeVarSymsPop(["gtts_limit_speed", "gtts_limit_speed"], 8, __var("main::gtts:race_state::racePage", 6)().onPenaltyLimitSpeed);
__storeVarSymsPop(["gtts_lap_invalid", "gtts_lap_invalid"], 9, __var("main::gtts:race_state::racePage", 6)().onNextlapInvalid);
__storeVarSymsPop(["gtts_complete", "gtts_complete"], 10, __var("main::gtts:race_state::racePage", 6)().onComplete);
__storeVarSymsPop(["gtts_start_vehicle", "gtts_start_vehicle"], 11, __var("main::gtts:race_state::racePage", 6)().onStartVehicle);
__pushStmt(null);
__rawMethodDefine("onStartSession", (context: any) => {
  gtts_start_session(context);
  __var("main::gtts:race_state::grid", 0)(gSequenceCondition.is_buffer_replay_mode == true);
  return;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onStartRace", (context: any, start_time: any) => {
  gtts_start_race(context, start_time);
  __var("main::gtts:race_state::go", 0)();
  return;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onStartVehicle", (context: any, slot_id: any) => {
  gtts_start_vehicle(context, slot_id);
  __var("main::gtts:race_state::started", 0)(slot_id);
  return;
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onGamePause", (context: any, pause: any, is_online: any) => {
  gtts_game_pause(context, pause, is_online);
  __var("main::gtts:race_state::pause", 0)(pause == true);
  return;
});
__pushStmt(null);
__rawMethodDefine("onFinalize", (context: any) => {
  let result!: any;
  result = gtts_finalize(context);
  __var("main::gtts:events::raceOver", 0)();
  return result;
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onLapCount", (context: any, slot_id: any, laps: any, laptime: any, is_penalty_lap: any) => {
  gtts_lap_count(context, slot_id, laps, laptime, is_penalty_lap);
  __var("main::gtts:race_state::lap", 0)(slot_id, laps, laptime, is_penalty_lap);
  return;
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onOvertake", (context: any, slot_id: any, from: any, to: any) => {
  gtts_overtake(context, slot_id, from, to);
  __var("main::gtts:race_state::overtake", 0)(slot_id, from, to);
  return;
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onPenaltyLimitSpeed", (context: any, slot_id: any, speed_kmh: any, reason: any, span_sec: any, now_sec: any) => {
  gtts_limit_speed(context, slot_id, speed_kmh, reason, span_sec, now_sec);
  __var("main::gtts:race_state::penalty", 0)(slot_id, reason);
  return;
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onNextlapInvalid", (context: any, reason: any, slot_id: any) => {
  gtts_lap_invalid(context, reason, slot_id);
  __var("main::gtts:race_state::penalty", 0)(slot_id, reason);
  return;
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onComplete", (context: any, slot_id: any, result: any, is_forced: any, is_target: any) => {
  gtts_complete(context, slot_id, result, is_forced, is_target);
  __var("main::gtts:race_state::finished", 0)(slot_id, result, is_forced);
  return;
});
__state(0);
__state(0);
