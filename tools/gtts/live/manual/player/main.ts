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
