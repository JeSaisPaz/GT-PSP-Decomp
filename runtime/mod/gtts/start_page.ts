// Goes into the library at the main menu: puts our handler on the single player page's start button, which asks for
// the time of day before a race on a track with more than one (gtts:launch::asksTime).
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
export {};
__module(["gtts:start_page"]);
__rawFunctionDefine("install", () => {
  let top!: any;
  top = __var("__projects__::ArcadeProject::TopRoot::Start");  // another one each time the menus' project is loaded
  if (top == null || top.defined("gtts_start")) {
    return;
  }
  __module(["__projects__", "ArcadeProject", "TopRoot", "Start", "__projects__::ArcadeProject::TopRoot::Start"]);
  __static("gtts_start");
  __pushStmt(null);
  __storeVarSymsPop(["gtts_start", "gtts_start"], 40, top.onActivate);
  __pushStmt(null);
  __rawMethodDefine("onActivate", (context: any) => {
    if (__varSyms(["canStart", "canStart"], 0)() && __var("main::gtts:launch::asksTime", 1)()) {
      __var("main::sound", 2).play("ok");
      return 2 as int;
    }
    return __varSyms(["gtts_start", "gtts_start"], 1)(context);
  });
  __leave(1, 1);
  __state(0);
  return;
});
__state(0);
__state(0);
