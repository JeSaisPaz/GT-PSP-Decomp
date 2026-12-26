import { readText } from "gtts:unsafe/fs";

export function run(): GttsExampleResult {
  const read = readText("readme.txt");
  if (!read.ok) {
    return { ok: false, code: read.code, message: "readText failed" };
  }
  if (read.value !== "GTTS UI mod") {
    return { ok: false, code: "not_found", message: "unexpected readme contents" };
  }

  const bad = readText("../secret.txt");
  if (!bad.ok) {
    if (bad.code !== "path_denied") {
      return { ok: false, code: bad.code, message: "expected path_denied" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "path_denied", message: "parent traversal must be denied" };
}
