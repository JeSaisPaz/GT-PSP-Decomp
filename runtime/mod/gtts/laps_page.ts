// Goes into the library at the main menu: puts our handler on the race details' open, which offers one lap on a road
// from A to B (gtts:launch::onOpenRoad).
__exactLayout();
let s0!: AdhocVal;
let s1!: AdhocVal;
export {};
__module(["gtts:laps_page"]);
__rawFunctionDefine("install", () => {
  let popup!: any;
  popup = __var("__projects__::DetailProject::RaceDetailPopup");  // another one each time the menus' project is loaded
  if (popup == null || popup.defined("gtts_open")) {
    return;
  }
  __module(["__projects__", "DetailProject", "RaceDetailPopup", "__projects__::DetailProject::RaceDetailPopup"]);
  __static("gtts_open");
  __pushStmt(null);
  __pushStmt(null);
  __storeVarSymsPop(["gtts_open", "gtts_open"], 40, popup.open);
  __pushStmt(null);
  __pushStmt(null);
  __rawMethodDefine("open", (context: any, data: any) => {
    if (__var("main::gtts:launch::onOpenRoad", 0)()) {
      data.arcade_laps = data.arcade_laps_min = data.arcade_laps_max = 1 as int;
    }
    return __varSyms(["gtts_open", "gtts_open"], 1)(context, data);
  });
  __leave(1, 1);
  __state(0);
  return;
});
__state(0);
__state(0);
