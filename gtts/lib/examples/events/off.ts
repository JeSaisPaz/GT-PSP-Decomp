import { off, on } from "gtts:events";
import type { EventPayload, EventsResult, SubscriptionId } from "gtts:events";

function handle(payload: EventPayload): EventsResult<nil> {
  if (payload.kind === "frame") {
    return { ok: true, value: null };
  }
  return { ok: true, value: null };
}

export function run(): GttsExampleResult {
  const registered = on("frame", handle);
  if (!registered.ok) {
    return { ok: false, code: "assertion_failed", message: "on(frame) failed: " + registered.code };
  }
  const removed = off(registered.value);
  if (!removed.ok) {
    return { ok: false, code: "assertion_failed", message: "off failed: " + removed.code };
  }
  if (removed.value !== null) {
    return { ok: false, code: "assertion_failed", message: "off must return nil on success" };
  }

  const unknown: SubscriptionId = 0;
  const bad = off(unknown);
  if (!bad.ok) {
    if (bad.code !== "invalid_subscription") {
      return { ok: false, code: "assertion_failed", message: "expected invalid_subscription, got " + bad.code };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "assertion_failed", message: "unknown subscription must fail" };
}
