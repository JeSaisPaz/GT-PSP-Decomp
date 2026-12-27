import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { resetScene, setScene } from "gtts:scene";

export function main(): void {
  // Night: black fog that begins behind the camera, and dim light on the cars.
  on("race_start", () => {
    const set = setScene({ sun: "#404468", ambient: "#20202c", fog: "#000010", fogStart: -60.0, fogEnd: 220.0, sky: "#202848" });
    log(set.ok ? "night" : set.message);
  });

  on("race_pause", (event) => {
    if (event.paused) {
      resetScene();
      log("day again");
    }
  });
}
