import { setView } from "gtts:camera";

export function run(): GttsExampleResult {
  // The car behind the player, as television would show it.
  const seen = setView("tv", 1);
  if (!seen.ok) {
    return { ok: false, code: seen.code, message: seen.message };
  }
  const wrong = setView("tv", 9);
  if (wrong.ok || wrong.code !== "not_found") {
    return { ok: false, code: "assertion_failed", message: "a car that is not there must be refused" };
  }
  return { ok: true, value: null };
}
