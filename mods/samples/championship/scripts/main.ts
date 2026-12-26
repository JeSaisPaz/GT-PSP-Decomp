// The Sunday Cup: a podium finish in a paying race wins 50,000 credits and an AC 427 S/C.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCar, addCredits } from "gtts:career";
import { notify } from "gtts:ui";

const PODIUM: int = 3;

let won: boolean = false;
let time: string = "";

// The line of the main menu, in the game's language.
function news(language: string): string {
  if (language == "fr") {
    if (won) {
      return "Coupe du Dimanche gagnée en " + time + " : 50 000 crédits et une AC 427 S/C sont à vous !";
    }
    return "Coupe du Dimanche : finissez sur le podium d'une course primée et gagnez une AC 427 S/C.";
  }
  if (language == "es") {
    if (won) {
      return "¡Copa del Domingo ganada en " + time + "! 50 000 créditos y un AC 427 S/C son tuyos.";
    }
    return "Copa del Domingo: sube al podio en una carrera con premio y gana un AC 427 S/C.";
  }
  if (won) {
    return "Sunday Cup won in " + time + ": 50,000 credits and an AC 427 S/C are yours!";
  }
  return "Sunday Cup: finish on the podium of a paying race to win an AC 427 S/C.";
}

export function main(): void {
  on("race_end", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "race_end" && !won && payload.finished && payload.position <= PODIUM && payload.prize > 0) {
      won = true;
      time = payload.time;
      addCredits(50000);
      addCar("ac_427_sc_66");
    }
    return { ok: true, value: null };
  });
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      notify(news(payload.language));
    }
    return { ok: true, value: null };
  });
}
