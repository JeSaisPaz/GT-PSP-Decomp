// gtts:time: timers in the game's time, the clock of the PC, chance that is not the game's own.
type Any = any;

class Timer {
  id: int = 0;
  mod: int = -1;
  handler: Any = null;
  // Milliseconds until it is due, and between two calls; 0 for once.
  left: float = 0.0;
  every: float = 0.0;
  live: boolean = true;
}

let timers: Timer[] = [];
let count: int = 0;
let dead: int = 0;

const LONGEST: int = 86400000;

function begin(ms: Any, handler: Any, again: boolean): Any {
  const mod: int = __var("gtts:events::owner")();
  let mine: int = 0;
  let i: int = 0;
  while (i < timers.length) {
    if (timers[i].live && timers[i].mod == mod) {
      mine = mine + 1;
    }
    i = i + 1;
  }
  const checked: Any = __var("gtts:events::answer")(
      __var("gtts:events::host")("time.check", [ms, handler, again, mine]));
  if (!checked.ok) {
    return checked;
  }
  if (count == 0) {
    __var("gtts:events::onFrame")(run);
    __var("gtts:events::onStop")(stopped);
  }
  count = count + 1;
  const t: Timer = new Timer();
  t.id = count;
  t.mod = mod;
  t.handler = handler;
  t.left = checked.value[0];
  t.every = again ? checked.value[1] : 0.0;
  timers.push(t);
  return __var("gtts:events::success")(count);
}

export function after(ms: Any, handler: Any): Any {
  return begin(ms, handler, false);
}

export function every(ms: Any, handler: Any): Any {
  return begin(ms, handler, true);
}

export function cancel(id: Any): Any {
  const mod: int = __var("gtts:events::owner")();
  let i: int = 0;
  while (__var("gtts:events::isInt")(id) && i < timers.length) {
    if (timers[i].live && timers[i].id == id && timers[i].mod == mod) {
      timers[i].live = false;
      dead = dead + 1;
      return __var("gtts:events::success")(null);
    }
    i = i + 1;
  }
  return __var("gtts:events::failure")("unknown_timer", "no such timer of this mod runs");
}

function stopped(mod: int): void {
  let i: int = 0;
  while (i < timers.length) {
    if (timers[i].live && timers[i].mod == mod) {
      timers[i].live = false;
      dead = dead + 1;
    }
    i = i + 1;
  }
}

class Due {
  kind: string = "timer";
  timerId: int = 0;
}

function run(deltaMs: float): void {
  // The game's pause menu holds the race: time stands still in it, for timers as well.
  if (timers.length == 0 || __var("gtts:events::held")()) {
    return;
  }
  const size: int = timers.length;
  let i: int = 0;
  while (i < size) {
    const t: Timer = timers[i];
    if (t.live) {
      t.left = t.left - deltaMs;
      if (t.left <= 0.0) {
        if (t.every > 0.0) {
          // On the beat; one that fell behind by more than a whole round skips it.
          t.left = t.left + t.every;
          if (t.left <= 0.0) {
            t.left = t.every;
          }
        } else {
          t.live = false;
          dead = dead + 1;
        }
        const d: Due = new Due();
        d.timerId = t.id;
        __var("gtts:events::call")(t.mod, t.handler, d);
      }
    }
    i = i + 1;
  }
  if (dead > 16) {
    const left: Timer[] = [];
    i = 0;
    while (i < timers.length) {
      if (timers[i].live) {
        left.push(timers[i]);
      }
      i = i + 1;
    }
    timers = left;
    dead = 0;
  }
}

export function clock(): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("time.clock", []));
}

export function milliseconds(): int {
  return __var("main::pdiext::MSystemPatch::pcHost")("time.milliseconds", []);
}

export function random(low: Any, high: Any): int {
  return __var("main::pdiext::MSystemPatch::pcHost")("time.random", [low, high]);
}

export function randomSeed(seed: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("time.seed", [seed]));
}

export function formatTime(timeMs: Any): string {
  return __var("main::pdiext::MSystemPatch::pcHost")("time.format", [timeMs]);
}

// The game groups the digits as the player's language does.
export function formatCredits(amount: Any): string {
  const text: string = __var("main::pdiext::MSystemPatch::pcHost")("time.credits", [amount]);
  return text == "Cr. -" || amount < 0 ? text : "Cr. " + __var("main::pdiext::MMisc::GetMoneyString")(amount);
}
