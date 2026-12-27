import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car } from "gtts:gameplay";
import { place, push, resetPhysics, setPhysics } from "gtts:physics";

let offMs: float = 0.0;

export function main(): void {
  // Low gravity, twice the power for you, less grip for all.
  on("race_start", () => {
    const set = setPhysics({ gravity: 0.3, cars: [{ car: 0, power: 2.0 }, { car: -1, grip: 0.8 }] });
    log(set.ok ? "moon rules" : set.message);
  });

  // A hop at the start.
  on("race_go", () => {
    if (push(0, 0.0, 6.0, 0.0).ok) {
      log("hop");
    }
  });

  // Back onto the track after three seconds beside it.
  on("frame", (event) => {
    const me = car(0);
    offMs = me.ok && me.value.offTrack ? offMs + event.deltaMs : 0.0;
    if (me.ok && offMs > 3000.0) {
      place(0, me.value.distance);
      offMs = 0.0;
    }
  });

  on("race_pause", (event) => {
    if (event.paused) {
      resetPhysics();
      log("physics back to normal");
    }
  });
}
