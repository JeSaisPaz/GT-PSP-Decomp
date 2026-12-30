import { carSetup, setPhysics } from "gtts:physics";

export function run(): GttsExampleResult {
  // The front springs a fifth stiffer than the car has them.
  const now = carSetup(0);
  if (!now.ok) {
    return { ok: false, code: now.code, message: now.message };
  }
  const front = now.value.suspension?.front;
  if (front == null || front.spring == null) {
    return { ok: false, code: "assertion_failed", message: "every car has springs" };
  }
  const stiffer = setPhysics({ cars: [{ car: 0, suspension: { front: { spring: front.spring * 1.2 } } }] });
  if (!stiffer.ok) {
    return { ok: false, code: stiffer.code, message: stiffer.message };
  }
  return { ok: true, value: null };
}
