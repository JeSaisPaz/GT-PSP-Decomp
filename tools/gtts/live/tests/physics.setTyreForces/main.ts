// physics.setTyreForces: what the function gives is what the tyres push with, in the race and at the same steps of its replay,
// where the function is not called; nil leaves it to the game, and an answer that is no forces ends it.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { push, setTyreForces, telemetry } from "gtts:physics";
import type { WheelForce, WheelState } from "gtts:physics";

let done: boolean = false;
let frames: int = 0;
let calls: int = 0;
let met: boolean = false;
let answer: string = "forces";
let steps: int[] = [];
let seen: float[] = [];
let same: int = 0;

function forces(wheels: WheelState[]): WheelForce[] | nil {
  calls = calls + 1;
  const w = wheels[0];
  met = wheels.length == 4 && w.wheelLoad > 500.0 && w.grip > 500.0 && w.surface == "tarmac";
  if (answer == "nil") {
    return null;
  }
  const lat: float = answer == "wrong" ? 1000000.0 : 700.0;
  return [{ long: 100.0, lat: lat }, { long: 100.0, lat: lat }, { long: 100.0, lat: lat }, { long: 100.0, lat: lat }];
}

function side(): float {
  const me = telemetry(0);
  return me.ok && me.value.speed > 6.0 ? me.value.wheels[0].forceLat : -1.0;
}

export function main(): void {
  on("menu_open", (e: EventPayload): void => {
    if (e.kind == "menu_open" && e.menuId == "GTTopRoot" && !done) {
      done = true;
      launchRace({ courseId: "suzuka_east_ps2", laps: 1, opponents: [{ carId: "s2000_99", aiSkill: 40 }], playerCarId: "ac_427_sc_66" });
    }
  });
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place == "menu") {
      return;
    }
    const me = telemetry(0);
    if (e.place == "replay") {
      let i: int = 0;
      while (me.ok && i < steps.length) {
        if (steps[i] == me.value.step && me.value.wheels[0].forceLat == seen[i]) {
          same = same + 1;
          if (same == steps.length) {
            log("replay same=" + same + " calls=" + (calls == 0));
          }
        }
        i = i + 1;
      }
      calls = 0;
      return;
    }
    frames = frames + 1;
    if (frames == 1400) {
      const no = setTyreForces(5 as any);
      const yes = setTyreForces(forces);
      log((no.ok ? "taken" : no.code) + " " + yes.ok);
      push(0, 20.0, 0.0, 0.0);
    }
    if (frames > 1402 && frames < 1410 && me.ok) {
      steps.push(me.value.step);
      seen.push(me.value.wheels[0].forceLat);
    }
    if (frames == 1410) {
      log("met " + met + " calls=" + calls + " side=" + side());
      answer = "nil";
    }
    if (frames == 1415) {
      log("nil: the game's own " + (side() != 700.0) + " calls=" + calls);
      answer = "wrong";
    }
    if (frames == 1420) {
      log("wrong: over calls=" + calls);
      answer = "forces";
      push(0, 20.0, 0.0, 0.0);
      setTyreForces(forces);
    }
    if (frames == 1425) {
      log("again " + side() + " " + setTyreForces(null).ok);
    }
    if (frames == 1430) {
      log("null: over " + (side() != 700.0) + " calls=" + calls);
      calls = 0;
    }
  });
}
