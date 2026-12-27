// career_ready: before it the career answers unavailable on every page, from it on it is the player's own.
import { on } from "gtts:events";
import { log } from "gtts:devtools";
import { addCar, addCredits, credits, day } from "gtts:career";
import { addGarageCar, buyCar, currentCar, giveCar, removeGarageCar, selectCar, sellCar, setSetup, setup } from "gtts:cars";
import { launchRace } from "gtts:gameplay";

let early: int = 0;
let wrong: int = 0;
let ready: int = 0;

function count(ok: boolean, code: string): void {
  early = early + 1;
  if (ok || code !== "unavailable") {
    log("call " + early + " answered " + code);
    wrong = wrong + 1;
  }
}

function ask(): void {
  const a = credits();
  count(a.ok, a.ok ? "" : a.code);
  const b = addCredits(1000);
  count(b.ok, b.ok ? "" : b.code);
  const c = day();
  count(c.ok, c.ok ? "" : c.code);
  const d = addCar("ac_427_sc_66");
  count(d.ok, d.ok ? "" : d.code);
  const e = currentCar();
  count(e.ok, e.ok ? "" : e.code);
  const f = selectCar("ac_427_sc_66");
  count(f.ok, f.ok ? "" : f.code);
  const g = addGarageCar("ac_427_sc_66");
  count(g.ok, g.ok ? "" : g.code);
  const h = removeGarageCar("ac_427_sc_66");
  count(h.ok, h.ok ? "" : h.code);
  const i = giveCar("ac_427_sc_66");
  count(i.ok, i.ok ? "" : i.code);
  const j = buyCar("ac_427_sc_66");
  count(j.ok, j.ok ? "" : j.code);
  const k = sellCar("ac_427_sc_66", 0);
  count(k.ok, k.ok ? "" : k.code);
  const l = setup("ac_427_sc_66", 0);
  count(l.ok, l.ok ? "" : l.code);
  const m = setSetup("ac_427_sc_66", 0, { powerPercent: 110 });
  count(m.ok, m.ok ? "" : m.code);
  const n = launchRace({ courseId: "suzuka_east", laps: 1, opponents: [] });
  count(n.ok, n.ok ? "" : n.code);
}

export function main(): void {
  ask();
  on("game_start", ask);
  on("menu_open", (payload) => {
    if (payload.menuId === "BootRoot") {
      ask();
    } else if (ready == 0) {
      log("a menu before career_ready: " + payload.menuId);
    }
  });
  on("career_ready", () => {
    ready = ready + 1;
    const balance = credits();
    const today = day();
    if (balance.ok && today.ok) {
      log("ready " + ready + ": " + balance.value + " credits, day " + today.value + "; before: " + early + " calls, wrong " + wrong);
      addCredits(77);
    }
  });
}
