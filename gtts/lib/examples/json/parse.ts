import { parse } from "gtts:json";

interface Best {
  readonly course: string;
  readonly timeMs: int;
}

export function run(): GttsExampleResult {
  const read = parse("{\"course\":\"suzuka_east\",\"timeMs\":83456}");
  if (!read.ok) {
    return { ok: false, code: read.code, message: read.message };
  }
  const best = read.value as unknown as Best;
  if (best.timeMs !== 83456) {
    return { ok: false, code: "assertion_failed", message: "wrong time" };
  }

  const bad = parse("{");
  if (!bad.ok && bad.code !== "invalid_json") {
    return { ok: false, code: bad.code, message: "expected invalid_json" };
  }
  return { ok: true, value: null };
}
