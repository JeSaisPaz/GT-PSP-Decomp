import { selectListItem, selectedListItem, setListItems } from "gtts:ui";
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
  const current = selectedListItem("gear_choice");
  if (!current.ok) {
    return { ok: false, code: current.code, message: "selectedListItem failed" };
  }
  if (current.value !== 1) {
    return { ok: false, code: "index_out_of_range", message: "selected index was not recorded" };
  }

  const bad = selectedListItem("missing_list");
  if (!bad.ok) {
    if (bad.code !== "unknown_list") {
      return { ok: false, code: bad.code, message: "expected unknown_list" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_list", message: "unknown list must fail" };
}
