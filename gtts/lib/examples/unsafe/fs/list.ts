import { list } from "gtts:unsafe/fs";

export function run(): GttsExampleResult {
  const entries = list("data");
  if (!entries.ok) {
    return { ok: false, code: entries.code, message: "list failed" };
  }
  if (entries.value.length < 1) {
    return { ok: false, code: "not_found", message: "data directory fixture must have entries" };
  }

  const bad = list("../");
  if (!bad.ok) {
    if (bad.code !== "path_denied") {
      return { ok: false, code: bad.code, message: "expected path_denied" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "path_denied", message: "listing outside the sandbox must be denied" };
}
