import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { launchChallenge } from "gtts:gameplay";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "coast", title: "Coasting", subtitle: "40 metres in 5 seconds", picture: "flag" });

  on("tile_press", () => {
    const challenge = launchChallenge({
      courseId: "suzuka_east_ps2",
      carId: "s2000_99",
      startAt: 300,
      finishAt: 340,
      startSpeedKmh: 100,
      goal: { kind: "time", value: 5 },
      failOn: ["spin", "off_track"],
      text: "Reach the 340 m mark within 5 seconds",
      onEnd: (result) => {
        log(result.finished ? "done" : `failed: ${result.reason}`);
      },
    });
    if (!challenge.ok) {
      notify(challenge.message);
    }
  });
}
