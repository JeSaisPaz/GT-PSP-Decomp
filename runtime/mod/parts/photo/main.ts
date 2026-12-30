// Photo Mode: its tile on the second page of the main menu. The photo mode itself is the program's (app/photo_mode.hpp)
// and needs a race or a replay; this page leads to one.
import { cars, makers, selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { courses, launchRace } from "gtts:gameplay";
import { get, set } from "gtts:save";
import { ask, closePage, openPage, registerMenuTile, text, updatePage } from "gtts:ui";
import type { ButtonItem } from "gtts:ui";

interface Brand {
  makerId: string;
  cars: string[];
}

let page: string = "";
let carId: string = "";
let courseIds: string[] = [];
let course: int = 0;
// The player's car of Single Player, which has to be there again after a photo of another one.
let chosen: any = null;
let toTheTrack: boolean = false;
let toTheReplays: boolean = false;

function carName(id: string): string {
  return id == "" ? "" : __var("main::gtengine::MSpecDB::getCarName")(id);
}

// The player's cars by brand.
function garage(): Brand[] {
  const brands: Brand[] = [];
  const mine = __var("gtts:cars::playerGarage")();
  const all = cars();
  if (mine == null || !all.ok) {
    return brands;
  }
  for (const id of all.value) {
    const code = __var("main::gtengine::MSpecDB::getCarCode")(id);
    if (!mine.hasCar(code)) {
      continue;
    }
    const maker: string = __var("gtts:cars::brandOf")(code);
    let at: int = brands.length - 1;
    while (at >= 0 && brands[at].makerId != maker) {
      at = at - 1;
    }
    if (at < 0) {
      brands.push({ makerId: maker, cars: [id] });
    } else if (brands[at].cars.length < 500) {
      brands[at].cars.push(id);
    }
  }
  return brands;
}

function chooseCar(owned: string[], name: string, brands: string): void {
  const list = openPage({
    title: text("car"),
    subtitle: name,
    items: [{
      kind: "cars", id: "cars", cars: owned, onPress: (e) => {
        carId = e.carId;
        set("car", carId);
        updatePage(page, { items: [{ id: "car", value: carName(carId) }] });
        closePage();
        closePage(brands);
      },
    }],
  });
  if (!list.ok) {
    ask({ text: list.message });
  }
}

function chooseBrand(): void {
  const all = makers();
  if (!all.ok) {
    return;
  }
  let page: string = "";
  const items: ButtonItem[] = [];
  const brands = garage();
  brands.sort((a, b) => a.makerId < b.makerId ? -1 : 1);
  for (const brand of brands) {
    let name: string = brand.makerId;
    for (const maker of all.value) {
      if (maker.makerId == brand.makerId) {
        name = maker.name;
      }
    }
    items.push({
      kind: "button", id: brand.makerId, text: name, value: "" + brand.cars.length, onPress: () => {
        chooseCar(brand.cars, name, page);
      },
    });
  }
  if (items.length == 0) {
    ask({ text: text("no_car") });
    return;
  }
  const opened = openPage({ title: text("car"), columns: 2, items: items });
  if (opened.ok) {
    page = opened.value;
  }
}

// The main menu as it was: no car is driven there, and Single Player keeps the player's.
function putBack(): void {
  __var("gtts:cars::playerGarage")().rideCar(__var("main::gtengine::MSpecDB::NO_CODE64"), 0);
  __var("main::GlobalStatus::game_context").setArcadeCar(chosen);
}

function go(): void {
  chosen = __var("main::gtengine::MCarParameter")();
  chosen.deepCopy(__var("main::GlobalStatus::game_context").getArcadeCar());
  const taken = selectCar(carId);
  if (!taken.ok) {
    ask({ text: text("no_car") });
    return;
  }
  const race = launchRace({
    courseId: courseIds[course], laps: 99, opponents: [], onEnd: () => {
      if (!toTheTrack) {
        // As after a replay from the Theatre, the game goes to the main menu he came from and lets no day pass.
        __var("main::GlobalStatus::game_context").is_theater = true;
      }
      toTheTrack = false;
      putBack();
    },
  });
  if (!race.ok) {
    putBack();
    ask({ text: race.code == "invalid_car" ? text("not_here") : race.message });
    return;
  }
  toTheTrack = true;
}

function open(): void {
  const all = courses();
  if (!all.ok) {
    return;
  }
  courseIds = [];
  const names: string[] = [];
  const last = get("course");
  for (const c of all.value) {
    if (last.ok && last.value == c.courseId) {
      course = courseIds.length;
    }
    courseIds.push(c.courseId);
    names.push(c.name);
  }
  const kept = get("car");
  carId = kept.ok ? kept.value : "";
  if (carId == "") {
    const owned = garage();
    if (owned.length > 0) {
      carId = owned[0].cars[0];
    }
  }
  const opened = openPage({
    title: text("title"),
    onClose: () => {
      if (toTheReplays) {
        toTheReplays = false;
        __var("gtts:tiles::openReplays")();
      }
    },
    items: [
      { kind: "label", text: text("about") },
      { kind: "heading", text: text("from_replay") },
      {
        kind: "button", id: "replay", text: text("replays"), help: text("replays_help"), onPress: () => {
          if (!__var("gtts:events::host")("replay.saved", [""])) {
            ask({ text: text("no_replay") });
            return;
          }
          toTheReplays = true;
          closePage(page);
        },
      },
      { kind: "heading", text: text("from_car") },
      { kind: "button", id: "car", text: text("car"), value: carName(carId), onPress: () => { chooseBrand(); } },
      {
        kind: "choice", id: "course", text: text("course"), options: names, index: course, onChange: (e) => {
          course = e.index;
          set("course", courseIds[course]);
        },
      },
      { kind: "button", id: "go", text: text("go"), help: text("go_help"), onPress: () => { go(); } },
    ],
  });
  if (!opened.ok) {
    log(opened.message);
    return;
  }
  page = opened.value;
}

export function main(): void {
  const tile = registerMenuTile({ id: "photo", title: text("title"), picture: "tile" });
  if (!tile.ok) {
    log(tile.message);
  }
  on("tile_press", (press) => {
    if (press.tileId == "photo") {
      open();
    }
  });
  on("race_start", () => {
    if (toTheTrack) {
      toTheTrack = false;
      __var("gtts:events::host")("photo.open", []);
    }
  });
}
