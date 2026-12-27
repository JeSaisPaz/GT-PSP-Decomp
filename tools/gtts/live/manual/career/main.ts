import { addCar, addCredits, credits, day, playerName, record, today as date } from "gtts:career";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { getInt, setInt } from "gtts:save";
import { formatCredits } from "gtts:time";
import { notify } from "gtts:ui";

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot") {
      return;
    }
    const money = credits();
    const today = day();
    if (money.ok && today.ok) {
      notify(`Day ${today.value}: ${formatCredits(money.value)}`);
    }
    const name = playerName();
    const when = date();
    const suzuka = record("suzuka_east_ps2");
    if (name.ok && when.ok && suzuka.ok) {
      log(`${name.value}, ${when.value.day}.${when.value.month}.${when.value.year}: rank ${suzuka.value.rank} on Suzuka East`);
    }
    // A welcome car, once in this career.
    const given = getInt("given");
    if (!given.ok && given.code == "not_found") {
      const car = addCar("s2000_99");
      if (car.ok) {
        setInt("given", 1);
        log("an S2000 is in your garage");
      }
    }
  });

  on("race_end", (race) => {
    if (race.finished && race.position == 1) {
      addCredits(500);
    }
  });
}
