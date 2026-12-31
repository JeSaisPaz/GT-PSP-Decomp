# HD tracks: how the textures are tried

Design and plan: `docs/specs/2026-12-31-hd-tracks-design.md`, `docs/plans/2026-12-31-hd-tracks.md`. Everything made from the
disc stays in `work/hdtracks/`.

1. `fetch.py work/hdtracks/sources`: the CC0 scans and models of `sources.tsv`.
2. `blender -b --factory-startup -P blender/materials.py -- work/hdtracks/sources work/hdtracks/library asphalt concrete grass foliage rock`:
   the materials (under Blender 5.2.6; 40 to 210 s each on an RTX 2070 SUPER).
3. `shots.py grandvalley_ps2 OUT ... --dump work/hdtracks/gv/dump`: the game's own textures by their keys.
4. `mod.py assets/hdtracks/recipes.tsv DUMP LIBRARY OUT`: the trial mod; every texture is measured.
5. `shots.py ... --mod OUT`: the same pictures with it. Two runs without a change are equal to the last pixel.

Grand Valley, both directions, race and replay: 353 textures in the dump, 187 of them of the course's own palette pictures.
Film with `--anisotropy 16`: without it HD textures blur sooner than the game's own at flat angles (to be mended in Task 7).

## Trees and people

Flat textures of photographed trees and people cannot be sharpened well, so these are whole models of our own making (kind `model`):

- `blender -b --factory-startup -P blender/trees.py -- assets/hdtracks/trees.json work/hdtracks/trees`: about 90 s for ten.
- People need MPFB 2.0.18 (`blender --command extension install-file`, with `BLENDER_USER_RESOURCES` set to a folder of its own)
  and these packs of files.makehumancommunity.org/asset_packs, all CC0, unpacked in its data folder; others are partly CC-BY:

  - system.zip: `b542127a8e25547c7c29c19f2d1d2adb9a664c80396ecd694095dbc8028a0107`
  - poses01.zip: `67b1d14923adda85f371f81e1c529fcd058f975d0bf93848838e1a3860705b7d`
  - poses03.zip: `9ea09bab67c99fecf35d149fcb295c2cfa998167053aad2bab566d9053a8acf8`
  - shirts01.zip: `a5a723b0e84a109bb190fcfeac7f1de4138d875da3e30fe5b3340eac9f38bcd3`
  - pants01.zip: `e4e0ec60db34f279be291a83cfd7b342a7c5cf09bb7676682a5f39f4f6ac4ad9`

  Render `assets/hdtracks/drawings/merch/*.svg` (shirts, flags, banner) to PNG with `resvg --use-font-file 'tools/fonts/src/Rubik[wght].ttf' -w 768` into PRINTS,
  then `blender -b -P blender/people.py -- assets/hdtracks/people.json DATA PRINTS work/hdtracks/people`: about 3 min for 42 people.
  The game mirrors half of the seated rows: no letters on flags.

The outline of a tree has to stay inside the original's: the game trims its cards there. `join.model` takes away what is far outside.

## How far Grand Valley has come (31 December)

- 187 of the 187 course textures of Grand Valley (both directions, race and replay) have a recipe in `assets/hdtracks/recipes.tsv`: 198 lines with trees, people, skies and smoke; 0 fail the measure except 5 small noisy panels accepted by eye (ledger).
- `mod.py`: about 6 minutes for all if run by parts (`--only`), about 380 MB of PNG; thickest picture 2048 a side.
- Drawing time, measured: 38 signs 25 min, 29 rails and fences 25 min, 30 walls and buildings 26 min, 37 ground/sky/hills by the main session 17 min, 44 small panels by nine DeepSeek helpers 14 to 22 min. Extrapolation for the other 44 courses (about 10,000 textures, ~60 times Grand Valley): about 20 to 30 hours of drawing with this many helpers, plus the joining tool and the launcher work. The count of Task 5 will replace this guess.
- Speed, trial mod (PNG pictures, not the final store): 6.76 ms a picture without, 8.51 ms with (p50, 1080p, 12 cars, RTX 2070 SUPER, 6000 pictures): 1.75 ms slower. Too slow: Task 7 must reach the 1 ms limit.
- Flicker (second difference over frames): forward start 8.9 before, 11.0 after; far hill 3.2 before, 3.9 after.

## Groups of the other courses (Task 9)

Made from `work/hdtracks/gv/all_keys.tsv` (10,326 course keys across 72 pack files, 45 courses + 27 reverses): first merge courses that share most textures (average Jaccard over their packs), then pack those clusters into **9 groups of 8** — one owner deck per group (ceil(72/8) = 9). A sign that is already drawn is not drawn again in another group.

| # | Courses | Keys |
|---|---|---|
| 1 | newyork_ps2, r_newyork_ps2, seattle_ps2, r_seattle_ps2, seoul_ps2, r_seoul_ps2, paris_tarmac_ps2, r_paris_tarmac_ps2 | 2539 |
| 2 | montecarlo_ps2, tsukuba_ps2, oval_ps2, nurburgring_ps2, trialmt_ps2, r_trialmt_ps2, tahiti_maze_ps2, r_tahiti_maze_ps2 | 1692 |
| 3 | akasaka_ps2, r_akasaka_ps2, nursnow_ps2, r_nursnow_ps2, icerace_ps2, r_icerace_ps2, sarthe_ps2, sarthe_old_ps2 | 1451 |
| 4 | capri_ps2, r_capri_ps2, deepforest_ps2, r_deepforest_ps2, fisco_ps2, new_fisco_ps2, kashiwa_ps2, r_kashiwa_ps2 | 1402 |
| 5 | apricot_ps2, r_apricot_ps2, assisi_ps2, r_assisi_ps2, laguna_ps2, suzuka_ps2, suzuka_east_ps2, suzuka_west_ps2 | 1127 |
| 6 | grandcanyon_ps2, r_grandcanyon_ps2, smtsouth_ps2, r_smtsouth_ps2, infineon_ps2, motegi_ps2, motegi_east_ps2, motegi_west_ps2 | 965 |
| 7 | 20r60r_ps2, r_20r60r_ps2, autumn_ps2, r_autumn_ps2, mini_ps2, r_mini_ps2, testcourse_ps2, valencia_ps2 | 711 |
| 8 | grandvalley_east_ps2, r_grandvalley_east_ps2, grandvalley_ps2, r_grandvalley_ps2, highspeedring_ps2, r_highspeedring_ps2, midfield_ps2, r_midfield_ps2 (Grand Valley done) | 582 |
| 9 | yosemite_dirt_ps2, r_yosemite_dirt_ps2, yosemite_dirt_short_ps2, r_yosemite_dirt_short_ps2, yosemite_dirt_mini_ps2, r_yosemite_dirt_mini_ps2, yosemite_ps2, r_yosemite_ps2 | 122 |
