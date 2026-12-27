// The offer of the day: one of Halden's cars, 20 % off, once a day.
import { credits, day } from "gtts:career";
import { buyCar, carPrice, carSpec } from "gtts:cars";
import { on } from "gtts:events";
import type { TilePressPayload } from "gtts:events";
import { getInt, setInt } from "gtts:save";
import { formatCredits } from "gtts:time";
import { ask, openPage, registerMenuTile, text, updatePage } from "gtts:ui";
import type { AnswerEvent } from "gtts:ui";

const CARS: string[] = ["halden_fjord", "halden_saga", "halden_tor"];
const DISCOUNT: int = 20;

let page: string = "";

// The day the player last bought the offer, 0 for never.
function lastBought(): int {
  const kept = getInt("bought");
  return kept.ok ? kept.value : 0;
}

function buy(carId: string, price: int, today: int): void {
  const bought = buyCar(carId, 0, price);
  if (!bought.ok) {
    ask({ text: text(bought.code == "garage_full" ? "full" : "poor") });
    return;
  }
  setInt("bought", today);
  updatePage(page, {
    items: [
      { id: "buy", disabled: true, value: text("sold") },
      { id: "credits", value: money() },
    ],
  });
}

function money(): string {
  const now = credits();
  return now.ok ? formatCredits(now.value) : "";
}

function open(): void {
  const today = day();
  if (!today.ok) {
    return;
  }
  const carId = CARS[today.value % CARS.length];
  const full = carPrice(carId);
  const spec = carSpec(carId);
  if (!full.ok || !spec.ok) {
    return;
  }
  const price: int = full.value / 100 * (100 - DISCOUNT);
  const sold: boolean = lastBought() == today.value;
  const confirm = (): void => {
    if (lastBought() == today.value) {
      return;
    }
    ask({
      title: spec.value.name,
      text: text("sure", [formatCredits(price)]),
      buttons: [text("yes"), text("no")],
      onAnswer: (answer: AnswerEvent): void => {
        if (answer.button == 0) {
          buy(carId, price, today.value);
        }
      },
    });
  };
  const opened = openPage({
    title: "Halden Motors",
    subtitle: text("day", ["" + today.value]),
    background: "menu",
    focus: sold ? "car" : "buy",
    help: text("help"),
    items: [
      { kind: "heading", text: text("offer") },
      { kind: "cars", id: "car", cars: [carId], onPress: confirm },
      { kind: "button", id: "buy", text: spec.value.name, value: sold ? text("sold") : text("buy"), disabled: sold, onPress: confirm },
      { kind: "table", id: "data", rows: [
        [text("power"), spec.value.powerPs + text("ps")],
        [text("weight"), spec.value.massKg + " kg"],
        [text("dealer"), formatCredits(full.value)],
        [text("today"), formatCredits(price)],
      ] },
      { kind: "button", id: "credits", text: text("yours"), value: money(), disabled: true, onPress: (): void => {} },
    ],
  });
  if (opened.ok) {
    page = opened.value;
  }
}

export function main(): void {
  registerMenuTile({ id: "shop", title: "Halden Motors", subtitle: text("tile"), picture: "shop" });
  on("tile_press", (press: TilePressPayload): void => {
    if (press.tileId == "shop") {
      open();
    }
  });
}
