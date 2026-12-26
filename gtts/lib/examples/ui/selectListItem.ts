import { selectListItem, setListItems } from "gtts:ui";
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
  const selected = selectListItem("gear_choice", 1);
  if (!selected.ok) {
    return { ok: false, code: selected.code, message: "selectListItem failed" };
  }

  const bad = selectListItem("gear_choice", 7);
  if (!bad.ok) {
    if (bad.code !== "index_out_of_range") {
      return { ok: false, code: bad.code, message: "expected index_out_of_range" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "index_out_of_range", message: "out-of-range index must fail" };
}
