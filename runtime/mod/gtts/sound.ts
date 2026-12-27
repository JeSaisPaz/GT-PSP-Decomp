// gtts:sound inside the game's script VM (built with `--module gtts:sound`). Mods' own files are played in C++
// (runtime/mod/api/host_sound.cpp), which also keeps who asked for which music; the game's effects and tracks
// are played here by the game's own players. While a mod's music plays, the game's is stopped and what the game
// asks for is remembered; it starts again when the mod's music ends.

type Any = any;

// Something of a mod's is heard: then every frame has work.
let busy: boolean = false;
// The game's music is stopped for a mod's.
let taken: boolean = false;
// The music request followed, and whether it is a track of the game.
let heard: int = 0;
let ours: boolean = false;
let group: string = "";
let volume: float = 0.0 as float;
let started: boolean = false;
let tries: int = 0;
let fadeMs: int = 0;
// The player's volume settings as last read; empty until the game has made them.
let levels: Any = [] as Any;
// What the game would play now: [scene, group, repeat].
let wanted: Any = null;

// The player's volume settings: sounds in menus, races and replays, then music in the same order.
function gains(): Any {
  // Not there yet when the mods are loaded (game_start): the volumes stay as they are.
  const p: Any = __var("gtts:sound_hooks::volumes")();
  if (p == null) {
    return [] as Any;
  }
  const none: float = 0.0 as float;
  return [__var("main::sound").menu_se_volume, p.race_se ? p.race_se_gain : none, p.replay_se ? p.replay_se_gain : none,
          p.menu_bgm ? p.menu_bgm_gain : none, p.race_bgm ? p.race_bgm_gain : none,
          p.replay_bgm ? p.replay_bgm_gain : none] as Any;
}

// The game's BGM functions go through these (loader.ts): what it wants to hear is remembered all along, and is
// not started while a mod's music plays.
export function gamePlays(): boolean {
  return !taken;
}

export function gameWants(scene: Any, code: Any, repeat: Any): void {
  wanted = [scene, code, repeat];
}

export function gameStops(): boolean {
  wanted = null;
  return !taken;
}

// The game's own functions behind the loader's.
function playOriginal(scene: Any, code: Any, repeat: Any): void {
  __var("main::SoundUtil::gtts_bgm_play")(scene, code, repeat);
}

function stopOriginal(): void {
  __var("main::SoundUtil::gtts_bgm_stop")();
}

function fadeOriginal(time: Any): void {
  __var("main::SoundUtil::gtts_bgm_fade")(time);
}

function take(): void {
  taken = true;
  stopOriginal();
}

// The group and place in it of the track "group:number" of the game, nil when there is none.
function find(track: Any): Any {
  const music: Any = __var("main::sound").stream;
  const groups: Any = music.getGroups();
  let i: int = 0;
  while (groups != null && i < groups.size) {
    const list: Any = music.getMusics(groups[i]);
    let k: int = 0;
    while (list != null && k < list.size) {
      if (groups[i] + ":" + k == track) {
        return [groups[i], k] as Any;
      }
      k = k + 1;
    }
    i = i + 1;
  }
  return null;
}

function startTrack(told: Any): void {
  const at: Any = find(told["track"]);
  if (at == null) {
    return;
  }
  const player: Any = __var("main::sound").default;
  group = at[0];
  volume = told["volume"];
  started = false;
  tries = 0;
  player.number = at[1];
  player.volume = volume;
  player.repeat = told["loop"];
  player.fadein(group, (told["fadeMs"] as float) / (1000.0 as float));
}

// The game's player: it may need more than one try to start, and a track without a loop ends.
function follow(told: Any): void {
  const player: Any = __var("main::sound").default;
  if (player.isPlaying()) {
    started = true;
    if (told["volume"] != volume) {
      volume = told["volume"];
      player.setCurrentVolume(volume);
    }
    return;
  }
  if (started) {
    if (!told["loop"]) {
      __var("gtts:events::host")("sound.musicEnded", [heard] as Any);
    }
    return;
  }
  if (tries < 60) {
    tries = tries + 1;
    player.stop();
    player.fadein(group, (told["fadeMs"] as float) / (1000.0 as float));
  }
}

// Asks what a mod's music is now and makes the game's players fit.
function update(): void {
  const told: Any = __var("gtts:events::host")("sound.frame", levels);
  if (told == null) {
    return;
  }
  busy = told["busy"];
  const id: int = told["id"];
  if (id != 0) {
    if (!taken) {
      take();
    }
    if (id != heard) {
      if (ours) {
        stopOriginal();
      }
      heard = id;
      ours = told["game"];
      if (ours) {
        startTrack(told);
      }
    } else if (ours) {
      follow(told);
    }
  } else if (taken) {
    if (ours) {
      if (fadeMs > 0) {
        fadeOriginal((fadeMs as float) / (1000.0 as float));
      } else {
        stopOriginal();
      }
    }
    taken = false;
    ours = false;
    heard = 0;
    const next: Any = wanted;
    if (next != null) {
      // Starting it stops what plays through the loader's own functions, which forgets it.
      playOriginal(next[0], next[1], next[2]);
      wanted = next;
    }
  }
  fadeMs = 0;
}

// The settings are read only here, outside every mod's call: before the game has made them (game_start), the
// read answers nil to the library and would end a mod's call.
function tick(deltaMs: float): void {
  if (busy || levels.size == 0) {
    levels = gains();
  }
  if (busy) {
    update();
  }
}

export function start(): void {
  __var("gtts:events::onFrame")(tick as Any);
}

export function playSound(name: Any, level: Any): Any {
  if (levels.size == 0) {
    // game_start: the game has not made its sound yet, and its own code would end the mod's call.
    return __var("gtts:events::failure")("unavailable", "no sound yet: wait for the first menu") as Any;
  }
  update();
  const r: Any = __var("gtts:events::answer")(__var("gtts:events::host")("sound.play", [name, level] as Any));
  if (r.ok) {
    busy = true;
    if (r.value == 0) {
      if (level == null) {
        __var("main::sound").play(name);
      } else {
        __var("main::sound").play(name, (level as float));
      }
    }
  }
  return r;
}

export function stopSound(id: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("sound.stop", [id] as Any));
}

export function playMusic(track: Any, options: Any): Any {
  if (levels.size == 0) {
    // game_start: the game has not made its sound yet, and its own code would end the mod's call.
    return __var("gtts:events::failure")("unavailable", "no sound yet: wait for the first menu") as Any;
  }
  if (__var("gtts:events::isText")(track) && track.substr(0, 7) != "sounds/" && find(track) == null) {
    return __var("gtts:events::failure")("not_found", "the game has no such track; see tracks()");
  }
  const r: Any = __var("gtts:events::answer")(__var("gtts:events::host")("sound.music", [track, options] as Any));
  if (r.ok) {
    update();
  }
  return r;
}

export function stopMusic(time: Any): Any {
  const r: Any = __var("gtts:events::answer")(__var("gtts:events::host")("sound.musicStop", [time] as Any));
  if (r.ok) {
    if (time != null) {
      fadeMs = time.toInt();
    }
    update();
  }
  return r;
}

// The game's own music, each piece once.
export function tracks(): Any {
  const music: Any = __var("main::sound").stream;
  const groups: Any = music.getGroups();
  const out: Any = [] as Any;
  const seen: Any = __var("System::Map")();
  let i: int = 0;
  while (groups != null && i < groups.size) {
    const list: Any = music.getMusics(groups[i]);
    let k: int = 0;
    while (list != null && k < list.size) {
      const title: string = "" + list[k]["title"];
      const artist: string = "" + list[k]["artist"];
      if (seen[title + "/" + artist] == null) {
        seen[title + "/" + artist] = true;
        out.push(({ "track": groups[i] + ":" + k, "title": title, "artist": artist } as Any));
      }
      k = k + 1;
    }
    i = i + 1;
  }
  return __var("gtts:events::answer")(({ "ok": true, "value": out } as Any));
}
