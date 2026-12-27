# Writing mods for GT Beyond

This page lists what works. `api/gtts.d.ts` declares more than that: it is the planned API, and a
script that imports anything not listed under [Scripts](#scripts) is skipped with a message.

A mod can do two things:

- **change game tables** (car prices, names, lists), from a data script that runs when you build it;
- **run scripts in the game**: react to menus and races, add tiles to the main menu, show text and
  pictures, launch races, change the career.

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

Pictures the scripts show go into `pictures/`, see [Pictures](#pictures). Every other script in `scripts/` runs in the game. Run `gtmod build` again after each change: the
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
[mods] my-mod: scripts/main.ts skipped: it uses gtts:gameplay::telemetry, which this version of GT Beyond does not provide
```

While the game runs, lines starting with `[gtts]` say what happened: each menu and race event, each
message shown and each change to the career.

### Errors

An error in a script ends the function the game was calling, and the game goes on. The mod is then off
until the next start: none of its functions is called again. The log says what went wrong and where, and
the main menu's news ticker tells the player, in the game's language:

```
[mods] my-mod: scripts/main.ts line 12: reads past the end of a list. The mod is off until the next start.
```

- What the script had already changed stays: credits added, cars given, its own variables. Change things
  last, after everything that can fail.
- Errors are: using a value that is `null`, a member or function a value does not have, an index outside a
  list, a function of the game given a value it cannot use, and an error outside any function.
- A call also ends when it runs without end (3 million steps of the script engine, about four seconds), calls
  itself more than 1000 deep, makes a text of more than 262,144 characters, or takes more than a third of the
  free memory (about 1.5 MB; an object of a class takes some 600 bytes).
- `list[i] = x` may write up to 4096 places past the end. Grow a list with `push`.
- `o.name` and `o["name"]` are the same on an object literal, except `o.size`: the number of its keys. A key it
  does not have reads as `null`.
- Dividing by zero is no error; the result is a meaningless number. A number called like a function answers
  `null`.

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

### What of TypeScript works

Scripts are checked as strict TypeScript, then compiled for the game's own script engine, which is not a
JavaScript engine. `gtmod build` refuses what the engine cannot do and names it.

**Works as in TypeScript**

| | |
| --- | --- |
| Values | `int`, `float`, `double`, texts, `boolean`, `null`, lists, object literals, `interface` and `type` |
| Flow | `if`, `while`, `do`, `for (;;)`, `break`, `continue`, early `return`, `?:` |
| Functions | arrows, closures that keep and change variables, default and optional parameters, recursion, use above the line that declares them |
| Classes | fields, constructors, `constructor(private x: int)`, methods, `extends`, `super`, `abstract`, `implements` |
| Operators | arithmetic, `**`, bit operators, `++`, `--`, comparisons of numbers and texts, `&&`, `\|\|`, `??`, `?.`, `??=`, `\|\|=`, `&&=` |
| Texts | `+` and `+=`, also with numbers, truths and `null` |
| Lists | `l[i]`, `push`, `pop`, `length` |
| Block scope | `let` and `const` of a block end with it |

**Differs**

| Code | In the game |
| --- | --- |
| `7 / 2` | `3`: between whole numbers the remainder is dropped, also for `number`. `7 / 2.0` is `3.5` |
| `int` arithmetic | 32 bits: `2000000000 + 2000000000` is `-294967296` |
| a `float` or `double` in a text | written with the game's digits: `0.5` may read `0.4999999999999999` |
| `length` of a text, and limits on texts | bytes of UTF-8: `é` is 2 |
| a missing key of an object | reads as `null`, and joins a text as `null` |
| an index outside a list | an error that switches the mod off, not `undefined` |
| `for` over a list | write `for (let i = 0; i < list.length; i++)` |

**Refused by `gtmod build`**

`for..of`, `for..in`, `switch`, template literals with `${}`, spread, destructuring, rest parameters,
labels, the comma operator, `try` and `throw`, `typeof`, `instanceof`, `in`, `delete`, `void`, `enum`,
`async`, generators, regular expressions, `get` and `set`, `static`, classes inside functions, methods
written as `{ f() {} }` (write `{ f: () => 1 }`), and `undefined` (write `null`).

There is no `Math`, `String`, `Number`, `Array`, `Object`, `Date`, `JSON`, `Map`, `Set` or `console`.
A list has no `sort`, `map`, `filter`, `find`, `indexOf`, `join`, `slice` or `splice`, and a text no
`substring`, `indexOf`, `split` or `toUpperCase`; numbers have no `toString`. A list or an object cannot
be joined into a text. An optional field of an `interface` needs a literal or class in the file that has
it (`label: null`).

### Events (`gtts:events`)

`on(event, handler)`, `once(event, handler)`, `off(id)`.

| Event | When | Payload |
| --- | --- | --- |
| `game_start` | once, after all mods are loaded | |
| `menu_open` | a menu opens (stepping back does not always count) | `menuId`, the main menu is `GTTopRoot`; `language`, the game's own: `en`, `fr` or `es` |
| `race_start` | the race screen opens, before the first race on it | |
| `race_end` | a race was finished (at the first menu after its prize), or the race screen is left without a finished race | `finished`, `position`, `time`, `prize` |
| `tile_press` | the player chose a tile of your mod on the main menu; no other mod hears of it | `tileId` |

`finished` says whether the race was run to its end; a player who quit gets `false`, `position` 0
and an empty `time`. A race given up after a finished one, on the same race screen, is not reported. `position` is 1 for first place, `time` is the race time as the result board
shows it, and `prize` is the credits the race paid. There is no per-frame event. `courseId` is always empty.

### Screen (`gtts:ui`)

`notify(message)` puts a line in the main menu's news ticker. Call it from a `menu_open` handler
of `GTTopRoot` or from `tile_press`. It answers `{ ok: false, code }` and shows nothing with `unavailable`
anywhere else, `invalid_message` for what is not a text or is blank, and `text_too_long` above 256 bytes of
UTF-8 (256 plain letters). There are no windows or text fields.

#### Tiles of the main menu

The tiles of mods are on pages of their own after the game's, eight to a page. The player opens them
with R and L, the arrows beside the tiles or the mouse. Without such a tile the main menu is the
game's own.

```ts
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "diary", title: "Diary", subtitle: "Your last races", picture: "diary" });
  on("tile_press", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "tile_press" && payload.tileId == "diary") {
      notify("Nothing written yet.");
    }
    return { ok: true, value: null };
  });
}
```

| Function | Does |
| --- | --- |
| `registerMenuTile(tile)` | adds a tile: `id`, `title` (at most 32 bytes, an accented letter takes two), `picture` and, if you like, `subtitle` (at most 40 bytes). The tooltip reads "title: subtitle" |
| `removeMenuTile(id)` | takes it away; to change a tile, remove it and register it again |
| `menuTiles()` | reads your mod's tiles, as copies |

Call them at any time, best from `main()`. A mod may have 8 tiles and only reaches its own. Tiles stand
in the order they were registered. A picture of 80 by 68, or of that shape, fills the tile. From
`tile_press` you can show a picture, launch a race with `launchRace`, or use any other function.

#### Pictures

Put PNG files into the mod's folder `pictures/`: `pictures/diary.png` is the picture `diary`. An SVG
there is drawn by `gtmod build`, which writes `pictures/diary.png` beside `pictures/diary.svg`; the
game itself never reads an SVG. Text in an SVG has to be outlines, and images in it are left out.

- A name has 1 to 32 characters of `a-z 0-9 _ . -` and begins with a letter or digit.
- A PNG has at most 2 MiB and 2048 pixels a side and is not interlaced; a mod ships at most 32. What
  breaks a rule is reported by `gtmod`, refused by the Workshop and skipped by the game with a log line.
- Make them about four times the size they are shown at, as the build does: they stay sharp on a large
  screen.

| Function | Does |
| --- | --- |
| `drawPicture({ id, picture, x, y, width, height })` | shows a picture on the open menu, on the game's screen of 480 by 272; the same `id` again moves it or changes it |
| `clearPicture(id)` | takes it away |

Call `drawPicture` from a `menu_open` or `tile_press` handler. The picture goes when the menu closes, and
one drawn on a page of tiles goes when that page is turned. It is stretched to `width` and `height` and
must lie inside the screen. A mod may show 8 pictures at once, one of them larger than 240 by 136: they
take of the little memory the game has left. In a race pictures cannot be drawn: `not_in_menu`.

Each of these functions returns `{ ok: true, value }`, or `{ ok: false, code, message }` and does nothing:

| Code | When |
| --- | --- |
| `invalid_id`, `invalid_message`, `text_too_long`, `invalid_tile`, `invalid_placement` | that value is missing, of the wrong type or out of range |
| `unknown_picture` | the mod ships no picture of this name that the game can use |
| `duplicate_tile`, `unknown_tile`, `tile_limit` | the mod has a tile of this id, has none, or has 8 already |
| `not_in_menu`, `picture_limit`, `unknown_drawing` | no menu's handler runs, too many pictures, or none is drawn as this id |

### Career (`gtts:career`)

| Function | Does |
| --- | --- |
| `credits()` | reads the credits |
| `addCredits(delta)` | adds credits (negative takes them away) |
| `day()` | reads the career day |
| `addCar(carLabel)` | puts a car in the garage, such as `ac_427_sc_66`, in its first colour |

Each returns `{ ok, value }`; test `ok` before reading `value`. These change the player's save the next
time the game saves. A call that is refused changes nothing:

| Code | When |
| --- | --- |
| `invalid_credits` | `addCredits`, for what is not a whole number, or a balance that would leave 0 to 999999999 |
| `invalid_car_id` | `addCar`, for what is not a car id (see Cars) |
| `unknown_car` | `addCar`, for a car the game does not have |
| `unavailable` | the game has no career yet, at `game_start` |

### Cars (`gtts:cars`)

A car is named by its id, the spec database label: `ac_427_sc_66`.

| Function | Does |
| --- | --- |
| `currentCar()` | reads the car the player drives: `carId` and `name`, both empty when there is none, as on the main menu after a start or after Single Player |
| `selectCar(carId)` | makes a car of the garage the one driven in the next race of Single Player |
| `addGarageCar(carId)` | puts a car in the garage, in its first colour; refused when the player owns one in some colour |
| `removeGarageCar(carId)` | takes one such car out of the garage |
| `carSpec(carId)` | reads the catalogue: price, year, maker, power, mass, sizes and more, see `api/gtts.d.ts` |
| `carPrice(carId)` | reads the price in credits |

Each returns `{ ok: true, value }`, or `{ ok: false, code, message }`:

| Code | When |
| --- | --- |
| `invalid_car_id` | the id is empty, longer than 64 characters, holds a character other than `A-Z a-z 0-9 _ . -`, or is not a text at all |
| `unknown_car` | the game has no such car |
| `car_not_in_garage` | `selectCar` and `removeGarageCar`, for a car the player does not own |
| `car_already_in_garage` | `addGarageCar`, for a car the player owns |
| `unavailable` | the game has no career yet, at `game_start`; `carSpec` and `carPrice` work there |

- `powerPs` is always in PS and `torque` always in kgfm, whatever units the player chose.
- Of a car owned in several colours, `selectCar` keeps the current one and otherwise takes the first;
  `removeGarageCar` takes the first.
- After the current car is removed there is no current car until the player or a mod selects one.
- Do not remove the player's last car: Single Player then stays closed, with the raw text
  `YOU_DONOT_HAVE_CARS`, until the player has a car again.
- The seven voucher cars (`..._sp_color`) can be added, but the game takes them back at its next start
  from a player without the voucher.

### Races (`gtts:gameplay`)

`launchRace(race)` describes a whole race in one object and takes the player to its race screen:

```ts
import { launchRace } from "gtts:gameplay";

const race = launchRace({
  courseId: "r_autumn_ps2",
  laps: 2,
  opponents: [
    { carId: "s2000_99", aiSkill: 40 },
    { carId: "viper_gts_99", aiSkill: 80, startDelaySeconds: 5 },
  ],
  prizes: [30000, 10000],
  playerCarId: "ac_427_sc_66",
});
if (!race.ok) {
  notify(race.message);
}
```

| Field | Value |
| --- | --- |
| `courseId` | the course's spec database label; a reverse layout is `r_` and the label, for courses that have one. The labels are the `code`s of `textdata/gt5m/courselist.xml` in the game |
| `laps` | 1 to 99 |
| `opponents` | at most 3, from the front of the grid; the player starts last. Each has a `carId`, an `aiSkill` from 0 to 100 and, if you like, `startDelaySeconds` up to 120 |
| `prizes` | optional: credits for places 1 to 4, each up to 99,000,000. The race pays these and nothing else; a place left out pays nothing |
| `playerCarId` | optional: a car lent for this race. It never enters the garage or the save. Without it the player drives his own |
| `startType` | optional: `grid` (standing) or `rolling` (flying, the clock starts at the line) |
| `playerStartDelaySeconds` | optional: how long the player waits at the start, up to 120 |
| `timeLimitSeconds` | optional: the race ends unfinished, without a prize, after this time, up to 3600. It runs from the moment the cars appear |
| `assists` | optional: `tcs` 0 to 10, `asm` true or false, `steeringAssist` 0 to 2, for this race only. One left out stays as the player set it |

Call it while a career menu is open, such as from a `menu_open` handler. The race starts after your
handler returns. The player can restart it, watch the replay and leave as in any single race, and
each finished run pays its prize; `race_start` and `race_end` come as usual. The race page shows
the race but does not let him change it. His options, garage and class on the course stay as they
were, and the career day goes on by one.

These change the next single race the player starts himself on the single player page, for that one
race. They can be called at any time, also from `main()`:

| Function | Does |
| --- | --- |
| `setLapLimit(laps)` | sets the laps; the game's prize money follows them |
| `setTimeLimit(seconds)` | ends the race unfinished after this time, 0 for no limit |
| `setAssists(assists)` | sets assists, as above |
| `setOpponents(opponents)` | puts 1 to 3 opponents in place of the game's, as above; one whose car cannot drive on the chosen course stays away |
| `opponents()` | reads the opponents your mod has waiting, a copy |
| `clearOpponents()` | takes them back |

Each mod has its own changes and sees only those. Where two mods set the same thing for one race,
the mod later in the list has it.

Each function returns `{ ok: true, value }`, or `{ ok: false, code, message }` and does nothing. A
missing or wrong value is refused, never passed on:

| Code | When |
| --- | --- |
| `invalid_race`, `invalid_course`, `invalid_laps`, `invalid_time_limit`, `invalid_start_type`, `invalid_assists`, `invalid_opponent`, `invalid_prize`, `invalid_car` | that part of the race is missing, of the wrong type or out of range; `invalid_car` also when no car is lent and the player has none chosen. Many race and open cars cannot drive on dirt and snow: there they answer `invalid_opponent` or `invalid_car` |
| `race_in_progress` | a race is starting, or the race screen is open |
| `wrong_menu` | the player is in the challenges, in an ad hoc session or outside the career menus |
| `unavailable` | no menu is open yet, as in `main()` and at `game_start` |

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

- An error in a file that replaces one of the game's own scripts can still end the game.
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
- Not available yet: `garageCars` of `gtts:cars`, `racePhase`, `rules`, `telemetry`, `assists` and
  `setAiDifficulty` of `gtts:gameplay`, `gtts:devtools`, `gtts:save` and the
  `gtts:unsafe/*` modules.

## Samples

| Folder in `mods/samples` | Shows |
| --- | --- |
| `welcome-message` | a line on the main menu |
| `championship` | a cup: a podium finish in a paying race wins credits and a car |
| `prize-randomizer` | a random car for every paying race you win |
| `microcar-race` | a race of its own, in a lent car |
| `trophy-room` | a tile on the main menu that shows a picture, in the game's language |
| `gameplay-tweak` | every race pays twice |
| `dev-overlay` | day, credits and races this session |
| `custom-menu-page` | a different driving tip per visit, in the game's language |
| `cheap-cobra`, `car-price-spec` | table changes |
