// A tile on the page after the main menu: it counts the races won and shows a shelf of cups.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { clearPicture, drawPicture, notify, registerMenuTile, removeMenuTile } from "gtts:ui";

let cups: int = 0;
let language: string = "";

function addTile(): void {
  registerMenuTile({
    id: "trophies",
    title: language == "es" ? "Sala de trofeos" : language == "fr" ? "Salle des trophées" : "Trophy room",
    subtitle: language == "es" ? "Tus victorias" : language == "fr" ? "Vos victoires" : "Your victories",
    picture: "trophy",
  });
}

export function main(): void {
  addTile();
  on("race_end", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "race_end" && payload.position == 1) {
      cups = cups + 1;
    }
    return { ok: true, value: null };
  });
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && language != payload.language) {
      language = payload.language;
      removeMenuTile("trophies");
      addTile();
    }
    return { ok: true, value: null };
  });
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "tile_press" && payload.tileId == "trophies") {
      // A second press takes the shelf away again; turning the page does so too.
      if (!clearPicture("shelf").ok) {
        drawPicture({ id: "shelf", picture: "shelf", x: 100, y: 130, width: 280, height: 84 });
        notify((language == "es" ? "Victorias desde el inicio: " : language == "fr" ? "Victoires depuis le lancement : " : "Races won since the start: ") + cups);
      }
    }
    return { ok: true, value: null };
  });
}
