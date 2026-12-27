#!/usr/bin/env python3
"""Every screen of the further pages of the main menu, in every language and at every size the game
offers, with a picture of each.

  menu_pages.py --exe <gt_native> --builtin <dir> --out <dir>

The pages: the main menu's second page, Music (now playing, library, its lists, settings), Photo Mode's
panel and car choice, Benchmark (its page, question, history, result and every page of a result), the
Mods list with no mod, one mod, forty mods and one stopped by an error, a mod's own page and its settings.
Run from the repository root, like shot.py. Sizes above 480x272 use the GPU renderer with a window
(SDL_VIDEODRIVER=offscreen) at 3, 4 and 8 times 480x272; 1280x720 is not one of the game's resolutions,
whose nearest is the 720 line (1440x816).
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image

from shot import ROOT, Game

LANGUAGES = (("gb", "1", "en"), ("fr", "2", "fr"), ("es", "3", "es"), ("de", "4", "de"),
             ("it", "5", "it"), ("nl", "6", "nl"), ("pt", "7", "pt"), ("ru", "8", "ru"))
# Name, GPU scale (0: the exact renderer at 480x272).
SIZES = (("480x272", 0), ("1440x816", 3), ("1920x1088", 4), ("3840x2176", 8))
SCENARIOS = ("zero", "one", "forty")

GOOD_SCRIPT = """import { addCredits } from "gtts:career";
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { openPage } from "gtts:ui";

let unsaved: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !unsaved) {
      unsaved = true;
      addCredits(1);
    }
    return { ok: true, value: null };
  });
  on("settings_open", (payload: EventPayload): EventsResult<nil> => {
    openPage({
      title: "Camera and Light",
      items: [
        { kind: "label", text: "The camera circles your car. Choose its distance, height and light here." },
        { kind: "toggle", id: "evening", text: "Evening light", on: false, onChange: () => {} },
        { kind: "button", id: "reset", text: "Restore the defaults", onPress: () => {} },
      ],
    });
    return { ok: true, value: null };
  });
}
"""
BROKEN_SCRIPT = """export function main(): void {
  let list: int[] = [1];
  let i: int = 2;
  let x: int = list[i];
}
"""

# A result of each mode, as the benchmark keeps them (runtime/native/bench.cpp), to show its pages
# without running four minutes of measurement.
def run_result(name, fps, low1, low01, longest, cpu, gpu, cut=False):
    return {"name": name, "fps": fps, "low1": low1, "low01": low01, "longest": longest, "seconds": 60.0,
            "cpu": cpu, "gpu": gpu, "curve": [14.0 + i * 0.2 for i in range(57)],
            "peak": [15.0 if i % 9 else 24.0 for i in range(57)], "frames": 3450 if not cut else 1200, "cut": cut}


def settings(mode="mine"):
    return {"enhanced": True, "width": 1920, "height": 1088, "antialiasing": 2, "anisotropy": 4,
            "upscale": 1, "hdArt": True, "hdPack": False, "colourGrade": True, "bloom": True,
            "vignette": False, "clearAir": True}


def benchmark_results():
    common = {"version": "0.2.0", "cpu": "Test processor at 4.20 GHz", "os": "Linux 6.18",
              "graphics": "Test graphics card", "driver": "Test driver 1.2.3", "settings": settings(),
              "tried": None, "offer": None}
    mine = dict(common, date="2026-12-27 10:00", mode="mine")
    mine["runs"] = [run_result("menu", 120.0, 98.5, 92.0, 16.2, 4.20, 10.5),
                    run_result("race", 96.0, 74.2, 68.1, 21.4, 8.20, 11.2),
                    run_result("replay", 110.0, 88.0, 80.0, 18.0, 5.10, 10.9)]
    find = dict(common, date="2026-12-27 11:00", mode="find")
    find["settings"] = dict(settings(), height=720, antialiasing=1, anisotropy=1, upscale=0, colourGrade=False, bloom=False)
    find["runs"] = [run_result("race", 75.5, 63.0, 58.4, 24.0, 11.2, 12.9, cut=True)]
    find["tried"] = [{"level": 0, "fps": 52.0, "low1": 41.0, "height": 2160},
                     {"level": 1, "fps": 78.0, "low1": 66.0, "height": 1088},
                     {"level": 2, "fps": 95.0, "low1": 74.0, "height": 720}]
    find["offer"] = 2
    standard = dict(common, date="2026-12-26 18:00", mode="standard")
    standard["settings"] = dict(settings(), enhanced=False)
    standard["runs"] = [run_result("menu", 60.0, 60.0, 59.0, 17.0, 2.0, -1),
                        run_result("race", 60.0, 59.5, 59.0, 17.2, 3.0, -1),
                        run_result("replay", 60.0, 60.0, 59.8, 16.9, 2.5, -1)]
    return [mine, find, standard]


class PagesGame(Game):
    """Game with the renderer off while keys are pressed; a picture turns it on for the shot only."""

    def picture(self, name, pause=0.1):
        self.c.cmd("render on")
        self.run(pause)
        self.shot(name)
        self.c.cmd("render off")


def node_build_adc(source, output):
    subprocess.run(["node", str(ROOT / "tools/gtts/gtts.mjs"), "build", str(source), "-o", str(output)],
                   cwd=ROOT, check=True, capture_output=True, text=True)


def fixtures(tmp):
    """A mod with a settings page, one stopped by an error, and the lists that show them."""
    root = tmp / "mods-fixtures"
    root.mkdir()
    good = root / "good"
    broken = root / "broken"
    for mod, script, name, version, author in ((good, GOOD_SCRIPT, "Camera and Light", "1.2.3", "Test Author"),
                                               (broken, BROKEN_SCRIPT, "Broken Mod", "0.1.0", "Test Author")):
        (mod / "scripts").mkdir(parents=True)
        (mod / "scripts" / "main.ts").write_text(script)
        (mod / "build" / "adc" / "scripts").mkdir(parents=True)
        node_build_adc(mod / "scripts" / "main.ts", mod / "build" / "adc" / "scripts" / "main.adc")
    Image.new("RGBA", (64, 64), (190, 70, 60, 255)).save(good / "icon.png")
    Image.new("RGBA", (64, 64), (60, 90, 190, 255)).save(broken / "icon.png")

    def entry(mod, id, name, version, author, order, pm):
        return {"id": id, "name": name, "version": version, "path": str(pm), "order": order, "unsafe": False,
                "enhancement": False, "permissions": [], "scripts": ["scripts/main.ts"], "patches": [],
                "script_patches": [], "raw_hooks": [], "recipes": [], "data_dir": str(pm)}

    profiles = {
        "zero": [],
        "one": [entry(good, "lang-good", "Camera and Light", "1.2.3-beta", "A Rather Long Author Name", 0, good)],
        "forty": [entry(good, "lang-good", "Camera and Light", "1.2.3-beta", "A Rather Long Author Name", 0, good),
                  entry(broken, "lang-broken", "Broken Mod", "0.1.0", "Test Author", 1, broken)],
    }
    api = next(line.split('"')[1] for line in (ROOT / "api/gtts-version.inc").read_text().splitlines()
               if line.startswith('"'))
    for name, mods in profiles.items():
        (root / f"profile-{name}.json").write_text(json.dumps(
            {"version": 1, "game": "UCES01245@2.00", "api_version": api, "mods": mods}, indent=1))

    def listed(mod, id, name, version, on=True, icon=True, author="Test Author"):
        return {"id": id, "name": name, "version": version, "author": author, "on": on, "allowed": True,
                "areas": ["menus", "pictures", "texts"], "path": str(mod)}

    files = {}
    files["zero"] = {"preset": "Test", "plain": False, "mods": []}
    files["one"] = {"preset": "Test", "plain": False,
                    "mods": [listed(good, "lang-good", "Camera and Light", "1.2.3-beta", author="A Rather Long Author Name")]}
    many = [listed(good, "lang-good", "Camera and Light", "1.2.3-beta", author="A Rather Long Author Name"),
            listed(broken, "lang-broken", "Broken Mod", "0.1.0")]
    many += [{"id": f"test-mod-{i:02d}",
              "name": "A Mod With a Rather Long Name for Width Tests" if i == 5 else f"Test Mod Number {i:02d}",
              "version": "1.0.0", "author": "Test Author", "on": i % 3 != 0, "allowed": True,
              "areas": ["races", "menus", "career"] if i % 2 else ["cars", "physics"],
              "path": str(good if i % 2 == 0 else broken) if i < 10 else ""}
             for i in range(2, 40)]
    files["forty"] = {"preset": "Test", "plain": False, "mods": many}
    for name, content in files.items():
        (root / f"mods-{name}.json").write_text(json.dumps(content, indent=1))
    return good, broken, root


def tap(game, buttons, wait=1.5):
    for button in buttons if isinstance(buttons, (list, tuple)) else [buttons]:
        game.tap(button, wait)


def walk_pages(game, shot, scenario):
    """Second page, Music, Photo Mode, Benchmark, Mods; `shot(name)` saves a picture."""
    shot("00_page1")
    tap(game, "r", 2.0)                       # the first page to ours; the focus is on Music
    shot("01_page2")
    # ---- Music
    tap(game, "cross", 2.0)
    shot("02_music_idle")
    tap(game, "cross", 2.0)                   # play the first track
    shot("03_music_playing")
    tap(game, ["down", "down", "left"], 1.5)  # icons of the player, then Library
    tap(game, "cross", 2.0)
    shot("04_music_library")
    tap(game, "cross", 2.0)                   # all tracks
    shot("05_music_list_all")
    tap(game, "up", 1.0)                      # the ordering switch
    tap(game, "cross", 1.0)
    shot("06_music_list_ordering")
    tap(game, "down", 1.0)
    tap(game, "cross", 1.0)                   # pick a track to move
    shot("07_music_list_picked")
    tap(game, "down", 1.0)
    tap(game, "cross", 1.0)                   # moved
    for _ in range(6):
        tap(game, "down", 0.5)
    shot("08_music_list_scrolled")
    for _ in range(5):
        tap(game, "r", 0.8)
    shot("08b_music_list_end")
    tap(game, "circle", 1.5)                  # back to Library
    tap(game, "down", 1.0)                    # Game tracks
    tap(game, "cross", 2.0)
    shot("09_music_list_game")
    tap(game, "r", 1.0)                       # a page down in the long list
    shot("10_music_list_game_2")
    tap(game, ["r", "r"], 1.0)
    shot("10b_music_list_game_3")
    tap(game, ["r", "r"], 1.0)
    shot("10c_music_list_game_4")
    tap(game, "circle", 1.5)
    tap(game, "down", 1.0)                    # My files
    tap(game, "cross", 2.0)
    shot("11_music_list_mine")
    tap(game, "circle", 1.5)
    tap(game, "down", 1.0)                    # Favourites
    tap(game, "cross", 2.0)
    shot("12_music_list_fav")
    tap(game, ["circle", "circle"], 1.5)      # list, library, back to the player
    tap(game, "circle", 1.5)                  # the player, back to the second page
    tap(game, "cross", 2.0)                   # Music again, focus on its icons
    tap(game, ["down", "down", "right"], 1.5) # Library, Settings (right from a wrong column)
    tap(game, "cross", 2.0)
    shot("13_music_settings")
    tap(game, "cross", 1.0)                   # the switch in the other state
    shot("14_music_settings_on")
    tap(game, "circle", 1.5)                  # settings, back to the player
    tap(game, "circle", 1.5)                  # the player, back to the second page
    # ---- Photo Mode
    tap(game, "right", 1.5)
    tap(game, "cross", 2.0)
    shot("20_photo_panel")
    tap(game, "down", 1.0)                    # the car
    tap(game, "cross", 4.0)                   # the game has no car list ready: this asks it for the brands
    shot("21_photo_brands")
    tap(game, "cross", 4.0)
    shot("22_photo_cars")
    tap(game, ["circle", "circle"], 1.5)      # cars, brands, back to the panel
    tap(game, "down", 1.0)                    # course
    tap(game, "cross", 1.5)
    shot("23_photo_course")
    tap(game, "circle", 1.5)                  # close the course list, or the panel
    tap(game, "circle", 1.5)                  # the panel
    # ---- Benchmark
    tap(game, "right", 1.5)
    tap(game, "cross", 2.0)
    shot("30_benchmark_main")
    tap(game, "cross", 1.5)                   # My settings: its question
    shot("31_benchmark_question")
    tap(game, "circle", 1.5)                  # cancel
    tap(game, ["down", "down", "down"], 1.0)  # Standard, Find, History
    tap(game, "cross", 2.0)
    shot("32_benchmark_history")
    tap(game, "cross", 2.0)                   # the first result (mine)
    shot("33_benchmark_result")
    tap(game, "cross", 2.0)                   # Frame times
    shot("34_benchmark_curves")
    tap(game, "circle", 1.5)
    tap(game, "right", 1.0)                   # Times for a frame
    tap(game, "cross", 2.0)
    shot("35_benchmark_times")
    tap(game, "circle", 1.5)
    tap(game, "down", 1.0)                    # Settings
    tap(game, "cross", 2.0)
    shot("36_benchmark_settings")
    tap(game, "circle", 1.5)
    tap(game, "left", 1.0)                    # This PC
    tap(game, "cross", 2.0)
    shot("37_benchmark_pc")
    tap(game, "circle", 1.5)
    tap(game, "circle", 1.5)                  # result, back to History
    tap(game, "down", 1.0)                    # the find result
    tap(game, "cross", 2.0)
    shot("38_benchmark_result_find")
    tap(game, "cross", 1.0)                   # Best settings
    shot("39_benchmark_best")
    tap(game, "circle", 1.0)
    tap(game, "circle", 1.0)                  # result, history
    tap(game, "circle", 1.5)                  # history, back to the Benchmark page
    tap(game, "circle", 1.5)                  # the Benchmark page, back to the second page
    # ---- Mods
    tap(game, "right", 1.5)
    tap(game, "cross", 2.0)
    shot("40_mods_list")
    if scenario == "forty":
        for _ in range(4):
            tap(game, "r", 0.8)
        shot("41_mods_scrolled")
        for _ in range(4):
            tap(game, "l", 0.8)
        tap(game, "down", 1.0)                # the stopped mod
        tap(game, "cross", 2.0)
        shot("42_mods_stopped")
        tap(game, "circle", 1.5)
        tap(game, "up", 1.0)                  # the mod with settings
        tap(game, "cross", 2.0)
        shot("43_mods_page")
        tap(game, "cross", 1.0)               # the switch
        shot("44_mods_switched")
        tap(game, "cross", 1.0)               # back to as it was
        tap(game, "down", 1.0)                # Settings of the mod
        tap(game, "cross", 2.0)
        shot("45_mods_settings")
        tap(game, "circle", 1.5)
        tap(game, "circle", 1.5)
    elif scenario == "one":
        tap(game, "cross", 2.0)
        shot("41_mods_page")
        tap(game, "cross", 1.0)               # the switch
        shot("42_mods_switched")
        tap(game, ["down", "down"], 1.0)      # Settings, then Restart the game now
        shot("43_mods_restart")
        tap(game, "cross", 2.0)               # the question about progress not saved
        shot("43b_mods_unsaved")
        tap(game, "circle", 1.5)              # cancel it, no new start
        tap(game, ["up", "up"], 1.0)          # back to the switch
        tap(game, "cross", 1.0)               # and back to as it was
        tap(game, "down", 1.0)
        tap(game, "cross", 2.0)
        shot("44_mods_settings")
        tap(game, "circle", 1.5)
        tap(game, "circle", 1.5)
    tap(game, "circle", 1.5)                  # the list, back to the second page (and to page one below?)


def sheet(out, paths, name, tile_width):
    """A sheet of the pictures at `tile_width` each, in groups of six or twelve to keep it readable."""
    if not paths:
        return
    images = []
    for path in paths:
        image = Image.open(path).convert("RGB")
        height = round(image.height * tile_width / image.width)
        images.append(image.resize((tile_width, height), Image.LANCZOS))
    columns = 3 if tile_width <= 480 else 2
    rows = 4 if tile_width <= 480 else 3
    per = columns * rows
    height = max(image.height for image in images)
    folder = out / "sheets"
    folder.mkdir(parents=True, exist_ok=True)
    for page in range(0, len(images), per):
        group = images[page:page + per]
        grid_rows = (len(group) + columns - 1) // columns
        canvas = Image.new("RGB", (columns * tile_width, grid_rows * height), (20, 20, 20))
        for i, image in enumerate(group):
            canvas.paste(image, ((i % columns) * tile_width, (i // columns) * height))
        canvas.save(folder / f"{name}_{page // per + 1}.png")


def run(exe, builtin, save, out, tmp, language, language_name, size_name, scale, scenario, good, broken, root):
    out.mkdir(parents=True, exist_ok=True)
    (out / "benchmark.json").write_text(json.dumps(benchmark_results(), indent=1))
    extra = ["--psp-language", language]
    if scale:
        extra += ["--window", "--ge-backend", "gpu", "--scale", str(scale)]
    extra += ["--mods-list", str(root / f"mods-{scenario}.json"),
              "--profile-resolved", str(root / f"profile-{scenario}.json"), "--profile", "pages",
              "--save-dir", str(tmp / "profile")]
    shutil.copytree(save, tmp / "profile")
    game = PagesGame(exe, builtin, save, out, tmp, *extra)
    try:
        game.boot()
        game.c.cmd("render off")
        names = []

        def shot(name, pause=0.1):
            game.picture(name, pause)
            names.append(out / (name + ".png"))

        walk_pages(game, shot, scenario)
        game.c.quit()
        game.proc.wait(120)
        sheet(out, names, f"{language_name}_{size_name}_{scenario}", 480 if not scale else 960)
        print(f"{language_name} {size_name} {scenario}: {len(names)} pictures", flush=True)
    except Exception:
        print(game.log.read_text(errors="replace")[-4000:])
        raise
    finally:
        if game.proc.poll() is None:
            game.proc.kill()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True, type=Path)
    ap.add_argument("--builtin", required=True, type=Path)
    ap.add_argument("--out", required=True, type=Path)
    ap.add_argument("--save", type=Path, default=ROOT / "work/diff/scenario_saves/day331")
    ap.add_argument("--languages", default=",".join(name for name, _, _ in LANGUAGES))
    ap.add_argument("--sizes", default=",".join(name for name, _ in SIZES))
    ap.add_argument("--scenarios", default=",".join(SCENARIOS))
    args = ap.parse_args()
    os.environ.setdefault("SDL_AUDIO_DRIVER", "dummy")
    os.environ.setdefault("SDL_VIDEODRIVER", "offscreen")
    languages = [l for l in LANGUAGES if l[0] in args.languages.split(",")]
    sizes = [s for s in SIZES if s[0] in args.sizes.split(",")]
    scenarios = [s for s in SCENARIOS if s in args.scenarios.split(",")]
    with tempfile.TemporaryDirectory() as tmp:
        good, broken, root = fixtures(Path(tmp))
        for scenario in scenarios:
            for language_name, language, _ in languages:
                for size_name, scale in sizes:
                    with tempfile.TemporaryDirectory() as gtmp:
                        run(args.exe.resolve(), args.builtin.resolve(), args.save, args.out.resolve() / language_name
                            / size_name / scenario, Path(gtmp), language, language_name, size_name, scale,
                            scenario, good, broken, root)


if __name__ == "__main__":
    main()
