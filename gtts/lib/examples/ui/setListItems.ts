import { setListItems } from "gtts:ui";
import type { ListItem } from "gtts:ui";

export function run(): GttsExampleResult {
  const items: ListItem[] = [
    { id: "auto", label: "Automatic" },
    { id: "manual", label: "Manual" },
  ];
  const set = setListItems("gear_choice", items);
  if (!set.ok) {
    return { ok: false, code: set.code, message: "setListItems failed" };
  }

  const bad = setListItems("gear_choice", []);
  if (!bad.ok) {
    if (bad.code !== "invalid_list") {
      return { ok: false, code: bad.code, message: "expected invalid_list" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_list", message: "empty list must fail" };
}
