import { log } from "gtts:devtools";
import { once } from "gtts:events";

enum Medal { Gold = 1, Silver, Bronze }

interface Run {
  driver: string;
  timeMs: int;
}

class Board {
  private runs: Run[] = [];

  add(driver: string, timeMs: int): void {
    this.runs.push({ driver, timeMs });
  }

  best(count: int = 3): Run[] {
    return [...this.runs].sort((a, b) => a.timeMs - b.timeMs).slice(0, count);
  }
}

function medal(place: int): string {
  switch (place) {
    case Medal.Gold:
      return "gold";
    case Medal.Silver:
      return "silver";
    case Medal.Bronze:
      return "bronze";
    default:
      return "no medal";
  }
}

export function main(): void {
  once("game_start", () => {
    const board = new Board();
    board.add("Ada", 83456);
    board.add("Bo", 81002);
    board.add("Cy", 84000);
    board.add("Dee", 99000);

    for (const [i, { driver, timeMs }] of board.best().entries()) {
      log(`${medal(i + 1)}: ${driver.toUpperCase()} ${(timeMs.toFloat() / 1000).toFixed(3)} s`);
    }

    const wins = new Map<string, int>();
    for (const name of "Bo,Ada,Bo".split(",")) {
      wins.set(name, (wins.get(name) ?? 0) + 1);
    }
    log(`wins: ${[...wins.keys()].join(", ")} / ${wins.get("Bo")}`);
    log(`whole numbers: 7 / 2 = ${7 / 2}, with a fraction ${7 / 2.0}, rounded down ${Math.floor(7 / 2.0)}`);
  });
}
