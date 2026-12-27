import { defineChampionship, openChampionship, standing } from "gtts:career";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  defineChampionship({
    id: "short-cup",
    name: "Short Cup",
    rounds: [
      { courseId: "suzuka_east_ps2", laps: 2, opponents: [{ carId: "s2000_99", aiSkill: 40 }] },
      { courseId: "r_autumn_ps2", laps: 2, opponents: [{ carId: "s2000_99", aiSkill: 60 }] },
    ],
    points: [10, 6],
    prizes: [{ credits: 50000, carId: "ac_427_sc_66" }, { credits: 10000 }],
    drivers: ["A. Rossi"],
    entryFee: 5000,
    allowed: { maxPowerPs: 300 },
    repeat: "always",
    onEnd: (end) => log(`${end.table[0].name} wins the cup`),
  });
  registerMenuTile({ id: "cup", title: "Short Cup", subtitle: "Two rounds, one winner", picture: "flag" });

  on("tile_press", () => {
    const now = standing("short-cup");
    if (now.ok) {
      log(`rounds driven: ${now.value.round} of ${now.value.rounds}`);
    }
    const opened = openChampionship("short-cup");
    if (!opened.ok) {
      notify(opened.message);
    }
  });
}
