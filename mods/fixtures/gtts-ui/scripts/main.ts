import {
  defineMenu,
  definePage,
  selectMenuItem,
  setFocus,
  setHudText,
  showMenu,
  showPage,
} from "gtts:ui";
import type { UiResult } from "gtts:ui";

export function main(): UiResult<nil> {
  const hud = setHudText("lap_time", "00:00.000");
  if (!hud.ok) {
    return hud;
  }
  const menu = defineMenu({
    id: "pause_menu",
    title: "Paused",
    items: [
      { id: "resume", label: "Resume", enabled: true },
      { id: "quit", label: "Quit", enabled: true },
    ],
  });
  if (!menu.ok) {
    return menu;
  }
  const opened = showMenu("pause_menu");
  if (!opened.ok) {
    return opened;
  }
  const selected = selectMenuItem("pause_menu", 1);
  if (!selected.ok) {
    return selected;
  }
  const page = definePage({
    id: "help_page",
    title: "Help",
    lines: ["Brake before the apex.", "Exit wide on the last corner."],
  });
  if (!page.ok) {
    return page;
  }
  const pageShown = showPage("help_page");
  if (!pageShown.ok) {
    return pageShown;
  }
  const focus = setFocus("help_page", "line:0");
  if (!focus.ok) {
    return focus;
  }
  return { ok: true, value: null };
}
