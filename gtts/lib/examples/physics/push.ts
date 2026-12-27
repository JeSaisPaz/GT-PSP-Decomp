import { push } from "gtts:physics";

export function run(): GttsExampleResult {
  // The player's car jumps: 6 m/s upwards.
  const jumped = push(0, 0, 6, 0);
  if (!jumped.ok) {
    return { ok: false, code: jumped.code, message: jumped.message };
  }
  const wrong = push(0, 0, 500, 0);
  if (wrong.ok || wrong.code !== "invalid_value") {
    return { ok: false, code: "assertion_failed", message: "a push of 500 m/s must be refused" };
  }
  return { ok: true, value: null };
}
