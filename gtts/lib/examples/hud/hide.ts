import { hide, show } from "gtts:hud";

export function run(): GttsExampleResult {
  const shown = show("hint", [{ shape: "text", x: 240, y: 60, text: "Box this lap", align: "centre" }]);
  if (!shown.ok) {
    return { ok: false, code: shown.code, message: shown.message };
  }
  const gone = hide("hint");
  if (!gone.ok) {
    return { ok: false, code: gone.code, message: gone.message };
  }
  const wrong = hide("hint");
  if (wrong.ok || wrong.code != "unknown_id") {
    return { ok: false, code: "assertion_failed", message: "it is gone already" };
  }
  return { ok: true, value: null };
}
