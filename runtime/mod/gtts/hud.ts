// gtts:hud (built with `--module gtts:hud`): what mods show over the race. Each set of shapes is a group of the game's
// own widgets on the race's display, so it is as sharp as the game's own, lies above the meters and below the pause
// menu, and is there in replays too. What is shown and what differs is worked out in api/host_hud.cpp.

type Any = any;

class Group {
  set: int = 0;
  mod: int = -1;
  box: Any = null;
  faces: Any[] = [];
}

// The race's display while it is open, and its context.
let page: Any = null;
let context: Any = null;
let groups: Group[] = [];
// What mods changed on the game's display: for each part whether it shows, and its place or nil; `was` is what the
// widgets have. Only while `changed` are they looked after.
let changed: boolean = false;
let parts: Any = null;
let was: Any = null;
// The message that stands and for how long yet.
let note: Any = null;
let noteMs: float = 0.0;

function host(name: string, args: Any): Any {
  return (__var("gtts:events::host") as Any)(name, args);
}

function answer(told: Any): Any {
  return (__var("gtts:events::answer") as Any)(told);
}

function noRace(): Any {
  return (__var("gtts:events::failure") as Any)("unavailable", "only while a race or its replay is shown");
}

function face(kind: int): Any {
  if (kind == 0) {
    const text: Any = (__var("main::menu::MTextFace") as Any)();
    text.font = "default";
    text.shadow_value = 1.0;
    return text;
  }
  if (kind == 1) {
    return (__var("main::menu::MColorFace") as Any)();
  }
  return (__var("main::menu::MImageFace") as Any)();
}

// Gives the widget `f` what tell() of api/host_hud.cpp says from `at` on; answers where the next shape begins.
function dress(f: Any, c: Any, at: int, mod: int): int {
  const kind: int = c[at + 1];
  const what: int = c[at + 2];
  let i: int = at + 3;
  let width: float = 0.0;
  let height: float = 0.0;
  if ((what & 1) != 0) {
    f.x = c[i];
    i = i + 1;
  }
  if ((what & 2) != 0) {
    f.y = c[i];
    i = i + 1;
  }
  if ((what & 4) != 0) {
    if (kind == 0) {
      const scale: float = c[i];
      f.scale_x = scale;
      f.scale_y = scale;
      f.w = 480.0;
      f.h = 16.0 * scale;
      f.align = c[i + 1];
    } else {
      width = c[i];
      height = c[i + 1];
      f.w = width;
      f.h = height;
    }
    i = i + 2;
  }
  if ((what & 8) != 0) {
    if (kind == 0) {
      f.text = c[i];
    } else if (kind == 2) {
      const file: string = (__var("gtts:ui::pictureFile") as Any)(mod, c[i], width, height);
      if (f.image_path != file) {
        f.from_disk = true;
        f.cache = true;
        f.image_path = file;
        f.doInitialize(context);
      }
    }
    i = i + 1;
  }
  if ((what & 16) != 0) {
    if (kind == 2) {
      f.opacity = c[i + 3];
    } else {
      const colour: Any = (__var("main::menu::MColorObject") as Any)(c[i], c[i + 1], c[i + 2], c[i + 3]);
      if (kind == 0) {
        f.text_color = colour;
      } else {
        f.setColor(colour);
      }
    }
    i = i + 4;
  }
  return i;
}

function draw(told: Any, mod: int): void {
  const set: int = told["set"];
  let g: Group | nil = null;
  let i: int = 0;
  while (i < groups.length) {
    if (groups[i].set == set) {
      g = groups[i];
    }
    i = i + 1;
  }
  if (g == null) {
    g = new Group();
    g.set = set;
    g.mod = mod;
    g.box = (__var("main::menu::MComposite") as Any)();
    g.box.w = 480.0;
    g.box.h = 272.0;
    page.appendChild(context, g.box);
    groups.push(g);
  }
  const from: int = told["from"];
  while (g.faces.length > from) {
    g.box.removeChild(context, g.faces.pop());
  }
  const faces: Any = g.faces;
  const x: Any = told["x"];
  const y: Any = told["y"];
  const text: Any = told["text"];
  const xs: int = x.size;
  const ys: int = y.size;
  const texts: int = text.size;
  i = 0;
  while (i < xs) {
    faces[x[i]].x = x[i + 1];
    i = i + 2;
  }
  i = 0;
  while (i < ys) {
    faces[y[i]].y = y[i + 1];
    i = i + 2;
  }
  i = 0;
  while (i < texts) {
    faces[text[i]].text = text[i + 1];
    i = i + 2;
  }
  const changes: Any = told["changes"];
  i = 0;
  while (i < changes.size) {
    const at: int = changes[i];
    if (at >= g.faces.length) {
      const f: Any = face(changes[i + 1]);
      g.box.appendChild(context, f);
      g.faces.push(f);
    }
    i = dress(g.faces[at], changes, i, mod);
  }
}

function drop(set: int): void {
  let kept: Group[] = [];
  let i: int = 0;
  while (i < groups.length) {
    if (groups[i].set == set) {
      page.removeChild(context, groups[i].box);
    } else {
      kept.push(groups[i]);
    }
    i = i + 1;
  }
  groups = kept;
}

// Gives the widget `w` of the part at `i` its place; its parent stands at `ox`, `oy`. The game's own code goes on
// setting `visible`, `x` and `y`, and slides some parts in and out.
function put(w: Any, i: int, ox: float, oy: float): void {
  if (!parts[i]) {
    w.opacity = 0.0;
  } else if (was != null && !was[i]) {
    w.opacity = 1.0;
  }
  if (parts[i + 1] != null) {
    w.translate_x = parts[i + 1] - ox;
  } else if (was != null && was[i + 1] != null) {
    w.translate_x = 0.0;
  }
  if (parts[i + 2] != null) {
    w.translate_y = parts[i + 2] - oy;
  } else if (was != null && was[i + 2] != null) {
    w.translate_y = 0.0;
  }
}

function arrange(): void {
  const footer: Any = page.Footer;
  put(page.CourseMap, 0, page.CourseMap.x, page.CourseMap.y);
  put(page.Position, 3, page.Position.x, page.Position.y);
  put(page.Lap, 6, page.Lap.x, page.Lap.y);
  // The list of the best and last lap; the running time and the final one move with it.
  put(page.MyRecord, 9, page.MyRecord.x, page.MyRecord.y);
  put(page.CurrentRecord, 9, page.MyRecord.x, page.MyRecord.y);
  put(page.ClearTime, 9, page.MyRecord.x, page.MyRecord.y);
  put(footer.SpeedMeter, 12, footer.x + footer.SpeedMeter.x, footer.y + footer.SpeedMeter.y);
  put(footer.Tachmeter, 15, footer.x + footer.Tachmeter.x, footer.y + footer.Tachmeter.y);
  put(footer.Boost, 15, footer.x + footer.Tachmeter.x, footer.y + footer.Tachmeter.y);
  put(page.Gear, 18, page.Gear.x, page.Gear.y);
  put(footer.Input, 21, footer.x + footer.Input.x, footer.y + footer.Input.y);
  was = parts;
}

function readParts(): void {
  const told: Any = host("hud.parts", []);
  parts = told["list"];
  if (page != null && (changed || told["any"])) {
    arrange();
  }
  changed = told["any"];
}

function clearNote(): void {
  if (note != null) {
    (__var("__projects__::RaceProject::RaceRoot") as Any).Info.removeChild(context, note);
    note = null;
  }
}

// The page `opened` of the race screen or a menu has opened.
export function opened(over: Any, opening: Any): void {
  if (opening.name != "OnboardMeterRoot") {
    return;
  }
  // A restarted race and the replay have the page of the run before, with its boxes in it.
  let i: int = 0;
  while (page != null && i < groups.length) {
    page.removeChild(context, groups[i].box);
    i = i + 1;
  }
  context = over;
  page = opening;
  groups = [];
  const sets: Any = host("hud.all", []);
  i = 0;
  while (i < sets.size) {
    draw(sets[i], sets[i]["mod"]);
    i = i + 1;
  }
  readParts();
}

// Each frame: what mods that were switched off had shown goes, the message runs out.
export function hudFrame(deltaMs: float): void {
  if (page == null) {
    return;
  }
  const gone: Any = host("hud.frame", []);
  if (gone != null) {
    let i: int = 0;
    while (i < gone["sets"].size) {
      drop(gone["sets"][i]);
      i = i + 1;
    }
    if (gone["message"]) {
      clearNote();
    }
    if (gone["parts"]) {
      readParts();
    }
  }
  if (changed) {
    arrange();
  }
  if (note != null) {
    noteMs = noteMs - deltaMs;
    if (noteMs <= 0.0) {
      clearNote();
    } else if (noteMs < 600.0) {
      note.opacity = noteMs / 600.0;
    }
  }
}

// The race screen has closed: its widgets are gone with it.
export function left(): void {
  page = null;
  context = null;
  groups = [];
  note = null;
  changed = false;
  parts = null;
  was = null;
  host("hud.frame", []);
}

export function show(id: Any, shapes: Any): Any {
  if (!(__var("gtts:events::racing") as Any)()) {
    return noRace();
  }
  const told: Any = host("hud.show", [id, shapes]);
  const result: Any = answer(told);
  if (result.ok) {
    if (page != null) {
      draw(told["value"], (__var("gtts:events::owner") as Any)());
    }
    result.value = null;
  }
  return result;
}

export function hide(id: Any): Any {
  const result: Any = answer(host("hud.hide", [id]));
  if (result.ok) {
    if (page != null) {
      drop(result.value);
    }
    result.value = null;
  }
  return result;
}

export function setPart(part: Any, change: Any): Any {
  if (!(__var("gtts:events::racing") as Any)()) {
    return noRace();
  }
  const result: Any = answer(host("hud.part", [part, change]));
  if (result.ok) {
    readParts();
  }
  return result;
}

export function resetParts(): Any {
  const result: Any = answer(host("hud.reset", []));
  readParts();
  return result;
}

// A line in the place and the look of the game's own words during a race.
export function message(text: Any, seconds: Any): Any {
  if (page == null) {
    return noRace();
  }
  const result: Any = answer(host("hud.message", [text, seconds]));
  if (!result.ok) {
    return result;
  }
  const info: Any = (__var("__projects__::RaceProject::RaceRoot") as Any).Info;
  clearNote();
  note = info.NextlapInvalid.doCopy();
  note.name = "gtts_message";
  // Above the game's own line, should that be shown at the same time.
  note.y = info.NextlapInvalid.y - 18.0;
  note.TextFace.text = text;
  note.TextFace.w = 440.0;
  note.TextFace.text_color = (__var("main::menu::MColorObject") as Any)(1.0, 1.0, 1.0, 1.0);
  note.opacity = 1.0;
  note.visible = true;
  info.appendChild(context, note);
  noteMs = result.value * 1000.0;
  result.value = null;
  return result;
}
