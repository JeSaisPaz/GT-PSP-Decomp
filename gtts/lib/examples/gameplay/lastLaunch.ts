import { lastLaunch, launchRace } from "gtts:gameplay";

export function run(): GttsExampleResult {
  const before = lastLaunch();
  if (!before.ok) {
    if (before.code !== "unavailable") {
      return { ok: false, code: before.code, message: "unexpected error: " + before.code };
    }
    return { ok: true, value: null };
  }
  if (before.value !== null) {
    return { ok: false, code: "assertion_failed", message: "lastLaunch must be nil before launch" };
  }

  const launched = launchRace({
    courseId: "tsukuba",
    reverse: false,
    laps: 3,
    timeLimitSeconds: 0,
    aiDifficulty: "normal",
    startType: "standing",
    playerStartDelayMs: 0,
    assists: { abs: true, tcs: true, asm: false, steeringAssist: false },
    opponents: [],
  });
  if (!launched.ok) {
    return { ok: false, code: launched.code, message: "launchRace failed" };
  }

  const after = lastLaunch();
  if (!after.ok || after.value === null || after.value.courseId !== "tsukuba" || after.value.laps !== 3) {
    return { ok: false, code: "assertion_failed", message: "lastLaunch mismatch" };
  }
  return { ok: true, value: null };
}
