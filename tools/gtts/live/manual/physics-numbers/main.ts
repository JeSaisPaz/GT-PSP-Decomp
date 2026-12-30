import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { carSetup, setPhysics, telemetry } from "gtts:physics";

export function main(): void {
  // On the grid: stiffer front springs, a tighter differential, and front tyres that keep their grip when they slide.
  on("race_grid", (event) => {
    const now = carSetup(0);
    if (event.replay || !now.ok) {
      return;
    }
    const spring: float = now.value.suspension?.front?.spring ?? 20000.0;
    const set = setPhysics({
      cars: [{
        car: 0,
        suspension: { front: { spring: spring * 2.0, dampingRatio: 0.7 } },
        tyres: { front: { road: { limit: [[0.0, 1.2], [10.0, 1.2]] } } },
        differential: now.value.differential?.rear != null ? { rear: { preload: 100.0, accel: 0.6 } } : {},
      }],
    });
    log(set.ok ? "tuned" : set.message);
  });

  // How far the front springs are pressed together on the grid.
  on("race_go", (event) => {
    const me = telemetry(0);
    if (!event.replay && me.ok) {
      log("front spring pressed " + Math.round(me.value.wheels[0].compression * 1000.0) + " mm");
    }
  });
}
