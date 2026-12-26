// Driving tips in the main menu's news ticker, the next one at each visit.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

const english: string[] = [
  "Tip: brake in a straight line, then turn in.",
  "Tip: look towards the exit of the corner.",
  "Tip: gentle steering keeps the tyres gripping.",
];
const french: string[] = [
  "Conseil : freinez en ligne droite, puis braquez.",
  "Conseil : regardez vers la sortie du virage.",
  "Conseil : des gestes doux au volant gardent les pneus accrochés.",
];
const spanish: string[] = [
  "Consejo: frena en línea recta y después gira.",
  "Consejo: mira hacia la salida de la curva.",
  "Consejo: con suavidad al volante los neumáticos agarran más.",
];

let visit: int = 0;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      const tip: int = visit % english.length;
      if (payload.language == "fr") {
        notify(french[tip]);
      } else if (payload.language == "es") {
        notify(spanish[tip]);
      } else {
        notify(english[tip]);
      }
      visit = visit + 1;
    }
    return { ok: true, value: null };
  });
}
