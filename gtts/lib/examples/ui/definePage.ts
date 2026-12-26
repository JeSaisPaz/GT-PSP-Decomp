import { definePage } from "gtts:ui";
import type { PageSpec } from "gtts:ui";

export function run(): GttsExampleResult {
  const spec: PageSpec = {
    id: "help_page",
    title: "Controls",
    lines: ["Cross: select", "Circle: back"],
  };
  const defined = definePage(spec);
  if (!defined.ok) {
    return { ok: false, code: defined.code, message: "definePage failed" };
  }

  const empty: PageSpec = { id: "empty_page", title: "Empty", lines: [] };
  const bad = definePage(empty);
  if (!bad.ok) {
    if (bad.code !== "invalid_page") {
      return { ok: false, code: bad.code, message: "expected invalid_page" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_page", message: "page without lines must fail" };
}
