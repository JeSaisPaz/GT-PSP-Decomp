import { car, race } from "gtts:gameplay";

// Finds who leads the race.
export function run(): GttsExampleResult {
  const now = race();
  if (!now.ok) {
    return { ok: false, code: now.code, message: now.message };
  }
  let leader: string = "";
  let i: int = 0;
  while (i < now.value.cars) {
    const one = car(i);
    if (one.ok && one.value.position == 1) {
      leader = one.value.name;
    }
    i = i + 1;
  }
  if (leader == "") {
    return { ok: false, code: "assertion_failed", message: "somebody must lead" };
  }
  const wrong = car(99);
  if (wrong.ok || wrong.code != "invalid_index") {
    return { ok: false, code: "assertion_failed", message: "the race has no car 99" };
  }
  return { ok: true, value: null };
}
