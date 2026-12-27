import { place } from "gtts:physics";

export function run(): GttsExampleResult {
  // Back to a place 200 m after the line.
  const back = place(0, 200);
  if (!back.ok) {
    return { ok: false, code: back.code, message: back.message };
  }
  const wrong = place(9, 0);
  if (wrong.ok || wrong.code !== "not_found") {
    return { ok: false, code: "assertion_failed", message: "a car that is not there must be refused" };
  }
  return { ok: true, value: null };
}
