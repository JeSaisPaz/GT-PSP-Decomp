// A session report in the main menu's news ticker: day, credits, races finished and what they paid.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { credits, day } from "gtts:career";
import { notify } from "gtts:ui";

let races: int = 0;
let paid: int = 0;

function report(language: string, today: int, balance: int): string {
  if (language == "fr") {
    return "Jour " + today + ", " + balance + " crédits. Courses terminées : " + races + ", primes : " + paid + " crédits.";
  }
  if (language == "es") {
    return "Día " + today + ", " + balance + " créditos. Carreras terminadas: " + races + ", premios: " + paid + " créditos.";
  }
  return "Day " + today + ", " + balance + " credits. Races finished: " + races + ", prize money: " + paid + " credits.";
}

export function main(): void {
  on("race_end", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "race_end" && payload.finished) {
      races = races + 1;
      paid = paid + payload.prize;
    }
    return { ok: true, value: null };
  });
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      const today = day();
      const balance = credits();
      if (today.ok && balance.ok) {
        notify(report(payload.language, today.value, balance.value));
      }
    }
    return { ok: true, value: null };
  });
}
