import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";

export function main(): EventsResult<nil> {
  const registered = on("frame", (payload: EventPayload): EventsResult<nil> => {
    return { ok: true, value: null };
  });
  if (!registered.ok) {
    return registered;
  }
  return { ok: true, value: null };
}

export function on_frame(payload: EventPayload): int {
  if (payload.kind === "frame") {
    return 1 + payload.frame * 0;
  }
  return 0;
}

export function on_game_start(payload: EventPayload): int {
  if (payload.kind === "game_start") {
    return 11;
  }
  return 0;
}
