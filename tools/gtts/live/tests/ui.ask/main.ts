// ui.ask: a question, answered by a press; the next one by Back, which stands for the last button.
import { on } from "gtts:events";
import type { MenuOpenPayload } from "gtts:events";
import { ask, notify } from "gtts:ui";
import type { AnswerEvent } from "gtts:ui";

let done: boolean = false;
let asked: int = 0;

function answered(event: AnswerEvent): void {
  asked = asked + 1;
  notify("answer " + asked + ": " + event.button);
  if (asked < 3) {
    ask({ title: "Live test", text: "And now?", buttons: ["Yes", "No", "Later"], onAnswer: answered });
  }
}

export function main(): void {
  on("menu_open", (payload: MenuOpenPayload): void => {
    if (payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const first = ask({ text: "Shall we?", buttons: ["Yes", "No"], onAnswer: answered });
      const second = ask({ text: "And this?" });
      const wrong = ask({ text: "" });
      if (first.ok && !second.ok && !wrong.ok) {
        notify("asked, " + second.code + ", " + wrong.code);
      }
    }
  });
}
