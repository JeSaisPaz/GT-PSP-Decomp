// gtts:save inside the game's script VM, in the compiler's exact form so that a missing argument is nil (a raw
// define takes one nil per parameter as its default) and gets an answer. The work is done in C++
// (runtime/mod/api/host_save.cpp).
__exactLayout();
let get!: AdhocVal;
let set!: AdhocVal;
let getInt!: AdhocVal;
let setInt!: AdhocVal;
let getObject!: AdhocVal;
let setObject!: AdhocVal;
let remove!: AdhocVal;
let keys!: AdhocVal;
export {};
__module(["gtts:save"]);
__pushStmt(null);
__rawFunctionDefine("get", (key: AdhocVal) => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.get", [key, "string"] as unknown as AdhocVal));
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("set", (key: AdhocVal, value: AdhocVal) => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.set", [key, value, "string"] as unknown as AdhocVal));
});
__pushStmt(null);
__rawFunctionDefine("getInt", (key: AdhocVal) => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.get", [key, "int"] as unknown as AdhocVal));
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("setInt", (key: AdhocVal, value: AdhocVal) => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.set", [key, value, "int"] as unknown as AdhocVal));
});
__pushStmt(null);
__rawFunctionDefine("getObject", (key: AdhocVal) => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.get", [key, "object"] as unknown as AdhocVal));
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("setObject", (key: AdhocVal, value: AdhocVal) => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.set", [key, value, "object"] as unknown as AdhocVal));
});
__pushStmt(null);
__rawFunctionDefine("remove", (key: AdhocVal) => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.remove", [key] as unknown as AdhocVal));
});
__rawFunctionDefine("keys", () => {
  return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("save.keys", [] as unknown as AdhocVal));
});
__state(0);
__state(0);
