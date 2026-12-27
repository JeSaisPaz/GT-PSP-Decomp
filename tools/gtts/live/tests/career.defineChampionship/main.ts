// career.defineChampionship: taken once it is right; the message names the round that is wrong.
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
    const none = defineChampionship({ id: "bad", name: "Bad", rounds: [CUP.rounds[0], { courseId: "moon", laps: 1, opponents: [] }], points: [1], prizes: [] });
    const unknown = standing("cup");
    const cup = defineChampionship(CUP);
    const known = standing("cup");
    if (!none.ok && !unknown.ok && cup.ok && known.ok) {
      log(none.code + ": " + none.message + ", " + unknown.code + ", then " + known.value.rounds + " rounds");
    }
  });
}
