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
