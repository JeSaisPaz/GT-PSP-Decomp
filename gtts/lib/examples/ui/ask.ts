import { ask, notify } from "gtts:ui";
import type { AnswerEvent } from "gtts:ui";

function answered(event: AnswerEvent): void {
  if (event.button == 0) {
    notify("Have a good race!");
  }
}

// Call this from a handler of menu_open, tile_press or of a page.
export function run(): GttsExampleResult {
  const asked = ask({ title: "Welcome", text: "Shall we begin?", buttons: ["Yes", "No"], onAnswer: answered });
  if (!asked.ok) {
    return { ok: false, code: asked.code, message: asked.message };
  }

  const second = ask({ text: "And another one?" });
  if (second.ok || second.code !== "busy") {
    return { ok: false, code: "busy", message: "one question at a time" };
  }
  return { ok: true, value: null };
}
