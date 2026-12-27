// Comparisons and `!` are true and false wherever a value is kept or given on, not the 1 and 0 of the game.
import { log } from "gtts:devtools";
import { on } from "gtts:events";
import { closePage, openPage } from "gtts:ui";
import { stringify, type JsonValue } from "gtts:json";
interface Box { v?: string; k?: int; o?: Box; f?: float }
let n: int = 3;
let done: boolean = false;
function told(name: string, v: JsonValue): void { const s = stringify({ v }); log(name + " " + (s.ok ? s.value : s.code)); }
export function main(): void {
  on("menu_open", (e) => {
    if (e.menuId != "GTTopRoot" || done) { return; }
    done = true;
    const b: Box = {}, c: Box = { v: "a", k: 2, o: {}, f: 1.5 };
    told("int", n > 2); told("int0", n > 5); told("not", !(n == 3)); told("notbool", !done); told("and", n > 2 && n < 9); told("and0", n > 5 && n < 9); told("or", n > 2 || n < 0); told("or2", n > 5 || n == 3); told("or0", n > 5 || n == 4);
    told("nil==text", b.v == "a"); told("text==text", c.v == "a"); told("nil==int", b.k == 2); told("int==int", c.k == 2); told("nil==null", b.o == null); told("obj==null", c.o == null); told("obj!=null", c.o != null); told("float", c.f == 1.5); told("floatint", (c.f ?? 0.0) > n); told("bool==", done == true); told("obj==obj", c.o == c.o);
    const kept: boolean = n >= 3; told("kept", kept); const list = [n == 3, n != 3]; told("list", list); told("Boolean", Boolean(n));
    let t = false; t = n > 2; told("set", t); told("cond", n > 2 ? "yes" : "no"); told("filter", [1, 2, 3].filter((x) => x > 1)); told("some", [1, 2, 3].some((x) => x > 2)); told("arrow", ((x: int) => x > 1)(n)); if (n > 2 && !(n > 5)) { log("if ok"); } let i: int = 0; while (i < 3) { i++; } log("while " + i + " " + (i == 3));
    const page = openPage({ title: "Truths", items: [{ kind: "toggle", id: "t", text: "On", on: n > 2, onChange: () => {} }] });
    log("page " + (page.ok ? "ok" : page.code));
    if (page.ok) {
      closePage(page.value);
    }
  });
}
