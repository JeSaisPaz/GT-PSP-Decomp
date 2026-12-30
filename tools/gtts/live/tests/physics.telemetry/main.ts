// physics.telemetry: a standing car's loads are its weight; the tyres' forces of a driving one give its acceleration,
// and in a bend that is speed times turning.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { telemetry } from "gtts:physics";
import type { CarTelemetry, WheelTelemetry } from "gtts:physics";

const DEGREE: float = 0.01745329;
let frames: int = 0;
let bends: int = 0;
let off: int = 0;
let unlike: int = 0;
let step: int = 0;
let old: CarTelemetry | nil = null;
let wheels: WheelTelemetry[] = [];
let speed: float = 0.0;

// Each answer stays as it was, whole or in parts, also when a mod has written into it.
function kept(): void {
  const now = telemetry(1);
  if (!now.ok) {
    return;
  }
  const t = now.value;
  if (old == null) {
    old = t;
    wheels = t.wheels;
    speed = t.speed;
    return;
  }
  log("kept " + (old.step < t.step && old.speed == speed && old.speed != t.speed) + " " + (old.wheels[2].spin == wheels[2].spin && wheels[2].spin != t.wheels[2].spin));
  old = null;
  // One nobody holds is written over: with a part held, a part another and a part more.
  const other = telemetry(2);
  if (!other.ok) {
    return;
  }
  const mine: any = other.value;
  const part: any = mine["wheels"][3];
  const spin: float = part["spin"];
  mine["wheels"][0] = "mine";
  mine["more"] = 1;
  const again = telemetry(2);
  log("fresh " + (part["spin"] == spin) + " " + (again.ok && again.value.wheels[0].wheelLoad > 100.0));
}

function clean(): void {
  let good: int = 0;
  let i: int = 0;
  while (i < 4) {
    const now = telemetry(2);
    if (now.ok) {
      const t: any = now.value;
      if (now.value.wheels[0].wheelLoad > 100.0 && t["more"] == null && now.value.wheels[3].surface.length > 3) {
        good = good + 1;
      }
    }
    i = i + 1;
  }
  log("clean " + good);
}

function near(a: float, b: float, by: float): boolean {
  return a - b < by && b - a < by;
}

function sideways(t: CarTelemetry): float {
  let sum: float = 0.0;
  let i: int = 0;
  while (i < 4) {
    const w = t.wheels[i];
    sum = sum + w.forceLat * Math.cos(w.steering * DEGREE) + w.forceLong * Math.sin(w.steering * DEGREE);
    i = i + 1;
  }
  return sum;
}

export function main(): void {
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place != "race") {
      return;
    }
    frames = frames + 1;
    if (frames == 300) {
      const me = telemetry(0);
      const far = telemetry(9);
      if (me.ok) {
        const t = me.value;
        const load: float = t.wheels[0].wheelLoad + t.wheels[1].wheelLoad + t.wheels[2].wheelLoad + t.wheels[3].wheelLoad;
        log("rest " + near(load, t.mass * 9.8, t.mass * 0.05) + " " + (t.speed < 0.1) + " " + t.wheels[0].surface + " " + t.wheels.length
          + " front=" + (t.diffFront != null) + " rear=" + (t.diffRear != null) + " " + (far.ok ? "" : far.code));
        step = t.step;
      }
    }
    if (frames == 1500 || frames == 1530) {
      kept();
    }
    if (frames == 1533) {
      clean();
    }
    if (frames > 1300) {
      const other = telemetry(1);
      if (!other.ok) {
        return;
      }
      const t = other.value;
      if (t.speed > 15.0 && (t.gLat > 0.5 || t.gLat < -0.5)) {
        bends = bends + 1;
        if (!near(sideways(t), t.gLat * 9.8 * t.mass, t.mass * 0.2)) {
          off = off + 1;
        }
        if (t.gLat * t.yawRate < 0.0 || !near(t.gLat * 9.8, t.speed * t.yawRate * DEGREE, 4.0)) {
          unlike = unlike + 1;
        }
      }
      if (bends == 200) {
        bends = 201;
        log("bend off=" + off + " unlike=" + (unlike < 40) + " steps=" + (t.step > step + 900));
      }
    }
  });
}
