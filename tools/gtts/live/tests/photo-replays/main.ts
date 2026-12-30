// The photo mode's "Choose a saved replay" (`photo` in run.py): without a saved replay it says so and opens nothing; with
// one the game's page shows that course only. The test's own pictures are the question and the page. Unsafe and in the
// exact form because it reads the game's page.
__exactLayout();
let main!: AdhocVal;
let opened!: AdhocVal;
export {};
__module(["gtmod"]);
__pushStmt(null);
__rawFunctionDefine("opened", (payload: any) => {
  let list!: any;
  if (payload.menuId == "ReplayRoot") {
    list = __var("__projects__::ArcadeProject::ReplayRoot", 0).IconBox.item_list;
    __var("main::pdiext::MSystemPatch::pcText", 1)("gtts:observed replays " + list.size + " " +
      __var("main::gtengine::MSpecDB::getCourseLabel", 2)(list[0 as int].course_code));
  }
  return;
});
__pushStmt(null);
__rawFunctionDefine("main", () => {
  __var("gtts:events::on", 7)("menu_open", opened);
  return;
});
__state(0);
__state(0);
