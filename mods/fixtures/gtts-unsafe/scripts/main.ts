import { log } from "gtts:devtools";
import { readText } from "gtts:unsafe/fs";
import { parse } from "gtts:unsafe/json";
import { readInt } from "gtts:unsafe/mem";

export function main(): GttsExampleResult {
  const logged = log("info", "unsafe fixture loaded");
  if (!logged.ok) {
    return { ok: false, code: logged.code, message: "log failed" };
  }
  const read = readText("readme.txt");
  if (!read.ok) {
    return { ok: false, code: read.code, message: "read failed" };
  }
  const parsed = parse("{\"ok\": true}");
  if (!parsed.ok) {
    return { ok: false, code: parsed.code, message: "parse failed" };
  }
  const value = readInt("test_block", 0);
  if (!value.ok) {
    return { ok: false, code: value.code, message: "readInt failed" };
  }
  return { ok: true, value: null };
}
