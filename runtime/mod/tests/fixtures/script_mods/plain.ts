import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

class Counter {
  seen: int = 0;
  add(n: int): void {
    this.seen = this.seen + n;
  }
}

let names: string[] = [];
let counter: Counter = new Counter();

function remember(name: string): void {
  names.push(name);
  counter.add(names.length);
}

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open") {
      remember(payload.menuId);
      let i: int = 0;
      while (i < names.length) {
        notify(names[i] + " " + counter.seen);
        i = i + 1;
      }
    }
    return { ok: true, value: null };
  });
}
