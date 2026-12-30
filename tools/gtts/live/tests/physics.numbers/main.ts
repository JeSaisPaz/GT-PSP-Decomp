// The numbers of setPhysics do what they say, by telemetry: a stiffer spring is pressed less, a locked differential keeps both
// wheels at one speed, tyres without the fall after the top hold more when they slide, and so does a magic tyre with a
// higher top; the steps are as short as told.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import type { EventPayload } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { carSetup, place, push, resetPhysics, setPhysics, telemetry } from "gtts:physics";

let done: boolean = false;
let frames: int = 0;
let steps: int = 0;
let locked: float = 0.0;
let open: float = 0.0;
let bends: int = 0;
let slide: float = 0.0;
let slides: int = 0;
let own: float = 0.0;
let flat: float = 0.0;

function pressed(car: int): float {
  const t = telemetry(car);
  return t.ok ? t.value.wheels[0].compression : 0.0;
}

// How much faster one rear wheel turns, in rad/s.
function apart(car: int): float {
  const t = telemetry(car);
  return t.ok ? Math.abs(t.value.wheels[2].spin - t.value.wheels[3].spin) : 0.0;
}

// The player's car goes sideways or nearly; what its tyres hold for each newton of load, over some frames.
function throwCar(): void {
  place(0, 300.0);
  slide = 0.0;
  slides = 0;
}
function look(): void {
  const t = telemetry(0);
  if (!t.ok || t.value.speed < 12.0) {
    return;
  }
  for (const w of t.value.wheels) {
    if (w.onGround && w.surface == "tarmac" && Math.abs(w.slipAngle) > 35.0) {
      slide = slide + Math.sqrt(w.forceLat * w.forceLat + w.forceLong * w.forceLong) / w.wheelLoad;
      slides = slides + 1;
    }
  }
}

export function main(): void {
  on("menu_open", (e: EventPayload): void => {
    if (e.kind == "menu_open" && e.menuId == "GTTopRoot" && !done) {
      done = true;
      launchRace({ courseId: "suzuka_east_ps2", laps: 3, opponents: [{ carId: "s2000_99", aiSkill: 40 }, { carId: "s2000_99", aiSkill: 40 }, { carId: "s2000_99", aiSkill: 40 }], playerCarId: "s2000_99" });
    }
  });
  on("frame", (e: EventPayload): void => {
    if (e.kind != "frame" || e.place != "race") {
      return;
    }
    frames = frames + 1;
    if (frames == 100) {
      const now = carSetup(1);
      const spring: float = now.ok ? now.value.suspension?.front?.spring ?? 0.0 : 0.0;
      const set = setPhysics({ cars: [
        { car: 1, suspension: { front: { spring: spring * 2.0 } }, differential: { rear: { preload: 5000.0, accel: 1.0, decel: 1.0 } } },
        { car: 2, differential: { rear: { preload: 0.0, accel: 0.0, decel: 0.0 } } },
      ] });
      log("set " + set.ok + " " + (spring > 5000.0));
    }
    if (frames == 400) {
      const by: float = pressed(1) / pressed(2);
      log("twice the spring, half the way: " + (by > 0.45 && by < 0.55));
    }
    if (frames > 1300 && frames < 2700) {
      const t = telemetry(1);
      if (t.ok && Math.abs(t.value.yawRate) > 8.0 && t.value.speed > 10.0) {
        locked = locked + apart(1);
        open = open + apart(2);
        bends = bends + 1;
      }
    }
    const at: int = frames - 1500;
    if (at == 0 || at == 200 || at == 400) {
      throwCar();
    }
    if (at == 5 || at == 205 || at == 405) {
      push(0, 25.0, 0.0, 0.0);
      push(0, 0.0, 0.0, 25.0);
    }
    if (at > 7 && at < 40 || at > 207 && at < 240 || at > 407 && at < 440) {
      look();
    }
    if (at == 100) {
      own = slide / slides;
      const line: float[][] = [[0.0, 1.2], [10.0, 1.2]];
      const hold: float[][] = [[0.0, 0.0], [8.0, 1.2], [90.0, 1.2]];
      const ground = { road: { limit: line, slipLat: hold } };
      log("no cliff: set " + (slides > 10) + " " + setPhysics({ cars: [{ car: 0, tyres: { front: ground, rear: ground } }] }).ok);
    }
    if (at == 300) {
      flat = slide / slides;
      log("holds more when it slides: " + (flat > own * 1.05));
      const curve = { b: 10.0, c: 1.0, d: 3.0, e: 0.0 };
      const model = { kind: "magic", long: curve, lat: curve, relaxationLat: 0.3 };
      log("magic: set " + setPhysics({ cars: [{ car: 0, tyres: { front: { model: model }, rear: { model: model } } }] }).ok);
    }
    if (at == 500) {
      log("a higher top holds more still: " + (slide / slides > flat * 1.3));
      setPhysics({ stepsPerFrame: 4 });
      const t = telemetry(0);
      steps = t.ok ? t.value.step : 0;
    }
    if (at == 520) {
      const t = telemetry(0);
      if (t.ok) {
        log("steps " + (t.value.step - steps) + " " + (t.value.stepSeconds > 0.00417 && t.value.stepSeconds < 0.00418));
      }
      setPhysics({ stepsPerFrame: 1 });
    }
    if (frames == 2700) {
      log("a lock keeps the wheels together: " + (bends > 100) + " " + (locked < open * 0.2));
      resetPhysics();
    }
  });
}
