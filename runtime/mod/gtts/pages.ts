// The pages of mods on the screen (gtts:ui openPage, updatePage, closePage, ask; built with `--module gtts:pages`).
// C++ keeps what is on them (runtime/mod/page_model.hpp) and answers which lines are in view; this puts them into
// copies of the pieces of our menu project (tools/gtts/page_layout.mjs) and tells the mods what the player does.
// A mod's call only changes the model: the page is opened, drawn and closed at the next frame, outside of it.

type Any = any;

class Shown {
  line: int = 0;
  revision: int = 0;
  kind: string = "";
  widget: Any = null;
  // The choice or the slider in the line.
  field: Any = null;
  used: boolean = false;
  dull: boolean = false;
  // The value a slider stands at while its popup is open.
  value: int = 0;
}

// What a mod's page calls, by the page's id: {mod, page: its three functions, items: {id: {onPress, onChange}}}.
let handlers: Any = {};
let project: Any = null;
// The page and its menu while it is on the screen.
let root: Any = null;
let menu: Any = null;
let opening: boolean = false;
let stale: boolean = false;
let ticking: boolean = false;
let shownId: string = "";
// The background last drawn: an update of a page may give its map another picture.
let shownBehind: string = "";
let live: Shown[] = [];
let spare: Shown[] = [];
let focused: int = -2;
let open: Shown | null = null;
let filling: boolean = false;
let writing: int = -1;
// While the game goes elsewhere no page may open: its mod's onClose would hold the game for ever.
let leaving: boolean = false;
// The question on the screen: {mod, onAnswer, title, text, lines, buttons}.
let question: Any = null;
let questionRoot: Any = null;
// What was put on it: [parent, piece]. The project keeps its pages, so all goes with the question.
let questionParts: Any[][] = [];

// The car of the page on the game's own car stage, as in its dealership. Such a stage takes commands only once it has been
// drawn, and turns the car only once that is loaded: `podiumStep` says how far it is, 0 new, 1 loading, 2 turning.
let podium: Any = null;
let podiumStep: int = 0;
let podiumAge: float = 0.0;
// What stands there or is to: the page's `stage`, as page_model.cpp made it.
let podiumCar: Any = null;
let podiumLight: Any = null;

let ink: int[] = [180, 210, 225, 255];
let grey: int[] = [96, 96, 96, 255];
let black: int[] = [0, 0, 0, 255];

function host(name: string, args: Any): Any {
  return __var("gtts:events::host")(name, args);
}

function sound(name: string): void {
  __var("main::sound").play(name);
}

// The game's colours are objects of their own; a changed copy of the face's goes back to it.
function tinted(from: Any, c: Any): Any {
  from.r = c[0] / 255.0;
  from.g = c[1] / 255.0;
  from.b = c[2] / 255.0;
  from.a = c[3] / 255.0;
  return from;
}

function colour(face: Any, c: Any): void {
  face.color = tinted(face.color, c);
}

function loadProject(): Any {
  if (project == null) {
    project = __var("main::manager").loadProject("/projects/gt5m/gtmod/gtmod");
  }
  return project;
}

function unloadProject(): void {
  if (project != null && root == null && questionRoot == null) {
    __var("main::manager").unloadProject(project);
    project = null;
  }
}

// ---- drawing

// A colour the car does not have is never asked for: its first is shown. So is it for a name that is no car, such as
// "", about which the game is not asked.
function shownColour(carId: string, colour: int): int {
  const found: Any = __var("gtts:cars::find")(carId);
  return found.ok && colour < __var("main::gtengine::MSpecDB::getCarVariation")(found.value) ? colour : 0;
}

// The game's own small picture of the car in that colour.
function carPicture(carId: string, colour: int): string {
  const n: int = shownColour(carId, colour);
  return "car/thumbnail/" + carId + (n < 10 ? ".0" : ".") + n;
}

function writingHelp(refused: boolean): string {
  const language: string = (__var("main::pdistd::MLocale::getLanguage")() as Any);
  if (language == "FR") {
    return refused ? "Le jeu n'a pas cette lettre." : "Écrivez au clavier. Entrée : garder. Échap : annuler.";
  }
  if (language == "ES") {
    return refused ? "El juego no tiene esa letra." : "Escribe con el teclado. Intro: guardar. Esc: cancelar.";
  }
  if (language == "DE") {
    return refused ? "Das Spiel hat diesen Buchstaben nicht." : "Mit der Tastatur tippen. Eingabe: behalten. Esc: abbrechen.";
  }
  if (language == "IT") {
    return refused ? "Il gioco non ha questa lettera." : "Scrivi con la tastiera. Invio: tieni. Esc: annulla.";
  }
  if (language == "NL") {
    return refused ? "Het spel heeft deze letter niet." : "Typ op het toetsenbord. Enter: bewaren. Esc: annuleren.";
  }
  if (language == "PT") {
    return refused ? "O jogo não tem esta letra." : "Escreva no teclado. Enter: guardar. Esc: cancelar.";
  }
  if (language == "RU") {
    return refused ? "В игре нет этой буквы." : "Наберите на клавиатуре. Enter: сохранить. Esc: отменить.";
  }
  return refused ? "The game does not have this letter." : "Type on the keyboard. Enter keeps it, Esc does not.";
}

function setText(face: Any, text: string): void {
  if (face.text != text) {
    face.text = text;
    face.resetScale();
  }
}

function place(face: Any, x: float, y: float, w: float, h: float): void {
  face.x = x;
  face.y = y;
  face.w = w;
  face.h = h;
}

function show(image: Any, file: string): void {
  if (image.image_path != file) {
    image.cache = true;
    image.from_disk = true;
    image.block = false;
    image.image_path = file;
    image.doInitialize(menu);
  }
  image.visible = true;
}

function pictureFile(mod: int, name: string, width: int, height: int): string {
  return __var("gtts:ui::pictureFile")(mod, name, width, height) as Any;
}

function switchWord(on: boolean): string {
  const language: string = (__var("main::pdistd::MLocale::getLanguage")() as Any);
  if (language == "FR") {
    return on ? "Oui" : "Non";
  }
  if (language == "ES") {
    return on ? "Sí" : "No";
  }
  if (language == "DE") {
    return on ? "An" : "Aus";
  }
  if (language == "IT") {
    return on ? "Sì" : "No";
  }
  if (language == "NL") {
    return on ? "Aan" : "Uit";
  }
  if (language == "PT") {
    return on ? "Sim" : "Não";
  }
  if (language == "RU") {
    return on ? "Вкл" : "Выкл";
  }
  return on ? "On" : "Off";
}

function template(kind: string): string {
  if (kind == "button" || kind == "toggle" || kind == "input") {
    return "Row";
  }
  if (kind == "choice" || kind == "slider" || kind == "progress") {
    return "Holder";
  }
  if (kind == "row" || kind == "head") {
    return "Cells";
  }
  if (kind == "car") {
    return "Car";
  }
  if (kind == "seek") {
    return "Seek";
  }
  if (kind == "segment") {
    return "Segment";
  }
  if (kind == "icon") {
    return "Icon";
  }
  if (kind == "place") {
    return "Place";
  }
  if (kind == "flyer") {
    return "Flyer";
  }
  return "Canvas";
}

function copyOf(name: string, parent: Any): Any {
  const piece: Any = root.hidden[name].doCopy();
  parent.appendChild(menu, piece);
  return piece;
}

// What fills the screen lies under the page's own frame; all else is a line of the list.
function holderOf(kind: string): Any {
  if (kind == "sheet" || kind == "cover") {
    return kind == "sheet" ? root.Sheet : root.Cover;
  }
  return kind == "place" || kind == "flyer" ? root.Stage : root.List;
}

function make(kind: string): Shown {
  const s: Shown = new Shown();
  s.kind = kind;
  s.widget = copyOf(template(kind), holderOf(kind));
  if (kind == "choice") {
    s.field = copyOf("Choice", s.widget);
  }
  if (kind == "slider") {
    s.field = copyOf("Slider", s.widget);
  }
  return s;
}

// The text above the value where lines stand beside each other.
function placeTexts(s: Shown, l: Any): void {
  const w: Any = s.widget;
  const wide: float = l["w"];
  const tall: float = l["h"];
  const cell: boolean = tall > 30.0;
  const half: float = cell ? wide - 16.0 : wide * 0.5 - 16.0;
  let left: float = 12.0;
  if (cell) {
    left = 8.0;
  }
  if (s.kind == "button") {
    const picture: string = l["picture"];
    if (picture != "") {
      show(w.icon, pictureFile(l["mod"], picture, 34, 20));
      place(w.icon, 4.0, 2.0, 34.0, 20.0);
      left = 44.0;
    } else {
      w.icon.visible = false;
    }
  }
  place(w.label, left, cell ? 1.0 : 0.0, s.kind == "button" ? l["split"] - left : half + 12.0 - left, cell ? 18.0 : tall);
  if (s.field != null) {
    s.field.x = cell ? 6.0 : wide * 0.5;
    s.field.y = cell ? 19.0 : 3.0;
    const width: float = cell ? wide - 12.0 : wide * 0.5 - 4.0;
    s.field.w = width;
    if (s.kind == "choice") {
      s.field.label.w = width - 28.0;
    } else {
      s.field.bg.w = width - 18.0;
      s.field.label.w = width - 28.0;
      s.field.Composite.x = width - 18.0;
    }
  }
}

function fillChoice(s: Shown, l: Any): void {
  const f: Any = s.field;
  const box: Any = f.popup.vbox;
  const options: Any = l["options"];
  box.clearWindow(menu);
  let i: int = 0;
  while (i < options.size) {
    const o: Any = root.hidden.Item.doCopy();
    o.name = "option" + i;
    o.label.text = options[i];
    o.labelf.text = options[i];
    if (i % 2 == 0) {
      o.bg1.visible = false;
    } else {
      o.bg0.visible = false;
    }
    box.appendChild(menu, o);
    i = i + 1;
  }
  f.copy_selected_item = false;
  f.applyAppend(menu);
  f.setIndex(menu, l["index"]);
  setText(f.label, options[l["index"]]);
}

function sliderText(s: Shown, index: int): string {
  return host("ui.slider", [s.line, index]);
}

function fillSlider(s: Shown, l: Any): void {
  const f: Any = s.field;
  const base: Any = f["popup"]["base"];
  f.min = 0;
  f.max = l["last"];
  f.step = 1;
  f.value = l["index"];
  s.value = l["index"];
  setText(base.min.label, l["least"]);
  setText(base.max.label, l["most"]);
  setText(f.label, sliderText(s, l["index"]) + l["unit"]);
}

// One face for each line: the game breaks no lines by itself.
function writeLines(box: Any, face: Any, lines: Any, x: float, y: float, w: float, align: int): void {
  let i: int = 0;
  while (i < lines.size) {
    const t: Any = face.doCopy();
    box.appendChild(menu, t);
    place(t, x, y + 18.0 * i.toFloat(), w, 18.0);
    t.align = align;
    t.text = lines[i];
    if (questionRoot != null) {
      questionParts.push([box, t]);
    }
    i = i + 1;
  }
}

function shape(s: Shown, l: Any): void {
  const w: Any = s.widget;
  if (s.kind == "label") {
    writeLines(w, root.hidden.Text, l["lines"], 4.0, 2.0, 432.0, 3);
    return;
  }
  if (s.kind == "heading") {
    const t: Any = copyOf("Text", w);
    place(t, 4.0, 3.0, 432.0, 18.0);
    t.text = l["text"];
    place(copyOf("Dots", w), 4.0, 20.0, 432.0, 4.0);
    return;
  }
  if (s.kind == "picture") {
    const p: Any = copyOf("Image", w);
    place(p, 0.0, 0.0, l["width"], l["height"]);
    show(p, pictureFile(l["mod"], l["picture"], l["width"], l["height"]));
    return;
  }
  const draw: Any = l["draw"];
  let i: int = 0;
  while (i < draw.size) {
    const d: Any = draw[i];
    const c: Any = d["colour"];
    if (d["shape"] == "text") {
      const t: Any = copyOf("Text", w);
      const size: float = d["size"];
      const at: int = d["align"];
      t.align = at;
      t.scale_x = size * d["narrow"];
      t.scale_y = size;
      const x: float = d["x"];
      place(t, at == 3 ? x : at == 4 ? x - 220.0 : x - 440.0, d["y"], 440.0, 18.0 * size);
      t.text = d["text"];
      colour(t, c);
    } else {
      const p: Any = copyOf(d["shape"] == "rect" ? "Rect" : "Image", w);
      place(p, d["x"], d["y"], d["w"], d["h"]);
      if (d["shape"] == "rect") {
        p.setColor(tinted(p.getColor(), c));
      } else {
        show(p, pictureFile(l["mod"], d["text"], (d["w"]).toInt(), (d["h"]).toInt()));
      }
      p.opacity = d["opacity"];
    }
    i = i + 1;
  }
}

function fillCells(s: Shown, l: Any): void {
  const w: Any = s.widget;
  const cells: Any = l["cells"];
  let i: int = 0;
  while (i < 8) {
    const c: Any = w["c" + i];
    c.visible = i < cells.size;
    if (i < cells.size) {
      const one: Any = cells[i];
      const x: float = one[1];
      const wide: float = one[2];
      place(c, x + 8.0, 0.0, wide - 16.0, l["h"]);
      c.align = one[3];
      setText(c, one[0]);
    }
    i = i + 1;
  }
  w.mark.visible = s.kind == "row" && l["marked"];
  w.bg.opacity = s.kind == "head" ? 0.4 : l["odd"] ? 0.6 : 0.9;
}

// The place's name stands at its foot, on the screen even where the place is at an edge; the orange is as wide as the name.
function fillPlace(s: Shown, l: Any): void {
  const w: Any = s.widget;
  const wide: float = l["w"];
  const tall: float = l["h"];
  const label: string = l["label"];
  const named: float = l["labelWidth"] * 0.8;
  const plate: float = named > 120.0 ? 128.0 : named + 8.0;
  const x: float = l["x"];
  let left: float = (wide - plate) * 0.5;
  if (x + left < 1.0) {
    left = 1.0 - x;
  }
  if (x + left + plate > 479.0) {
    left = 479.0 - plate - x;
  }
  const middle: float = left + plate * 0.5;
  // Written directly, as on a canvas: setText() resets a face's scale, and these are smaller than the menus' letters.
  w.label.text = label;
  w.shade.text = label;
  place(w.label, middle - 60.0, tall - 9.0, 120.0, 13.0);
  place(w.shade, middle - 59.0, tall - 8.0, 120.0, 13.0);
  place(w.plate, left, tall - 9.0, plate, 13.0);
  w.plate.visible = label != "";
  const picture: string = l["picture"];
  if (picture == "") {
    w.mark.visible = false;
  } else {
    place(w.mark, 0.0, 0.0, wide, tall);
    show(w.mark, pictureFile(l["mod"], picture, wide.toInt(), tall.toInt()));
  }
}

// A picture the game drops again when its face shows another one.
function showLoose(image: Any, file: string): void {
  if (image.image_path != file) {
    image.cache = false;
    image.from_disk = true;
    image.block = false;
    image.image_path = file;
    image.doInitialize(menu);
  }
  image.visible = true;
}

function fillFlyer(s: Shown, l: Any): void {
  const w: Any = s.widget;
  const wide: float = l["w"];
  const tall: float = l["h"];
  const middle: boolean = l["middle"];
  const dull: boolean = l["dull"];
  place(w.frame, -2.0, -2.0, wide + 4.0, tall + 4.0);
  w.frame.visible = middle;
  place(w.edge, -1.0, -1.0, wide + 2.0, tall + 2.0);
  w.edge.visible = !middle;
  place(w.picture, 0.0, 0.0, wide, tall);
  // The middle texture size is enough, as sharp art replaces it; a row may hold 200 cards and the game has little room.
  showLoose(w.picture, pictureFile(l["mod"], l["picture"], 240, 136));
  place(w.veil, 0.0, 0.0, wide, tall);
  w.veil.visible = !middle || dull;
  const badge: string = l["badge"];
  if (badge == "") {
    w.badge.visible = false;
  } else {
    const part: float = wide / 316.0;
    place(w.badge, wide - 68.0 * part, 3.0 * part, 64.0 * part, 38.0 * part);
    show(w.badge, pictureFile(l["mod"], badge, 64, 38));
  }
}

// What a map and a card row have around them: a narrower frame than other pages, and under a row the card's name, its
// place and the marks that there are more on a side.
function around(v: Any): void {
  const row: boolean = v["caption"] != null;
  const whole: boolean = row || v["map"] != null;
  const up: float = whole ? 8.0 : 0.0;
  // A map without its frame is all the mod's own; the way back is the button for it on the pad.
  const bare: boolean = v["bare"] == true;
  root.head.visible = !whole;
  root.Bands.visible = whole && !bare;
  root.Title.visible = !bare;
  root.Subtitle.visible = !bare;
  root.Back.visible = !bare;
  root.Help.visible = !bare;
  root.Title.y = 9.0 - up;
  root.Subtitle.y = 11.0 - up;
  root.Back.y = 11.0 - up;
  root.Help.y = whole ? 252.0 : 247.0;
  root.Caption.visible = row;
  root.Count.visible = row;
  let before: boolean = false;
  let after: boolean = false;
  if (row) {
    before = v["before"];
    after = v["after"];
    root.Caption.text = v["caption"];
    root.Caption.adjustScale();
    root.Count.text = v["count"];  // a scaled face: see fillPlace()
    // The arrows of the main menu's pages.
    show(root.Before, "piece_gt5m/gtmod/gtts_prev_c.img");
    show(root.After, "piece_gt5m/gtmod/gtts_next_c.img");
  }
  root.Before.visible = before;
  root.After.visible = after;
}

function fill(s: Shown, l: Any): void {
  const w: Any = s.widget;
  s.revision = l["revision"];
  filling = true;
  if (s.kind == "row" || s.kind == "head") {
    fillCells(s, l);
  } else if (s.kind == "car") {
    show(w.picture, carPicture(l["carId"], l["colour"]));
    w.picture.opacity = l["dull"] ? 0.3 : 1.0;
  } else if (template(s.kind) == "Canvas") {
    shape(s, l);
  } else if (s.kind == "seek") {
    const part: float = l["part"];
    setText(w.left, l["text"]);
    setText(w.right, l["value"]);
    w.bar.w = 336.0 * part;
    w.bar.visible = part > 0.0;
    w.knob.x = 50.0 + 336.0 * part;
  } else if (s.kind == "icon") {
    const wide: float = l["w"];
    const tall: float = l["h"];
    const size: float = l["large"] ? 28.0 : 20.0;
    place(w.picture, (wide - size) * 0.5, (tall - size) * 0.5, size, size);
    show(w.picture, pictureFile(l["mod"], l["picture"], size.toInt(), size.toInt()));
    w.picture.opacity = l["dull"] ? 0.3 : 1.0;
    w.bg.w = wide;
    w.bg.h = tall;
    w.bgf.w = wide;
    w.bgf.h = tall;
  } else if (s.kind == "segment") {
    s.dull = l["dull"];
  } else if (s.kind == "place") {
    fillPlace(s, l);
  } else if (s.kind == "flyer") {
    fillFlyer(s, l);
  } else {
    placeTexts(s, l);
    setText(w.label, l["text"]);
    if (s.kind == "choice") {
      s.field.insensitive = l["dull"];
      fillChoice(s, l);
    } else if (s.kind == "slider") {
      s.field.insensitive = l["dull"];
      fillSlider(s, l);
    } else if (s.kind == "progress") {
      const cell: boolean = l["h"] > 30.0;
      const wide: float = l["w"];
      const x: float = cell ? 8.0 : wide * 0.5;
      const all: float = wide - x - 12.0;
      place(w.track, x, cell ? 25.0 : 9.0, all, 6.0);
      place(w.bar, x, cell ? 25.0 : 9.0, all * l["part"], 6.0);
      w.track.visible = true;
      w.bar.visible = l["part"] > 0.0;
    } else {
      const cell: boolean = l["h"] > 30.0;
      const wide: float = l["w"];
      const left: float = s.kind == "button" ? l["split"] + 8.0 : cell ? 8.0 : wide * 0.5;
      place(w.value, left, cell ? 19.0 : 0.0, wide - left - 12.0, cell ? 20.0 : l["h"]);
      setText(w.value, s.kind == "toggle" ? switchWord(l["on"]) : l["value"]);
    }
  }
  filling = false;
}

// The letters of a line are dark on the blue of the chosen one.
function ink_of(s: Shown, on: boolean): void {
  const dull: boolean = s.dull;
  const c: int[] = on ? black : dull ? grey : ink;
  const w: Any = s.widget;
  if (s.kind == "row" || s.kind == "head") {
    let i: int = 0;
    while (i < 8) {
      colour(w["c" + i], c);
      i = i + 1;
    }
  } else if (s.kind == "seek" || s.kind == "segment" || s.kind == "icon" || s.kind == "place" || s.kind == "flyer") {
    return;
  } else if (s.kind != "car" && template(s.kind) != "Canvas") {
    colour(w.label, c);
    if (s.field != null) {
      colour(s.field.label, dull ? grey : ink);
    } else if (s.kind != "progress") {
      colour(w.value, c);
    }
  }
}

function put(s: Shown, l: Any, anew: boolean): void {
  const w: Any = s.widget;
  s.line = l["line"];
  s.used = true;
  s.dull = l["dull"];
  place(w, l["x"], l["y"], s.kind == "car" ? 86.0 : l["w"], s.kind == "car" ? 66.0 : l["h"]);
  if (s.kind == "seek") {
    w.can_focus = false;
  }
  w.visible = true;
  if (s.field != null) {
    s.field.place = s.line;
  } else if (template(s.kind) != "Canvas" && s.kind != "progress" && s.kind != "seek") {
    w.place = s.line;
    w.can_focus = l["focus"];
  }
  if (anew || (s.revision != l["revision"] && s != open)) {
    fill(s, l);
    ink_of(s, s.line == focused);
  }
}

function find(line: int): Shown | null {
  let i: int = 0;
  while (i < live.length) {
    if (live[i].line == line) {
      return live[i];
    }
    i = i + 1;
  }
  return null;
}

// Takes a piece of that kind from those not in view.
function free(kind: string): Shown | null {
  let i: int = 0;
  while (i < spare.length) {
    const s: Shown = spare[i];
    if (s.kind == kind) {
      spare[i] = spare[spare.length - 1];
      spare.pop();
      return s;
    }
    i = i + 1;
  }
  return null;
}

function backdrop(name: string, map: Any, mod: int): void {
  // A map is the page's own picture, over the whole screen and not dimmed.
  if (map != null) {
    show(root.photo, pictureFile(mod, map, 480, 272));
    root.shade.visible = false;
    return;
  }
  const dark: boolean = name == "dark";
  root.photo.visible = false;
  if (!dark) {
    show(root.photo, name == "menu" ? "piece_gt5m/gtmod/gtts_menu.img" : pictureFile(mod, name, 480, 272));
  }
  root.shade.visible = !dark;
}

// ---- the car of the page

function aimPodium(): void {
  const camera: Any = podiumCar["camera"];
  let i: int = 0;
  while (i < camera.size) {
    podium.execCommand(camera[i]);
    i = i + 1;
  }
}

function paintPodium(): void {
  podium.execCommand("setCarVariation " + shownColour(podiumCar["carId"], podiumCar["colour"]) + " car");
}

// The camera, the light and what the paint reflects are the dealership's.
function loadPodium(): void {
  aimPodium();
  podium.execCommand("setCameraUp 0.0 1.0 0.0");
  podium.execCommand("setLightDir -0.3 0.5 -0.2");
  podium.execCommand("setLightDiffuse 0.7 0.7 0.7");
  podium.execCommand("setLightSpecular 0.9 0.9 0.9");
  podium.execCommand("setGlobalAmbient 0.7 0.7 0.7");
  podium.execCommand("setEnvironmentParameter worldcarlight.AmbientRGBA 0 0 0 1");
  podium.execCommand("loadCar " + podiumCar["carId"] + " car");
  paintPodium();
  podium.execCommand("setCarOcclusionShadowAlphaScale 2 car");
  podium.execCommand("setModelTranslation 0.0 0.0 0.0 car");
  podiumLight = __var("main::pdiext::LoadTextureSetFromMemory")(__var("main::pdistd::ReadFile")("piece_gt5m/env/env2.txs")["buffer"]);
  podium.setExternalEnvTextureSet(podiumLight["memory"]);
}

function takePodium(context: Any): void {
  if (podium != null) {
    podium.visible = false;
    root.Podium.removeChild(context, podium);
    podium = null;
  }
  if (podiumLight != null) {
    __var("main::pdiext::DeleteTextureSet")(podiumLight);
    podiumLight = null;
  }
  podiumCar = null;
}

// A stage keeps its first car whatever it is told, so another car gets a stage of its own.
function setPodium(stage: Any): void {
  if (stage == null || (podiumCar != null && podiumCar["carId"] != stage["carId"])) {
    takePodium(menu);
  }
  root.Note.visible = stage != null;
  if (stage == null) {
    return;
  }
  place(root.Note, stage["x"], stage["y"], stage["w"], 18.0);
  root.Note.text = stage["text"];  // a scaled face: see fillPlace()
  const before: Any = podiumCar;
  podiumCar = stage;
  if (podium == null) {
    podium = copyOf("Scene", root.Podium);
    podium.visible = true;
    podium.setClearColorBuffer(false);  // from its first frame on, else it flashes grey
    podiumStep = 0;
    podiumAge = 0.0;
  } else if (podiumStep > 0) {
    aimPodium();
    if (before["colour"] != stage["colour"]) {
      paintPodium();
    }
  }
}

function turnPodium(deltaMs: float): void {
  if (podium == null) {
    return;
  }
  podiumAge = podiumAge + deltaMs;
  if (podiumStep == 0 && podiumAge >= 200.0) {
    podiumStep = 1;
    loadPodium();
  } else if (podiumStep == 1 && podium.isEntityRenderable("CAR", "car")) {
    podiumStep = 2;
    podium.setEntityRotateVelocityY("CAR", "car", 15.0);  // a turn in 24 seconds
  }
}

function helpOf(v: Any): string {
  return v["car"] != null ? __var("main::gtengine::MSpecDB::getCarName")(v["car"]) as Any : v["help"];
}

// The field goes without the player: the keyboard and the pad are the game's again.
function dropWriting(): void {
  if (writing >= 0) {
    host("ui.stop_writing", [false]);
    writing = -1;
  }
}

// Draws the page anew: a line that stays keeps its piece, others take one that is free.
function draw(v: Any): void {
  let i: int = 0;
  const other: boolean = v["id"] != shownId;
  if (other) {
    dropWriting();
    shownId = v["id"];
    focused = -2;
  }
  const map: Any = v["map"];
  const behind: string = map != null ? "map " + map : v["background"];
  if (other || behind != shownBehind) {
    shownBehind = behind;
    backdrop(v["background"], map, v["mod"]);
  }
  setPodium(v["stage"]);
  root.Title.text = v["title"];
  root.Title.adjustScale();
  setText(root.Subtitle, v["subtitle"]);
  while (i < live.length) {
    live[i].used = false;
    i = i + 1;
  }
  const lines: Any = v["lines"];
  const next: Shown[] = [];
  i = 0;
  while (i < lines.size) {
    const l: Any = lines[i];
    l["mod"] = v["mod"];
    let s: Shown | null = other ? null : find(l["line"]);
    // Pieces that are put together of others are made anew.
    if (s != null && (s.kind != l["kind"] || (s.revision != l["revision"] && template(s.kind) == "Canvas"))) {
      s = null;
    }
    const anew: boolean = s == null;
    if (s == null) {
      s = free(l["kind"]);
    }
    if (s == null) {
      s = make(l["kind"]);
    }
    put(s, l, anew);
    next.push(s);
    i = i + 1;
  }
  const before: Shown[] = live;
  live = next;
  const focus: int = v["focus"];
  if (focus != focused) {
    const s: Shown | null = find(focus);
    if (s == null) {
      root.setFocus(root.Back);
    } else {
      root.setFocus(s.field != null ? s.field : s.widget);
    }
    focused = focus;
  }
  i = 0;
  while (i < before.length) {
    if (!before[i].used) {
      before[i].widget.visible = false;
      if (template(before[i].kind) == "Canvas") {
        holderOf(before[i].kind).removeChild(menu, before[i].widget);
      } else {
        before[i].line = -9;
        spare.push(before[i]);
      }
    }
    i = i + 1;
  }
  around(v);
  setText(root.Help, writing >= 0 ? root.Help.text : helpOf(v));
  const bar: boolean = v["barPart"] != null;
  root.Bar.visible = bar;
  if (bar) {
    root.Bar.part.y = 200.0 * v["barTop"];
    root.Bar.part.h = 200.0 * v["barPart"];
  }
}

function clear(): void {
  root = null;
  menu = null;
  live = [];
  spare = [];
  shownId = "";
  focused = -2;
  open = null;
  dropWriting();
}

// Takes our page off the screen. The game's page below is as it was.
function leave(context: Any): void {
  if (root != null) {
    const page: Any = root;
    let i: int = 0;
    takePodium(context);
    while (i < live.length) {
      holderOf(live[i].kind).removeChild(context, live[i].widget);
      i = i + 1;
    }
    i = 0;
    while (i < spare.length) {
      holderOf(spare[i].kind).removeChild(context, spare[i].widget);
      i = i + 1;
    }
    clear();
    context.closePage(page);
    unloadProject();
  }
}

function refresh(): void {
  stale = false;
  if (root == null) {
    return;
  }
  const v: Any = host("ui.view", []);
  if (v == null) {
    menu.pushEvent(__var("main::menu::MFunctionEvent")(leave as Any, menu));
  } else {
    draw(v);
  }
}

// ---- what the player does (page.ts)

export function begin(page: Any, context: Any): void {
  root = page;
  menu = context;
  refresh();
}

function tell(told: Any): void {
  stale = true;
  if (told == null) {
    return;
  }
  const known: Any = handlers[shownId];
  if (known == null) {
    return;
  }
  const item: Any = known["items"][told["id"]];
  if (item != null && item[told["call"]] != null) {
    __var("gtts:events::call")(known["mod"], item[told["call"]], told["payload"]);
  }
}

function write(): void {
  const now: Any = host("ui.written", []);
  const s: Shown | null = find(writing);
  if (s != null) {
    setText(s.widget.value, now["done"] ? now["text"] : now["text"] + "_");
  }
  setText(root.Help, writingHelp(now["refused"]));
  if (now["done"]) {
    writing = -1;
    stale = true;
    tell(now["told"]);
  }
}

export function press(line: int): void {
  if (root == null) {
    return;
  }
  sound("ok");
  if (writing >= 0) {
    // The mouse has pressed something else: what is written stays.
    host("ui.stop_writing", [true]);
    write();
  }
  if (host("ui.write", [line])) {
    writing = line;
    return;
  }
  tell(host("ui.press", [line]));
}

export function chosen(line: int, on: boolean): void {
  if (root == null) {
    return;
  }
  const s: Shown | null = find(line);
  if (s != null) {
    ink_of(s, on);
  }
  if (on && line != focused) {
    focused = line;
    host("ui.focus", [line]);
    stale = true;
  }
}

function fieldOf(field: Any): Shown | null {
  return field.place == null ? null : find(field.place);
}

export function picked(field: Any): void {
  const s: Shown | null = root == null || filling ? null : fieldOf(field);
  if (s != null) {
    const o: Any = field.getItem(field.index);
    if (o != null) {
      setText(field.label, o.label.text);
    }
    tell(host("ui.set", [s.line, field.index]));
  }
}

export function slid(field: Any): void {
  const s: Shown | null = root == null || filling ? null : fieldOf(field);
  if (s != null) {
    const base: Any = field["popup"]["base"];
    s.value = field.index.toInt();
    setText(base.value.label, sliderText(s, s.value));
    base.bar.bar.w = base.bar.bg0.w * (s.value.toFloat() / field.max);
  }
}

export function popup(field: Any, isOpen: boolean): void {
  const s: Shown | null = root == null ? null : fieldOf(field);
  open = isOpen ? s : null;
  if (s == null) {
    return;
  }
  if (s.kind == "slider") {
    if (isOpen) {
      slid(field);
    } else {
      tell(host("ui.set", [s.line, s.value]));
    }
  }
  stale = true;
}

// Whether the key was ours. The arrows move over all lines of the page, not only those in view.
export function key(code: int): boolean {
  if (root == null || open != null) {
    return false;
  }
  let way: string = "";
  if (code == 65362) {
    way = "up";
  } else if (code == 65364) {
    way = "down";
  } else if (code == 65361) {
    way = "left";
  } else if (code == 65363) {
    way = "right";
  } else if (code == 65495) {
    way = "pageup";
  } else if (code == 65500) {
    way = "pagedown";
  }
  if (way == "") {
    return false;
  }
  if (writing < 0) {
    const moved: Any = host("ui.nudge", [way]);
    if (moved != null) {
      tell(moved);
      refresh();
      return true;
    }
  }
  if (writing < 0 && host("ui.key", [way])) {
    sound("cursor");
    refresh();
  }
  return true;
}

// The page `id` is gone: its functions with it, and its mod is told.
function closed(id: string): void {
  const known: Any = handlers[id];
  __var("gtts:std::map_delete")(handlers, id);
  stale = true;
  if (known != null && known["onClose"] != null) {
    __var("gtts:events::call")(known["mod"], known["onClose"], {} as Any);
  }
}

export function back(): void {
  if (root == null || open != null) {
    return;
  }
  sound("cancel");
  if (writing >= 0) {
    host("ui.stop_writing", [false]);
    return;
  }
  const known: Any = handlers[shownId];
  if (known == null) {
    return;
  }
  if (known["onBack"] != null) {
    __var("gtts:events::call")(known["mod"], known["onBack"], {} as Any);
    return;
  }
  if (host("ui.close", [shownId, known["mod"]])["ok"]) {
    closed(shownId);
  }
}

// ---- each frame

function tick(deltaMs: float): void {
  if (root == null) {
    return;
  }
  if (writing >= 0) {
    write();
  }
  const known: Any = handlers[shownId];
  if (known != null && known["onFrame"] != null) {
    const payload: Any = {};
    payload["deltaMs"] = deltaMs;
    __var("gtts:events::call")(known["mod"], known["onFrame"], payload);
  }
  if (stale) {
    refresh();
  }
  const moved: Any = host("ui.chosen", []);
  if (moved != null) {
    tell(moved);
    refresh();
  }
  turnPodium(deltaMs);
}

// ---- opening and closing

function bring(context: Any): void {
  if (__var("gtts:events::waits")(context, bring as Any)) {
    return;
  }
  opening = false;
  if (root == null && host("ui.view", []) != null) {
    context.pushPage(loadProject()["PageRoot"]);
  }
}

function failure(code: string, words: string): Any {
  return __var("gtts:events::failure")(code, words);
}

function success(value: Any): Any {
  return __var("gtts:events::success")(value);
}

// The context of the menu that is open, nil when there is none: in a race, in a replay and before the main menu.
function menuNow(): Any {
  if (leaving || __var("gtts:events::racing")() || __var("gtts:events::where")() != 0) {
    return null;
  }
  const context: Any = __var("gtts:tiles::context");
  const page: Any = context == null ? null : context.getCurrentPage();
  // The first screen and the opening movie go on by themselves.
  return page == null || page.name == "BootRoot" || page.name == "MovieRoot" ? null : context;
}

function keep(known: Any, spec: Any, name: string): void {
  if (spec[name] != null) {
    known[name] = spec[name];
  }
}

// The functions of the page and of its items; those a change does not name stay.
function remember(known: Any, spec: Any): void {
  keep(known, spec, "onBack");
  keep(known, spec, "onClose");
  keep(known, spec, "onFrame");
  const items: Any = spec["items"];
  let i: int = 0;
  while (items != null && i < items.size) {
    const id: Any = items[i]["id"];
    const name: string = id == null ? "item" + (i + 1) : id;
    if (known["items"][name] == null) {
      known["items"][name] = {};
    }
    keep(known["items"][name], items[i], "onPress");
    keep(known["items"][name], items[i], "onChange");
    keep(known["items"][name], items[i], "onChoose");
    i = i + 1;
  }
}

// The first car in the page's items that the game does not have; "" when there is none.
function unknownCar(spec: Any): string {
  const cars: Any = host("ui.cars", [spec]);
  let i: int = 0;
  while (i < cars.size) {
    // "" stands for no car: its place stays blank.
    if (cars[i] != "" && !__var("gtts:cars::find")(cars[i]).ok) {
      return cars[i];
    }
    i = i + 1;
  }
  return "";
}

function takeQuestion(context: Any): void {
  const page: Any = questionRoot;
  let i: int = 0;
  while (i < questionParts.length) {
    questionParts[i][0].removeChild(context, questionParts[i][1]);
    i = i + 1;
  }
  questionParts = [];
  question = null;
  questionRoot = null;
  if (page != null) {
    context.closePage(page);
    unloadProject();
  }
}

function endQuestion(context: Any, answer: int): void {
  const q: Any = question;
  if (q == null) {
    return;
  }
  takeQuestion(context);
  if (q["onAnswer"] != null) {
    const payload: Any = {};
    payload["button"] = answer;
    __var("gtts:events::call")(q["mod"], q["onAnswer"], payload);
  }
}

// A mod has been stopped: C++ has taken its pages, and nobody waits for the answer to its question.
function stopped(mod: int): void {
  stale = true;
  const ids: Any = __var("gtts:std::map_keys")(handlers);
  let i: int = 0;
  while (i < ids.size) {
    if (handlers[ids[i]]["mod"] == mod) {
      __var("gtts:std::map_delete")(handlers, ids[i]);
    }
    i = i + 1;
  }
  if (question != null && question["mod"] == mod) {
    const context: Any = question["context"];
    context.pushEvent(__var("main::menu::MFunctionEvent")(endQuestion as Any, context, 0));
  }
}

function listen(): void {
  if (!ticking) {
    ticking = true;
    __var("gtts:events::onFrame")(tick as Any);
    __var("gtts:events::onStop")(stopped as Any);
  }
}

export function openPage(spec: Any): Any {
  const context: Any = menuNow();
  if (context == null || !host("ui.ready", [])) {
    return failure("not_in_menu", "a page opens in the menus only");
  }
  const car: string = unknownCar(spec);
  if (car != "") {
    return failure("unknown_car", "unknown car: " + car);
  }
  const told: Any = host("ui.open", [spec]);
  if (!told["ok"]) {
    return __var("gtts:events::answer")(told);
  }
  const known: Any = {};
  known["mod"] = __var("gtts:events::owner")();
  known["items"] = {};
  remember(known, spec);
  handlers[told["value"]] = known;
  listen();
  stale = true;
  if (root == null && !opening) {
    opening = true;
    context.pushEvent(__var("main::menu::MFunctionEvent")(bring as Any, context));
  }
  return success(told["value"]);
}

export function updatePage(id: Any, changes: Any): Any {
  const car: string = unknownCar(changes);
  if (car != "") {
    return failure("unknown_car", "unknown car: " + car);
  }
  const told: Any = host("ui.update", [id, changes]);
  if (!told["ok"]) {
    return __var("gtts:events::answer")(told);
  }
  remember(handlers[id], changes);
  stale = true;
  return success(null);
}

export function closePage(id: Any): Any {
  const told: Any = host("ui.close", [id]);
  if (!told["ok"]) {
    return __var("gtts:events::answer")(told);
  }
  closed(told["value"]);
  return success(null);
}

// ---- questions

export function beginQuestion(page: Any, context: Any): void {
  questionRoot = page;
  const q: Any = question;
  const box: Any = page.Box;
  const lines: Any = q["lines"];
  const buttons: Any = q["buttons"];
  const count: int = buttons.size;
  const title: boolean = q["title"] != "";
  const tall: float = 18.0 * lines.size.toFloat();
  const top: float = title ? 34.0 : 14.0;
  box.h = top + tall + 48.0;
  box.y = (272.0 - box.h) * 0.5;
  box.Title.text = q["title"];
  menu = context;
  writeLines(box, page.hidden.Text, lines, 10.0, top, 300.0, 4);
  box.Buttons.y = top + tall + 14.0;
  const wide: float = count > 2 ? 300.0 / count.toFloat() - 6.0 : 100.0;
  const all: float = count.toFloat() * (wide + 6.0) - 6.0;
  let i: int = 0;
  let first: Any = null;
  while (i < count) {
    const b: Any = page.hidden.Button.doCopy();
    box.Buttons.appendChild(context, b);
    questionParts.push([box.Buttons, b]);
    b.place = i;
    b.x = (300.0 - all) * 0.5 + i.toFloat() * (wide + 6.0);
    b.w = wide;
    b.label.w = wide - 8.0;
    b.label.text = buttons[i];
    b.labelf.w = wide - 8.0;
    b.labelf.text = buttons[i];
    if (first == null) {
      first = b;
    }
    i = i + 1;
  }
  page.setFocus(first);
}

// A button was pressed, or Back (-1), which answers the last one.
export function reply(button: int): void {
  if (questionRoot == null || question["answered"] != null) {
    return;
  }
  question["answered"] = true;
  sound(button < 0 ? "cancel" : "ok");
  const context: Any = question["context"];
  context.pushEvent(__var("main::menu::MFunctionEvent")(endQuestion as Any, context, button < 0 ? question["buttons"].size - 1 : button));
}

function bringQuestion(context: Any): void {
  if (question == null || __var("gtts:events::waits")(context, bringQuestion as Any)) {
    return;
  }
  context.pushPage(loadProject()["AskRoot"]);
}

export function ask(spec: Any): Any {
  // The menu of a paused race takes a question too.
  const paused: boolean = __var("gtts:events::racing")() && __var("main::ORG").pauseRace;
  const context: Any = paused ? __var("gtts:tiles::context") : menuNow();
  if (context == null || !host("ui.ready", [])) {
    return failure("not_in_menu", "a question is asked in the menus and in a paused race only");
  }
  const told: Any = host("ui.question", [spec]);
  if (!told["ok"]) {
    return __var("gtts:events::answer")(told);
  }
  if (question != null) {
    return failure("busy", "a question is open");
  }
  question = told["value"];
  question["mod"] = __var("gtts:events::owner")();
  question["onAnswer"] = spec["onAnswer"];
  question["context"] = context;
  listen();
  context.pushEvent(__var("main::menu::MFunctionEvent")(bringQuestion as Any, context));
  return success(null);
}

// The game goes to another page or into a race: nothing of ours may stay over it.
export function gone(context: Any): void {
  takeQuestion(context);
  leaving = true;
  let v: Any = host("ui.view", []);
  while (v != null) {
    const id: string = v["id"];
    host("ui.close", [id, v["mod"]]);
    closed(id);
    v = host("ui.view", []);
  }
  leaving = false;
  leave(context);
}

// ---- texts

export function text(key: Any, values: Any): string {
  return host("ui.text", [key, values, (__var("main::pdistd::MLocale::getLanguage")() as Any)]);
}

export function language(): string {
  return host("ui.language", [(__var("main::pdistd::MLocale::getLanguage")() as Any)]);
}
