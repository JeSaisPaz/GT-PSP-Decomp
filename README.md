# GT-PSP-Decomp

A decompilation of Gran Turismo PSP (EU, UCES01245, version 2.00) into C, and the runtime that
runs it as a native 64-bit program on Windows and Linux.

**[Website](https://gtbeyond.android-dev-network.win) · [Discord](https://discord.gg/bjzzBpYZb8) · [Play it with GT Beyond](https://github.com/JeSaisPaz/GT-Beyond) · [Make mods with GT Beyond Studio](https://github.com/JeSaisPaz/GT-Beyond-Studio)**

**To play, get [GT Beyond](https://github.com/JeSaisPaz/GT-Beyond)**, the launcher that builds the game
from your disc. This repository is for people who want to read, change or mod the game.

**You need your own disc: Gran Turismo PSP, EU, UCES01245, version 2.00. No game data is included or can be provided.**

A free fan project. It is not made, endorsed or supported by Sony Interactive Entertainment or
Polyphony Digital. Gran Turismo and all car, maker and sponsor names and logos belong to their owners.

## What is here

| Folder | Content |
| --- | --- |
| `rewrite/` | the game's functions in C, one file per function, by address |
| `runtime/` | the PSP services the game needs: graphics, sound, files, saves, mods, race tracks; `runtime/native` is the program |
| `assets/hdart/`, `rust/hdart` | the menus, logos and gauges redrawn as SVG, and what draws them |
| `gtts/`, `api/`, `mods/`, `rust/gtmod`, `rust/repo-server` | the scripting language of mods, sample mods, physics, mod tools, the Workshop server |
| `tools/`, `rust/r9`, `tests/` | build, verification and format tools |
| `third_party/` | scripts that fetch and build SDL3, FFmpeg and lcs-recomp |

To write mods, read [docs/modding.md](docs/modding.md). Race tracks are described in
[docs/gttrack-v1.md](docs/gttrack-v1.md) and physics in [docs/physics-numbers.md](docs/physics-numbers.md).
Before sending a change, read [CONTRIBUTING.md](CONTRIBUTING.md).

Many files in `rewrite/` started as Ghidra's decompiler output and were then corrected against the game's code;
their headers say so. Ghidra's raw exports and the function registry (`decomp/`, `registry/`) are not published, so
the tools and tests that read them (`rust/r9`, `runtime/mod/tests/raw_hooks_tests.cpp`) need your own.

This repository starts at one commit: it has no development history.

## Building

On Linux, with Zig 0.17.1, Rust 1.99 or newer, CMake, Ninja, gcc, Python 3 and, on Debian or Ubuntu, `patch
glslang-tools zlib1g-dev libssl-dev libvulkan-dev libpulse-dev libasound2-dev libudev-dev libx11-dev
libxext-dev libxcursor-dev libxi-dev libxfixes-dev libxrandr-dev libxss-dev libxkbcommon-dev`. Nothing here
needs the disc:

```sh
python3 tools/native/build_game.py --zig ZIG --compile-only --out work/check   # every function of rewrite/
cargo check --workspace --manifest-path rust/Cargo.toml                        # the Rust tools

third_party/fetch_lcs_recomp.sh && third_party/build_ffmpeg.sh && third_party/build_sdl3.sh
cmake -S runtime/native -B work/host -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build work/host --target gt_native                                     # the program, with hdart.zip
```

The game itself links against addresses of the original program. Put your own `EBOOT.dec.BIN` into
`build/` (GT Beyond leaves it in the `build` folder of its data folder), then:

```sh
python3 tools/native/build_link.py --out work/link --no-lto --trap-unresolved --allow-multiple-definition --no-link
python3 tools/native/gen_hle_shims.py shims --json tools/native/imports.json \
    --out-h work/link/gen/gt_native_imports.h --out-c work/link/gen/gt_native_shims.c
python3 tools/native/build_game.py --zig ZIG --gen work/link/gen --shims work/link/gen --out work/game
work/host/gt_native --code work/game/gt_game.bin --elf build/EBOOT.dec.BIN --game DISC.iso --ms0 SAVES --window --ge-backend gpu
```

The Windows program is built on Linux too: `third_party/build_windows.sh`, then CMake with
`tools/native/zig-toolchain.cmake`.

## Problems

Report what goes wrong while playing at [GT Beyond](https://github.com/JeSaisPaz/GT-Beyond/issues), and
faults in this code here. Never attach files from the disc.

## Licence

MITNC-1.0, "MIT + NO CLAUDE" (see [LICENSE](LICENSE)). Parts adapted from other projects keep
their own notices: [THIRD_PARTY.md](THIRD_PARTY.md).
