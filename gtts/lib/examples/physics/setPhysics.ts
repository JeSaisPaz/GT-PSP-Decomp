import { setPhysics } from "gtts:physics";
import type { PhysicsSpec } from "gtts:physics";

export function run(): GttsExampleResult {
  // The moon: everything falls slowly. The player's car has half its weight, the others brake badly.
  const moon: PhysicsSpec = {
    gravity: 0.17,
    cars: [
      { car: 0, weight: 0.5 },
      { car: -1, brakes: 0.6 },
    ],
  };
  const changed = setPhysics(moon);
  if (!changed.ok) {
    return { ok: false, code: changed.code, message: changed.message };
  }
  const wrong = setPhysics({ gravity: 0 });
  if (wrong.ok || wrong.code !== "invalid_value") {
    return { ok: false, code: "assertion_failed", message: "a factor of 0 must be refused" };
  }
  return { ok: true, value: null };
}
