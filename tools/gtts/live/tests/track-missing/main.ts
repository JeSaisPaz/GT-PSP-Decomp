// A career that names a mod's track in every place it keeps one (last course, favourites, diary), started
// with the track, without it and with it again: `missing` in run.py. Without it the first course of the game stands in
// its place, nothing starts on the track and the player is told; with it everything is back. Unsafe and in the exact
// form because a mod may not write these places. The track is that of gone-track/.
__exactLayout();
let main!: AdhocVal;
let opened!: AdhocVal;
let logged!: any;
let singles!: any;
export {};
__module(["gtmod"]);
__static("logged");
__static("singles");
__pushStmt(null);
__rawFunctionDefine("opened", (payload: any) => {
  let status!: any;
  let player!: any;
  let calendar!: any;
  let code!: any;
  let label!: any;
  status = __var("main::GlobalStatus::game_context", 0);
  label = __var("main::gtengine::MSpecDB::getCourseLabel", 1);
  // live-gone:r_ring, as the game's tables call it.
  code = __var("main::gtengine::MSpecDB::getCourseCode", 2)("r_gtb_track_4a269568143c8c67");
  player = __var("main::GlobalStatus::checkout", 4)().user_profile;
  calendar = player.calendar;
  if (payload.menuId == "GTTopRoot" && !logged) {
    logged = true;
    if (label(player.option.favorite_courses[3 as int]) == "") {
      status.arcade_course = code;
      player.option.favorite_courses[3 as int] = code;
      calendar.putRunCourseEvent(__var("main::gtengine::MSpecDB::getCarCode", 7)("ac_427_sc_66"), 0 as int, code, "TIME_TRIAL", 0 as int, null, 90000 as int);
    }
    __var("main::pdiext::MSystemPatch::pcText", 5)("gtts:observed career " + label(status.arcade_course) + " " +
      label(player.option.favorite_courses[3 as int]) + " " + label(calendar.getEvent(calendar.getEventSize() - (1 as int))[4 as int]));
    status.need_save = true;
  }
  if (payload.menuId == "TopRoot") {
    singles = singles + (1 as int);
    // The second time, as if the career still named the track.
    if (singles == (2 as int)) {
      status.course = code;
    }
  }
  return;
});
__pushStmt(null);
__rawFunctionDefine("main", () => {
  logged = false;
  singles = 0 as int;
  __var("gtts:events::on", 7)("menu_open", opened);
  return;
});
__state(0);
__state(0);
