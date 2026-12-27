// career.openChampionship: its page over the main menu starts the first round, whose fee is paid then; one that is left does not count.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { defineChampionship, openChampionship, standing } from "gtts:career";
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
    defineChampionship({ id: CUP.id, name: CUP.name, rounds: CUP.rounds, points: CUP.points, prizes: CUP.prizes, drivers: CUP.drivers, entryFee: 0 });
    const none = openChampionship("no-cup");
    const cup = openChampionship("cup");
    log("open " + cup.ok + ", " + (none.ok ? "no-cup" : none.code));
  });
  on("race_end", (): void => {
    const cup = standing("cup");
    if (cup.ok) {
      log("left at round " + cup.value.round);
    }
  });
}
