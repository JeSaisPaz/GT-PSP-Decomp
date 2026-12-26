// gtts:ui inside the game's script VM, written in the compiler's exact form because it drives the
// game's own widgets. A raw define takes one nil per parameter as its default.
__exactLayout();
let notify!: AdhocVal;
let trace!: AdhocVal;
let registerSvg!: AdhocVal;
let removeSvg!: AdhocVal;
let drawSvg!: AdhocVal;
let clearSvg!: AdhocVal;
let registerMenuTile!: AdhocVal;
let removeMenuTile!: AdhocVal;
let menuTiles!: AdhocVal;
export {};
__module(["gtts:ui"]);
// Writes `line` to the game log, where the launcher's lessons look for what a mod did.
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("trace", (line: AdhocVal) => {
  __var("main::pdiext::MSystemPatch::pcText", 0)((((("gtts:" as unknown) as number) + (line as unknown as number)) as unknown) as AdhocVal);
  return;
});
// Puts `message` in the main menu's news ticker and shows it now; other menus have no ticker.
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("notify", (message: AdhocVal) => {
  let page!: AdhocVal;
  let box!: AdhocVal;
  page = __var("gtts:events::current", 0)();
  if (((((page) as unknown) != (((null as unknown as AdhocVal)) as unknown)) as unknown as boolean)) {
    if (((((page.name) as unknown) == (("GTTopRoot" as unknown) as AdhocVal)) as unknown as boolean)) {
      box = page.MessageBox;
      box.message_list.push((["status", message, (null as unknown as AdhocVal)] as unknown as AdhocVal));
      box.message_index = ((box.message_list.size as unknown as number) - ((1 as int) as unknown as number)) as unknown as AdhocVal;
      box.send();
      trace(((("notify " as unknown) as number) + (message as unknown as number)) as unknown as AdhocVal);
    }
  }
  return;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("registerSvg", (spec: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:ui_state::registerSvg", 0)(spec["id"], spec["svg"], spec["width"], spec["height"]);
  if (((res.ok) as unknown as boolean)) {
    trace(((("svg register " as unknown) as number) + (spec["id"] as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("removeSvg", (id: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:ui_state::removeSvg", 0)(id);
  if (((res.ok) as unknown as boolean)) {
    trace(((("svg remove " as unknown) as number) + (id as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("drawSvg", (placement: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:ui_state::drawSvg", 0)(placement["slotId"], placement["iconId"], placement["x"], placement["y"], placement["width"], placement["height"]);
  if (((res.ok) as unknown as boolean)) {
    trace(((("svg draw " as unknown) as number) + (placement["slotId"] as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("clearSvg", (slotId: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:ui_state::clearSvg", 0)(slotId);
  if (((res.ok) as unknown as boolean)) {
    trace(((("svg clear " as unknown) as number) + (slotId as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("registerMenuTile", (spec: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:ui_state::registerMenuTile", 0)(spec["id"], spec["page"], spec["title"], spec["subtitle"], spec["iconId"], spec["targetMenuId"]);
  if (((res.ok) as unknown as boolean)) {
    trace(((("tile register " as unknown) as number) + (spec["id"] as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("removeMenuTile", (id: AdhocVal) => {
  let res!: AdhocVal;
  res = __var("gtts:ui_state::removeMenuTile", 0)(id);
  if (((res.ok) as unknown as boolean)) {
    trace(((("tile remove " as unknown) as number) + (id as unknown as number)) as unknown as AdhocVal);
  }
  return res;
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("menuTiles", (page: AdhocVal) => {
  return __var("gtts:ui_state::menuTiles", 0)(page);
});
__state(0);
__state(0);
