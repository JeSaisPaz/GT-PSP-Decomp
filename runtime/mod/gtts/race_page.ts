// Goes into the race project over the game's race page and prize page, only for a race a mod has a
// hand in (gtts:gameplay::page): the page then shows, drives and pays that race.
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
let s2!: AdhocVal;
let s3!: AdhocVal;
let s4!: AdhocVal;
let gtts_calculate!: any;
let gtts_level!: any;
let gtts_rank!: any;
let gtts_heading!: any;
let Header!: any;
let QuickArcadeRoot!: any;
export {};
// The page works out the prize money again from laps and class whenever it opens.
__module(["RewardUtil"]);
__static("gtts_calculate");
__storeVarSymsPop(["gtts_calculate", "gtts_calculate"], 0, __var("RewardUtil::calculate", 1));
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("calculate", (course_length: any, laps: any, difficulty: any, penalty_level: any) => {
  let race!: any;
  race = __var("main::gtts:gameplay::running", 0)();
  if (race["launched"]) {
    return race["prizes"];
  }
  return gtts_calculate(course_length, laps, difficulty, penalty_level);
});
__state(0);
__module(["QuickArcadeRoot"]);
// The start button gives every other driver the skill of the class the player chose.
__static("gtts_level");
__static("gtts_heading");
__storeVarSymsPop(["gtts_heading", "gtts_heading"], 6, __var("QuickArcadeRoot::updatePankuzu", 7));
__storeVarSymsPop(["gtts_level", "gtts_level"], 2, __var("QuickArcadeRoot::applyEnemyLevel", 3));
__rawMethodDefine("applyEnemyLevel", () => {
  let race!: any;
  let i!: int;
  let other!: any;
  let rules!: any;
  gtts_level();
  race = __var("main::gtts:gameplay::running", 0)();
  if (race["opponents"] != null) {
    i = 0 as int;
    while (i < race["opponents"].size) {
      other = __var("main::ORG", 1).getEntriedDriverParameter(i);
      other.setAILevel(race["opponents"][i]["skill"]);
      __var("main::ORG", 1).setChangeableDriverParameterAtBeginningOfSession(i, null as any, other);
      i = i + (1 as int);
    }
  }
  if (race["launched"]) {
    // No help for whoever is behind: the class sets that too.
    rules = __var("main::RaceOperator", 2).race_parameter;
    rules.setBoostParams(0 as int, 0 as int, 100 as int, 100 as int, 100 as int, 100 as int);
    __var("main::RaceOperator", 2).race_parameter = rules;
  }
  return;
});
// The page's heading names the class; a launched race has none, its course stands there.
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("updatePankuzu", (context: any, rp: any) => {
  let label!: any;
  if (!__var("main::gtts:gameplay::running", 0)()["launched"]) {
    gtts_heading(context, rp);
    return;
  }
  label = __var("main::gtengine::MSpecDB::getCourseLabel", 1)(rp.course_code);
  if (label.beginWith("r_")) {
    label = label.substr(2 as int);
  }
  Header.TextFacePankuzu.text = context.translate(QuickArcadeRoot, "PankuzuSingleRace").build(context.translate(QuickArcadeRoot, "CourseName", label), rp.race_limit_laps);
  return;
});
// The details would change the race, and copy its assists into the player's options and garage.
__module(["Controller", "HBox", "Controller::HBox"]);
__module(["Opt", "RaceDetail", "Opt::RaceDetail"]);
__pushStmt(null);
__rawMethodDefine("onActivate", (context: any) => {
  __var("main::sound", 0).play("cancel");
  return 2 as int;
});
__state(0);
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
// A launched race says nothing about the player's class on its course.
__module(["PrizeRoot"]);
__static("gtts_rank");
__storeVarSymsPop(["gtts_rank", "gtts_rank"], 4, __var("PrizeRoot::UpdateCourseRank", 5));
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("UpdateCourseRank", (context: any, order: any) => {
  if (__var("main::gtts:gameplay::running", 0)()["launched"]) {
    return -1 as int;
  }
  return gtts_rank(context, order);
});
__state(0);
__state(0);
