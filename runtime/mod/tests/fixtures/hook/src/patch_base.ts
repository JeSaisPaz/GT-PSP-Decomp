import type { EventPayload } from "gtts:events";

export function on_frame(payload: EventPayload): int {
  if (payload.kind === "frame") {
    return 1;
  }
  return 0;
}
