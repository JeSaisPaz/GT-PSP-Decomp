// A script may describe a race, with a list of one, and read back the opponents it chose.
import { launchRace, opponents, setOpponents } from "gtts:gameplay";
import { notify } from "gtts:ui";

export function main(): void {
  setOpponents([{ carId: "s2000_99", aiSkill: 50 }]);
  const waiting = opponents();
  if (waiting.ok && waiting.value.length > 0) {
    const first = waiting.value[0];
    notify(first.carId + " " + first.aiSkill + " " + first.startDelaySeconds);
  }
  launchRace({ courseId: "autumn_ps2", laps: 1, opponents: [], prizes: [1000] });
}
