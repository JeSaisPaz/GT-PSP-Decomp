# Contributing

Never attach or commit files from the disc, the game's fonts or keys.

## Mod functions

- **A new mod function is merged only after it was seen working in the real game.** Passing unit
  tests and the test doubles is not enough: functions have passed them and then did nothing, or
  crashed the game.
- **A function which does nothing must not be listed as provided.** `api/gtts-provided.inc` is what
  the game has. A name goes there when the function does what `api/gtts.d.ts` says, and returns what
  it says.
- **Every name in that list has a live test**, in `tools/gtts/live/tests/<module>.<function>/`:
  `main.ts`, a small mod that uses the function, and `expected.txt`, the lines the game must log.
  Where the function changes something, compare with what the game itself holds (the `observed`
  lines), not only with what the function answers.

## The live test

It starts the game once per function, so it needs your own disc and CI cannot run it. Say in your
pull request that you ran it, and paste its last line.

1. Build the game as in [README.md](README.md#building), with `EBOOT.dec.BIN` in `build/`.
2. Build `gtlauncher` from [GT Beyond](https://github.com/JeSaisPaz/GT-Beyond):
   `npm ci --prefix rust/launcher/ui`, then `cargo build --manifest-path rust/Cargo.toml -p launcher --bin gtlauncher`.
3. Here: `npm ci --prefix tools/adhoc`, then

```sh
python3 tools/gtts/live/run.py --game work/host/gt_native --code work/game/gt_game.bin \
    --disc DISC.iso --save SAVES --launcher ../GT-Beyond/rust/target/debug/gtlauncher
```

`SAVES` is a folder holding `PSP/SAVEDATA` of a career of yours; the test works on copies. Name one
test to run it alone, such as `career.addCar`. Logs and a picture of the main menu are left in
`work/live-mods/`.

## What CI checks

Without the disc: every file of `rewrite/` compiles, the Rust tools check, the compiler
passes its tests, the generated library files are current, and the script bridge passes its own tests.

```sh
node tools/gtts/compiler/tests/run.mjs
node --test tools/gtts/compiler/tests/prelude_*.test.mjs
node tools/gtts/prelude.mjs --check       # the library built into the game
node tools/gtts/lib/gen.mjs --check       # its types and manual
python3 tools/gtts/live/run.py --check    # every provided function has a live test
```
