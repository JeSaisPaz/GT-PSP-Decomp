// gtts:ui inside the game's script VM, written in the compiler's exact form because it drives the
// game's own widgets. A raw define takes one nil per parameter as its default. In a function, each name
// reached with __var has a slot of its own.
__exactLayout();
let notify!: AdhocVal;
let trace!: any;
let show!: AdhocVal;
let stopped!: AdhocVal;
let texts!: AdhocVal;
let isInt!: any;
let known!: any;
let pictureFile!: any;
let drawPicture!: AdhocVal;
let clearPicture!: AdhocVal;
let registerMenuTile!: AdhocVal;
let removeMenuTile!: AdhocVal;
let menuTiles!: AdhocVal;
let openPage!: any;
let updatePage!: any;
let closePage!: any;
let ask!: any;
let text!: any;
let language!: any;
export {};
__module(["gtts:ui"]);
// Writes `line` to the game log, where the launcher's lessons look for what a mod did.
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("trace", (line: AdhocVal) => {
  __var("main::pdiext::MSystemPatch::pcText", 0)((((("gtts:" as unknown) as number) + (line as unknown as number)) as unknown) as AdhocVal);
  return;
});
// Puts `message` in the news ticker of the main menu `page` and shows it now.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("show", (page: AdhocVal, message: AdhocVal) => {
  let box!: AdhocVal;
  box = page.MessageBox;
  box.message_list.push(["status", message, null as unknown as AdhocVal] as unknown as AdhocVal);
  box.message_index = (box.message_list.size as number) - (1 as int);
  box.send();
  return;
});
// The mods' notify: other menus have no ticker. The game reads the message long after the mod's call,
// so nothing but a text may reach it.
__pushStmt(null);
__rawFunctionDefine("notify", (message: AdhocVal) => {
  let page!: AdhocVal;
  let spaces!: int;
  if (message == null || !message.isInstanceOf(__var("System::String", 0))) {
    return __var("gtts:events::failure", 1)("invalid_message", "notify takes a text of 1 to 256 characters");
  }
  // substr gives "" at the end of a text and faults past it, so it is only walked up to there.
  spaces = 0 as int;
  while (message.substr(spaces, 1 as int) == " ") {
    spaces = spaces + (1 as int);
  }
  if (message.substr(spaces, 1 as int) == "") {
    return __var("gtts:events::failure", 1)("invalid_message", "notify takes a text of 1 to 256 characters");
  }
  if ((message.size as number) > (256 as int)) {
    return __var("gtts:events::failure", 1)("text_too_long", "notify takes a text of 1 to 256 characters");
  }
  page = __var("gtts:events::home", 2)();
  if (page == null) {
    return __var("gtts:events::failure", 1)("unavailable", "notify shows in the main menu only");
  }
  __var("gtts:ui::show", 3)(page, message);
  __var("gtts:ui::trace", 4)("notify " + message);
  return __var("gtts:events::success", 5)(null as unknown as AdhocVal);
});
// Tells the player in the main menu which mods an error has ended; `locale` is the game's own code.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("stopped", (page: AdhocVal, locale: AdhocVal) => {
  let name!: AdhocVal;
  let before!: AdhocVal;
  let after!: AdhocVal;
  if (page.name != "GTTopRoot") {
    return;
  }
  before = "The mod ";
  after = " had an error and is off until the next start.";
  if (locale == "FR") {
    before = "Le mod ";
    after = " a rencontré une erreur. Il est désactivé jusqu'au prochain démarrage.";
  }
  if (locale == "ES") {
    before = "El mod ";
    after = " ha tenido un error y está desactivado hasta el próximo inicio.";
  }
  name = __var("main::pdiext::MSystemPatch::pcText", 0)("gtts?stopped");
  while (name != null) {
    __var("gtts:ui::show", 1)(page, (before as string) + name + after);
    __var("gtts:ui::trace", 2)("told of " + name);
    name = __var("main::pdiext::MSystemPatch::pcText", 0)("gtts?stopped");
  }
  return;
});
// Whether `spec` is a map whose `names` are texts. An object of a mod's own class is none.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("texts", (spec: any, names: any) => {
  let i!: int;
  let text!: any;
  if (spec == null || !spec.isInstanceOf(__var("System::Map", 0))) {
    return false;
  }
  i = 0 as int;
  while (i < names.size) {
    text = spec[names[i]];
    if (text == null || !text.isInstanceOf(__var("System::String", 1))) {
      return false;
    }
    i = i + (1 as int);
  }
  return true;
});
__pushStmt(null);
__rawFunctionDefine("isInt", (value: any) => {
  return __var("gtts:events::isInt", 0)(value);
});
// Whether the mod `owner` ships the picture `name`.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("known", (owner: any, name: any) => {
  return __var("gtts:events::host", 0)("core.picture", [owner, name] as any);
});
// The file of a picture to be shown at `width` x `height`: the smallest that is large enough
// (kPictureBoxes in runtime/mod/pictures.hpp).
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("pictureFile", (owner: any, name: any, width: any, height: any) => {
  let size!: any;
  size = "a";
  if (width <= (240 as int) && height <= (136 as int)) {
    size = "b";
  }
  if (width <= (120 as int) && height <= (68 as int)) {
    size = "c";
  }
  if (width <= (60 as int) && height <= (34 as int)) {
    size = "d";
  }
  return __str("piece_gt5m/gtmod/", owner, "_", name, "_", size, ".img");
});
__pushStmt(null);
__rawFunctionDefine("drawPicture", (spec: any) => {
  let result!: any;
  let owner!: any;
  if (!__var("gtts:ui::texts", 0)(spec, ["id", "picture"] as any)) {
    return __var("gtts:events::failure", 1)("invalid_id", "id and picture must be texts");
  }
  if (!isInt(spec["x"]) || !isInt(spec["y"]) || !isInt(spec["width"]) || !isInt(spec["height"])) {
    return __var("gtts:events::failure", 1)("invalid_placement", "x, y, width and height must be int");
  }
  owner = __var("gtts:events::owner", 2)();
  result = __var("gtts:ui_state::checkPicture", 3)(spec["id"], spec["picture"], known(owner, spec["picture"]), spec["x"], spec["y"], spec["width"], spec["height"]);
  if (!result.ok) {
    return result;
  }
  result = __var("gtts:tiles::draw", 4)(owner, spec["id"], pictureFile(owner, spec["picture"], spec["width"], spec["height"]), spec["x"], spec["y"], spec["width"], spec["height"]);
  if (result.ok) {
    trace(__str("picture draw ", spec["id"]));
  }
  return result;
});
__pushStmt(null);
__rawFunctionDefine("clearPicture", (id: any) => {
  let result!: any;
  if (id == null || !id.isInstanceOf(__var("System::String", 0)) || !__var("gtts:ui_state::validId", 1)(id)) {
    return __var("gtts:events::failure", 2)("invalid_id", "id must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  result = __var("gtts:tiles::clear", 3)(__var("gtts:events::owner", 4)(), id);
  if (result.ok) {
    trace(__str("picture clear ", id));
  }
  return result;
});
__pushStmt(null);
__rawFunctionDefine("registerMenuTile", (spec: any) => {
  let result!: any;
  let owner!: any;
  let subtitle!: any;
  let picture!: any;
  if (!__var("gtts:ui::texts", 0)(spec, ["id", "title"] as any)) {
    return __var("gtts:events::failure", 1)("invalid_tile", "id and title must be texts");
  }
  subtitle = spec["subtitle"];
  if (subtitle == null) {
    subtitle = "";
  }
  picture = spec["picture"];
  if (picture == null) {
    picture = "@default";
  }
  if (!subtitle.isInstanceOf(__var("System::String", 2)) || !picture.isInstanceOf(__var("System::String", 2))) {
    return __var("gtts:events::failure", 1)("invalid_tile", "subtitle and picture must be texts");
  }
  owner = __var("gtts:events::owner", 3)();
  result = __var("gtts:ui_state::addTile", 4)(owner, spec["id"], spec["title"], subtitle, picture, known(owner, picture));
  if (result.ok) {
    trace(__str("tile register ", spec["id"]));
  }
  return result;
});
__pushStmt(null);
__rawFunctionDefine("removeMenuTile", (id: any) => {
  let result!: any;
  if (id == null || !id.isInstanceOf(__var("System::String", 0))) {
    return __var("gtts:events::failure", 1)("invalid_id", "id must be a text");
  }
  result = __var("gtts:ui_state::removeTile", 2)(__var("gtts:events::owner", 3)(), id);
  if (result.ok) {
    trace(__str("tile remove ", id));
  }
  return result;
});
__rawFunctionDefine("menuTiles", () => {
  return __var("gtts:ui_state::ownTiles", 0)(__var("gtts:events::owner", 1)());
});
// Pages, questions and texts are in gtts:pages.
__pushStmt(null);
__rawFunctionDefine("openPage", (page: any) => {
  return __var("gtts:pages::openPage", 0)(page);
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("updatePage", (id: any, changes: any) => {
  return __var("gtts:pages::updatePage", 0)(id, changes);
});
__pushStmt(null);
__rawFunctionDefine("closePage", (id: any) => {
  return __var("gtts:pages::closePage", 0)(id);
});
__pushStmt(null);
__rawFunctionDefine("ask", (question: any) => {
  return __var("gtts:pages::ask", 0)(question);
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("text", (key: any, values: any) => {
  return __var("gtts:pages::text", 0)(key, values);
});
__rawFunctionDefine("language", () => {
  return __var("gtts:pages::language", 0)();
});
__state(0);
__state(0);
