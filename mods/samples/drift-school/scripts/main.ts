// Drift School: four drift trials in lent cars. Each has its own set-up and grip, and the mod keeps its own scores:
// a trial in a lent car or with changed physics counts for no record of the game.
import { on } from "gtts:events";
import type { MenuOpenPayload, TilePressPayload } from "gtts:events";
import { launchDriftTrial } from "gtts:gameplay";
import type { CarSetup, RaceResult } from "gtts:gameplay";
import type { PhysicsSpec } from "gtts:physics";
import { getInt, setInt } from "gtts:save";
import { notify, openPage, registerMenuTile, text, updatePage } from "gtts:ui";

interface Lesson {
  id: string;
  courseId: string;
  carId: string;
  setup: CarSetup;
  physics?: PhysicsSpec;
  stars: int[]; // the points for one, two and three stars
}

const lessons: Lesson[] = [
  {
    id: "wet",
    courseId: "tsukuba_ps2",
    carId: "rx7_rs_00",
    setup: { tyresFront: "S1", tyresRear: "N1", springFront: 3, springRear: 5, traction: 0 },
    physics: { cars: [{ car: 0, grip: 0.6 }] },
    stars: [500, 2000, 5000],
  },
  {
    id: "power",
    courseId: "suzuka_east_ps2",
    carId: "ac_427_sc_66",
    setup: { tyresFront: "S2", tyresRear: "N2", traction: 0 },
    physics: { cars: [{ car: 0, grip: 0.9, power: 1.2 }] },
    stars: [500, 2500, 6000],
  },
  {
    id: "slow",
    courseId: "deepforest_ps2",
    carId: "s2000_99",
    setup: { tyresFront: "S1", tyresRear: "N1", traction: 0 },
    physics: { gameSpeed: 0.8, cars: [{ car: 0, grip: 0.8 }] },
    stars: [400, 2000, 5000],
  },
  {
    id: "road",
    courseId: "autumn_ps2",
    carId: "rx7_rs_00",
    setup: { tyresFront: "S2", tyresRear: "N2", traction: 0 },
    stars: [500, 2500, 6000],
  },
];

let open: string = "";
let news: string = ""; // for the line of the main menu, which is open only later

function best(lesson: Lesson): int {
  const kept = getInt(lesson.id);
  return kept.ok ? kept.value : 0;
}

function stars(lesson: Lesson, points: int): int {
  let count = 0;
  while (count < lesson.stars.length && points >= lesson.stars[count]) {
    count++;
  }
  return count;
}

function standing(lesson: Lesson): string {
  const points = best(lesson);
  return points == 0 ? text("none") : text("score", [`${points}`, `${stars(lesson, points)}`]);
}

function start(lesson: Lesson): void {
  const launched = launchDriftTrial({
    courseId: lesson.courseId,
    carId: lesson.carId,
    fullLap: true,
    assists: { tcs: 0, asm: false },
    playerSetup: lesson.setup,
    physics: lesson.physics,
    onEnd: (result: RaceResult): void => ended(lesson, result),
  });
  if (!launched.ok) {
    updatePage(open, { help: launched.message });
  }
}

// The trial's page is back: what its best lap was worth.
function ended(lesson: Lesson, result: RaceResult): void {
  const points = Math.floor(result.value);
  if (points <= 0) {
    news = text("nothing", [text(lesson.id)]);
  } else if (points > best(lesson)) {
    setInt(lesson.id, points);
    news = text("record", [text(lesson.id), `${points}`, `${stars(lesson, points)}`]);
  } else {
    news = text("again", [text(lesson.id), `${points}`, `${best(lesson)}`]);
  }
}

function school(): void {
  const page = openPage({
    title: text("name"),
    subtitle: text("subtitle"),
    help: text("help"),
    items: lessons.map((lesson: Lesson) => ({
      kind: "button" as const,
      id: lesson.id,
      text: text(lesson.id),
      help: text(lesson.id + "Help", lesson.stars.map((points: int): string => `${points}`)),
      value: standing(lesson),
      onPress: (): void => start(lesson),
    })),
  });
  open = page.ok ? page.value : "";
}

export function main(): void {
  registerMenuTile({ id: "school", title: text("name"), subtitle: text("tile"), picture: "marks" });
  on("menu_open", (menu: MenuOpenPayload): void => {
    if (menu.menuId == "GTTopRoot" && news != "") {
      notify(news);
      news = "";
    }
  });
  on("tile_press", (press: TilePressPayload): void => {
    if (press.tileId == "school") {
      school();
    }
  });
}
