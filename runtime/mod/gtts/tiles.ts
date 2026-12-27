// The pictures of mods on the game's menus, and the pages of the main menu that hold their tiles.
//
// The game's main menu is one page of eight tiles. A further page is those same eight widgets with other
// pictures, names and press handlers, so size, focus, cursor, sounds and the flight between two pages are
// the game's own. While nobody registered a tile, nothing on the menu is touched.
//
// Written in the compiler's exact form because it drives the game's widgets. A raw define takes one nil
// per parameter as its default. In a function, each name reached with __var has a slot of its own;
// outside of one all plain names share a slot, so everything here happens in functions.
__exactLayout();
let context!: any;
let root!: any;
let sheet!: any;
let turning!: any;
let shownVersion!: any;
let game!: any;
let arrows!: any;
let drawn!: any;
let packed!: any;
let onPageIn!: any;
let onPageOut!: any;
let start!: any;
let pageIn!: any;
let pageOut!: any;
let install!: any;
let attach!: any;
let detach!: any;
let sheets!: any;
let tileOf!: any;
let dress!: any;
let setPicture!: any;
let arrow!: any;
let showArrows!: any;
let refresh!: any;
let key!: any;
let turn!: any;
let turned!: any;
let press!: any;
let tooltip!: any;
let activate!: any;
let light!: any;
let findDrawn!: any;
let draw!: any;
let clear!: any;
let clearSheet!: any;
export {};
__module(["gtts:tiles"]);
// The menu page that is open and its context, and the page itself when it is the main menu.
__static("context");
__static("root");
// 0 is the game's own page, 1 the first one of the mods. `turning` while the tiles fly out.
__static("sheet");
__static("turning");
__static("shownVersion");
// What the eight widgets hold on the game's page: [name, icon, height of the icon, board, lit board,
// check function].
__static("game");
// [the arrow to the page before, the one to the next], nil until there are tiles.
__static("arrows");
// The pictures on the open page: [mod, id, widget, sheet, the page].
__static("drawn");
// A page that lays out what is on it, while it is not to do so with a picture of ours.
__static("packed");
// The game's own functions that ours call.
__static("onPageIn");
__static("onPageOut");

// Runs once, before the mods.
__rawFunctionDefine("start", () => {
  let i!: int;
  let first!: any;
  let digit!: any;
  context = null;
  root = null;
  sheet = 0 as int;
  turning = false;
  shownVersion = 0 as int;
  arrows = null;
  drawn = [];
  packed = null;
  first = __var("gtts:mods::firstSlots", 0)();
  i = 0 as int;
  while (i < first.size) {
    digit = first.substr(i, 1 as int);
    __var("gtts:events::share", 1)(i, digit.toInt());
    i = i + (1 as int);
  }
  onPageIn = __var("main::SequenceUtil::on_page_in_start_", 2);
  onPageOut = __var("main::SequenceUtil::on_page_out_end_", 3);
  __storeVarPop("main::SequenceUtil::on_page_in_start_", 2, pageIn);
  __storeVarPop("main::SequenceUtil::on_page_out_end_", 3, pageOut);
  return;
});

// The game calls these two around every change of a page, whatever way it is opened.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("pageIn", (menu: any, transition: any) => {
  let page!: any;
  context = menu;
  page = menu.getCurrentPage();
  if (page != null && page.name == "GTTopRoot") {
    root = page;
    sheet = 0 as int;
    turning = false;
    refresh();
  }
  return onPageIn(menu, transition);
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("pageOut", (menu: any, transition: any) => {
  let result!: any;
  result = onPageOut(menu, transition);
  clearSheet(-1 as int);
  if (packed != null) {
    packed.pack_children = true;
    packed = null;
  }
  if (root != null) {
    detach();
    root = null;
  }
  return result;
});

// Gives the main menu our handlers beside the game's. The script of the menu is loaded anew after a race
// or the options, and only then again without them.
__rawFunctionDefine("install", () => {
  if (root.defined("gtts_key")) {
    return;
  }
  __module(["__projects__", "ArcadeProject", "GTTopRoot", "__projects__::ArcadeProject::GTTopRoot"]);
  __static("gtts_key");
  __storeVarSymsPop(["gtts_key", "gtts_key"], 40, root.onKeyPress);
  // The names of the prelude are seen from the game's projects by their full path only.
  __pushStmt(null);
  __pushStmt(null);
  __rawMethodDefine("onKeyPress", (menu: any, event: any) => {
    if (__var("main::gtts:tiles::key", 0)(event)) {
      return 2 as int;
    }
    return __varSyms(["gtts_key", "gtts_key"], 1)(menu, event);
  });
  // Of the arrows: every other widget of the menu answers these itself.
  __pushStmt(null);
  __rawMethodDefine("onActivate", (menu: any) => {
    return __var("main::gtts:tiles::activate", 0)();
  });
  __pushStmt(null);
  __pushStmt(null);
  __rawMethodDefine("onFocusEnter", (menu: any, event: any) => {
    return __var("main::gtts:tiles::light", 0)(event.widget, true);
  });
  __pushStmt(null);
  __pushStmt(null);
  __rawMethodDefine("onFocusLeave", (menu: any, event: any) => {
    return __var("main::gtts:tiles::light", 0)(event.widget, false);
  });
  __module(["IconBox"]);
  __static("gtts_tip");
  __storeVarSymsPop(["gtts_tip", "gtts_tip"], 41, root.IconBox.set_balloon_tip);
  __pushStmt(null);
  __pushStmt(null);
  __rawMethodDefine("set_balloon_tip", (menu: any, tile: any) => {
    if (!__var("main::gtts:tiles::tooltip", 0)(menu, tile)) {
      __varSyms(["gtts_tip", "gtts_tip"], 1)(menu, tile);
    }
    return;
  });
  __leave(2, 1);
  __state(0);
  __leave(1, 1);
  __state(0);
  return;
});

// The first tiles are there: notes what the game's page holds and adds the arrows.
__rawFunctionDefine("attach", () => {
  let tile!: any;
  let body!: any;
  install();
  game = [];
  tile = root.IconBox.first;
  while (tile != null) {
    body = tile.Icon.Body;
    game.push([tile.name, body.icon.image_path, body.icon.h, body.board.image_path, body.board_i.image_path, tile.on_active_check_func]);
    tile = tile.next_widget;
  }
  arrows = [arrow("gtts_prev", 8.0 as float), arrow("gtts_next", 444.0 as float)];
  return;
});
// The menu closes: it opens again as the game left it.
__rawFunctionDefine("detach", () => {
  if (arrows == null) {
    return;
  }
  sheet = 0 as int;
  turning = false;
  dress();
  root.removeChild(context, arrows[0 as int]);
  root.removeChild(context, arrows[1 as int]);
  arrows = null;
  return;
});

// How many pages the tiles need, and the tile in place `i` of the page shown, nil where there is none.
__rawFunctionDefine("sheets", () => {
  return ((__var("gtts:ui_state::count", 0)() as number) + (7 as int)) / (8 as int);
});
__pushStmt(null);
__rawFunctionDefine("tileOf", (i: any) => {
  let at!: any;
  at = (sheet - (1 as int)) * (8 as int) + i;
  if (sheet == (0 as int) || at >= __var("gtts:ui_state::count", 0)()) {
    return null;
  }
  return __var("gtts:ui_state::at", 1)(at);
});

__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("setPicture", (face: any, path: any) => {
  if (face.image_path != path) {
    // A picture of the game is in the page's own file, a mod's in one of its own.
    face.from_disk = path.beginsWith("piece_gt5m/gtmod/");
    face.cache = face.from_disk;
    face.image_path = path;
    face.doInitialize(context);
  }
  return;
});
// Gives the eight widgets what the page `sheet` shows.
__rawFunctionDefine("dress", () => {
  let widget!: any;
  let body!: any;
  let own!: any;
  let tile!: any;
  let i!: int;
  widget = root.IconBox.first;
  i = 0 as int;
  while (widget != null) {
    body = widget.Icon.Body;
    own = game[i];
    tile = tileOf(i);
    if (sheet == (0 as int)) {
      widget.name = own[0 as int];
      setPicture(body.icon, own[1 as int]);
      body.icon.h = own[2 as int];
      setPicture(body.board, own[3 as int]);
      setPicture(body.board_i, own[4 as int]);
      widget.on_active_check_func = own[5 as int];
    } else {
      // Without the game's name, the news ticker does not let the tile jump for the game's tile.
      widget.name = __str("gtts_tile", i);
      setPicture(body.board, "image/gt5m/panel/boad.png");
      setPicture(body.board_i, "image/gt5m/panel/boad_i.png");
      widget.on_active_check_func = press;
      if (tile != null) {
        body.icon.h = 68.0 as float;
        setPicture(body.icon, __var("gtts:ui::pictureFile", 0)(tile.owner, tile.tile.picture, 80 as int, 68 as int));
      }
    }
    // The widget itself stays: the game's flight ends with the end of the longest one's.
    body.visible = sheet == (0 as int) || tile != null;
    widget.Icon.Shadow.visible = body.visible;
    widget.can_focus = body.visible;
    widget = widget.next_widget;
    i = i + (1 as int);
  }
  return;
});

// An arrow beside the tiles, for the mouse and the pad alike.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("arrow", (name: any, x: any) => {
  let face!: any;
  face = __var("main::menu::MImageFace", 0)();
  face.name = name;
  face.x = x;
  face.y = 114.0 as float;
  face.w = 28.0 as float;
  face.h = 40.0 as float;
  face.can_focus = true;
  // A face finds its picture through the page it is on.
  root.appendChild(context, face);
  setPicture(face, __str("piece_gt5m/gtmod/", name, "_c.img"));
  return face;
});
__rawFunctionDefine("showArrows", () => {
  arrows[0 as int].visible = sheet > (0 as int);
  arrows[0 as int].can_focus = arrows[0 as int].visible;
  arrows[1 as int].visible = sheet < sheets();
  arrows[1 as int].can_focus = arrows[1 as int].visible;
  return;
});

// Shows the list of tiles as it is now, after anything that may have changed it.
__rawFunctionDefine("refresh", () => {
  let count!: any;
  if (root == null || turning) {
    return;
  }
  count = __var("gtts:ui_state::count", 0)();
  if (arrows == null) {
    if (count == (0 as int)) {
      return;
    }
    attach();
  } else {
    if (shownVersion == __var("gtts:ui_state::version", 1)()) {
      return;
    }
  }
  shownVersion = __var("gtts:ui_state::version", 1)();
  if (sheet > sheets()) {
    sheet = sheets();
  }
  dress();
  showArrows();
  if (sheet > (0 as int) && !root.getFocusWidget().can_focus) {
    root.IconBox.current_focus = 0 as int;
    root.setFocus(root.IconBox.first);
  }
  return;
});

// L and R. True when the key was ours.
__pushStmt(null);
__rawFunctionDefine("key", (event: any) => {
  if (arrows == null) {
    return false;
  }
  if (event.keysym == (65500 as int)) {
    return turn(1 as int);
  }
  if (event.keysym == (65495 as int)) {
    return turn(-1 as int);
  }
  return false;
});
// The tiles fly out and turned() brings those of the next page. Nothing answers in between, as while the
// game opens its page.
__pushStmt(null);
__rawFunctionDefine("turn", (step: any) => {
  let box!: any;
  box = root.IconBox;
  if (turning || (context.event_mask & (1 as int)) == (0 as int) || sheet + step < (0 as int) || sheet + step > sheets()) {
    return false;
  }
  turning = true;
  clearSheet(sheet);
  sheet = sheet + step;
  __var("main::sound", 0).play("cursor");
  root.BalloonTip.reset_value();
  (context.event_mask as number) &= (~(1 as int));
  box.start_close_animation(context);
  __attr(box.first, "Icon::Effect").on_effect_end = turned;
  __var("gtts:ui::trace", 1)(__str("tiles page ", sheet));
  return true;
});
__pushStmt(null);
__rawFunctionDefine("turned", (menu: any) => {
  let box!: any;
  let i!: int;
  if (root == null) {
    return;
  }
  box = root.IconBox;
  __attr(box.first, "Icon::Effect").on_effect_end = null as any;
  turning = false;
  if (sheet > sheets()) {
    sheet = sheets();
  }
  shownVersion = __var("gtts:ui_state::version", 0)();
  dress();
  showArrows();
  i = 0 as int;
  while (i < drawn.size) {
    drawn[i][2 as int].visible = drawn[i][3 as int] == sheet;
    i = i + (1 as int);
  }
  box.current_focus = 0 as int;
  root.setFocus(box.first);
  box.start_open_animation(context);
  return;
});

// The game asks before it closes the menu for a tile: ours never does.
__pushStmt(null);
__rawFunctionDefine("press", (menu: any) => {
  let tile!: any;
  tile = tileOf(root.IconBox.get_focus_widget().index);
  if (tile != null) {
    __var("main::sound", 0).play("ok");
    __var("gtts:ui::trace", 1)(__str("event tile_press ", tile.tile.id));
    __var("gtts:events::press", 2)(tile.owner, tile.tile.id, root);
    __var("gtts:ui::stopped", 3)(root, __var("main::pdistd::MLocale::getLanguage", 4)());
    refresh();
  }
  return false;
});
// True when the tooltip was ours to show.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("tooltip", (menu: any, widget: any) => {
  let tile!: any;
  let text!: any;
  if (sheet == (0 as int)) {
    return false;
  }
  tile = tileOf(widget.index);
  if (tile != null) {
    text = tile.tile.title;
    if (tile.tile.subtitle != "") {
      text = __str(text, ": ", tile.tile.subtitle);
    }
    root.BalloonTip.set_value(menu, widget.Icon, text, 18.5 as float);
  }
  return true;
});

// The arrows' answers: 2 for done, 0 for not ours.
__rawFunctionDefine("activate", () => {
  let name!: any;
  if (arrows == null) {
    return 0 as int;
  }
  name = root.getFocusWidget().name;
  if (name == "gtts_next") {
    turn(1 as int);
    return 2 as int;
  }
  if (name == "gtts_prev") {
    turn(-1 as int);
    return 2 as int;
  }
  return 0 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("light", (widget: any, on: any) => {
  if (arrows == null || (widget.name != "gtts_next" && widget.name != "gtts_prev")) {
    return 0 as int;
  }
  if (on) {
    root.BalloonTip.reset_value();
    setPicture(widget, __str("piece_gt5m/gtmod/", widget.name, "_lit_c.img"));
  } else {
    setPicture(widget, __str("piece_gt5m/gtmod/", widget.name, "_c.img"));
  }
  return 2 as int;
});

// Pictures of mods on the open page.
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("findDrawn", (owner: any, id: any) => {
  let i!: int;
  i = 0 as int;
  while (i < drawn.size) {
    if (drawn[i][0 as int] == owner && drawn[i][1 as int] == id) {
      return i;
    }
    i = i + (1 as int);
  }
  return -1 as int;
});
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("draw", (owner: any, id: any, path: any, x: any, y: any, width: any, height: any) => {
  let page!: any;
  let face!: any;
  let at!: any;
  let count!: any;
  let large!: any;
  let other!: any;
  let i!: int;
  page = __var("gtts:events::current", 0)();
  if (page == null || __var("gtts:events::racing", 1)()) {
    return __var("gtts:events::failure", 2)("not_in_menu", "pictures can be drawn while a menu_open or tile_press handler runs, outside of races");
  }
  at = findDrawn(owner, id);
  // A large one takes half a megabyte of the few the game has left.
  count = 0 as int;
  large = 0 as int;
  i = 0 as int;
  while (i < drawn.size) {
    if (i != at && drawn[i][0 as int] == owner) {
      other = drawn[i][2 as int];
      count = count + (1 as int);
      if (other.w > (240 as int) || other.h > (136 as int)) {
        large = large + (1 as int);
      }
    }
    i = i + (1 as int);
  }
  if (count >= (8 as int) || large >= (1 as int) && (width > (240 as int) || height > (136 as int))) {
    return __var("gtts:events::failure", 2)("picture_limit", "at most 8 pictures per mod on a page, one of them larger than 240x136");
  }
  if (at < (0 as int)) {
    face = __var("main::menu::MImageFace", 3)();
    face.name = __str("gtts_picture", owner, "_", id);
    if (page.pack_children) {
      packed = page;
      page.pack_children = false;
    }
    page.appendChild(context, face);
    drawn.push([owner, id, face, sheet, page]);
  } else {
    face = drawn[at][2 as int];
    drawn[at][3 as int] = sheet;
  }
  face.x = x.toFloat();
  face.y = y.toFloat();
  face.w = width.toFloat();
  face.h = height.toFloat();
  face.visible = true;
  setPicture(face, path);
  return __var("gtts:events::success", 4)(null as any);
});
__pushStmt(null);
__pushStmt(null);
__rawFunctionDefine("clear", (owner: any, id: any) => {
  let at!: any;
  let left!: any;
  let i!: int;
  at = findDrawn(owner, id);
  if (at < (0 as int)) {
    return __var("gtts:events::failure", 0)("unknown_drawing", __str("no picture is drawn as ", id));
  }
  left = [];
  i = 0 as int;
  while (i < drawn.size) {
    if (i == at) {
      drawn[i][4 as int].removeChild(context, drawn[i][2 as int]);
    } else {
      left.push(drawn[i]);
    }
    i = i + (1 as int);
  }
  drawn = left;
  return __var("gtts:events::success", 1)(null as any);
});
// The page `closed` of the main menu is left, -1 for the whole menu. What was drawn on the game's own
// page of tiles is there again when the player comes back to it.
__pushStmt(null);
__rawFunctionDefine("clearSheet", (closed: any) => {
  let left!: any;
  let i!: int;
  left = [];
  i = 0 as int;
  while (i < drawn.size) {
    if (closed == (0 as int)) {
      drawn[i][2 as int].visible = false;
      left.push(drawn[i]);
    } else {
      if (drawn[i][3 as int] == closed || closed < (0 as int)) {
        drawn[i][4 as int].removeChild(context, drawn[i][2 as int]);
      } else {
        left.push(drawn[i]);
      }
    }
    i = i + (1 as int);
  }
  drawn = left;
  return;
});
__state(0);
__state(0);
