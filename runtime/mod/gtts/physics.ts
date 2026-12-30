// gtts:physics inside the game's script VM: how the cars of a race drive. The work is C++ (runtime/mod/api/
// host_physics.cpp, race_physics.cpp).

type Any = any;

function told(name: string, args: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")(name, args));
}

// Whether a mod used one of these since the last race it had a hand in, and whether the race's own scripts have been
// told that this one may count for nothing (race_record.ts).
let used: boolean = false;
let guarded: boolean = false;
let watched: boolean = false;

// Whether a mod has a hand in how this race drives: it counts for no record then.
export function changed(): boolean {
  const now: Any = [];
  return __var("gtts:events::host")("physics.changed", now) as Any;
}

// Every frame. The race's scripts are all there once the cars are.
function guard(deltaMs: float): void {
  if (!used) {
    return;
  }
  const none: Any = [];
  if (!__var("gtts:events::racing")()) {
    if (guarded) {
      used = false;
      guarded = false;
    }
  } else if (!guarded && (__var("gtts:events::host")("physics.driving", none) as Any)) {
    guarded = true;
    __var("__projects__::RaceProject").load("/scripts/gtmod/race_record");
  }
}

// What changes a race, from here on or from its start.
function change(name: string, args: Any): Any {
  const done: Any = told(name, args);
  if (done.ok) {
    used = true;
    if (!watched) {
      watched = true;
      __var("gtts:events::onFrame")(guard as Any);
    }
  }
  return done;
}

// A licence test has to be passed with the car as it is.
function closed(): boolean {
  return !__var("gtts:events::racing")() || (__var("main::GlobalStatus::game_context") as Any).license_id >= 0;
}

function notHere(): Any {
  return __var("gtts:events::failure")("wrong_place", "only in a race, and not in a licence test");
}

// Whether a race would take `spec`, for the library: nothing is changed.
export function checkPhysics(spec: Any): Any {
  return told("physics.check", [spec]);
}

// For the library: `spec` holds from the start of the race whose screen is opening, for the mod `mod`.
export function startPhysics(spec: Any, mod: int): Any {
  return change("physics.set", [spec, mod]);
}

export function setPhysics(spec: Any): Any {
  if (closed()) {
    const wrong: Any = checkPhysics(spec);
    return wrong.ok ? notHere() : wrong;
  }
  return change("physics.set", [spec]);
}

export function resetPhysics(): Any {
  withoutTyres(__var("gtts:events::owner")());
  return told("physics.reset", []);
}

export function telemetry(car: Any): Any {
  return told("physics.telemetry", [car]);
}

export function carSetup(car: Any): Any {
  return told("physics.setup", [car]);
}

export function push(car: Any, x: Any, y: Any, z: Any): Any {
  return closed() ? notHere() : change("physics.push", [car, x, y, z]);
}

export function place(car: Any, distance: Any): Any {
  return closed() ? notHere() : change("physics.place", [car, distance]);
}

// ---- Forces of a mod's own for the tyres of the player's car.
class Tyres {
  mod: int = -1;
  work: Any = null;
}

// The last one's count.
let tyres: Tyres[] = [];
let asking: boolean = false;

function withoutTyres(mod: int): void {
  const left: Tyres[] = [];
  let i: int = 0;
  while (i < tyres.length) {
    if (tyres[i].mod != mod) {
      left.push(tyres[i]);
    }
    i = i + 1;
  }
  tyres = left;
}

// Every frame, before the race takes its steps: what the wheels meet goes to the mod, its forces act in these steps.
function askTyres(deltaMs: float): void {
  if (tyres.length == 0) {
    return;
  }
  if (!__var("gtts:events::racing")()) {
    tyres = [];
    return;
  }
  const t: Tyres = tyres[tyres.length - 1];
  const none: Any = [];
  const wheels: Any = __var("gtts:events::held")() ? null : __var("gtts:events::host")("physics.wheels", none);
  if (wheels == null) {
    return;
  }
  let forces: Any = null;
  if (__var("gtts:events::own")(t.mod)) {
    forces = t.work(wheels);
  }
  __var("gtts:events::own")(-1);
  const done: Any = told("physics.forces", [t.mod, forces]);
  if (!done.ok) {
    told("physics.forces", [t.mod, null]);
    withoutTyres(t.mod);
    __var("gtts:events::host")("physics.refused", [t.mod, done.message]);
  }
}

export function setTyreForces(work: Any): Any {
  const mod: int = __var("gtts:events::owner")();
  if (work == null) {
    withoutTyres(mod);
    return told("physics.forces", [mod, null]);
  }
  if (!__var("gtts:events::host")("core.callable", [work])) {
    return __var("gtts:events::failure")("invalid_value", "forces: a function is needed, or nil");
  }
  if (closed()) {
    return notHere();
  }
  const none: Any = [];
  const done: Any = change("physics.tyres", none);
  if (!done.ok) {
    return done;
  }
  withoutTyres(mod);
  const t: Tyres = new Tyres();
  t.mod = mod;
  t.work = work;
  tyres.push(t);
  if (!asking) {
    asking = true;
    __var("gtts:events::onFrame")(askTyres as Any);
    __var("gtts:events::onStop")(withoutTyres as Any);
  }
  return done;
}
