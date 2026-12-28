// Mods: the tile on the second page of the main menu, and the list of the mods the launcher knows, with a page for each:
// what it changes, what stopped it, its switch and its own settings. A switch counts from the next start of the game on;
// installing and permissions are the launcher's.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { ask, openPage, registerMenuTile, text, updatePage } from "gtts:ui";
import type { ItemEvent, PageItem, ToggleEvent } from "gtts:ui";

let listPage: string = "";
let modPage: string = "";
// The mod whose page is open, by its place in the list.
let shown: int = -1;

// A page holds 300 lines.
const MOST: int = 290;

// What host_mods.cpp tells of a mod, and of them all.
interface Mod {
  id: string;
  name: string;
  version: string;
  author: string;
  on: boolean;
  allowed: boolean;
  areas: string[];
  number: int;
  fault: string;
  wanted: boolean;
  same: string;
  icon: string;
}
interface Listed {
  preset: string;
  plain: boolean;
  known: boolean;
  changed: boolean;
  mods: Mod[];
}

// deno-lint-ignore no-explicit-any
function host(name: string, args: any): any {
  return __var("gtts:events::host")(name, args);
}

function state(mod: Mod): string {
  if (mod.fault != "") {
    return text("stopped");
  }
  if (mod.wanted != mod.on) {
    return mod.wanted ? text("on_later") : text("off_later");
  }
  return mod.on ? text("on") : text("off");
}

// What follows the list, and the page of a mod: that a new start is needed.
function restart(changed: boolean): PageItem[] {
  return [
    { kind: "label", id: "later", text: text("later"), hidden: !changed },
    { kind: "button", id: "again", text: text("again"), hidden: !changed, onPress: () => {
      // The game saves by itself only as the main menu opens, and not at all when the player has switched that off.
      if (!__var("main::GlobalStatus::game_context").need_save) {
        host("mods.again", []);
        return;
      }
      ask({ text: text("unsaved"), buttons: [text("restart"), text("cancel")], onAnswer: (answer) => {
        if (answer.button == 0) {
          host("mods.again", []);
        }
      } });
    } },
  ];
}

function join(list: PageItem[], more: PageItem[]): void {
  let i: int = 0;
  while (i < more.length) {
    list.push(more[i]);
    i = i + 1;
  }
}

function openList(): void {
  const all: Listed = host("mods.page", []);
  const items: PageItem[] = [];
  if (!all.known) {
    items.push({ kind: "label", text: text("no_launcher") });
  } else if (all.plain) {
    items.push({ kind: "label", text: text("plain") });
  } else if (all.mods.length == 0) {
    items.push({ kind: "label", text: text("none") });
  }
  let i: int = 0;
  while (!all.plain && i < all.mods.length && i < MOST) {
    const mod = all.mods[i];
    const press = (event: ItemEvent) => {
      openMod(event.id);
    };
    if (mod.icon != "") {
      items.push({ kind: "button", id: `${i}`, text: mod.name, value: state(mod), picture: mod.icon, onPress: press });
    } else {
      items.push({ kind: "button", id: `${i}`, text: mod.name, value: state(mod), onPress: press });
    }
    i = i + 1;
  }
  join(items, restart(all.changed));
  const opened = openPage({ title: text("title"), subtitle: all.known ? all.preset : "", items: items });
  if (opened.ok) {
    listPage = opened.value;
  } else {
    log(opened.message);
  }
}

// The list and the page of the mod after a switch.
function refresh(): void {
  const all: Listed = host("mods.page", []);
  const mod = all.mods[shown];
  updatePage(listPage, { items: [{ id: `${shown}`, value: state(mod) }, { id: "later", hidden: !all.changed }, { id: "again", hidden: !all.changed }] });
  updatePage(modPage, { items: [{ id: "later", hidden: !all.changed }, { id: "again", hidden: !all.changed }] });
}

function openMod(id: string): void {
  const all: Listed = host("mods.page", []);
  let i: int = 0;
  while (i < all.mods.length && `${i}` != id) {
    i = i + 1;
  }
  if (i == all.mods.length) {
    return;
  }
  shown = i;
  const mod = all.mods[i];
  const items: PageItem[] = [];
  if (mod.icon != "") {
    items.push({ kind: "picture", picture: mod.icon, width: 48, height: 48 });
  }
  items.push({ kind: "label", text: mod.author != "" ? text("by", [mod.version, mod.author]) : text("version", [mod.version]) });
  if (mod.fault != "") {
    items.push({ kind: "label", text: text("fault", [mod.fault]) });
  }
  if (mod.areas.length > 0) {
    let areas: string = "";
    let a: int = 0;
    while (a < mod.areas.length) {
      areas = areas + (a > 0 ? "; " : "") + text("area_" + mod.areas[a]);
      a = a + 1;
    }
    items.push({ kind: "label", text: areas });
  }
  const name: string = mod.id;
  // Only the launcher asks for a mod's permissions.
  const locked: boolean = !mod.on && !mod.allowed;
  const taken: boolean = !mod.wanted && mod.same != "";
  items.push({ kind: "toggle", id: "switch", text: text("switch"), on: mod.wanted, disabled: locked || taken, onChange: (event: ToggleEvent) => {
    if (!host("mods.set", [name, event.on])) {
      updatePage(modPage, { items: [{ id: "switch", on: !event.on }] });
      return;
    }
    refresh();
  } });
  if (locked) {
    items.push({ kind: "label", text: text("ask_launcher") });
  }
  if (taken) {
    items.push({ kind: "label", text: text("same_car", [mod.same]) });
  }
  const number: int = mod.number;
  if (number >= 0 && mod.fault == "" && __var("gtts:events::hasSettings")(number)) {
    items.push({ kind: "button", id: "settings", text: text("settings"), onPress: () => {
      __var("gtts:events::openSettings")(number);
    } });
  }
  join(items, restart(all.changed));
  const opened = openPage({ title: mod.name, items: items });
  if (opened.ok) {
    modPage = opened.value;
  } else {
    log(opened.message);
  }
}

export function main(): void {
  const tile = registerMenuTile({ id: "mods", title: text("title"), picture: "tile" });
  if (!tile.ok) {
    log(tile.message);
  }
  on("tile_press", (press) => {
    if (press.tileId == "mods") {
      openList();
    }
  });
}
