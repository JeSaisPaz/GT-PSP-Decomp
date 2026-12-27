import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { parse, stringify } from "gtts:json";
import type { JsonValue } from "gtts:json";
import { get, getInt, getObject, keys, remove, set, setInt, setObject } from "gtts:save";

interface Best {
  readonly course: string;
  readonly timeMs: int;
}

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot") {
      return;
    }
    const before = getInt("visits");
    const visits = before.ok ? before.value + 1 : 1;
    setInt("visits", visits);
    log(`visit ${visits}`);

    if (visits == 1) {
      set("driver", "Ada");
      setObject("best", { course: "suzuka_east_ps2", timeMs: 83456 });
      return;
    }
    const driver = get("driver");
    const best = getObject("best");
    if (driver.ok && best.ok) {
      const written = stringify(best.value as unknown as JsonValue);
      if (written.ok) {
        const read = parse(written.value);
        if (read.ok) {
          const lap = read.value as unknown as Best;
          log(`${driver.value}: ${lap.timeMs} on ${lap.course}`);
        }
      }
    }
    remove("driver");
    const left = keys();
    if (left.ok) {
      log(`kept: ${left.value.join(", ")}`);
    }
  });
}
