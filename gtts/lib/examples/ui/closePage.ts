import { ask, closePage, openPage } from "gtts:ui";
import type { AnswerEvent, InputEvent } from "gtts:ui";

let name: string = "Ada";
let changed: boolean = false;

function written(event: InputEvent): void {
  name = event.value;
  changed = true;
}

function answered(event: AnswerEvent): void {
  if (event.button == 0) {
    closePage();
  }
}

// With onBack the page stays until closePage() is called.
function back(): void {
  if (changed) {
    ask({ text: "Leave without saving?", buttons: ["Leave", "Stay"], onAnswer: answered });
  } else {
    closePage();
  }
}

export function run(): GttsExampleResult {
  const opened = openPage({
    title: "Driver",
    items: [{ kind: "input", id: "name", text: "Name", value: name, maxLength: 16, onChange: written }],
    onBack: back,
  });
  if (!opened.ok) {
    return { ok: false, code: opened.code, message: opened.message };
  }

  const closed = closePage(opened.value);
  if (!closed.ok) {
    return { ok: false, code: closed.code, message: closed.message };
  }

  const twice = closePage(opened.value);
  if (twice.ok || twice.code !== "unknown_page") {
    return { ok: false, code: "unknown_page", message: "a page can be closed once" };
  }
  return { ok: true, value: null };
}
