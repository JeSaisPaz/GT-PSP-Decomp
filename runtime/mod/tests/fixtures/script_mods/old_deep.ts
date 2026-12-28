// Built by the compiler of 0.3.0 and never again: it asked for 16 places for values whatever a function needed.
import { notify } from "gtts:ui";

export function main(): void {
  const o = { a: { b: { c: { d: { e: { f: { g: { h: 1 } } } } } } } };
  notify(String(o.a.b.c.d.e.f.g.h));
}
