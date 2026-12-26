import { writeText } from "gtts:unsafe/fs";

export function run(): GttsExampleResult {
  const written = writeText("data/note.txt", "saved by the mod");
  if (!written.ok) {
    return { ok: false, code: written.code, message: "writeText failed" };
  }

  const bad = writeText("../escape.txt", "nope");
  if (!bad.ok) {
    if (bad.code !== "path_denied") {
      return { ok: false, code: bad.code, message: "expected path_denied" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "path_denied", message: "escaping the data root must be denied" };
}
