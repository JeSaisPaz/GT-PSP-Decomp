import { on } from "gtts:events";
import type { EventName, EventPayload, EventsResult } from "gtts:events";

function handle(payload: EventPayload): EventsResult<nil> {
  if (payload.kind === "game_start") {
    return { ok: true, value: null };
  }
  return { ok: true, value: null };
}

export function run(): GttsExampleResult {
  const registered = on("game_start", handle);
  if (!registered.ok) {
    return { ok: false, code: "assertion_failed", message: "on(game_start) failed: " + registered.code };
  }
  if (registered.value <= 0) {
    return { ok: false, code: "assertion_failed", message: "subscription id must be positive" };
  }

  const bad = on("not_an_event" as EventName, handle);
  if (!bad.ok) {
    if (bad.code !== "invalid_event") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_event, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "unknown event must fail" };
}
