// The Autumn Cup: three rounds, a table that is kept in the save, and a prize car. The library draws the page, adds up
// the points and pays; the mod describes the races and opens the page from its tile.
import { defineChampionship, openChampionship, standing } from "gtts:career";
import type { Standing } from "gtts:career";
import { on } from "gtts:events";
import type { MenuOpenPayload, TilePressPayload } from "gtts:events";
import type { OpponentSpec } from "gtts:gameplay";
import { notify, registerMenuTile, text } from "gtts:ui";

const CUP: string = "autumn";

// The three others drive the same cars in every round and get quicker from round to round.
function rivals(skill: int): OpponentSpec[] {
  return [
    { carId: "s2000_99", aiSkill: skill },
    { carId: "integra_r_98", aiSkill: skill + 10 },
    { carId: "elise_111r_04", aiSkill: skill + 20 },
  ];
}

function playerPoints(cup: Standing): int {
  for (let i = 0; i < cup.table.length; i++) {
    if (cup.table[i].player) {
      return cup.table[i].points;
    }
  }
  return 0;
}

// The line of the main menu says how the cup stands.
function news(): void {
  const cup = standing(CUP);
  if (!cup.ok) {
    return;
  }
  if (cup.value.finished) {
    if (cup.value.table[0].player) {
      notify(text("won"));
    }
  } else if (cup.value.round > 0) {
    notify(text("going", ["" + cup.value.round, "" + cup.value.rounds, "" + playerPoints(cup.value)]));
  } else {
    notify(text("news"));
  }
}

export function main(): void {
  defineChampionship({
    id: CUP,
    name: text("name"),
    rounds: [
      { courseId: "autumn_ps2", laps: 2, opponents: rivals(30) },
      { courseId: "tsukuba_ps2", laps: 3, opponents: rivals(40) },
      { courseId: "deepforest_ps2", laps: 2, startType: "rolling", opponents: rivals(50) },
    ],
    points: [10, 6, 4, 2],
    prizes: [{ credits: 60000, carId: "amuse_s2000_04" }, { credits: 30000 }, { credits: 15000 }],
    drivers: ["H. Ahorn", "M. Lefort", "S. Koyo"],
    entryFee: 5000,
    allowed: { maxPowerPs: 280 },
    repeat: "always",
  });
  registerMenuTile({ id: CUP, title: text("name"), subtitle: text("tile"), picture: "cup" });
  on("tile_press", (press: TilePressPayload): void => {
    if (press.tileId == CUP) {
      openChampionship(CUP);
    }
  });
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId == "GTTopRoot") {
      news();
    }
  });
}
