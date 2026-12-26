# Writing mods for GT Beyond

This page lists what works. `api/gtts.d.ts` declares more than that: it is the planned API, and a
script that imports anything not listed under [Scripts](#scripts) is skipped with a message.

A mod can do two things:

- **change game tables** (car prices, names, lists), from a data script that runs when you build it;
- **run scripts in the game**: react to menus and races, show a line of text, change the career.

Mods change nothing on your game disc.

## Set up

You need GT Beyond with your game built, Rust 1.99 and Node 22. From the root of the GT-PSP-Decomp repository:

```sh
npm ci --prefix tools/adhoc
cargo build --manifest-path rust/Cargo.toml -p gtmod
alias gtmod=$PWD/rust/target/debug/gtmod
```

## Create and build

```sh
gtmod new my-mod --id my-mod --name "My Mod"
gtmod build my-mod      # compiles the scripts, writes table patches
gtmod check my-mod
gtmod pack my-mod       # a .gtmod file to share
```

A mod is a folder with `mod.toml` and `scripts/`:

```toml
id = "my-mod"
name = "My Mod"
version = "0.1.0"
author = "you"
game = "UCES01245@2.00"
api = "^1"
data_entry = "scripts/data.ts"   # only if the mod changes tables
```

Every other script in `scripts/` runs in the game. Run `gtmod build` again after each change: the
game loads what is in `build/`.

## Install

`gtmod pack my-mod`, then in GT Beyond: Workshop, "Install a mod file". On the command line, with the
`gtlauncher` program that comes with GT Beyond:

```sh
gtlauncher --install-mod my-mod
gtlauncher --enable-mod my-mod
gtlauncher --launch
```

`--launch` starts the game the launcher built from your disc. To start your own build of
`gt_native` instead, add `--game-exe <path to gt_native>`.

The game log says what happened to each mod, one line per script:

```
[mods] my-mod: scripts/main.ts loaded
[mods] my-mod: scripts/main.ts skipped: it uses gtts:cars::addGarageCar, which this version of GT Beyond does not provide
```

While the game runs, lines starting with `[gtts]` say what happened: each menu and race event, each
message shown and each change to the career.

## Scripts

Scripts are TypeScript. `main()` runs once when the game starts and subscribes to events.

```ts
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { addCredits } from "gtts:career";
import { notify } from "gtts:ui";

let bonus: int = 0;

export function main(): void {
  on("race_end", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "race_end") {
      addCredits(1000);
      bonus = bonus + 1000;
    }
    return { ok: true, value: null };
  });
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot") {
      notify("Race bonuses this session: " + bonus);
    }
    return { ok: true, value: null };
  });
}
```

### Events (`gtts:events`)

`on(event, handler)`, `once(event, handler)`, `off(id)`.

| Event | When | Payload |
| --- | --- | --- |
| `game_start` | once, after all mods are loaded | |
| `menu_open` | a menu opens (stepping back does not always count) | `menuId`, the main menu is `GTTopRoot`; `language`, the game's own: `en`, `fr` or `es` |
| `race_start` | the race screen opens, before the first race on it | |
| `race_end` | a race was finished (at the first menu after its prize), or the race screen is left without a finished race | `finished`, `position`, `time`, `prize` |

`finished` says whether the race was run to its end; a player who quit gets `false`, `position` 0
and an empty `time`. A race given up after a finished one, on the same race screen, is not reported. `position` is 1 for first place, `time` is the race time as the result board
shows it, and `prize` is the credits the race paid. There is no per-frame event. `courseId` is always empty.

### Screen (`gtts:ui`)

`notify(message)` puts a line in the main menu's news ticker. Call it from a `menu_open` handler
of `GTTopRoot`; anywhere else it does nothing. There are no windows, buttons or overlays.

### Career (`gtts:career`)

| Function | Does |
| --- | --- |
| `credits()` | reads the credits |
| `addCredits(delta)` | adds credits (negative takes them away) |
| `day()` | reads the career day |
| `addCar(carLabel)` | puts a car in the garage, such as `ac_427_sc_66`, in its first colour |

Each returns `{ ok, value }`; test `ok` before reading `value`. These change the player's save the
next time the game saves. The functions do not check their arguments: a wrong car label or an
amount that takes the credits out of range is passed to the game as it is.

## Tables

A data script runs at build time and may only import `gtts:data`:

```ts
import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  return specdbUpsert("GENERIC_CAR", "ac_427_sc_66", { price: 1000 });
}
```

`specdbUpsert`, `specdbDelete`, `xmlListUpsert`, `xmlListDelete`, `textKeySet`. See
`mods/samples/cheap-cobra` and `mods/samples/car-price-spec`.

## Limits

- **A script that goes wrong ends the game.** An index past the end of an array, or a value of the
  wrong type, crashes it. The log says which mods were loaded, not which one failed or where.
- At most 8 game scripts are loaded, across all mods.
- A script may use only the gtts functions above and what it declares itself. `require`, `eval`
  and reaching into the game's own modules are refused.
- A mod that replaces the game's own scripts (`.adc` files under `GT.VOL/`) is unsafe, whether it
  says so or not.
- A mod marked unsafe (the launcher asks you to agree) is not checked that way. Only install one
  you trust.
- Name and author have at most 100 characters, the description 4000, and none of them control
  characters. `mod.toml` and each recipe have at most 64 KiB, each file in `patches/` 4 MiB, and one
  mod changes at most 10,000 table rows. No file name holds `..`.
- The Workshop takes at most 200 versions of a mod. An update that changes a script, a picture, a
  table patch or a file under `GT.VOL/` waits until it is reviewed.
- A script's variables are lost when the game closes. There is no storage for mods yet.
- Not available yet: `gtts:cars`, `gtts:gameplay`, `gtts:devtools`, `gtts:save` and the
  `gtts:unsafe/*` modules.

## Samples

| Folder in `mods/samples` | Shows |
| --- | --- |
| `welcome-message` | a line on the main menu |
| `championship` | a cup: a podium finish in a paying race wins credits and a car |
| `prize-randomizer` | a random car for every paying race you win |
| `gameplay-tweak` | every race pays twice |
| `dev-overlay` | day, credits and races this session |
| `custom-menu-page` | a different driving tip per visit, in the game's language |
| `cheap-cobra`, `car-price-spec` | table changes |
