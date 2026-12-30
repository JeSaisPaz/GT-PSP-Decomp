import { telemetry } from "gtts:physics";

export function run(): GttsExampleResult {
  // How hard the front left tyre works.
  const now = telemetry(0);
  if (!now.ok) {
    return { ok: false, code: now.code, message: now.message };
  }
  const tyre = now.value.wheels[0];
  if (tyre.used > 1.0) {
    return { ok: false, code: "sliding", message: "it slides at " + tyre.slipAngle + " degrees" };
  }
  const wrong = telemetry(9);
  if (wrong.ok || wrong.code !== "not_found") {
    return { ok: false, code: "assertion_failed", message: "a car that is not there must be refused" };
  }
  return { ok: true, value: null };
}
