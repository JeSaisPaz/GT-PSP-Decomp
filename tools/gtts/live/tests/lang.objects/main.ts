// lang.objects: members of object literals are read and written as in TypeScript: nested, in a list,
// of a returned object and of a value nothing else holds.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { credits } from "gtts:career";
import { notify } from "gtts:ui";

interface Point { x: int; y: int; }
interface Named { name: string; }
interface Shape { count: int; inner: Named; size: int; }

function make(): Point { return { x: 3, y: 4 }; }

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const shape: Shape = { count: 1, inner: { name: "x" }, size: 9 };
      shape.count = shape.count + 1;
      shape.count += 10;
      shape.inner.name = "y";
      // `size` of an object literal is the number of its keys.
      notify("test object " + shape.count + shape.inner.name + shape.size);
      const points: Point[] = [{ x: 5, y: 1 }, { x: 6, y: 2 }];
      points[1].x = 7;
      notify("test list " + points[0].x + points[1].x + points[1].y);
      const kept: Point = make();
      kept.y = kept.y + make().x;
      notify("test returned " + kept.x + kept.y + make().y);
      const q: int = ({ q: 9 } as { q: int }).q;
      notify("test unheld " + q + (credits().ok ? 1 : 0));
      const map: Record<string, int> = { a: 1 };
      map["b"] = 2;
      const none: int = map["c"];
      if (none == null) {
        notify("test missing " + map["a"] + map["b"]);
      }
    }
    return { ok: true, value: null };
  });
}
