import { exists } from "gtts:unsafe/fs";

export function main(): GttsExampleResult {
  const present = exists("readme.txt");
  if (!present.ok) {
    return { ok: false, code: present.code, message: "exists failed" };
  }
  return { ok: true, value: null };
}
