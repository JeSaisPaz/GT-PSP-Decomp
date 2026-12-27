// lang.language: what TypeScript says these do, they do in the game: closures and blocks, defaults,
// loops, `??` and `?.`, names used before their line, texts joined, and copies of numbers in lists
// and members.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

interface Inner { n: int; }
interface Outer { p?: Inner; }

let total: int = 0;
for (let i: int = 0; i < 4; i++) {
  total += i;
}
let step: int = 1;
let done: boolean = false;

function counter(): () => int {
  let n: int = 0;
  return (): int => { n++; return n; };
}
function given(a: int = step, list: int[] = []): int { list.push(a); return a * 10 + list.length; }
function twice(a: int, b: int = a * 2): int { return b; }
function even(n: int): boolean { return n == 0 ? true : odd(n - 1); }
function odd(n: int): boolean { return n == 0 ? false : even(n - 1); }
function later(): int { return last + new Late().v; }
function bump(v: int): void { v++; }

class Late { v: int = 4; }
class Holder {
  v: int = 0;
  constructor(public start: int) { this.v = start; }
  sum(list: int[]): int {
    let t: int = 0;
    const add = (x: int): void => { t += x + this.v; };
    add(list[0]);
    add(list[1]);
    return t;
  }
}

const last: int = 3;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const c: () => int = counter();
      c();
      let seen: int = 1;
      const read = (): int => seen;
      seen = 2;
      const fns: (() => int)[] = [];
      for (let i: int = 0; i < 3; i++) {
        fns.push((): int => i);
      }
      const down = (n: int): int => n <= 0 ? 0 : n + down(n - 1);
      notify("test closures " + c() + " " + read() + fns[0]() + fns[1]() + fns[2]() + " " + down(3));

      let x: int = 1;
      { let x: int = 2; x++; }
      for (let x: int = 7; x < 8; x++) { }
      notify("test blocks " + x + " " + total);

      step = 2;
      given();
      notify("test defaults " + given() + " " + given(5) + " " + twice(4) + " " + twice(4, 1));

      let s: string = "";
      for (let i: int = 0; i < 5; i++) {
        if (i == 1) { continue; }
        if (i == 3) { break; }
        s += i;
      }
      let j: int = 0;
      do { j++; if (j == 2) { continue; } s += j; } while (j < 3);
      notify("test loops " + s);

      const map: Record<string, int> = {};
      const none: Outer = {};
      const some: Outer = { p: { n: 2 } };
      let t: int | nil = null;
      t ??= 6;
      map["k"] ??= 8;
      notify("test nil " + (map["x"] ?? 4) + (none.p?.n ?? 5) + (some.p?.n ?? 5) + t + map["k"]);

      notify("test order " + later() + " " + even(6) + odd(7));

      const k: int = 3;
      const nothing: string | nil = null;
      notify("test text " + (k > 0) + " " + !(k > 0) + " " + nothing + " " + map["gone"] + " " + -k);

      let a: int = 1;
      const l: int[] = [];
      l.push(a);
      l[0] = 5;
      const lit: int[] = [a];
      lit[0] += 1;
      const h: Holder = new Holder(a);
      h.v += 1;
      const kept: int = h.v;
      h.v = 9;
      let word: string = "w";
      const words: string[] = [word];
      words[0] += "x";
      bump(a);
      notify("test copies " + a + l[0] + lit[0] + h.start + kept + h.v + " " + word + words[0]);

      const g: int[] = [];
      for (let i: int = 0; i < 3; i++) {
        g.push(i);
        g[i] += 1;
      }
      notify("test lists " + g[0] + g[1] + g[2] + g.length + " " + h.sum([1, 2]));
      const short: string = "a";
      const full: string = "ab";
      const accent: string = "\u00e9";
      notify("test texts " + (short < full) + " " + (full == short) + " " + full.length + accent.length);
    }
    return { ok: true, value: null };
  });
}
