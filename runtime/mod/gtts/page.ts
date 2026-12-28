// The script of the port's own menu project, projects/gt5m/gtmod (tools/gtts/page_layout.mjs): the page and the question
// a mod opens. What its pieces are told goes on to gtts:pages, which this file knows by the full path only. Exact form:
// one nil for each parameter but `self`, and a slot of its own for each name in a function.
__exactLayout();
export {};
__module(["GtmodProject"]);
__module(["PageRoot"]);
__pushStmt(null);
__rawMethodDefine("onInitialize", (context: any) => {
  __var("main::gtts:pages::begin", 0)(__varSyms(["PageRoot", "PageRoot"], 1), context);
  return;
});
__pushStmt(null);
__rawMethodDefine("onCancel", (context: any) => {
  __var("main::gtts:pages::back", 0)();
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onKeyPress", (context: any, event: any) => {
  if (__var("main::gtts:pages::key", 0)(event.keysym)) {
    return 2 as int;
  }
  return 0 as int;
});
__module(["Back"]);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::back", 0)();
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(-1 as int, true);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Row", "hidden::Row"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::press", 0)(self.place);
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusLeave", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, false);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Cells", "hidden::Cells"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::press", 0)(self.place);
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusLeave", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, false);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Car", "hidden::Car"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::press", 0)(self.place);
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Segment", "hidden::Segment"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::press", 0)(self.place);
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Icon", "hidden::Icon"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::press", 0)(self.place);
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Place", "hidden::Place"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::press", 0)(self.place);
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Flyer", "hidden::Flyer"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::press", 0)(self.place);
  return 2 as int;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Choice", "hidden::Choice"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusLeave", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, false);
  return;
});
__pushStmt(null);
__rawMethodDefine("onValueChanged", (self: any, context: any) => {
  __var("main::gtts:pages::picked", 0)(self);
  return;
});
__pushStmt(null);
__rawMethodDefine("onPopupOpen", (self: any, context: any) => {
  __var("main::gtts:pages::popup", 0)(self, true);
  return;
});
__pushStmt(null);
__rawMethodDefine("onPopupClosed", (self: any, context: any) => {
  __var("main::gtts:pages::popup", 0)(self, false);
  return;
});
__leave(3, 1);
__state(0);
__module(["hidden", "Slider", "hidden::Slider"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusEnter", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, true);
  return;
});
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onFocusLeave", (self: any, context: any, event: any) => {
  __var("main::gtts:pages::chosen", 0)(self.place, false);
  return;
});
__pushStmt(null);
__rawMethodDefine("onValueChanged", (self: any, context: any) => {
  __var("main::gtts:pages::slid", 0)(self);
  return;
});
__pushStmt(null);
__rawMethodDefine("onPopupOpen", (self: any, context: any) => {
  __var("main::gtts:pages::popup", 0)(self, true);
  return;
});
__pushStmt(null);
__rawMethodDefine("onPopupClosed", (self: any, context: any) => {
  __var("main::gtts:pages::popup", 0)(self, false);
  return;
});
__leave(3, 1);
__state(0);
__leave(2, 1);
__state(0);
__module(["AskRoot"]);
__pushStmt(null);
__rawMethodDefine("onInitialize", (context: any) => {
  __var("main::gtts:pages::beginQuestion", 0)(__varSyms(["AskRoot", "AskRoot"], 1), context);
  return;
});
__pushStmt(null);
__rawMethodDefine("onCancel", (context: any) => {
  __var("main::gtts:pages::reply", 0)(-1 as int);
  return 2 as int;
});
__module(["hidden", "Button", "hidden::Button"]);
__defineAttribute("place", null);
__pushStmt(null);
__pushStmt(null);
__rawMethodDefine("onActivate", (self: any, context: any) => {
  __var("main::gtts:pages::reply", 0)(self.place);
  return 2 as int;
});
__leave(3, 1);
__state(0);
__leave(2, 1);
__state(0);
__state(0);
__state(0);
