// physics.carSetup: giving back what was read changes nothing; one number changed is the only one that changes.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { carSetup, resetPhysics, setPhysics } from "gtts:physics";

let done: boolean = false;
let frames: int = 0;
let own: float = 0.0;

function spring(): float {
  const now = carSetup(0);
  if (!now.ok) {
    return 0.0;
  }
  const front = now.value.suspension?.front;
  return front == null || front.spring == null ? 0.0 : front.spring;
}

export function main(): void {
  on("menu_open", (e: EventPayload): void => {
    if (e.kind == "menu_open" && e.menuId == "GTTopRoot" && !done) {
      done = true;
      launchRace({ courseId: "suzuka_east_ps2", laps: 1, opponents: [{ carId: "s2000_99", aiSkill: 40 }], playerCarId: "ac_427_sc_66" });
    }
  });
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place != "race") {
      return;
    }
    frames = frames + 1;
    if (frames == 300) {
      const now = carSetup(0);
      const far = carSetup(9);
      if (!now.ok) {
        log(now.message);
        return;
      }
      own = spring();
      log("setup " + (own > 5000.0) + " back=" + setPhysics({ cars: [now.value] }).ok + " same=" + (spring() == own) + " " + (far.ok ? "" : far.code));
      // With driven rear wheels there is no differential in front.
      const none = setPhysics({ cars: [{ car: 0, differential: { front: { accel: 0.5 } } }] });
      log("front " + (now.value.differential?.front == null) + " " + (now.value.differential?.rear != null) + " " + (none.ok ? "taken" : none.code));
    }
    if (frames == 330) {
      setPhysics({ cars: [{ car: 0, suspension: { front: { spring: 50000.0 } } }] });
    }
    if (frames == 360) {
      log("stiff " + spring());
      resetPhysics();
    }
    if (frames == 390) {
      log("own " + (spring() == own));
    }
  });
}
