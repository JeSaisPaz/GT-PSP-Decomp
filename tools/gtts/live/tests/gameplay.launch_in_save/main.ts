// A race launched while the game's own save dialog is up starts when the dialog has closed.
import { addCredits } from "gtts:career";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { launchRace } from "gtts:gameplay";

let launched: boolean = false;

export function main(): void {
  on("career_ready", () => addCredits(1));  // the game saves as the main menu opens
  on("before_save", () => {
    if (!launched) {
      launched = true;
      const race = launchRace({ courseId: "suzuka_east_ps2", laps: 1, playerCarId: "s2000_99", opponents: [] });
      log("launched in the save: " + (race.ok ? "ok" : race.code));
    }
  });
}
