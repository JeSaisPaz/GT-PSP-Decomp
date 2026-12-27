// Music: the tile on the second page of the main menu, and its player. It plays the game's tracks, the player's own
// files and the mods' music through the menus, and gives the game its music back when the game needs it.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { get, getInt, getObject, set, setInt, setObject } from "gtts:save";
import { musicStatus, pauseMusic, playMusic, seekMusic, stopMusic, tracks } from "gtts:sound";
import type { Track } from "gtts:sound";
import { random } from "gtts:time";
import { openPage, registerMenuTile, text, updatePage } from "gtts:ui";
import type { IconButton, IconEvent, ItemEvent, PageItem, Shape, RowEvent, SeekEvent, ToggleEvent } from "gtts:ui";

let all: Track[] = [];
let loaded: boolean = false;
// Indices into `all`: the player's order, and the list that is played.
let order: int[] = [];
let shown: int[] = [];
let favs: boolean[] = [];
// Of the saved order and favourites, what is not there now: a folder that is away comes back with its places.
let absent: string[] = [];
let absentFavs: string[] = [];
let history: int[] = [];
const MOST_ABSENT: int = 500;
let current: int = -1;
// The player wants music; `requested` while gtts:sound has it.
let wanted: boolean = false;
let paused: boolean = false;
let requested: boolean = false;
let failures: int = 0;
let position: float = 0.0;
let duration: float = 0.0;
// The game needs its own music: a race (and its replay), or a film.
let racing: boolean = false;
let away: boolean = false;
let film: boolean = false;
let shuffle: boolean = false;
// 0 off, 1 all, 2 one.
let repeat: int = 1;
let races: boolean = false;
// The list played: 0 all tracks, 1 the game's, 2 the player's files, 3 favourites.
let list: int = 0;
let page: string = "";
// A list's page over the player's, and which list it shows; the track picked up there to be moved.
let listPage: string = "";
let listShown: int = 0;
let ordering: boolean = false;
let picked: int = -1;
// What the player page shows, to change only what has changed.
let drawn: string = "";
let named: int = -2;

function indexOf(list: int[], value: int): int {
  let i: int = 0;
  while (i < list.length) {
    if (list[i] == value) {
      return i;
    }
    i = i + 1;
  }
  return -1;
}

function find(track: string): int {
  let i: int = 0;
  while (i < all.length) {
    if (all[i].track == track) {
      return i;
    }
    i = i + 1;
  }
  return -1;
}

function saved(key: string): string[] {
  const r = getObject(key);
  if (r.ok) {
    return r.value as unknown as string[];
  }
  return [];
}

function savedText(key: string): string {
  const r = get(key);
  if (r.ok) {
    return r.value;
  }
  return "";
}

function number(key: string, otherwise: int): int {
  const r = getInt(key);
  if (r.ok) {
    return r.value;
  }
  return otherwise;
}

function belongs(track: int, kind: int): boolean {
  if (kind == 1) {
    return !all[track].own;
  }
  if (kind == 2) {
    return all[track].own;
  }
  if (kind == 3) {
    return favs[track];
  }
  return true;
}

function tracksOf(kind: int): int[] {
  const found: int[] = [];
  let i: int = 0;
  while (i < order.length) {
    if (belongs(order[i], kind)) {
      found.push(order[i]);
    }
    i = i + 1;
  }
  return found;
}

function rebuild(): void {
  shown = tracksOf(list);
  // A list with nothing left in it (the last favourite taken off, files gone) gives way to all tracks.
  if (shown.length == 0) {
    list = 0;
    shown = tracksOf(list);
  }
}

function keep(): void {
  const names: string[] = [];
  const liked: string[] = [];
  let i: int = 0;
  while (i < order.length) {
    names.push(all[order[i]].track);
    if (favs[order[i]]) {
      liked.push(all[order[i]].track);
    }
    i = i + 1;
  }
  for (const name of absent) {
    names.push(name);
  }
  for (const name of absentFavs) {
    liked.push(name);
  }
  setObject("order", names);
  setObject("favs", liked);
}

function halt(): void {
  if (requested) {
    stopMusic();
    requested = false;
  }
}

function request(): void {
  position = 0.0;
  duration = 0.0;
  const r = playMusic(all[current].track, { loop: repeat == 2 });
  if (r.ok) {
    requested = true;
    if (paused) {
      pauseMusic(true);
    }
  } else {
    // A file taken away or damaged since it was listed: the next one.
    log(all[current].track + ": " + r.message);
    failures = failures + 1;
    step(1, true);
  }
}

function start(track: int): void {
  current = track;
  set("track", all[track].track);
  wanted = true;
  paused = false;
  halt();
}

function step(by: int, ended: boolean): void {
  if (shown.length == 0) {
    return;
  }
  let at: int = indexOf(shown, current);
  if (shuffle && by > 0 && shown.length > 1) {
    let other: int = random(0, shown.length - 2);
    if (at >= 0 && other >= at) {
      other = other + 1;
    }
    at = other;
  } else {
    at = at + by;
    if (at >= shown.length) {
      if (ended && repeat == 0) {
        wanted = false;
        halt();
        return;
      }
      at = 0;
    }
    if (at < 0) {
      at = shown.length - 1;
    }
  }
  if (by > 0 && current >= 0) {
    history.push(current);
  }
  start(shown[at]);
}

function back(): void {
  if (position > 3.0 && wanted) {
    start(current);
  } else if (shuffle && history.length > 0) {
    start(history.pop() as int);
  } else {
    step(-1, false);
  }
}

// Once a frame: makes what gtts:sound plays fit what the player and the game want.
function follow(): void {
  if (!wanted || current < 0 || film || (!races && (racing || away))) {
    halt();
    return;
  }
  if (!requested) {
    if (failures > 5) {
      wanted = false;
      failures = 0;
    } else {
      request();
    }
    return;
  }
  const s = musicStatus();
  if (s.ok) {
    if (s.value.heard && s.value.duration > 0.0) {
      position = s.value.position;
      duration = s.value.duration;
      failures = 0;
    }
    return;
  }
  requested = false;
  if (duration <= 0.0) {
    // Gone without ever being heard: a file that no longer opens. Not for ever through a list of those.
    failures = failures + 1;
  }
  // Gone before its end: something else stopped the game's player, and it starts again.
  if (duration <= 0.0 || position > duration - 2.0) {
    step(1, true);
  }
}

function time(seconds: float): string {
  let left: float = seconds;
  let minutes: int = 0;
  while (left >= 60.0) {
    left = left - 60.0;
    minutes = minutes + 1;
  }
  let whole: int = 0;
  while (whole + 1 <= left) {
    whole = whole + 1;
  }
  if (whole < 10) {
    return minutes + ":0" + whole;
  }
  return minutes + ":" + whole;
}

// The game's menu music has no titles of its own.
function title(t: int): string {
  if (all[t].title != "") {
    return all[t].title;
  }
  if (all[t].track == "menu:0") {
    return text("menuMusic");
  }
  if (all[t].track == "before_race:0") {
    return text("beforeRace");
  }
  if (all[t].track == "title:0") {
    return text("titleMusic");
  }
  return all[t].track;
}

function clock(): string {
  if (duration <= 0.0) {
    return "";
  }
  return time(position) + " / " + time(duration);
}

function playWord(): string {
  if (wanted && !paused) {
    return "playing";
  }
  return "";
}

function favWord(): string {
  if (current >= 0 && favs[current]) {
    return "*";
  }
  return "";
}

function rows(tracks: int[]): string[][] {
  const lines: string[][] = [];
  // A column for artists only where one of the tracks has one.
  let artists: boolean = false;
  let i: int = 0;
  while (i < tracks.length) {
    if (all[tracks[i]].artist != "") {
      artists = true;
    }
    i = i + 1;
  }
  i = 0;
  while (i < tracks.length) {
    const t: int = tracks[i];
    let mark: string = "";
    if (favs[t]) {
      mark = "*";
    }
    if (artists) {
      lines.push([mark, title(t), all[t].artist]);
    } else {
      lines.push([mark, title(t)]);
    }
    i = i + 1;
  }
  return lines;
}

function listName(kind: int): string {
  if (kind == 1) {
    return text("game");
  }
  if (kind == 2) {
    return text("mine");
  }
  if (kind == 3) {
    return text("favourites");
  }
  return text("everything");
}

// The track of this name; most often it stands where it stood when the name was saved.
function findFrom(track: string, at: int): int {
  if (at < all.length && all[at].track == track) {
    return at;
  }
  return find(track);
}

function load(): void {
  const r = tracks();
  if (!r.ok) {
    log(r.message);
    return;
  }
  all = r.value;
  order = [];
  favs = [];
  absent = [];
  absentFavs = [];
  const placed: boolean[] = [];
  let i: int = 0;
  while (i < all.length) {
    favs.push(false);
    placed.push(false);
    i = i + 1;
  }
  const kept: string[] = saved("order");
  i = 0;
  while (i < kept.length) {
    const t: int = findFrom(kept[i], i);
    if (t < 0) {
      if (absent.length < MOST_ABSENT) {
        absent.push(kept[i]);
      }
    } else if (!placed[t]) {
      placed[t] = true;
      order.push(t);
    }
    i = i + 1;
  }
  i = 0;
  while (i < all.length) {
    if (!placed[i]) {
      order.push(i);
    }
    i = i + 1;
  }
  const liked: string[] = saved("favs");
  i = 0;
  while (i < liked.length) {
    const t: int = find(liked[i]);
    if (t >= 0) {
      favs[t] = true;
    } else if (absentFavs.length < MOST_ABSENT) {
      absentFavs.push(liked[i]);
    }
    i = i + 1;
  }
  shuffle = number("shuffle", 0) == 1;
  repeat = number("repeat", 1);
  races = number("races", 0) == 1;
  list = number("list", 0);
  current = find(savedText("track"));
  rebuild();
  if (!loaded) {
    loaded = true;
    on("frame", (e: EventPayload): EventsResult<nil> => {
      if (e.kind == "frame") {
        away = e.place != "menu";
        follow();
      }
      return { ok: true, value: null };
    });
  }
}

// ---- the list page

function listRows(found: int[]): string[][] {
  const lines: string[][] = rows(found);
  const at: int = indexOf(found, picked);
  if (at >= 0) {
    lines[at][0] = ">";
  }
  return lines;
}

function showList(): void {
  if (listPage != "") {
    const found: int[] = tracksOf(listShown);
    let mark: int = indexOf(found, current);
    if (picked >= 0) {
      mark = indexOf(found, picked);
    }
    updatePage(listPage, { items: [{ id: "list", rows: listRows(found), marked: mark }] });
  }
  drawn = "";
}

// Puts `track` where `target` stands, in the player's order and so in every list.
function moveTo(track: int, target: int): void {
  const after: boolean = indexOf(order, track) < indexOf(order, target);
  const next: int[] = [];
  let i: int = 0;
  while (i < order.length) {
    const t: int = order[i];
    if (t == target) {
      if (after) {
        next.push(target);
        next.push(track);
      } else {
        next.push(track);
        next.push(target);
      }
    } else if (t != track) {
      next.push(t);
    }
    i = i + 1;
  }
  order = next;
  rebuild();
  keep();
}

function pressRow(row: int): void {
  const found: int[] = tracksOf(listShown);
  if (row < 0 || row >= found.length) {
    return;
  }
  if (ordering) {
    if (picked < 0) {
      picked = found[row];
    } else {
      if (picked != found[row]) {
        moveTo(picked, found[row]);
      }
      picked = -1;
    }
    showList();
    return;
  }
  list = listShown;
  rebuild();
  failures = 0;
  start(found[row]);
  setInt("list", list);
}

function openFolder(press: ItemEvent): void {
  const r: any = __var("gtts:events::answer")(__var("gtts:events::host")("sound.openFolder", [] as unknown as AdhocVal));
  if (!r.ok && listPage != "") {
    updatePage(listPage, { items: [{ id: "said", text: text("noFolder"), hidden: false }] });
  }
}

function openList(kind: int): void {
  listShown = kind;
  ordering = false;
  picked = -1;
  const found: int[] = tracksOf(kind);
  const items: PageItem[] = [];
  if (kind == 2) {
    items.push({ kind: "label", id: "where", text: text("folder") });
    items.push({ kind: "button", id: "open", text: text("openFolder"), onPress: openFolder });
    items.push({ kind: "label", id: "said", text: "", hidden: true });
  }
  if (found.length == 0) {
    if (kind == 3) {
      items.push({ kind: "label", text: text("noFavourites") });
    }
  } else {
    items.push({
      kind: "toggle",
      id: "ordering",
      text: text("ordering"),
      help: text("orderingHelp"),
      on: false,
      onChange: (change: ToggleEvent) => {
        ordering = change.on;
        picked = -1;
        showList();
      },
    });
  }
  items.push({
    kind: "table",
    id: "list",
    rows: listRows(found),
    marked: indexOf(found, current),
    onPress: (press: RowEvent) => {
      pressRow(press.row);
    },
  });
  const r = openPage({
    title: listName(kind),
    items: items,
    focus: "list",
    onFrame: (frame) => {
      refresh();
    },
    onClose: () => {
      listPage = "";
    },
  });
  if (r.ok) {
    listPage = r.value;
  } else {
    log(r.message);
  }
}

function openLibrary(press: ItemEvent): void {
  openPage({
    title: text("library"),
    items: [
      {
        kind: "button",
        id: "everything",
        text: text("everything"),
        value: "" + all.length,
        onPress: (pressed: ItemEvent) => {
          openList(0);
        },
      },
      {
        kind: "button",
        id: "game",
        text: text("game"),
        value: "" + tracksOf(1).length,
        onPress: (pressed: ItemEvent) => {
          openList(1);
        },
      },
      {
        kind: "button",
        id: "mine",
        text: text("mine"),
        help: text("folder"),
        value: "" + tracksOf(2).length,
        onPress: (pressed: ItemEvent) => {
          openList(2);
        },
      },
      {
        kind: "button",
        id: "favourites",
        text: text("favourites"),
        value: "" + tracksOf(3).length,
        onPress: (pressed: ItemEvent) => {
          openList(3);
        },
      },
    ],
  });
}

function openSettings(press: ItemEvent): void {
  openPage({
    title: text("settings"),
    items: [
      {
        kind: "toggle",
        id: "races",
        text: text("races"),
        on: races,
        onChange: (change: ToggleEvent) => {
          races = change.on;
          if (races) {
            setInt("races", 1);
          } else {
            setInt("races", 0);
          }
        },
      },
      { kind: "label", text: text("racesHelp") },
    ],
  });
}

// ---- now playing

function head(): Shape[] {
  let name: string = text("nothing");
  let artist: string = "";
  if (current >= 0) {
    name = title(current);
    artist = all[current].artist;
  }
  return [
    { shape: "text", x: 220.0, y: 4.0, text: name, size: 22, align: "centre", colour: "#ffffff" },
    { shape: "text", x: 220.0, y: 34.0, text: artist, size: 14, align: "centre", colour: "#8fb4c8" },
  ];
}

function transport(): IconButton[] {
  let middle: string = "play";
  if (wanted && !paused) {
    middle = "pause";
  }
  return [
    { id: "back", picture: "back", help: text("back") },
    { id: "play", picture: middle, help: text(middle) },
    { id: "next", picture: "next", help: text("next") },
  ];
}

function options(): IconButton[] {
  let mix: string = "shuffle";
  let mixed: string = "shuffleOff";
  if (shuffle) {
    mix = "shuffle_on";
    mixed = "shuffleOn";
  }
  let again: string = "repeat";
  let repeated: string = "repeatOff";
  if (repeat == 1) {
    again = "repeat_on";
    repeated = "repeatAll";
  } else if (repeat == 2) {
    again = "repeat_one";
    repeated = "repeatOne";
  }
  let star: string = "star";
  let liked: string = "favouriteOff";
  if (current >= 0 && favs[current]) {
    star = "star_on";
    liked = "favouriteOn";
  }
  return [
    { id: "shuffle", picture: mix, help: text(mixed) },
    { id: "repeat", picture: again, help: text(repeated) },
    { id: "favourite", picture: star, help: text(liked) },
    { id: "stop", picture: "stop", help: text("stop") },
  ];
}

function refresh(): void {
  if (page == "") {
    return;
  }
  if (listPage != "" && named != current) {
    showList();
  }
  const line: string = current + clock() + playWord() + repeat + shuffle + favWord();
  if (line == drawn) {
    return;
  }
  drawn = line;
  let most: float = 1.0;
  let left: string = "";
  let right: string = "";
  if (duration > 0.0) {
    most = duration;
    left = time(position);
    right = time(duration);
  }
  updatePage(page, {
    items: [
      { id: "bar", value: position, max: most, left: left, right: right },
      { id: "main", buttons: transport() },
      { id: "more", buttons: options() },
    ],
  });
  if (named != current) {
    named = current;
    updatePage(page, { items: [{ id: "head", draw: head() }] });
  }
}

function play(): void {
  if (!wanted) {
    if (current >= 0) {
      start(current);
    } else if (shuffle) {
      step(1, false);
    } else if (shown.length > 0) {
      start(shown[0]);
    }
  } else {
    paused = !paused;
    if (requested) {
      pauseMusic(paused);
    }
  }
}

function like(): void {
  if (current >= 0) {
    favs[current] = !favs[current];
    rebuild();
    keep();
  }
}

function pressed(button: string): void {
  if (button == "back") {
    back();
  } else if (button == "play") {
    play();
  } else if (button == "next") {
    step(1, false);
  } else if (button == "shuffle") {
    shuffle = !shuffle;
    if (shuffle) {
      setInt("shuffle", 1);
    } else {
      setInt("shuffle", 0);
    }
  } else if (button == "repeat") {
    repeat = repeat + 1;
    if (repeat > 2) {
      repeat = 0;
    }
    setInt("repeat", repeat);
  } else if (button == "favourite") {
    like();
  } else if (button == "stop") {
    wanted = false;
    paused = false;
    halt();
    position = 0.0;
    duration = 0.0;
  }
}

function open(): void {
  // Anew each time: files may have come into the folder or gone.
  if (!wanted) {
    load();
  }
  if (!loaded) {
    return;
  }
  let most: float = 1.0;
  let left: string = "";
  let right: string = "";
  if (duration > 0.0) {
    most = duration;
    left = time(position);
    right = time(duration);
  }
  const r = openPage({
    title: text("title"),
    columns: 2,
    focus: "main",
    items: [
      { kind: "canvas", id: "head", width: 440, height: 52, draw: head() },
      {
        kind: "seek",
        id: "bar",
        value: position,
        max: most,
        step: 5.0,
        left: left,
        right: right,
        onChange: (moved: SeekEvent) => {
          if (requested) {
            position = moved.value;
            seekMusic(moved.value);
          }
        },
      },
      {
        kind: "icons",
        id: "main",
        large: true,
        buttons: transport(),
        onPress: (press: IconEvent) => {
          pressed(press.button);
        },
      },
      {
        kind: "icons",
        id: "more",
        buttons: options(),
        onPress: (press: IconEvent) => {
          pressed(press.button);
        },
      },
      { kind: "button", id: "library", text: text("library"), onPress: openLibrary },
      { kind: "button", id: "settings", text: text("settings"), onPress: openSettings },
    ],
    onFrame: (frame) => {
      refresh();
    },
    onClose: () => {
      page = "";
    },
  });
  if (r.ok) {
    page = r.value;
    drawn = "";
    named = current;
  } else {
    log(r.message);
  }
}

export function main(): void {
  const tile = registerMenuTile({ id: "music", title: text("title"), picture: "tile" });
  if (!tile.ok) {
    log(tile.message);
  }
  on("tile_press", (press: EventPayload): EventsResult<nil> => {
    if (press.kind == "tile_press" && press.tileId == "music") {
      open();
    }
    return { ok: true, value: null };
  });
  on("race_start", (e: EventPayload): EventsResult<nil> => {
    racing = true;
    follow();
    return { ok: true, value: null };
  });
  on("race_end", (e: EventPayload): EventsResult<nil> => {
    racing = false;
    return { ok: true, value: null };
  });
  on("menu_open", (e: EventPayload): EventsResult<nil> => {
    if (e.kind == "menu_open") {
      film = e.menuId == "MovieRoot";
      follow();
    }
    return { ok: true, value: null };
  });
}
