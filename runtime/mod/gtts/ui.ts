// gtts:ui inside the game's script VM, written in the compiler's exact form because it drives the
// game's own widgets. A raw define takes one nil per parameter as its default.
__exactLayout();
let notify!: AdhocVal;
let trace!: AdhocVal;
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
__state(0);
__state(0);
