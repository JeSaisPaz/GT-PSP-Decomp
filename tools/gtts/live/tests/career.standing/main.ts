// career.standing: a table with the player and his opponent, nothing driven.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { defineChampionship, standing } from "gtts:career";
import type { ChampionshipSpec } from "gtts:career";

let done: boolean = false;

const CUP: ChampionshipSpec = {
  id: "cup",
  name: "Live Cup",
  rounds: [
    { courseId: "suzuka_east_ps2", laps: 1, playerCarId: "ac_427_sc_66", opponents: [{ carId: "s2000_99", aiSkill: 40 }] },
    { courseId: "r_autumn_ps2", laps: 1, playerCarId: "ac_427_sc_66", opponents: [{ carId: "s2000_99", aiSkill: 40 }] },
  ],
  points: [10, 6],
  prizes: [{ credits: 1000 }],
  drivers: ["A. Rossi"],
};

export function main(): void {
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    defineChampionship(CUP);
    const cup = standing("cup");
    if (cup.ok) {
      const table = cup.value.table;
      log(cup.value.round + "/" + cup.value.rounds + " " + cup.value.finished + ": " + table.length + " drivers, " + table[0].player + " " +
        table[0].points + ", " + table[1].name);
    }
  });
}
