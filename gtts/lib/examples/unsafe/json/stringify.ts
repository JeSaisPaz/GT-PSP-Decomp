import { stringify } from "gtts:unsafe/json";
import type { JsonValue } from "gtts:unsafe/json";

export function run(): GttsExampleResult {
  const value: JsonValue = { name: "test", count: 2, ok: true, items: [1, "two", null] };
  const encoded = stringify(value);
  if (!encoded.ok) {
    return { ok: false, code: encoded.code, message: "stringify failed" };
  }
  if (encoded.value === "") {
    return { ok: false, code: "unsupported_value", message: "stringify returned empty text" };
  }

  let big: string = "x";
  for (let i: int = 0; i < 17; i = i + 1) {
    big = big + big;
  }
  const bad = stringify(big);
  if (!bad.ok) {
    if (bad.code !== "size_exceeded") {
      return { ok: false, code: bad.code, message: "expected size_exceeded" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "size_exceeded", message: "oversized JSON output must fail" };
}
