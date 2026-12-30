# Writing mods for GT Beyond

This book is for people who can program a little, and for AI assistants. It explains how mods work and shows one
working example for every part of the library.

- Every function, field, type and error code: [`api/gtts-docs.md`](../api/gtts-docs.md), generated.
- The types, for your editor: [`api/gtts.d.ts`](../api/gtts.d.ts).
- Every example below is a file that runs in the real game in this repository's live test.

**If you are an AI assistant:** use only what this book and the reference name. Do not guess functions, events,
fields or ids. A mod is TypeScript, but it does not run on Node or in a browser: read
[TypeScript in a mod](#typescript-in-a-mod) first, and check your work with `gtmod build`.

## Contents

- [Your first mod in ten minutes](#your-first-mod-in-ten-minutes)
- [How a mod runs](#how-a-mod-runs)
- [TypeScript in a mod](#typescript-in-a-mod)
- [Events](#events-gttsevents)
- [Menus, pages and texts](#menus-pages-and-texts-gttsui)
- [Career](#career-gttscareer), [cars](#cars-gttscars)
- [Races, trials and challenges](#races-trials-and-challenges-gttsgameplay), [on the course](#on-the-course-gttsgameplay)
- [Race display](#race-display-gttshud), [physics](#physics-gttsphysics), [camera](#camera-gttscamera), [scene](#scene-gttsscene)
- [Time and chance](#time-and-chance-gttstime), [input](#input-gttsinput), [storage](#storage-gttssave-and-gttsjson), [sound](#sound-gttssound)
- [Replacing the game's pictures and sounds](#replacing-the-games-pictures-and-sounds)
- [Other mods](#other-mods-gttsmods), [log](#log-gttsdevtools), [game tables](#changing-the-games-tables-gttsdata)
- [Finding faults](#finding-faults), [changing a mod while the game runs](#changing-a-mod-while-the-game-runs-gtmod-dev), [publishing](#publishing), [what a mod cannot do](#what-a-mod-cannot-do), [course ids](#course-ids)

## Your first mod in ten minutes

A mod can change the game's tables (car prices, names, new cars) when it is built, and run scripts in the game that
react to menus and races. Your game disc is never changed.

You need GT Beyond with your game built, Rust 1.99 and Node 22. From the root of this repository:

```sh
npm ci --prefix tools/adhoc
cargo build --manifest-path rust/Cargo.toml -p gtmod
alias gtmod=$PWD/rust/target/debug/gtmod
gtmod new my-first-mod --id my-first-mod --name "My First Mod"
```

A mod is a folder. `mod.toml` says who it is:

<!-- file: tools/gtts/live/manual/first/mod.toml -->
```toml
id = "my-first-mod"
name = "My First Mod"
version = "0.1.0"
author = "you"
game = "UCES01245@2.00"
api = "^1.2"
```

`api = "^1.2"` means: version 1.2 of the mod library, or a later 1.x. An older GT Beyond refuses the mod and says
which version it needs. New in 1.2 are the event `settings_open`, the page items `seek` and `icons`, `seekMusic`,
`pauseMusic`, `musicStatus` and the player's own music in `tracks()`. A mod without them may say `^1.1`.

Put this into `my-first-mod/scripts/main.ts`:

<!-- file: tools/gtts/live/manual/first/main.ts -->
```ts
import { on } from "gtts:events";
import { addCredits } from "gtts:career";
import { notify } from "gtts:ui";

let thanked: boolean = false;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && !thanked) {
      thanked = true;
      const paid = addCredits(1000);
      if (paid.ok) {
        notify(`A gift: 1000 credits. You have ${paid.value} now.`);
      }
    }
  });
}
```

Build it, then install it into a preset and start the game:

```sh
gtmod build my-first-mod          # compiles the scripts into build/
gtlauncher --install-mod my-first-mod
gtlauncher --enable-mod my-first-mod
gtlauncher --launch
```

`gtlauncher` comes with GT Beyond. `--launch` starts the game the launcher built from your disc; add
`--game-exe <gt_native>` for a build of your own. The main menu's news line shows your message. Run `gtmod build`
again after every change (and `--install-mod` again): the game loads what is in `build/`.

Or let [`gtmod dev`](#changing-a-mod-while-the-game-runs-gtmod-dev) do both at every save, in the running game.

To share it: `gtmod pack my-first-mod` writes `my-first-mod.gtmod`, which the player installs in GT Beyond under
Workshop, "Install a mod file".

`gtmod new` also writes `tsconfig.json` and `types/`, so that an editor such as VS Code shows the errors that
`gtmod build` shows.

## How a mod runs

The game loads every script of every mod once, when it starts, and calls its `main()`. After that your code runs only
when the game calls it: an event, a timer, a button of your page. Nothing runs "in the background".

`main()` and `game_start` come before the first menu: there is no career, no menu and no sound yet. Subscribe there,
and do the work in `menu_open` or later.

The career is there from `career_ready` on. The game's first menus open before the save is loaded, and until
`career_ready` the functions that read or change the career (`gtts:career`, the garage, race launches) answer
`unavailable`.

| Where the game is | What works there |
| --- | --- |
| menus | `menu_open`, `tile_press`, `settings_open`, `day_change`, `car_change`; pages, tiles, pictures, `launchRace` and the other launches |
| a race or trial | `race_grid`, `race_go`, `lap` and the other race events; `car()`, `race()`, race display, physics, camera, scene. A question can be asked while it is paused |
| a replay | the race events again, with `replay: true`; race display, camera, scene; of the physics only `gameSpeed` |
| everywhere | `frame`, timers, input, storage, sound, messages between mods, the log |

A function called where it does not work changes nothing and answers `{ ok: false, code, message }`.

**Frames.** `frame` comes once for every frame the game shows. Timers use the game's time: they stand still while a
race is paused; `frame` and `pressed()` go on.

**Time budget.** All functions of a mod together may take 2 ms of a frame. A mod that takes more on average over a
second (and at least 15 frames) is switched off. One long frame counts as 20 ms at most: loading something once is
allowed, and a mod that holds the game for 300 ms once a second is not switched off, though every player sees it.
What your call sets off in the functions of other mods counts as your time. A call into the library costs about
0.01 ms; ask once and keep the answer when you can.

**Limits of one call.** A call also ends when it runs about 3 million steps (four seconds, so an endless loop ends),
calls itself more than 1000 deep, builds a text of more than 262,144 characters, or takes more than a third of the
free memory. At most 32 game scripts are loaded, over all mods.

**Built scripts.** The game checks each built script when it starts and skips one that is not well formed; the log says
why. 0.3.0 and older could build such a script from a function whose last line is a conditional `return`, or from very
deep expressions: `gtmod build` with this version repairs it.

**Errors.** An error ends the function the game was calling; the game goes on. The mod is off until the next start:
its handlers, timers, tiles, pictures and pages are gone, and what it changed for the race is put back. What it
already changed in the career or in its storage stays, so do that last, after everything that can fail. The player
sees one line in the news ticker, the log says where:

<!-- file: tools/gtts/live/manual/error/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";

const cups: string[] = ["Autumn", "Winter"];

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      log("before");
      log(cups[2].toUpperCase()); // there is no third cup: the mod ends here
      log("never written");
    }
  });
}
```

```text
[mods] my-mod: scripts/main.ts line 10: reads past the end of a list. The mod is off until the next start.
```

Errors are: using a value that is `null`, reading past the end of a list, giving a function of the game a value it
cannot use, and an error outside any function. A library function given a wrong argument does not end the mod: it
answers `ok: false`.

**Several mods.** Mods load in the order of the launcher's mods list; their handlers run in that order. When two
change the same thing (a part of the race display, a physics factor, the laps of the next race, the music), the
later one counts, the log says so, and when it gives it back, the earlier one has it again. Each mod has its own
storage, timers, tiles and pictures and cannot reach another's.

**Results.** Most library functions answer `{ ok: true, value }` or `{ ok: false, code, message }`. Test `ok` before
you read `value`. The codes are in the reference.

## TypeScript in a mod

A mod is checked as strict TypeScript and compiled for the game's own script engine, which is not JavaScript.
`gtmod build` refuses what the engine cannot do, and says what to write instead.

Classes, `extends`, `abstract`, closures, default and optional parameters, generics, interfaces, `enum`, `switch`,
`for..of`, `for..in`, template texts, destructuring, spread, `?.` and `??` work. So do the methods of lists and texts
(`map`, `filter`, `sort`, `join`, `split`, `includes`, `toUpperCase` and the rest), `Map`, `Set`, `Math`,
`Number`, `Object.keys`, `values`, `entries`, `assign`, `Array.isArray` and `Array.from`.

<!-- file: tools/gtts/live/manual/language/main.ts -->
```ts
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
```

Where it differs from JavaScript:

| Code | In a mod |
| --- | --- |
| `7 / 2` | `3`: between whole numbers the rest is dropped. Write `a.toFloat() / b` or `7 / 2.0` for a fraction |
| `int` | a whole number of 32 bits: `2000000000 + 2000000000` is `-294967296`. `float` and `double` are fractions |
| a `float` from an `int` value | refused: write `count.toFloat()`. A literal such as `5` is fine |
| `list[i]` past the end | an error that switches the mod off, not `undefined`. `list.at(i)` answers `undefined` |
| `list[i] = x` past the end | may leave more empty places than you expect; grow a list with `push` |
| the keys of a `Map`, `Set` or object | come sorted, not in the order they were set |
| a list or object in a text | refused: join its values yourself |
| `length` of a text | counts characters; the limits of the library on texts count bytes of UTF-8 |
| `sort()` without a function | sorts texts only |

Not available: `async`, `await`, `Promise`, `setTimeout` (use [time](#time-and-chance-gttstime)), `try` and `throw`,
generators, regular expressions, `typeof`, `instanceof`, `void`, rest parameters (`...args`), labels, the comma
operator, `get` and `set`, `static`, classes inside functions, methods written `{ f() {} }` (write
`{ f: () => 1 }`), namespaces, `Date`, `JSON` (use [`gtts:json`](#storage-gttssave-and-gttsjson)), `console` (use
`log`), and `flat`. A mod has no network and no files of the PC.

A script may import `gtts:` modules and other files of its mod's `scripts` folder. `require`, `eval` and the game's
own classes are refused.

### Several files

A long script can be split. A file of `scripts/` that has a `main()` is a script, which the game starts; one without
is a part that scripts import:

<!-- file: tools/gtts/live/manual/files/pace.ts -->
```ts
export function pace(metres: number, seconds: number): string {
  return `${Math.round(metres / seconds * 3.6)} km/h`;
}
```

<!-- file: tools/gtts/live/manual/files/main.ts -->
```ts
import { log } from "gtts:devtools";
import { pace } from "./pace";

export function main(): void {
  log(pace(400.0, 12.5));
}
```

`gtmod build` puts the parts into each script that imports them, so two scripts that import the same file have a copy
of its variables each. The files of a script share one set of names: two of them cannot declare the same name at the
top level, and `as`, `* as` and `default` do not work between them. A mistake is told in the file and line it is in.

## Events (`gtts:events`)

The game tells a mod when something happens.

| Function | Does |
| --- | --- |
| `on(event, handler)` | calls `handler` every time; answers an id |
| `once(event, handler)` | calls it one time |
| `off(id)` | ends a subscription of your own |

| Event | When | What the handler gets |
| --- | --- | --- |
| `game_start` | once, after all mods are loaded | |
| `career_ready` | the save is loaded, or a new career begins; before the first menu, and again after the player loads a save | |
| `menu_open`, `menu_close` | a menu opens or is left | `menuId`; `menu_open` also `language` (`en`, `fr`, `es`) |
| `tile_press` | the player chose a tile of your mod | `tileId` |
| `settings_open` | the player pressed Settings of your mod on the game's Mods page; the button is there when your mod waits for this event. Open a page with `openPage` | |
| `frame` | every frame | `deltaMs`, `place` (`menu`, `race`, `replay`) |
| `race_start` | the race screen opens | `courseId` |
| `race_grid` | the cars stand on the course | `cars`, `laps`, `replay` |
| `race_go` | the lights are out | `replay` |
| `lap`, `sector` | a car ends a lap or a sector | `car`, `lap`, `timeMs`, `replay`; `lap` also `best`, `valid`; `sector` also `sector` |
| `overtake` | a car changes its place (one event for each of the two; none for the ghost of a time trial) | `car`, `from`, `to`, `replay` |
| `penalty` | the game punishes a car or does not count its lap; rare, single races punish nothing | `car`, `reason` (`car`, `wall`, `shortcut`, `other`), `replay` |
| `race_finish` | a car finishes | `car`, `position`, `timeMs`, `replay` |
| `race_pause` | the pause menu opens or closes | `paused` |
| `race_end` | a race was finished, after its prize; or the race screen is left without one | `finished`, `position`, `time`, `prize`, `courseId`, `owner` (your mod launched it) |
| `day_change` | a new day in the career | `day` |
| `car_change` | the player sits in another car, or in one of another colour | `carId`, `colour` |
| `before_save` | the game is about to write the career | |
| `mod_message` | another mod sent something | `from`, `name`, `data` |

`car` is 0 for the player, 1 to 3 for the others. `position` is 1 for first place; a race that was left has
`finished: false` and `position` 0. The main menu's id is `GTTopRoot`, Single Player's `TopRoot`, the race page's
`QuickArcadeRoot`; the log names every menu that opens.

<!-- file: tools/gtts/live/manual/events/main.ts -->
```ts
import { log } from "gtts:devtools";
import { off, on, once } from "gtts:events";

let visits: int = 0;

export function main(): void {
  once("game_start", () => log("the game has started"));

  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      visits = visits + 1;
      log(`main menu, visit ${visits}`);
    }
  });

  // Only the first time a menu is left.
  const first = on("menu_close", (event) => {
    log(`left ${event.menuId}`);
    if (first.ok) {
      off(first.value);
    }
  });
}
```

## Menus, pages and texts (`gtts:ui`)

### Messages, tiles and pictures

| Function | Does |
| --- | --- |
| `notify(message)` | a line in the main menu's news ticker, at most 256 bytes. Only while the main menu is open |
| `registerMenuTile(tile)` | a tile on the main menu: `id`, `title` (at most 32 bytes), optional `picture` and `subtitle` (at most 40 bytes) |
| `removeMenuTile(id)` | takes it away |
| `menuTiles()` | your tiles |
| `drawPicture({ id, picture, x, y, width, height })` | a picture over the open menu, on a screen of 480 x 272 |
| `clearPicture(id)` | takes it away |

Mods' tiles are on pages after the game's own main menu, eight to a page; the player turns with L and R. A mod may
have 8. Press one and your mod gets `tile_press`. Leave `picture` out and the tile shows a spark plug; a mod that does so needs
`api = "^1.2.1"`. A name without a picture of yours is still refused, with `unknown_picture`.

Call `drawPicture` from a `menu_open` or `tile_press` handler. The picture goes when the menu closes. A mod may show
8 at once, one of them larger than 240 x 136. In a race there are no pictures; use the [race display](#race-display-gttshud).

Pictures are PNG files in the mod's `pictures/` folder: `pictures/flag.png` is the picture `flag`. You can also put
an SVG there; `gtmod build` writes the PNG beside it (text must be outlines, images inside are left out). Names are 1
to 32 characters of `a-z 0-9 _ . -`. At most 1000 pictures, each at most 2 MiB and 2048 pixels a side, not
interlaced. Make them about four times the size you show them at; a tile is 80 x 68.

<!-- file: tools/gtts/live/manual/tile/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { clearPicture, drawPicture, menuTiles, notify, registerMenuTile, removeMenuTile } from "gtts:ui";

let presses: int = 0;

export function main(): void {
  registerMenuTile({ id: "flag", title: "Flag", subtitle: "Show the flag", picture: "flag" });
  registerMenuTile({ id: "spare", title: "Spare", picture: "flag" });
  removeMenuTile("spare");
  const tiles = menuTiles();
  if (tiles.ok) {
    log(`my tiles: ${tiles.value.map((tile) => tile.title).join(", ")}`);
  }

  on("tile_press", (event) => {
    presses = presses + 1;
    if (presses % 2 == 1) {
      drawPicture({ id: "big", picture: "flag", x: 160, y: 60, width: 160, height: 136 });
      notify("Press again to take the flag away.");
    } else {
      clearPicture("big");
    }
    log(`tile ${event.tileId}, press ${presses}`);
  });
}
```

### Pages, questions and texts

A page is a screen of your own over the menu, built from the game's own widgets: it works with pad, keyboard and
mouse, and Back closes it.

| Function | Does |
| --- | --- |
| `openPage(page)` | opens it from the next frame; its value is the page's id. Up to 8 pages may be stacked |
| `updatePage(id, changes)` | changes what `changes` names; items are found by their `id`, a new `id` is added at the end |
| `closePage(id?)` | closes it, without an id the last one you opened |
| `ask({ title?, text, buttons?, onAnswer? })` | a question with 1 to 4 buttons; `onAnswer` gets `button` from 0. Back answers the last one |
| `text(key, values?)` | your text of `texts/<language>.json`, else the English one, else the key. `{1}` to `{9}` are `values` |
| `language()` | the player's language: `en`, `fr`, `es`, `de`, `it`, `nl`, `pt` or `ru` |

A page has `title`, `items` and optionally `subtitle`, `help` (a line at the bottom), `columns` (1 to 3), `focus`
(an item's id), `background` (`"dark"`, `"menu"` or a picture), `car` (a car that turns, below), `onBack` (then you close the page yourself),
`onClose` and `onFrame`. Every item has a `kind`, and optionally `id`, `text`, `help`, `disabled`, `hidden`:

| `kind` | Is | Its fields |
| --- | --- | --- |
| `button` | a line to press | `onPress`, `value`, `picture` |
| `toggle` | a switch | `on`, `onChange({ on })` |
| `choice` | a pull-down list | `options`, `index`, `onChange({ index })` |
| `slider` | a slider | `min`, `max`, `step`, `value`, `unit`, `onChange({ value })` when it is closed |
| `input` | a text typed on the PC's keyboard | `value`, `maxLength` (at most 64), `onChange({ value })`; Enter keeps, Esc does not |
| `label`, `heading`, `gap` | text, a title, room | |
| `picture` | a picture of the mod | `picture`, `width`, `height` |
| `progress` | a bar | `value`, `max` |
| `table` | rows of texts | `rows`, `head`, `marked`, `onPress({ row })` |
| `cars` | the game's car pictures | `cars` (ids, or `{ carId, colour }`), `onPress({ carId, colour })` |
| `seek` | a bar over the whole width that left, right and the mouse move | `value`, `max`, `step`, `left`, `right`, `onChange({ value })` |
| `icons` | 1 to 8 buttons that are your pictures, in the middle | `buttons: [{ id, picture }]`, `large`, `onPress({ button })` |
| `canvas` | free drawing | `width`, `height`, `draw`: texts, rectangles, pictures. Colours are `"#rrggbb"` or `"#rrggbbaa"` |
| `map` | your picture over the whole screen with places on it | `picture`, `places`, `chosen`, `draw`, `frame`, `onPress({ place })`, `onChoose({ place })` |
| `cards` | a row of your cards, one in the middle | `cards`, `chosen`, `onPress({ card })` |

A car of a `cars` item is shown in its first colour. `{ carId, colour }` in place of its id shows that colour, a
number as `colours(carId)` of `gtts:cars` lists them, and `onPress` gets the `colour` back (0 for an id alone); a
colour the car does not have shows as the first. Both need `api = "^1.5"`. The types give `CarsItem.cars` as
`(string | ListedCar)[]`: code that reads it back as texts has to look at each entry.

A `map` is the only item of its page, such as a world map that leads to the events of a career. The page's frame covers
the top 27 dots of your picture and the lowest 21. Each place is `{ id, x, y, width, height }` in dots of the 480 x 272
screen, with a `label` written over its lowest 9 dots, a `picture` drawn over the map while it is chosen, and a `help`
for the bottom line. The arrows jump to the nearest place that way, the mouse chooses the one it stands on, and up from
the topmost place goes to the way back. `chosen` names the place to start on, and `updatePage` with another `chosen`
moves there.

A `map` can also be a page that is all your own. `frame: false` leaves out the bars with the title, the bottom line and
the button back (back on the pad still works; give the player a place to press as well). `draw` takes up to 64 shapes, as a
`canvas` does, anywhere on the screen, over the picture and under the places. A place may have a `draw` of its own, up to
16 shapes that show over all else while it is chosen: a button that lights up, or its name in a bubble. `onChoose({ place
})` tells that the player has chosen another place, for example to move a long list on with `updatePage`. Put what never
changes into the picture and write all words as texts, so that they can be in the player's language; a text with a
`width` is narrowed to fit it. These four need `api = "^1.4"`.

A `cards` item is also the only item of its page: the events of a hall side by side. Each card is `{ id, picture }`, its
picture 450 wide to 200 high, with a `title` written under the row, a `help` for the bottom line, a `badge` over its
corner, such as the trophy of the best result, and `disabled` for one that cannot be opened yet. Left, right and the
mouse's wheel bring the next card to the middle, page up and page down the fifth, and only the middle one is pressed. A
mod that opens a map or a card row needs `api = "^1.3"`.

The page's `car` is a car on the game's own car stage, which turns as in the dealership: `{ carId, colour, text }`, with
`text` a small line at its lower left. It stands over the background, or over the picture of a `map`, and under all else.
Alone it has all the room between the page's top and bottom lines; `x`, `y`, `width` (from 120) and `height` (from 60)
give it a box of its own on the 480 x 272 screen, such as the upper left corner of a tuning shop, whose items then begin
below it (an empty `canvas` keeps the room free). `updatePage(id, { car: { colour: 2 } })` paints it, another
`carId` brings another car after a moment, and `carId: ""` takes it away. A page has one car. It needs
`api = "^1.4"`.

Limits: 300 items, a table 1000 rows of 8 texts, a choice 100 options, a car list 500, a canvas or a map 64 shapes, a map 32
places of 16 shapes, a card row 200 cards; a text 256 bytes, a title 64, a label 1000. Pages open over menus only and close when the
game goes to another menu or a race.

Write what the player reads into `texts/en.json`, and the same keys into `texts/fr.json`, `texts/es.json` and so on.
The game has no Chinese (it runs in English then): Chinese letters cannot be shown. A file has at most 256 KiB and
2000 texts of 1000 bytes.

<!-- file: tools/gtts/live/manual/page/texts/en.json -->
```json
{
  "title": "Pit wall",
  "driver": "Driver",
  "sure": "Call {1} in now?",
  "called": "{1}, box this lap!"
}
```

<!-- file: tools/gtts/live/manual/page/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { ask, closePage, language, notify, openPage, registerMenuTile, text, updatePage } from "gtts:ui";

let driver: string = "Ada";
let wing: float = 5.0;

export function main(): void {
  registerMenuTile({ id: "pit", title: "Pit wall", picture: "flag" });

  on("tile_press", () => {
    const opened = openPage({
      title: text("title"),
      help: `Language: ${language()}`,
      items: [
        {
          kind: "button", id: "box", text: "Box, box", onPress: () => {
            ask({
              text: text("sure", [driver]),
              buttons: ["Yes", "No"],
              onAnswer: (answer) => {
                if (answer.button == 0) {
                  log(text("called", [driver]));
                  updatePage(page, { items: [{ id: "box", disabled: true, value: "called" }] });
                }
              },
            });
          },
        },
        { kind: "toggle", id: "rain", text: "Rain tyres ready", on: false, onChange: (event) => log(`rain tyres ${event.on}`) },
        { kind: "choice", id: "plan", text: "Plan", options: ["A", "B"], index: 0, onChange: (event) => log(`plan ${event.index}`) },
        { kind: "slider", id: "wing", text: "Front wing", min: 0.0, max: 10.0, step: 1.0, value: wing, onChange: (event) => { wing = event.value; } },
        { kind: "input", id: "driver", text: text("driver"), value: driver, maxLength: 12, onChange: (event) => { driver = event.value; } },
        { kind: "gap" },
        { kind: "table", head: ["Lap", "Time"], rows: [["1", "1'24.102"], ["2", "1'23.456"]], marked: 1 },
        { kind: "button", text: "Done", onPress: () => closePage() },
      ],
      onClose: () => notify("The pit wall is closed."),
    });
    const page = opened.ok ? opened.value : "";
  });
}
```

## Career (`gtts:career`)

| Function | Does |
| --- | --- |
| `credits()` | reads the credits |
| `addCredits(delta)` | adds (or, negative, takes) credits; answers the new balance. The game knows at most 99,000,000: adding stops there. More than the player has is not taken: `invalid_credits` |
| `setCredits(amount)` | sets them, 0 to 99,000,000 |
| `day()` | the career's day, from 1 |
| `today()` | the date behind the day: `year`, `month`, `day`, `weekday` (0 Sunday). A career begins on 1 October 2009 |
| `advanceDay(days?)` | lets days pass as after a race, 1 to 366; in the menus, `race_end` and `onEnd`, not while cars are on the track |
| `addCar(carId)` | puts a car in the garage, in its first colour, also a second one of the same kind |
| `playerName()` | the player's name, `Player` when the PC gives none |
| `history(count?)` | the player's diary, newest first, at most 100: `day`, `kind` (`race`, `garage`, `challenge`), `text`; in the menus |
| `statistics()` | `kilometres`, `earned`, `wins` (single races), `cars` |
| `challenge(id)` | a driving challenge, `A-1` to `Q-6`: `medal` (`none`, `bronze`, `silver`, `gold`), `bestTimeMs` |
| `record(courseId)` | the player on a course: `rank` (`S` to `D`), `bestTimeMs`, `driftPoints`, `driftLapPoints`; 0 for none |

What a mod changes is saved the next time the game saves (by itself at the next main menu, unless the player switched
that off). Before a mod first changes the career in a session, the save is copied to `PSP/SAVEDATA/gt_backup/` (the
last three copies are kept). Challenges, medals and records can only be read; keep your own results in `gtts:save`.

<!-- file: tools/gtts/live/manual/career/main.ts -->
```ts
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
```

### Championships

Describe a championship once, in `main()`, and open its page. The library draws the page, takes the entry fee, starts
the rounds, adds up the points, pays the prizes and keeps everything in the player's save.

| Function | Does |
| --- | --- |
| `defineChampionship(spec)` | describes one; a mod may have 16 |
| `openChampionship(id)` | opens its page, in the menus; after a round it opens by itself |
| `standing(id)` | `round` (driven so far), `rounds`, `finished` and the `table` of `name`, `points`, `player` |
| `resetChampionship(id)` | takes back what the player reached; prizes and fees stay paid |

The `spec`: `id` and `name`; `rounds`, 1 to 30 races as for `launchRace` (the first opponent of each round is the same
driver, and so on); `points` for places 1 to 4; `prizes` for places 1 to 4 of the final table, `credits`, a `carId` or
both, may be `[]`. Optional: `drivers` (names of the opponents), `entryFee` (paid with the first round), `allowed`
(`cars` and `maxPowerPs` for the player's own car; rounds that lend one with `playerCarId` do not ask), `repeat`
(`once`, the default, or `always`), `onRound` and `onEnd` (called with the standing).

<!-- file: tools/gtts/live/manual/championship/main.ts -->
```ts
import { defineChampionship, openChampionship, standing } from "gtts:career";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  defineChampionship({
    id: "short-cup",
    name: "Short Cup",
    rounds: [
      { courseId: "suzuka_east_ps2", laps: 2, opponents: [{ carId: "s2000_99", aiSkill: 40 }] },
      { courseId: "r_autumn_ps2", laps: 2, opponents: [{ carId: "s2000_99", aiSkill: 60 }] },
    ],
    points: [10, 6],
    prizes: [{ credits: 50000, carId: "ac_427_sc_66" }, { credits: 10000 }],
    drivers: ["A. Rossi"],
    entryFee: 5000,
    allowed: { maxPowerPs: 300 },
    repeat: "always",
    onEnd: (end) => log(`${end.table[0].name} wins the cup`),
  });
  registerMenuTile({ id: "cup", title: "Short Cup", subtitle: "Two rounds, one winner", picture: "flag" });

  on("tile_press", () => {
    const now = standing("short-cup");
    if (now.ok) {
      log(`rounds driven: ${now.value.round} of ${now.value.rounds}`);
    }
    const opened = openChampionship("short-cup");
    if (!opened.ok) {
      notify(opened.message);
    }
  });
}
```

- A round counts once it is driven to its end. One that is left, from the pause menu or by closing the game, is driven
  again, and nothing is lost.
- With equal points more wins count, then more second places and so on, then the better place in the last round.
- The table, fee and prizes are in the same save as credits and cars: a prize is paid once and a fee taken once. A prize
  car the garage has no room for waits on the page.
- A new version of your mod may have other rounds, points or prizes: what is driven stays. The page is in English,
  French or Spanish; give `name` in the player's language with `text()`.

## Cars (`gtts:cars`)

A car is named by its id, such as `ac_427_sc_66`. To learn the id of a car, sit in it: `car_change` and
`currentCar()` tell it.

| Function | Does |
| --- | --- |
| `currentCar()` | the car the player drives: `carId`, `name`, `colour`; empty outside Single Player |
| `selectCar(carId, colour?)` | makes a car of the garage the one of the next Single Player race; a colour needs `api = "^1.4"` |
| `addGarageCar(carId)` | puts a car in the garage, refused if the player already owns one |
| `removeGarageCar(carId)` | takes one out. After the current car is removed there is none |
| `carSpec(carId)` | `name`, `price`, `year`, `makerLabel`, `powerPs`, `massKg`, `drivetrain`, sizes and more |
| `carPrice(carId)` | the price in credits |
| `cars(filter?)` | the ids of all cars, or of those that match `maker`, `country`, `drivetrain`, `minPowerPs`, `maxPowerPs` |
| `makers()` | the brands: `makerId`, `name`, `country` |
| `colours(carId)` | the colours a car is sold in: `index` and `name` |
| `giveCar(carId, colour?)` | puts a car in the garage, free |
| `buyCar(carId, colour?, price?)` | buys as the dealer does, at the game's price unless you give one |
| `sellCar(carId, colour, price?)` | sells one car of that colour, for a quarter of its price unless you give one; never the last car |
| `dealers(day?)` | the brands at the dealers today, or on a day of the career |
| `setup(carId, colour)` | the settings an owned car is driven with, in the units of the tuning page |
| `setSetup(carId, colour, setup)` | changes the settings given, all or none; the car becomes a favourite |
| `setupLimits(carId)` | `[smallest, largest, step]` of every setting |

Power is always in PS and torque in kgfm, whatever the player chose. Do not remove the player's last car: Single
Player stays closed until there is one again. Change the garage from `menu_open` of `GTTopRoot` or later.
`carSpec`, `carPrice`, `cars`, `makers`, `colours` and `setupLimits` read the catalogue and work before
`career_ready`. A setup has the fields listed under [races](#races-trials-and-challenges-gttsgameplay).

<!-- file: tools/gtts/live/manual/cars/main.ts -->
```ts
import { addGarageCar, carPrice, cars, carSpec, colours, currentCar, removeGarageCar, selectCar } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { formatCredits } from "gtts:time";

let lent: boolean = false;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "TopRoot") { // Single Player: lend a car
      const spec = carSpec("_500_f_65");
      const price = carPrice("_500_f_65");
      if (spec.ok && price.ok) {
        const car = spec.value;
        log(`${car.name}: ${car.powerPs} PS, ${car.massKg} kg, ${car.drivetrain}, maker ${car.makerLabel}, ${formatCredits(price.value)}`);
      }
      const fiats = cars({ maker: "fiat" });
      const paints = colours("_500_f_65");
      if (fiats.ok && paints.ok) {
        log(`Fiat has ${fiats.value.length} cars; the 500 comes in ${paints.value.length} colours, first ${paints.value[0].name}`);
      }
      const added = addGarageCar("_500_f_65");
      lent = added.ok; // only a car this mod gave is taken back
      if (added.ok || added.code == "car_already_in_garage") {
        selectCar("_500_f_65");
        const mine = currentCar();
        if (mine.ok) {
          log(`you sit in the ${mine.value.name}`);
        }
      }
    } else if (event.menuId == "GTTopRoot" && lent) { // and take it back
      lent = false;
      const taken = removeGarageCar("_500_f_65");
      log(taken.ok ? "returned" : taken.code);
    }
  });
  on("car_change", (event) => log(`now in ${event.carId}`));
}
```

## Races, trials and challenges (`gtts:gameplay`)

Describe a race in one object, and the player is taken to its race page. Call a launch while a career menu is open,
for example from `tile_press` or `menu_open`; it starts after your handler returns.

| Function | Does |
| --- | --- |
| `launchRace(spec)` | a race |
| `launchTimeTrial(spec)` | a time trial: `courseId`, optional `carId`, `ghost: false` to drive without the best lap's ghost |
| `launchDriftTrial(spec)` | a drift trial: `courseId`, optional `carId`, `fullLap: true` for the whole lap, not only the drift section |
| `launchChallenge(spec)` | a challenge with a goal of your own |

A race has `courseId`, `laps` (1 to 99) and `opponents` (at most 3, from the front of the grid; the player starts
last), each with `carId`, `aiSkill` 0 to 100 and optionally `startDelaySeconds`, `colour` (0 the car's first),
`braking` and `cornering` (0 to 100, in place of `aiSkill` for late braking and fast bends), `setup`. Optional: `prizes` (credits for places 1 to 4; the race pays exactly these), `playerCarId` (a car lent for
this race, never added to the garage), `startType` (`grid`; `rolling`, a flying start; `delayed`, one after the other
five seconds apart, the front car first), `playerStartDelaySeconds`,
`timeLimitSeconds`, `rules` (`collisions: false` lets cars drive through each other; `boost` 0 to 5 speeds up the
cars behind and slows those ahead), `assists` (`tcs` 0 to 10, `asm`, `steeringAssist` 0 to
2), `playerSetup`, `physics` and `onEnd`. All four launches take `onEnd`, `assists`, `timeLimitSeconds`,
`playerSetup` and `physics`.

A course id is its label, such as `suzuka_east_ps2`; `r_autumn_ps2` is the reverse layout. `courses()` lists them;
the [course ids](#course-ids) are also at the end of this book. Car ids are listed by `cars()` in the game.

A mod's race track is `"<mod id>:<track id>"`, in reverse `"<mod id>:r_<track id>"`; name that mod in `depends` unless it
is your own. It may have several times of day, which `courses()` gives as `timesOfDay` (`id` and `name`): all four launches
and the rounds of a championship take `timeOfDay`, the id, and use the first without it. A track from A to B has one lap;
more, and a drift trial with `fullLap`, are refused with `invalid_argument`. Its time trial goes from the grid to the finish.
On these tracks an opponent that has come no 10 metres further in 60 seconds is put back on the racing line, as is any car
that fell below the road.

While the game shows a dialog of its own, as when it saves, a launched race and a page of yours wait until it has closed.
If the player's car has left the garage by then, no race starts and `onEnd` gets `reason: "left"`.

A launch from a page's button works like one from a tile. When the player leaves the race page, he is on Single Player,
not on the main menu.
A setup holds what the game's tuning page has: `tyresFront`, `tyresRear` (`N1` to `R3`), `powerPercent`,
`weightPercent`, `downforceFront`/`Rear`, ride height, springs, dampers, camber, toe and `traction`, each in the
range the game gives that car.

A challenge has a `goal` (`kind` and `value`), optional `startAt`, `finishAt` (metres along the course),
`startSpeedKmh` (the game drives until START), `laps`, `opponents`, `failOn` (`off_track`, `wall`, `car`, `spin`;
a time limit fails it too) and a `text` of at most 200 characters, shown on one line of the race page. Goals and failures count from
START on. In a challenge the game counts no win and pays no prize.

| Goal | `value` | Needs |
| --- | --- | --- |
| `time` | seconds, to `finishAt` or over the laps | |
| `position` | the place at the end | `opponents` |
| `overtakes` | places won | `opponents` |
| `speed` | km/h, reached once | |
| `stop_in_zone` | length of the zone in metres | `finishAt`, where it begins |
| `drift_points` | the game's points | runs as a drift trial |

`onEnd(result)` is called once for each run, after `race_end` and while the race screen is still open, so `notify`
does not work there: keep what you want to say and say it at the next `menu_open` of `GTTopRoot`. It gets `finished`, `position`, `timeMs`, `bestLapMs`, `order`, `value`, and
`reason` (empty, `left`, `time`, `missed`, `off_track`, `wall`, `car`, `spin`). Only the player's own car without
setup or changed physics enters his records.

<!-- file: tools/gtts/live/manual/race/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { launchRace } from "gtts:gameplay";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "duel", title: "Autumn duel", subtitle: "Two rivals, two laps", picture: "flag" });

  on("tile_press", () => {
    const race = launchRace({
      courseId: "r_autumn_ps2",
      laps: 2,
      opponents: [
        { carId: "s2000_99", aiSkill: 40 },
        { carId: "viper_gts_99", aiSkill: 80, startDelaySeconds: 5 },
      ],
      prizes: [30000, 10000],
      playerCarId: "ac_427_sc_66",
      assists: { tcs: 3, asm: true },
      onEnd: (result) => {
        log(result.finished ? `finished, place ${result.position}` : `not finished: ${result.reason}`);
      },
    });
    if (!race.ok) {
      notify(race.message);
    }
  });
}
```

A challenge:

<!-- file: tools/gtts/live/manual/challenge/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { launchChallenge } from "gtts:gameplay";
import { notify, registerMenuTile } from "gtts:ui";

export function main(): void {
  registerMenuTile({ id: "coast", title: "Coasting", subtitle: "40 metres in 5 seconds", picture: "flag" });

  on("tile_press", () => {
    const challenge = launchChallenge({
      courseId: "suzuka_east_ps2",
      carId: "s2000_99",
      startAt: 300,
      finishAt: 340,
      startSpeedKmh: 100,
      goal: { kind: "time", value: 5 },
      failOn: ["spin", "off_track"],
      text: "Reach the 340 m mark within 5 seconds",
      onEnd: (result) => {
        log(result.finished ? "done" : `failed: ${result.reason}`);
      },
    });
    if (!challenge.ok) {
      notify(challenge.message);
    }
  });
}
```

These change the next single race the player starts himself on the Single Player page, for that one race. They work
at any time, also from `main()`:

| Function | Does |
| --- | --- |
| `setLapLimit(laps)` | the laps; the game's prize money follows them |
| `setTimeLimit(seconds)` | ends the race unfinished after this time, 0 for no limit |
| `setAssists(assists)` | the driving assists |
| `setOpponents(opponents)` | 1 to 3 opponents of yours instead of the game's |
| `opponents()` | those waiting for the next race |
| `clearOpponents()` | takes them back |

Many race cars and open cars cannot drive on dirt and snow: there a launch refuses them.

## On the course (`gtts:gameplay`)

| Function | Does |
| --- | --- |
| `race()` | `courseId`, `laps`, `lap`, `cars`, `timeMs`, `phase` (`grid`, `countdown`, `racing`, `finished`), `replay`, `owner` |
| `car(index)` | car 0 is the player: `name`, `position`, `lap`, `lapTimeMs`, `bestLapMs`, `gapAheadMs`, `speedKmh`, `rpm`, `gear`, `throttle`, `brake`, `steering`, `x`, `y`, `z`, `heading`, `distance`, `offTrack`, `slip` |
| `courses()` | every course: `courseId`, `name`, `reverse`, `lengthMetres`, `surface`, `timesOfDay` |
| `endRace()` | leaves the race without a result |
| `restartRace()` | like Restart in the pause menu |
| `pauseRace(paused)` | stops the cars and the clock, or lets them go |

They answer from the moment the cars stand on the grid, also in replays; in menus they answer `unavailable`.
`distance` is in metres from the start line, on the grid behind it below 0. `gapAheadMs` is how long ago the car on the
next place was where this one is. `lengthMetres` of a course is the figure of the game's course list; a
real lap can be a few percent longer (Autumn Ring: 2950 there, about 3036 driven). `race_end` comes for trials and challenges too. A restart sends
`race_grid` again, and leaving from the pause menu sends no `race_pause` with `paused: false`. `heading` is in radians: the car looks along `x = -sin(heading)`,
`z = -cos(heading)`.

<!-- file: tools/gtts/live/manual/events-race/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, courses, race } from "gtts:gameplay";

let told: boolean = false;
let places: int = 0;

export function main(): void {
  on("race_grid", (event) => {
    log(`${event.cars} cars, laps: ${event.laps}${event.replay ? " (replay)" : ""}`);
    told = false;
    const all = courses();
    const here = race();
    if (all.ok && here.ok) {
      const course = all.value.find((each) => each.courseId == here.value.courseId);
      if (course) {
        log(`${course.name}: ${course.lengthMetres} m, ${course.surface}`);
      }
    }
  });

  on("frame", (event) => {
    if (event.place != "race" || told) {
      return;
    }
    const state = race();
    const me = car(0);
    if (state.ok && me.ok && state.value.phase == "racing") {
      told = true;
      log(`you are place ${me.value.position} of ${state.value.cars} in a ${me.value.name}`);
    }
  });

  on("overtake", (event) => {
    if (event.car == 0 && places < 3) {
      places = places + 1;
      log(`place ${event.from} -> ${event.to}`);
    }
  });
  on("lap", (event) => log(`car ${event.car}: lap ${event.lap} in ${event.timeMs} ms`));
  on("race_pause", (event) => log(event.paused ? "paused" : "resumed"));
  on("race_end", (event) => log(event.finished ? `finished, place ${event.position}` : "left the race"));
}
```

## Race display (`gtts:hud`)

Your own texts, rectangles and pictures over a race, and the game's meters hidden or moved. The screen is 480 x 272 at
every resolution. Everything goes when the race is left; it is there in the replay too.

| Function | Does |
| --- | --- |
| `show(id, shapes)` | shows texts, rectangles and pictures; the same id again replaces them. At most 32 shapes per mod |
| `hide(id)` | takes them away |
| `message(text, seconds?)` | a line where the game shows its own, 0.5 to 30 seconds, at most 200 bytes |
| `setPart(part, { visible?, x?, y? })` | hides or moves `map`, `position`, `lap`, `times`, `speed`, `tachometer`, `gear` (sideways only), `pedals`; `all` can only be hidden |
| `resetParts()` | the game's display as it was |

`show` in every frame is fine: only what changed is drawn anew. Better keep the list of shapes and change its fields
than make a new list each frame.

The game's own meters: position and lap at the top left with the map under them (to about y 135), the lap times at the
top right, and a bar from y 228 down with speed, gear and prize. The middle of the left and right edges is free. The
pause menu lies above what you show.

<!-- file: tools/gtts/live/manual/hud/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car } from "gtts:gameplay";
import { hide, message, resetParts, setPart, show } from "gtts:hud";

let paused: boolean = false;

export function main(): void {
  on("race_grid", () => {
    resetParts();
    const moved = setPart("map", { visible: false });
    log(moved.ok ? "map hidden" : moved.message);
  });

  on("race_go", () => {
    const said = message("Push!", 3.0);
    log(said.ok ? "push" : said.code);
  });

  on("race_pause", (event) => {
    paused = event.paused;
    if (paused) {
      hide("speed");
    }
  });

  on("frame", (event) => {
    const me = car(0);
    if (event.place == "menu" || paused || !me.ok) {
      return;
    }
    show("speed", [
      { shape: "rect", x: 8, y: 180, width: 92, height: 22, colour: "#000000a0" },
      { shape: "text", x: 94, y: 182, text: `${Math.round(me.value.speedKmh)} km/h`, size: 16, colour: "#ffcc00", align: "right" },
    ]);
  });
}
```

## Physics (`gtts:physics`)

Changes how the cars drive in the race that is open, from `race_start` on. It ends when the race screen is left or
your mod is switched off. It does nothing in licence tests and in races against other players. A race with changed
physics, or with a car pushed or placed, keeps no record, no drift points, no ghost and no class on the course, and its
replay can be watched but not saved, also after `resetPhysics()`. The prize money is paid. Records of your own go into
`gtts:save`.

| Function | Does |
| --- | --- |
| `setPhysics(spec)` | factors, 1 is normal, 0.1 to 10: `gravity` and `gameSpeed` for the race; `power`, `weight`, `grip`, `brakes`, `downforce` for each entry of `cars` (`car` 0 the player, -1 all). Numbers of a car: `tyres`, `suspension`, `differential`. Finer steps: `stepsPerFrame`, 1 to 8 |
| `resetPhysics()` | takes back what your mod changed |
| `push(car, x, y, z)` | adds speed in metres per second, at most 50 each; `y` is up. Not before `race_go`; a car that starts later than the others gets the last push when it is let go |
| `place(car, distance)` | puts a car on the middle of the track, standing, that many metres after the line. A car put across the line has not driven the lap |
| `telemetry(car)` | reads what the last step gave: speeds, turning, pedals, engine, and for each of the four `wheels` slip, load, forces, `grip`, how much of it is `used`, spring and damper |
| `carSetup(car)` | reads the numbers the car drives with, in the shape `setPhysics` takes: tyres and their curves, suspension, differentials |
| `setTyreForces(forces)` | your own function works out the forces of the player's tyres, once a frame |

The two that read work in replays, too, and a race stays a normal one with them. Units are metres, newtons, seconds and
degrees; to the right, forwards and up are above 0. `telemetry` for all four cars costs about 0.1 ms of the 2 ms a mod
has in a frame; reading the numbers of all their wheels about 0.4 ms. What the numbers are and where the game has them:
[physics-numbers.md](physics-numbers.md).

A factor of 2 does not make a car twice as fast: tyres limit engine and brakes. Try `grip` first. `downforce`
does nothing for a car without wings, and little for the others below 200 km/h. A replay drives
the race again from the player's inputs, so only `gameSpeed` can change there.

<!-- file: tools/gtts/live/manual/physics/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car } from "gtts:gameplay";
import { place, push, resetPhysics, setPhysics } from "gtts:physics";

let offMs: float = 0.0;

export function main(): void {
  // Low gravity, twice the power for you, less grip for all.
  on("race_start", () => {
    const set = setPhysics({ gravity: 0.3, cars: [{ car: 0, power: 2.0 }, { car: -1, grip: 0.8 }] });
    log(set.ok ? "moon rules" : set.message);
  });

  // A hop at the start.
  on("race_go", () => {
    if (push(0, 0.0, 6.0, 0.0).ok) {
      log("hop");
    }
  });

  // Back onto the track after three seconds beside it.
  on("frame", (event) => {
    const me = car(0);
    offMs = me.ok && me.value.offTrack ? offMs + event.deltaMs : 0.0;
    if (me.ok && offMs > 3000.0) {
      place(0, me.value.distance);
      offMs = 0.0;
    }
  });

  on("race_pause", (event) => {
    if (event.paused) {
      resetPhysics();
      log("physics back to normal");
    }
  });
}
```

### A car's own numbers

Read, change, give back. What a car does not have (no driven front axle, no differential there) is not in `carSetup`,
and `setPhysics` answers `not_found` for it.

<!-- file: tools/gtts/live/manual/physics-numbers/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { carSetup, setPhysics, telemetry } from "gtts:physics";

export function main(): void {
  // On the grid: stiffer front springs, a tighter differential, and front tyres that keep their grip when they slide.
  on("race_grid", (event) => {
    const now = carSetup(0);
    if (event.replay || !now.ok) {
      return;
    }
    const spring: float = now.value.suspension?.front?.spring ?? 20000.0;
    const set = setPhysics({
      cars: [{
        car: 0,
        suspension: { front: { spring: spring * 2.0, dampingRatio: 0.7 } },
        tyres: { front: { road: { limit: [[0.0, 1.2], [10.0, 1.2]] } } },
        differential: now.value.differential?.rear != null ? { rear: { preload: 100.0, accel: 0.6 } } : {},
      }],
    });
    log(set.ok ? "tuned" : set.message);
  });

  // How far the front springs are pressed together on the grid.
  on("race_go", (event) => {
    const me = telemetry(0);
    if (!event.replay && me.ok) {
      log("front spring pressed " + Math.round(me.value.wheels[0].compression * 1000.0) + " mm");
    }
  });
}
```

- `tyres.front.road.limit`, `slipLat`, `slipLong` are the game's curves: lists of 2 to 32 points `[slip, share]`. The
  "cliff" past the top is the fall of `limit` and `slipLat`; a flat end takes it away.
- `tyres.front.model = { kind: "magic", long, lat }` puts Pacejka's Magic Formula in their place, with a friction ellipse,
  `loadSensitivity` and a relaxation length in metres (`relaxationLong`, `relaxationLat`). It runs in the program, for all
  cars, at full speed.
- `setTyreForces((wheels) => forces)` is for a formula of your own: you get slip, load, speed and surface of the four wheels
  and give `{ long, lat }` in newtons for each. It is called once a frame; with `stepsPerFrame` above 1 its forces
  hold for all steps of the frame.
- `spring` and `frequency` say the same, and so do the dampers and `dampingRatio`: change one of the two.
- You may set numbers in every frame, for active springs or a differential that thinks. It costs your mod about 0.1 ms a
  car.
- Numbers outside their range are refused. Inside it no set of numbers can stop the game: a car they throw off, with a speed
  or place no car can have, goes on with the game's own numbers, and the log says so.

### Raw hooks, and how often the physics runs

**Can a mod replace a function of the game?** No. `raw_hooks` in `mod.toml` do nothing: they belonged to an old test
build that ran the PSP's code instruction by instruction. GT Beyond is compiled for the PC; there is no such
place to hook, and compiled code in a mod could do anything to a player's PC. `gtmod check` warns of
them (`W_RAW_HOOKS`). What such a hook was wanted for is there as functions: curves, the magic tyre, `setTyreForces`.
They work in Workshop mods and in replays, and stay the same when GT Beyond changes.

**How often?** 59.94 steps a second, one a frame, each 0.016683 s long, always. The PC's speed and the refresh rate of
the screen do not change that. `gameSpeed` 0.5 makes the steps half as long, `gameSpeed` 2 takes two in a frame.

**Is that enough for a tyre with memory?** For a relaxation length of 0.2 m or more, yes. Stiff springs and tyres
want more: `stepsPerFrame: 4` takes 240 steps a second. Each step costs the PC what one costs today.

Two samples show all of it: `mods/samples/telemetry-overlay` reads, `mods/samples/tyre-lab` tunes and plots.

## Camera (`gtts:camera`)

Where a race, its replay or the car at a dealer is seen from. It ends when the race screen or page is left.

| Function | Does |
| --- | --- |
| `setView(view, car?)` | the game's own cameras: `bumper`, `bonnet`, `roof`, `cockpit`, `chase`, `tv`, on you or on `car` |
| `setCamera(shot)` | your own: at `x`, `y`, `z`, looking at `lookX`, `lookY`, `lookZ` (metres, `y` up), optional `fov` 5 to 120 and `roll`. Call it every frame to move |
| `resetCamera()` | the player's view again |

At a dealer the car stands at 0, 0, 0, and the game looks at it from -9, 1.3, 0 with `fov` 21.

<!-- file: tools/gtts/live/manual/camera/main.ts -->
```ts
import { resetCamera, setCamera, setView } from "gtts:camera";
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car } from "gtts:gameplay";

export function main(): void {
  // The race from the cockpit, its replay from a helicopter.
  on("race_grid", (event) => {
    if (!event.replay) {
      const set = setView("cockpit");
      log(set.ok ? "cockpit" : set.message);
    } else {
      resetCamera();
      log("replay from above");
    }
  });

  on("frame", (event) => {
    const me = car(0);
    if (event.place != "replay" || !me.ok) {
      return;
    }
    const at = me.value;
    setCamera({ x: at.x, y: at.y + 25.0, z: at.z + 20.0, lookX: at.x, lookY: at.y, lookZ: at.z, fov: 50.0 });
  });
}
```

## Scene (`gtts:scene`)

The light on the cars and the fog of the course, until the race screen is left, in the replay too. The course carries
its light in its pictures, so `sun` and `ambient` reach the cars only. Fog covers everything but the sky, which has
its own colour: `sky` tints its picture (`"#ffffff"` leaves it, `"#404060"` makes it dark blue). The game has no rain
and no time of day.

| Function | Does |
| --- | --- |
| `setScene({ sun?, ambient?, fog?, fogStart?, fogEnd?, sky? })` | colours such as `"#ff8800"`; distances in metres, `fogEnd` 1 to 20000 |
| `resetScene()` | the course's own light, fog and sky |

A `fogStart` below 0 puts even near things into the fog: with black fog that looks like night.

Cars with a [model of their own](#changing-the-games-tables-gttsdata) turn on their head and tail lights when `sun` and
`ambient` together are dark, as in this example, and dimly at dusk (`"#666666"` with `"#262626"`). By the game's own
light they are off on every course. Fog and `sky` do not count. The game's own cars have no such lights and stay dark,
and no lamp lights the road.

<!-- file: tools/gtts/live/manual/scene/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { resetScene, setScene } from "gtts:scene";

export function main(): void {
  // Night: black fog that begins behind the camera, and dim light on the cars.
  on("race_start", () => {
    const set = setScene({ sun: "#404468", ambient: "#20202c", fog: "#000010", fogStart: -60.0, fogEnd: 220.0, sky: "#202848" });
    log(set.ok ? "night" : set.message);
  });

  on("race_pause", (event) => {
    if (event.paused) {
      resetScene();
      log("day again");
    }
  });
}
```

## Time and chance (`gtts:time`)

| Function | Does |
| --- | --- |
| `after(ms, handler)` | calls once, later; answers the timer's id. At most 64 timers |
| `every(ms, handler)` | calls again and again |
| `cancel(id)` | ends a timer |
| `clock()` | the PC's date and time |
| `milliseconds()` | game time since the start |
| `random(low, high)` | a whole number, both ends included; the game's own chance is not touched |
| `randomSeed(seed)` | makes the numbers repeatable, on every PC |
| `formatTime(ms)` | `1'23.456` |
| `formatCredits(amount)` | `Cr. 1,250,000` |

`random` and the two `format` functions answer the value itself, not a result.

<!-- file: tools/gtts/live/manual/time/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { after, cancel, clock, every, formatCredits, formatTime, milliseconds, random, randomSeed } from "gtts:time";

let started: boolean = false;
let count: int = 0;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot" || started) {
      return;
    }
    started = true;
    const before = milliseconds();

    randomSeed(7); // the same numbers on every PC
    log(`dice: ${random(1, 6)} ${random(1, 6)} ${random(1, 6)}`);
    log(`${formatTime(83456)} and ${formatCredits(1250000)}`);

    const now = clock();
    if (now.ok) {
      log(`the PC says it is ${now.value.year}`);
    }

    every(500, (timer) => {
      count = count + 1;
      log(`tick ${count}`);
      if (count == 3) {
        cancel(timer.timerId);
      }
    });
    after(2000, () => log(`two seconds are over: ${milliseconds() - before >= 2000}`));
  });
}
```

## Input (`gtts:input`)

The player's keyboard, mouse and controllers, with his own settings.

| Function | Does |
| --- | --- |
| `pressed(button)` | true for the one frame a button goes down: `up`, `down`, `left`, `right`, `accept`, `back`, `triangle`, `square`, `l`, `r`, `start`, `select` |
| `held(button)` | true while it is down |
| `axis(name)` | `steering` -1 to 1, `throttle` and `brake` 0 to 1 |
| `key(name)` | a key of the keyboard the game leaves free, such as `"f5"` or `"k"` |
| `vibrate(strength, ms)` | strength 0 to 1, at most 5000 ms |

These answer the value itself, except `vibrate`. In a menu the game reacts to the same press, so use a button the
menu leaves alone.

<!-- file: tools/gtts/live/manual/input/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { axis, held, key, pressed, vibrate } from "gtts:input";

export function main(): void {
  on("frame", (event) => {
    if (event.place == "menu" && pressed("square")) {
      const shook = vibrate(0.5, 200);
      log(`square, ${held("square") ? "held" : "let go"}, vibration ${shook.ok}`);
      log(`F5 down: ${key("f5")}, throttle ${axis("throttle")}`);
    }
  });
}
```

## Storage (`gtts:save` and `gtts:json`)

What a mod remembers, under its own keys, apart for every mod and every preset. Variables are lost when the game
closes; storage is not.

| Function | Does |
| --- | --- |
| `get(key)`, `set(key, value)` | a text |
| `getInt(key)`, `setInt(key, value)` | a whole number |
| `getObject(key)`, `setObject(key, value)` | maps and lists of texts, numbers, true, false and null |
| `remove(key)` | forgets one |
| `keys()` | your keys, sorted |
| `stringify(value)`, `parse(text)` | (`gtts:json`) a JSON text of such values, and back. Give the result of `parse` its type with `as` |

A key is a text of 1 to 128 bytes without control characters: `a` to `z`, digits and signs take one byte each, `é` two,
other scripts and emoji up to four. All mods of a preset share 4 MiB; over that, `set` answers `full`. A missing key
answers `not_found`. The storage is written when the game saves and when it closes, in one step, to `PSP/SAVEDATA/gtts_save.dat` of the
preset. It stays while the mod is removed. A preset whose career was deleted starts with empty storage. It is written
at closing even when the player did not save the career: do not take it as proof that a car you gave is still there.
To know whether he owns a car, `setup(carId, colour)` answers `car_not_in_garage` for a colour he does not own.

<!-- file: tools/gtts/live/manual/save/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { parse, stringify } from "gtts:json";
import type { JsonValue } from "gtts:json";
import { get, getInt, getObject, keys, remove, set, setInt, setObject } from "gtts:save";

interface Best {
  readonly course: string;
  readonly timeMs: int;
}

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot") {
      return;
    }
    const before = getInt("visits");
    const visits = before.ok ? before.value + 1 : 1;
    setInt("visits", visits);
    log(`visit ${visits}`);

    if (visits == 1) {
      set("driver", "Ada");
      setObject("best", { course: "suzuka_east_ps2", timeMs: 83456 });
      return;
    }
    const driver = get("driver");
    const best = getObject("best");
    if (driver.ok && best.ok) {
      const written = stringify(best.value as unknown as JsonValue);
      if (written.ok) {
        const read = parse(written.value);
        if (read.ok) {
          const lap = read.value as unknown as Best;
          log(`${driver.value}: ${lap.timeMs} on ${lap.course}`);
        }
      }
    }
    remove("driver");
    const left = keys();
    if (left.ok) {
      log(`kept: ${left.value.join(", ")}`);
    }
  });
}
```

## Settings of your mod

The game has a page Mods, behind its tile on the second page of the main menu. The player sees his mods there and
switches them on and off. A mod that waits for the event `settings_open` has a button Settings there; the event comes
when it is pressed, and you open a page of your own. Keep what the player chose in `gtts:save`.

<!-- file: tools/gtts/live/manual/settings/main.ts -->
```ts
import { day } from "gtts:career";
import { on } from "gtts:events";
import { getInt, setInt } from "gtts:save";
import { notify, openPage } from "gtts:ui";

let greets: boolean = true;

export function main(): void {
  on("career_ready", () => {
    const kept = getInt("greets");
    greets = !kept.ok || kept.value == 1;
  });
  on("menu_open", (event) => {
    const today = day();
    if (event.menuId == "GTTopRoot" && greets && today.ok) {
      notify(`Good morning, it is day ${today.value}`);
    }
  });
  // The player pressed Settings of this mod on the page Mods.
  on("settings_open", () => {
    openPage({
      title: "Morning greeting",
      items: [
        { kind: "toggle", text: "Greet me in the main menu", on: greets, onChange: (event) => {
          greets = event.on;
          setInt("greets", greets ? 1 : 0);
          notify(greets ? "I will greet you" : "I will be quiet");
        } },
      ],
    });
  });
}
```

## Sound (`gtts:sound`)

The game's effects and music, and your own files.

| Function | Does |
| --- | --- |
| `playSound(name, volume?)` | an effect of the game (`ok`, `cancel`, `cursor`, `start`, `return`, `coin`, `count_s`, `count_d`) or `"sounds/<file>"`; answers an id |
| `stopSound(id)` | stops your file; game effects cannot be stopped |
| `playMusic(track, { loop?, fadeMs?, volume? })` | a track of `tracks()` or your file, in place of the game's; it repeats unless `loop` is false |
| `seekMusic(seconds)` | go to a place in your music |
| `stopMusic(fadeMs?)` | the game's music comes back |
| `pauseMusic(paused)`, `musicStatus()` | hold your music; where it stands: `track`, `paused`, `heard`, `position` and `duration` in seconds |
| `tracks()` | the game's music, then the player's own OGG, WAV and FLAC files (folder `music` in his data folder): `track`, `title`, `artist`, `own` (true for a file of the player's) |

Your files are `sounds/<name>.wav` (PCM) or `.ogg` (Vorbis), mono or stereo, 8000 to 96000 Hz, at most 16 MiB each and
64 in all; an effect may be 60 seconds long. Recordings for a car's engine lie in `sounds/engine/` and are counted apart ([engine sounds](#engine-sounds)). 16 sounds play at once, then the oldest gives way. The player's volume
settings apply. There is no sound before the first menu.

<!-- file: tools/gtts/live/manual/sound/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { playMusic, playSound, stopMusic, stopSound, tracks } from "gtts:sound";
import { after } from "gtts:time";

let done: boolean = false;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId != "GTTopRoot" || done) {
      return;
    }
    done = true;
    playSound("coin"); // one of the game's effects
    const beep = playSound("sounds/beep.wav", 0.5); // a file of the mod
    if (beep.ok) {
      after(100, () => log(`beep stopped: ${stopSound(beep.value).ok}`));
    }

    const music = tracks();
    if (music.ok && music.value.length > 0) {
      const song = music.value[0];
      const playing = playMusic(song.track, { loop: false, fadeMs: 300 });
      log(`playing ${song.title} by ${song.artist}: ${playing.ok}`);
      after(2000, () => {
        stopMusic(500);
        log("the game's music is back");
      });
    }
  });
}
```

A small player: `icons` and `seek` are made for it.

<!-- file: tools/gtts/live/manual/player/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { musicStatus, pauseMusic, playMusic, seekMusic, stopMusic, tracks } from "gtts:sound";
import { every } from "gtts:time";
import { openPage, registerMenuTile, updatePage } from "gtts:ui";
import type { IconEvent } from "gtts:ui";

let page: string = "";

function clock(seconds: float): string {
  const whole = seconds as int;
  const rest = whole % 60;
  return `${whole / 60}:${rest < 10 ? "0" : ""}${rest}`;
}

function show(): void {
  const now = musicStatus();
  if (now.ok) {
    updatePage(page, {
      items: [{ id: "bar", value: now.value.position, max: now.value.duration, left: clock(now.value.position), right: clock(now.value.duration) }],
    });
  }
}

function pressed(event: IconEvent): void {
  const now = musicStatus();
  if (event.button == "stop") {
    stopMusic();
  } else if (now.ok) {
    pauseMusic(!now.value.paused); // holds it, or lets it go on
  }
  log(event.button);
}

export function main(): void {
  on("tile_press", () => {
    const list = tracks();
    if (!list.ok || !playMusic(list.value[0].track).ok) {
      return;
    }
    const opened = openPage({
      title: "Player",
      subtitle: list.value[0].title,
      items: [
        { kind: "icons", id: "keys", large: true, buttons: [{ id: "play", picture: "play" }, { id: "stop", picture: "stop" }], onPress: pressed },
        { kind: "seek", id: "bar", value: 0.0, max: 60.0, step: 10.0, left: "0:00", right: "0:00", onChange: (event) => {
          if (seekMusic(event.value).ok) {
            log(`from ${event.value as int} s on`);
          }
        } },
      ],
      onClose: () => {
        stopMusic();
      },
    });
    if (opened.ok) {
      page = opened.value;
      every(500.0, show); // twice a second is enough for a clock
    }
  });
  registerMenuTile({ id: "player", title: "Player", picture: "play" });
}
```

## Replacing the game's pictures and sounds

A mod can show its own picture in place of one of the game's, and play its own file in place of a menu sound or a
piece of music. It needs no script: a file's name says what it replaces. A mod may be nothing but this:

<!-- file: tools/gtts/live/manual/replace/mod.toml -->
```toml
id = "my-look"
name = "My Look"
version = "0.1.0"
author = "you"
game = "UCES01245@2.00"
api = "^1.2"
source = "painted by me"
```

```
my-look/
  mod.toml
  pictures/replace/p-b57726e77e6b4f1d-00ff03-128x512.png    the flag on the Single Player page
  pictures/replace/256x64-0ff52e091aa720ab.png              the banner over the start at Suzuka
  sounds/replace/ok.wav                                     the sound of OK in the menus
```

### Pictures

The game knows each of its pictures by what it looks like, so you get the names from your own game. For one picture,
click it: run [`gtmod dev`](#changing-a-mod-while-the-game-runs-gtmod-dev), type `find` in its terminal, press Enter and
click the picture in the game's window. The game does not get this click.

```text
find
gtmod: click the picture in the game's window
gtmod: pictures/replace/p-1e7d6627f9db442b-00ff03-128x128.png  (the game's is 128 x 128)
gtmod:   under it: pictures/replace/p-30dd14b5aa3a5a02-00ff03-128x64.png  (the game's is 128 x 64)
```

That is the file to make. The first line is the topmost picture there; what else was drawn at that place follows. A car's
paint gets the name for all its sizes. It says so when a mod cannot replace a picture: the letters of texts, films, copies
of the screen (the blurred page behind another one) and the few pictures without a lasting name, the models of mods' cars,
and pictures that are a mod's own. Where the game only fills with a colour there is no picture. Tracks work too: what is
under the pointer there is the road, a wall or the sky, as the course draws it.

To have the pictures themselves, to paint over them:

```sh
gtmod pictures my-pictures                    # or: --launcher "<folder of GT Beyond>/gtlauncher"
```

This starts the game as the launcher does. Go to the screens whose pictures you want to change, then quit. In
`my-pictures/` there is now a PNG of every picture that stood still on a screen for a moment (films are left out), named
as the game knows it, and `pictures.tsv` with one line for each: the picture's name, a tab, and the name its palette gives it (`p-...`), or `-` without one.

Copy a picture to `pictures/replace/` in your mod and paint over it. Which of its two names the file gets (`find` gives you
the right one):

- the **palette name** for car paint (the game has one picture for each colour of a car) and for a picture that comes
  again under a new name each time you open its screen;
- the picture's own name otherwise.

A palette name ends in a size, such as `-256x64`. The game keeps car paint in several sizes, a large one for a car
close by and small ones for cars far away, and they show in `pictures.tsv` as the same palette name with different
sizes. Leave the size off (`p-33fafb81235cd3f5-00ff03.png`) and one file replaces all of them; paint it from the
largest. In one mod, a file named with a size wins over the one without for that size.

Some pictures are only used in their upper or left part; the rest is noise that is never shown.

A replacement is a PNG whose sides are powers of two up to 2048 (64, 128, 256 ...), usually four times the game's,
not interlaced and at most 8 MiB. A mod may replace 1000. They show with **Enhanced** graphics only, whether HD
textures are on or off, and they win over the player's own HD textures.

### Sounds and music

`sounds/replace/<name>.wav` or `.ogg` plays in place of the game's sound of that name: `ok`, `cancel`, `cursor`,
`start` and `coin` in the menus, `count_s` and `count_d` at the start of a race. (The game's `return` makes no
sound, so there is nothing to replace.)

Music has the names of `tracks()` in [Sound](#sound-gttssound), with `-` for `:`: `title-0` is the title screen's
and the main menu's, `arcade-0` Single Player's, `racing-0` to `racing-27` those of races. The game uses some pieces
in several places; a replacement is heard in all of them. It plays at its own length, and repeats where the game
repeats the piece.
The files are as your own sounds: at most 16 MiB, mono or stereo, 8000 to 96000 Hz, an effect at most 60 seconds.

### Two mods

When two mods of a preset replace the same picture or sound, the one later in the preset wins. The launcher says so
on the two mods and under "Clashes"; the game starts all the same. `gtmod check` tells you about names the game does
not have and files it would not take.

## Other mods (`gtts:mods`)

| Function | Does |
| --- | --- |
| `info()` | your mod's `id`, `name`, `version`, the library's `apiVersion` and the game's `gameVersion` |
| `mods()` | the mods that run, in load order |
| `send(modId, name, data)` | a text to another mod, or with `"*"` to all others; it arrives in the next frame as `mod_message` |

`name` is at most 64 bytes, `data` 65536; use `gtts:json` for more than a text.

<!-- file: tools/gtts/live/manual/mods/main.ts -->
```ts
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { info, mods, send } from "gtts:mods";

export function main(): void {
  const me = info();
  if (me.ok) {
    log(`I am ${me.value.id} ${me.value.version}, library ${me.value.apiVersion}`);
  }
  const all = mods();
  if (all.ok) {
    log(`running: ${all.value.map((mod) => mod.id).join(", ")}`);
  }
  on("mod_message", (message) => log(`${message.from} says ${message.name}: ${message.data}`));
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      // To every other mod; it arrives there in the next frame.
      send("*", "hello", "from the main menu");
    }
  });
}
```

## Log (`gtts:devtools`)

| Function | Does |
| --- | --- |
| `log(value)` | writes `[mods] your-mod: ...` into the game's log; maps and lists as JSON, at most 2000 bytes |
| `assert(condition, text)` | writes `assertion failed: text` when the condition is false; the mod goes on |

<!-- file: tools/gtts/live/manual/devtools/main.ts -->
```ts
import { assert, log } from "gtts:devtools";
import { on } from "gtts:events";

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot") {
      log(`menu ${event.menuId}`);
      assert(event.language == "en", "this mod has only English texts");
      assert(1 + 1 == 3, "arithmetic is broken");
    }
  });
}
```

## Changing the game's tables (`gtts:data`)

A data script runs once, when `gtmod build` builds the mod, not in the game. It may import only `gtts:data`, and
`mod.toml` names it: `data_entry = "scripts/data.ts"`. Its `main()` answers a result; `gtmod` shows a failure. It has no
library for texts, lists and objects (`split`, `map`, `Object.entries`, `Math.floor`): write a table as a list, such as
`[["car_id", 5000]]`, and walk it with `for`..`of`.

| Function | Does |
| --- | --- |
| `specdbUpsert(table, rowId, fields)`, `specdbDelete(table, rowId)` | a row of the car database |
| `xmlListUpsert(table, key, fields)`, `xmlListDelete(table, key)` | a record of an XML list |
| `textKeySet(table, key, value)` | a text of the game |
| `addCar(carId, like, { name, makerId?, price?, year?, colours?, model?, engine?, tables? })` | a new car: the models and sounds of `like` or your own, with your name, price and data, its colours or your own, and an [engine sound](#engine-sounds) of its own |
| `setCarModel(carId, { model?, engine? })` | another 3D model or [engine sound](#engine-sounds) for a car of the game |
| `addMaker(makerId, { name, country, logo })` | a new brand; `logo` is a PNG of the mod |
| `addToDealer(makerId, { cars?, everyDays? })` | puts cars on sale at a brand's dealership |

In the game the new car has the id you gave (`carSpec("s2000_club")`). `tables` sets fields of its rows in other
tables, such as `{ CHASSIS: { mass: 1100 } }` (kg). A brand's id is its name in small letters, such as `honda`;
`makers()` lists them.

The table and field names are listed at the end of the [reference](../api/gtts-docs.md#tables-of-gttsdata). The mods
`cheap-cobra` and `car-price-spec` in `mods/samples` show more.

<!-- file: tools/gtts/live/manual/data/data.ts -->
```ts
// The AC 427 S/C costs 1,000 credits.
import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  return specdbUpsert("GENERIC_CAR", "ac_427_sc_66", { price: 1000 });
}
```

A new car is a car like any other: bought, driven and tuned. A player who removes the mod keeps his car, hidden,
until the mod is back.

`like` can also be a car of another mod: `"fox-pack:fox"` is the car `fox` of the mod `fox-pack`. Your car then has that
car's data, engine sound, price, model and pictures as that mod has them when the game starts, except for what you change.
Write the mod into `mod.toml`: `depends = ["fox-pack"]` and `api = "^1.7"`. Without it your car is not in the game. A car
that GT Beyond painted for a livery cannot be `like` for another one.

Liveries of other mods are painted on a car model before the game starts. Laying out its paint may take a minute; a model
whose paint has very many small bumps takes longer and gets no livery.

**Colours and pictures.** `colours` is a list of 1 to 32 colours, in place of those of `like`. Each has a `name`,
shown as it is in every language, and a `colour` for its dot, such as `#ff6a00`. A `picture` is a PNG file of your mod,
the car in this colour on a clear ground: the game shows it in every list of cars, small and large. Best make it 4:3,
such as 896 x 672 pixels; another shape is kept, with clear space around it. A colour without a picture has that of
`like`. At most 2 MiB and 2048 pixels a side.

The save keeps a colour by its place in the list. In a later version of your mod, add new colours at the end. A player
who has a colour that is no longer there sees the car in the first one.

**A model of its own.** `model` names a car model of your mod, such as `cars/s2000_sunset.gtcar`. GT Beyond Studio
makes the file, and the files of its paint designs, which stay beside it. The game then draws this model in races,
replays and menus, with the paint and the lights your model has; its wheels steer and turn, and it casts its own
shadow. Give the car as many `colours` as the model has: colour 1 of the car is colour 1 of the model, and colours past
the model's last look like the last. `like` still counts for everything else: how the car drives, and the inside of a
car whose model has none. The model is shown with Enhanced graphics; with Original graphics, or on a graphics card that
cannot show it, a player sees `like`. A damaged model is skipped in the same way, and the log says why.

Its lights shine by the glow of their material: brake and reversing lights when they are used, head and tail lights in
the dark that a mod makes with [`setScene`](#scene-gttsscene). A tail light then shines with at most a third of
its glow, and never brighter than a third of white, so that braking is seen; a model without brake lights brakes with its
tail lights. Where brake and tail lights have different materials, give the brake light a glow of 1 or more. Models made
before 0.5.0 do this too, as they are.

The lists of cars, the starting grid and the results show flat pictures, not the model: give each colour a `picture`.

`setCarModel("s2000_99", { model: "cars/s2000.gtcar" })` does the same for a car the game already has.
One mod may give a car its model and another its engine sound: the car has both. When two mods give the same car a
model, or both an engine sound, the one later in the preset wins; the launcher says so on the two mods and under
"Clashes", and the log names both.

Without a model of its own, the car in races and menus is drawn as `like`: in its colour with the same number, or in
another of its colours when `like` has no such number.

<!-- file: tools/gtts/live/manual/colours/data.ts -->
```ts
// A car with colours of its own: each has a name, its colour dot and, when you give one, a picture.
import { addCar, addToDealer } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const car = addCar("s2000_sunset", "s2000_99", {
    name: "S2000 Sunset", price: 27000,
    colours: [
      { name: "Sunset Orange", colour: "#ff6a00", picture: "cars/s2000_sunset.0.png" },
      { name: "Dusk Violet", colour: "#5a2d82" },
    ],
  });
  if (!car.ok) {
    return car;
  }
  return addToDealer("honda", { cars: ["s2000_sunset"] });
}
```

<!-- file: tools/gtts/live/manual/colours/main.ts -->
```ts
import { colours } from "gtts:cars";
import { log } from "gtts:devtools";
import { on } from "gtts:events";

export function main(): void {
  on("menu_open", (event) => {
    const paint = colours("s2000_sunset");
    if (event.menuId == "GTTopRoot" && paint.ok) {
      for (const colour of paint.value) {
        log(`${colour.index}: ${colour.name}`);
      }
    }
  });
}
```

**Ids and numbers.** Choose ids nobody else will take, such as your name and the car's: `jane_falcon`, not `falcon`.

- Two mods that add a car of one id cannot both be on. GT Beyond says so when the second one is switched on.
- A brand is shared. Many mods may add cars of one new brand, and each should call `addMaker` for it, so that it works
  alone. With several of them on, the one that comes first in the preset gives the name, country and logo; the cars and
  dealer entries of all of them are at that one brand.
- The game knows each new car by a number it works out from the id, the same on every PC, and replays keep it. Now
  and then two different ids give the same number. Then the car that came first keeps it, and GT Beyond gives the
  newer one a free number on that PC and remembers it. Garages and saves are not touched by this. Only a replay with
  such a moved car may not work on another PC. You have nothing to do.

<!-- file: tools/gtts/live/manual/new-car/data.ts -->
```ts
// A new car: the S2000 under its own name and price, sold by Honda's dealer.
import { addCar, addToDealer } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const car = addCar("s2000_club", "s2000_99", { name: "S2000 Club Edition", price: 25000 });
  if (!car.ok) {
    return car;
  }
  return addToDealer("honda", { cars: ["s2000_club"] });
}
```

### Engine sounds

`engine` says how a car sounds, for the player and for opponents: in `setCarModel` for a car of the game, in `addCar`
for a new one. How it drives does not change, and without your mod the car sounds as before. There are two ways.

**An engine of the game, changed.** `like` is the car whose engine it is. All others are optional:

| Field | Does |
| --- | --- |
| `pitch` | how high it sounds, 0.25 to 4; 1 is as in the game |
| `volume` | how loud engine and exhaust are, 0 to 2 |
| `exhaust` | how loud the exhaust is beside the engine, 0 to 2 |
| `turbo` | how loud the turbo's whistle and hiss are, 0 to 4, on a car that has a turbo |
| `shiftRpm` | the game has one recording for about every 1000 turns a minute; this moves them, -10000 to 10000. With 1000 the car sounds at 6000 as the other one does at 5000, on its own note |

**Your own recordings.** Each is a loop of the engine at one speed, `rpm`, which the game plays faster and slower and
blends with its neighbours:

| Field | Does |
| --- | --- |
| `on` | with the foot on the gas: a list of 1 to 16 `{ rpm, file }`; needed |
| `off` | with the foot off the gas; without it `on` plays, quieter |
| `gears` | other recordings for single gears, `{ 1: { on, off }, 2: { on } }`, gears 1 to 8 |
| `shift` | a sound at every gear change |
| `turbo` | a loop in place of the turbo's whistle: it gets louder and higher as the turbo spins up |
| `blowOff` | a sound in place of the turbo's hiss when the gas is let go |
| `volume` | 0 to 2 |

The files lie in `sounds/engine/`, or in a folder in there: WAV (PCM) or Ogg Vorbis, at most 10 seconds and 4 MiB each,
1024 in a mod, 300 seconds for one engine. They do not count as the sounds of [`gtts:sound`](#sound-gttssound). Tips:

- `rpm` is the engine speed of the recording, 200 to 20000. Give it exactly, not rounded: a wrong one is out of tune.
- The whole file is the loop, one to three seconds are enough. WAV is best: it ends exactly where you cut it.
- Record them equally loud, or as loud as the engine was: the game changes the loudness only with distance and camera.
- The car stands in the world, so stereo becomes mono.

<!-- file: tools/gtts/live/manual/engine/data.ts -->
```ts
// Two engines: the S2000 has one of my own recordings, and the Fiat 500 that of a Viper, higher and louder at the back.
import { setCarModel } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const own = setCarModel("s2000_99", {
    engine: {
      on: [
        { rpm: 1000, file: "sounds/engine/s2000/on_1000.wav" },
        { rpm: 3000, file: "sounds/engine/s2000/on_3000.wav" },
        { rpm: 8000, file: "sounds/engine/s2000/on_8000.wav" },
      ],
      off: [
        { rpm: 1000, file: "sounds/engine/s2000/off_1000.wav" },
        { rpm: 8000, file: "sounds/engine/s2000/off_8000.wav" },
      ],
    },
  });
  if (!own.ok) {
    return own;
  }
  return setCarModel("_500_f_65", { engine: { like: "viper_gts_99", pitch: 1.3, exhaust: 1.5 } });
}
```

This script starts a race to hear them, once in the S2000 and once in a car that keeps its own engine:

<!-- file: tools/gtts/live/manual/engine/main.ts -->
```ts
// A race to hear them: in the S2000, and after it in a car that keeps its own engine.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { car, launchRace } from "gtts:gameplay";
import { every } from "gtts:time";

const cars: string[] = ["s2000_99", "r34_gtr_v_99"];
let next: int = 0;

export function main(): void {
  on("menu_open", (event) => {
    if (event.menuId == "GTTopRoot" && next < cars.length) {
      launchRace({ courseId: "autumn_ps2", laps: 2, playerCarId: cars[next], opponents: [{ carId: "_500_f_65", aiSkill: 50 }] });
      next += 1;
    }
  });
  every(100, () => {
    const mine = car(0);
    if (mine.ok) {
      log(`rpm ${mine.value.rpm}`);
    }
  });
}
```

## Finding faults

- **`gtmod build`** shows TypeScript errors and what the game cannot do, with file and line. `gtmod check` checks the
  whole mod folder, and says what the Workshop's server would refuse.
- **The log.** Started by GT Beyond, the game writes to `logs/play.out.log` in GT Beyond's data folder
  (`~/.local/share/GT Beyond`, on Windows `%LOCALAPPDATA%\GT Beyond\data`). Started from a terminal, it prints
  there. Lines that begin with `[mods]` are from your mod or about it; lines with `[gtts]` say what happened: menus
  and races, messages shown, changes to the career.
- **The mod does not run.** The log says `loaded` or `skipped`, and why:

```text
[mods] my-mod: scripts/main.ts loaded
[mods] my-mod: scripts/main.ts skipped: it uses gtts:hud::show, which this version of GT Beyond does not provide
```

- **It stops.** Look for `The mod is off until the next start` in the log: the line before it says the reason.
- **`log()`** what you do not understand, and test `ok` of every result: the `message` says what was wrong.

**A test in the real game.** This repository can drive the game without a window and compare what it logs. Put your
`main.ts` and an `expected.txt` (the log lines you expect) into `tools/gtts/live/tests/<name>/`, then:

```sh
python3 tools/gtts/live/run.py --game <gt_native> --disc <your disc.iso> --save <folder with PSP/SAVEDATA> <name>
```

The head of `tools/gtts/live/run.py` explains the lines and how to drive a race.

## Changing a mod while the game runs (`gtmod dev`)

```sh
gtmod dev my-first-mod
```

This builds the mod, starts the game with it and watches the folder. Save a file and the mod is built again and the
running game reads it again, without a new start. Close the game to end. Close GT Beyond's own window first.

The mod runs in a preset of its own, `gtmod-dev`, with a copy of the save of the game without mods; your other presets
and saves are not touched. `gtmod` finds `gtlauncher` beside itself (a build of this repository) or in GT Beyond's
folder on Windows; else give `--launcher <path>`. `--data <folder>` names GT Beyond's data folder when it is not the
usual one, `--game-exe <gt_native>` a build of your own, `--allow-unsafe` answers the permission question of your own
mod, and `--all` shows the game's whole log.

Type `find` and press Enter to learn [which picture of the game](#pictures) you click next; `find off` gives that up.

The terminal shows what goes wrong, with its place, and what your mod writes with `log()`:

```text
gtmod: scripts/main.ts:4:9: Cannot find name 'notfy'.
gtmod: the game still runs the last version that built
[mods] my-first-mod: scripts/main.ts line 7: takes an element of nil, or uses nil as an index. The mod is off until the next start.
gtmod: error: my-first-mod: scripts/main.ts line 7: takes an element of nil, or uses nil as an index; the mod is off
gtmod: ok reloaded my-first-mod
```

**What happens at a reload.** The old version is switched off first, like a mod that failed: its handlers, timers,
tiles, pages, pictures on the menus, changes to the race and music are gone. Then the new scripts, pictures, sounds and
texts are read, `main()` runs, then `game_start`, `career_ready` once a career is loaded, and `menu_open` for the menu
that is open. What you kept with `gtts:save` stays; your variables start anew. A version that does not build is not
sent, and one that fails leaves the mod off until you save a good one.

**What needs a restart.** A change to `mod.toml`, to the game's tables, cars or prices (a data script, `patches/`,
`GT.VOL/`, `cars/`): the answer says `restart the game to see the changes to ...`. Files in `pictures/replace/` and
`sounds/replace/` are read again like scripts; music that is playing changes when it starts the next time.

### The test connection

`gtmod dev` talks to the game over its test connection, which your own tools can use too. A game opens it only when
the program that starts it sets two environment variables: `GT_BEYOND_CONTROL`, a new socket path (on Windows, a new
pipe's name), and `GT_BEYOND_CONTROL_SECRET`, at least 16 random characters. It listens on this PC only. A game you
start yourself opens nothing.

Send one command per line. The first is `auth <secret>`; without it the game answers nothing. Each answer is one line,
`ok ...` or `error: ...`.

| Command | What it does |
| --- | --- |
| `reload <mod>` | reads the mod again from the folder the game loaded it from; the answer comes once it runs |
| `find <x> <y>` | the pictures drawn at this point of the 480x272 screen, the topmost first |
| `find click` | takes the player's next left click in the game's window for that; the game does not get it |
| `find` | `ok waiting` until that click, then once what it found; `ok off` when nothing is asked for |
| `find off` | the next click is the game's again |
| `picture <x> <y>` | the topmost picture there, in one line of words |
| `shot <file.png>` | saves the picture on the screen |
| `quit` | ends the game |

`find` answers with a JSON list, `ok []` where there is only a colour, and an error while the game draws nothing. Each picture has `name`, the name of a file in
`pictures/replace/` that takes its place, without `.png`; `key` and `palette`, its two names in `pictures.tsv`; and its
`width` and `height`. Where a mod cannot replace a picture, `why` stands in place of `name`: `text` (a letter), `made` (the
game makes it while it runs, under another name each time), `mod` (a picture of a mod, named by `file`) or `mod_car`.

`picture` answers `ok none`, or `ok key=<key> size=<width>x<height>`, with `palette=<key>` for a picture with a palette
and `file=<name>` when the picture is in an HD pack's table or is one of a mod. The keys are those of HD packs. It works
in menus and races. The head of `runtime/app/headless_control.hpp` lists the other commands (buttons, mouse, time).

## Publishing

1. Give `mod.toml` a `description`, and add `icon.png` and a licence file to the folder.
2. Raise `version` for every new release (small letters only: `1.1.0`, `1.1.0-rc1`), then `gtmod build` and
   `gtmod check`. A script changed after the last build is not packed or sent: build again.
3. In GT Beyond: Workshop, Publish, sign in with GitHub, choose the mod's folder, Send. Everything in the folder can
   become public.
4. A new version waits for review before others see it. Only one whose scripts, pictures, sounds, texts, tables and
   `mod.toml` (but for the `version`) are all as they were in a version already approved goes out at once.

A mod that brings a car model (`.gtcar`), a race track (`.gttrack`) or replaced pictures (`pictures/replace/`) says in `mod.toml` where they come
from, for its page in the Workshop: `source = "modelled by me"` (at most 500 characters). Without it the Workshop
refuses the mod.

Players are told what your mod changes ("changes how cars drive", "changes your credits and career") on its card,
before they install it, and when an update changes more than before; such an update waits for their yes. The list comes
from what the built scripts call and what the mod brings; functions that only read do not count. One that starts a race
or defines a championship counts for all it could change: a race may set the physics, the car and prizes. `gtmod build`
shows the list under `areas`.

The id of a new car belongs to the author who brought it to the Workshop first. An upload with a car id that another
author's mod has (public or waiting for review) is refused, and the message names that mod. Your own mods may share
car ids, but only one of them can be on. Brand ids are for everybody. `gtmod check` can only compare the mods you give
it.

A mod has at most 256 MiB unpacked, in at most 4096 files of at most 64 MiB each. One with a race track
(`tracks/<id>.gttrack`, with `api = "^1.8"` or later) has at most 5 GiB, and each track file 2 GiB; the Workshop takes
more than 256 MiB only from an account that already has an approved mod. Name and author have at most 100
characters, the description 4000, without control characters; in name and author, none that cannot be seen. The card
also names the GitHub account a mod belongs to. An `id` that differs from another author's only in `-`, `_` or `.` is
refused. `mod.toml` has at most 64 KiB, each file of `patches/` 4 MiB (its JSON nested at most 64 deep), and one mod
changes at most 10,000 table rows. A file name must work on every system: no `..`, none of `\ : < > " | ? *`, no dot or
space at the end, not `con` or `nul`, and no two names that differ only in upper and lower case. The Workshop keeps at
most 200 versions of a mod.

A mod that replaces the game's own scripts (`.adc` files under `GT.VOL/`) is unsafe: the launcher asks the player to
agree, and such a mod can crash the game.

## What a mod cannot do

| Not possible | Why |
| --- | --- |
| more than four cars in a race, damage, tyre wear, fuel, rain, time of day | the game has none of these |
| penalties and drivers' names in a launched race | the game showed no effect of them |
| writing records, licence medals or challenge results | they are fixed places in the save; a wrong one spoils it. Keep your own in `gtts:save` |
| online races and ad hoc | the library reaches only single player |
| reading memory, files or the network, changing the game's code (`raw_hooks` do nothing) | the library has no such functions; a mod cannot harm the PC |
| Chinese letters | the game's fonts have Latin, Cyrillic and some Japanese ones |

Samples of whole mods are in `mods/samples`: a message, a cup with prizes, a random prize car, a race in a lent car,
a tile with a picture, a tip on a page of its own, a championship, a dealer, table changes, `race-engineer` (gaps, sector
and lap times over the race, own sounds, and a page of switches it remembers), `drift-school` (lent cars with set-ups,
changed physics, scores of its own), `photo-camera` (a camera of its own, light and sky, a page with sliders),
`telemetry-overlay` (what the tyres do, live) and `tyre-lab` (tyres, springs and differential on a page of sliders, a
Magic Formula tyre and a plot).

## Course ids

The reverse layout of a course marked "yes" is `r_` and its id. Surface is tarmac unless said.

| id | Course | Reverse | |
| --- | --- | --- | --- |
| `apricot_ps2` | Apricot Hill Raceway | yes |  |
| `autumn_ps2` | Autumn Ring | yes |  |
| `mini_ps2` | Autumn Ring Mini | yes |  |
| `20r60r_ps2` | Beginner Course | yes |  |
| `montecarlo_ps2` | Côte d'Azur |  |  |
| `yosemite_dirt_ps2` | Cathedral Rocks trail Ⅰ | yes | dirt |
| `yosemite_dirt_short_ps2` | Cathedral Rocks trail Ⅱ | yes | dirt |
| `yosemite_dirt_mini_ps2` | Cathedral Rocks trail Ⅲ | yes | dirt |
| `nursnow_ps2` | Chamonix | yes | snow |
| `valencia_ps2` | Circuit de la Comunitat Valenciana Ricardo Tormo |  |  |
| `sarthe_old_ps2` | Circuit de la Sarthe 2 |  |  |
| `sarthe_ps2` | Circuit de la Sarthe 2005 |  |  |
| `assisi_ps2` | Citta di Aria | yes |  |
| `capri_ps2` | Costa di Amalfi | yes |  |
| `deepforest_ps2` | Deep Forest Raceway | yes |  |
| `yosemite_ps2` | El Capitan | yes |  |
| `new_fisco_ps2` | Fuji Speedway |  |  |
| `fisco_ps2` | Fuji Speedway 90's |  |  |
| `grandcanyon_ps2` | Grand Canyon | yes | dirt |
| `grandvalley_ps2` | Grand Valley | yes |  |
| `grandvalley_east_ps2` | Grand Valley East Section | yes |  |
| `highspeedring_ps2` | High Speed Ring | yes |  |
| `icerace_ps2` | Ice Arena | yes | snow |
| `infineon_ps2` | Infineon Raceway |  |  |
| `laguna_ps2` | Laguna Seca Speedway |  |  |
| `midfield_ps2` | Midfield Raceway | yes |  |
| `kashiwa_ps2` | Motorland | yes |  |
| `newyork_ps2` | New York | yes |  |
| `nurburgring_ps2` | Nurburgring |  |  |
| `paris_tarmac_ps2` | Opera Paris | yes |  |
| `seattle_ps2` | Seattle Circuit | yes |  |
| `seoul_ps2` | Seoul Central | yes |  |
| `suzuka_ps2` | Suzuka Circuit |  |  |
| `suzuka_east_ps2` | Suzuka Circuit East Course |  |  |
| `suzuka_west_ps2` | Suzuka Circuit West Course |  |  |
| `smtsouth_ps2` | Swiss Alps | yes | dirt |
| `tahiti_maze_ps2` | Tahite Maze | yes | dirt |
| `testcourse_ps2` | Test Course |  |  |
| `akasaka_ps2` | Tokyo R246 | yes |  |
| `trialmt_ps2` | Trial Mountain | yes |  |
| `tsukuba_ps2` | Tsukuba Circuit |  |  |
| `motegi_east_ps2` | Twin Ring Motegi East Short Course |  |  |
| `motegi_ps2` | Twin Ring Motegi Road Course |  |  |
| `oval_ps2` | Twin Ring Motegi Super Speedway |  |  |
| `motegi_west_ps2` | Twin Ring Motegi West Short Course |  |  |
