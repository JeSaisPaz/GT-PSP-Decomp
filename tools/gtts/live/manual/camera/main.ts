import { resetCamera, setCamera, setView } from "gtts:camera";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car } from "gtts:gameplay";

export function main(): void {
  // The race from the cockpit, its replay from a helicopter.
  on("race_grid", (event) => {
    if (!event.replay) {
      const set = setView("cockpit");
      log(set.ok ? "cockpit" : set.message);
    } else {
      resetCamera();
      log("replay from above");
    }
  });

  on("frame", (event) => {
    const me = car(0);
    if (event.place != "replay" || !me.ok) {
      return;
    }
    const at = me.value;
    setCamera({ x: at.x, y: at.y + 25.0, z: at.z + 20.0, lookX: at.x, lookY: at.y, lookZ: at.z, fov: 50.0 });
  });
}
