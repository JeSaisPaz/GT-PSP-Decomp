import { setScene } from "gtts:scene";
import type { SceneChange } from "gtts:scene";

export function run(): GttsExampleResult {
  // Thick morning fog: 120 m of sight, little light on the cars and a grey sky.
  const morning: SceneChange = { fog: "#b8bcc4", fogStart: 0, fogEnd: 120, sun: "#806850", ambient: "#606878", sky: "#a0a4b0" };
  const changed = setScene(morning);
  if (!changed.ok) {
    return { ok: false, code: changed.code, message: changed.message };
  }
  const wrong = setScene({ fog: "red" });
  if (wrong.ok || wrong.code !== "invalid_value") {
    return { ok: false, code: "assertion_failed", message: "a colour without its number must be refused" };
  }
  return { ok: true, value: null };
}
