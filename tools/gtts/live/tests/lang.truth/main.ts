// lang.truth: a condition is true or false as in TypeScript, whatever the value: the game itself takes
// texts, lists and objects for false and ends a mod for null. expected.txt is what JavaScript prints.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

class K { z: int = 1; }
interface Holder { name?: string; tags?: string[]; count: int; }

function f_obj(v: { p: int } | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_nobj(v: { p: int } | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_emptyobj(v: object): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_list(v: int[] | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_emptylist(v: int[]): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_inst(v: K | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_func(v: (() => number) | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); return out; }
function f_str(v: string): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_emptystr(v: string): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_nstr(v: string | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_optstr(v: string | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_num(v: int): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_zero(v: int): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_nnum(v: int | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_optnum(v: int | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_half(v: float): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_yes(v: boolean): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_no(v: boolean): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_nbool(v: boolean | nil): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_anyobj(v: any): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_anystr(v: any): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_anytext(v: any): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_anynil(v: any): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_anynum(v: any): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_anylist(v: any): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_anyfalse(v: any): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_mixed(v: string | int): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }
function f_undef(v: int | undefined): string { let out = v ? "1" : "0"; out += !v ? "1" : "0"; if (v) out += "if"; out += Boolean(v); const a: unknown = v && "and"; const o: unknown = v || "or"; out += String(a) === "and" ? "A" : "a"; out += String(o) === "or" ? "O" : "o"; return out; }

function untyped(v: any): string { return (v ? "1" : "0") + (!v ? "1" : "0") + Boolean(v); }

function run(): void {
  const half: double = 0.5;
  notify("untyped " + untyped(half) + " " + untyped(half - half) + " " + untyped(() => 1) + " " + untyped(new K()) + " " + untyped("0") + " " + untyped(1.5 as float));
  notify("obj " + f_obj({ p: 1 }));
  notify("nobj " + f_nobj(null));
  notify("emptyobj " + f_emptyobj({}));
  notify("list " + f_list([1]));
  notify("emptylist " + f_emptylist([]));
  notify("inst " + f_inst(new K()));
  notify("func " + f_func(() => 1));
  notify("str " + f_str("a"));
  notify("emptystr " + f_emptystr(""));
  notify("nstr " + f_nstr(null));
  notify("optstr " + f_optstr("b"));
  notify("num " + f_num(3));
  notify("zero " + f_zero(0));
  notify("nnum " + f_nnum(null));
  notify("optnum " + f_optnum(0));
  notify("half " + f_half(0.5));
  notify("yes " + f_yes(true));
  notify("no " + f_no(false));
  notify("nbool " + f_nbool(null));
  notify("anyobj " + f_anyobj({ p: 1 }));
  notify("anystr " + f_anystr(""));
  notify("anytext " + f_anytext("z"));
  notify("anynil " + f_anynil(null));
  notify("anynum " + f_anynum(0));
  notify("anylist " + f_anylist([]));
  notify("anyfalse " + f_anyfalse(false));
  notify("mixed " + f_mixed("m"));
  notify("undef " + f_undef(undefined));
  const items: (Holder | null)[] = [{ count: 0 }, null, { count: 2, name: "" }, { count: 3, name: "n", tags: [] }];
  notify("kept " + items.filter((x) => x).length + " " + items.filter((x) => x?.name).length + " " + items.some((x) => x?.tags) + " " + items.every((x) => x));
  const h: Holder = items[3] as Holder;
  const name = h.name || "none";
  const other = items[2]?.name || "none";
  let filled: string | nil = null;
  filled ||= "filled";
  let kept: string = "k";
  kept &&= kept + "&";
  let n = 3;
  while (n) n--;
  notify("values " + name + " " + other + " " + filled + " " + kept + " " + n + " " + (h && h.count) + " " + (h.tags ? "tags" : "no tags"));
}

let done = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      run();
    }
    return { ok: true, value: null };
  });
}
