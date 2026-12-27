// lang.classes: fields are made for every instance, and a class extends another as in TypeScript.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

let made: int = 0;
function next(): int { made = made + 1; return made; }

class Item { value: int = 7; }

class Bag {
  items: int[] = [];
  table: int[][] = [[1]];
  inner: Item = new Item();
  id: int = next();
  twice: int = this.id * 2;
}

class Animal {
  log: string[] = [];
  constructor(protected legs: int, public name: string = "animal") { this.log.push("A"); }
  describe(): string { return this.name; }
}
class Dog extends Animal {
  toys: int[] = [1];
  constructor(name: string) {
    super(4, name);
    this.log.push("B");
  }
  describe(): string { return "dog " + super.describe(); }
}
class Puppy extends Dog {
  age: int = 1;
  constructor() {
    super("rex");
    this.log.push("C");
  }
  describe(): string { return "puppy, " + super.describe(); }
}
// No constructor of its own: it takes the base's, with its default.
class Bird extends Animal { eggs: int[] = [2, 3]; }
class Plain { n: int = 2; }
class Kept extends Plain {
  list: int[] = [8];
  constructor() { super(); this.n = this.n + 1; }
}

let done: boolean = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      const a: Bag = new Bag();
      const b: Bag = new Bag();
      a.items.push(1);
      a.table[0].push(2);
      a.inner.value = 1;
      notify("test own " + b.items.length + " " + b.table[0].length + " " + b.inner.value + " " + a.id + b.id + " " + b.twice);
      const one: int[] = [5];
      const nested: int[][] = [[6], [], [[9][0]]];
      notify("test one " + one[0] + one.length + nested[0][0] + nested[1].length + nested[2][0] + [4][0]);
      const p: Puppy = new Puppy();
      const q: Puppy = new Puppy();
      p.toys.push(2);
      notify("test chain " + p.describe() + " legs=" + p.log.length + q.toys.length + p.age);
      const bird: Bird = new Bird(2);
      const named: Bird = new Bird(2, "tweety");
      bird.eggs.push(4);
      notify("test inherit " + bird.describe() + " " + named.describe() + " " + named.eggs.length);
      const kept: Kept = new Kept();
      notify("test plain " + kept.n + kept.list[0]);
    }
    return { ok: true, value: null };
  });
}
