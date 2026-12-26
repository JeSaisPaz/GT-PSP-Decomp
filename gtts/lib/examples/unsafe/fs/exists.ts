import { exists } from "gtts:unsafe/fs";

export function run(): GttsExampleResult {
  const present = exists("readme.txt");
  if (!present.ok) {
    return { ok: false, code: present.code, message: "exists failed" };
  }
  if (present.value !== true) {
    return { ok: false, code: "not_found", message: "readme.txt must exist in the fixture" };
  }

  const bad = exists("../secret.txt");
  if (!bad.ok) {
    if (bad.code !== "path_denied") {
      return { ok: false, code: bad.code, message: "expected path_denied" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "path_denied", message: "escaping the sandbox must be denied" };
}
