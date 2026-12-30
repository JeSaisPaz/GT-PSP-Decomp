import { setTyreForces } from "gtts:physics";
import type { WheelForce, WheelState } from "gtts:physics";

// A plain tyre: stiff up to 8 degrees or 10 % of slip, then it holds what it can.
function plain(wheels: WheelState[]): WheelForce[] {
  const forces: WheelForce[] = [];
  let i: int = 0;
  while (i < wheels.length) {
    const w = wheels[i];
    let along: float = w.slipRatio * 10.0;
    let across: float = w.slipAngle / 8.0;
    const both: float = Math.sqrt(along * along + across * across);
    if (both > 1.0) {
      along = along / both;
      across = across / both;
    }
    forces.push({ long: along * w.grip, lat: across * w.grip });
    i = i + 1;
  }
  return forces;
}

export function run(): GttsExampleResult {
  const done = setTyreForces(plain);
  if (!done.ok) {
    return { ok: false, code: done.code, message: done.message };
  }
  const back = setTyreForces(null);
  if (!back.ok) {
    return { ok: false, code: back.code, message: back.message };
  }
  return { ok: true, value: null };
}
