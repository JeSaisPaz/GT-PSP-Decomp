import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "duel", title: "Autumn duel", subtitle: "Two rivals, two laps", picture: "flag" });

  on("tile_press", () => {
    const race = launchRace({
      courseId: "r_autumn_ps2",
      laps: 2,
      opponents: [
        { carId: "s2000_99", aiSkill: 40 },
        { carId: "viper_gts_99", aiSkill: 80, startDelaySeconds: 5 },
      ],
      prizes: [30000, 10000],
      playerCarId: "ac_427_sc_66",
      assists: { tcs: 3, asm: true },
      onEnd: (result) => {
        log(result.finished ? `finished, place ${result.position}` : `not finished: ${result.reason}`);
      },
    });
    if (!race.ok) {
      notify(race.message);
    }
  });
}
