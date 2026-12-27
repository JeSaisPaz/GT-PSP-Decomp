// lang.standard: what a TypeScript author writes without thinking, doing what TypeScript says: for..of,
// switch, template literals, list and text methods, Math, spread and destructuring, optional parameters,
// enums, generics, Map and Set, objects as records. expected.txt is what JavaScript prints for this file.
import { on } from "gtts:events";
import type { EventPayload, EventsResult } from "gtts:events";
import { notify } from "gtts:ui";

enum Gear { Neutral, First, Second = 5, Third }
enum Kind { Road = "road", Race = "race" }

interface Car { name: string; price: int; power: int; tags: string[]; kind: Kind; }
interface Named { name: string; }

function names<T extends Named>(items: T[]): string { return items.map((x) => x.name).join(","); }
function greet(name: string, times?: int, mark: string = "!"): string {
  let out = "";
  for (let i = 0; i < (times ?? 1); i++) out += `hi ${name}${mark}`;
  return out;
}
function total({ price, power = 1 }: { price: int; power?: int }): int { return price + power; }
function say(n: int, text: string): void { notify("test " + n + " " + text); }

function loops(): void {
  let text = "";
  for (const x of [3, 1, 2]) {
    if (x == 1) continue;
    text += x;
  }
  for (const ch of "né€") text += `[${ch}]`;
  for (const [key, value] of new Map<string, int>([["a", 1], ["b", 2]])) text += `${key}=${value};`;
  for (const x of new Set<int>([4, 4, 9])) text += `s${x}`;
  const fns: (() => int)[] = [];
  for (const x of [7, 8]) fns.push(() => x);
  for (const [i, x] of ["p", "q"].entries()) text += `${i}${x}`;
  say(1, text + fns[0]() + fns[1]());
}

function choose(g: Gear): string {
  switch (g) {
    case Gear.Neutral:
      return "n";
    case Gear.First:
    case Gear.Second: {
      const word = "moving";
      return word;
    }
    case Gear.Third:
      break;
    default:
      return "?";
  }
  return "third";
}

function switches(): void {
  let out = "";
  for (const g of [Gear.Neutral, Gear.First, Gear.Second, Gear.Third, 99 as Gear]) out += choose(g) + " ";
  for (const word of ["a", "b", "c", "d"]) {
    switch (word) {
      case "a":
        continue;
      default:
        out += "*";
      case "c":
        out += word;
        break;
      case "d":
        out += "end";
    }
    out += ".";
  }
  say(2, `${out}${Gear.Third} ${Kind.Race}`);
}

function lists(): void {
  const cars: Car[] = [
    { name: "Zonda", price: 900, power: 555, tags: ["fast", "loud"], kind: Kind.Race },
    { name: "Kei", price: 100, power: 64, tags: [], kind: Kind.Road },
    { name: "Elise", price: 400, power: 190, tags: ["light"], kind: Kind.Road },
  ];
  const cheap = cars.filter((c) => c.price < 500).map((c) => c.name);
  say(3, `${cheap.join(" + ")} ${cheap.length} ${names(cars)}`);
  const byPrice = [...cars].sort((a, b) => a.price - b.price);
  say(4, `${names(byPrice)} then ${names(cars)}`);
  const found = cars.find((c) => c.power > 100 && c.kind == Kind.Road);
  const none = cars.find((c) => c.power > 9000);
  say(5, `${found?.name} ${none?.name ?? "none"} ${none === undefined || none === null} ${cars.findIndex((c) => c.name == "Kei")} ${cars.findIndex((c) => c.name == "?")}`);
  const nums = [5, 1, 4, 1, 3];
  say(6, `${nums.some((x) => x > 4)} ${nums.every((x) => x > 1)} ${nums.includes(4)} ${nums.indexOf(1)} ${nums.lastIndexOf(1)} ${nums.indexOf(8)}`);
  say(7, `${nums.slice(1, 3).join()} | ${nums.slice(-2).join("")} | ${nums.concat([6], [7, 8]).join("")} | ${nums.join()}`);
  const sorted = nums.slice().sort((a, b) => b - a);
  const reversed = nums.slice().reverse();
  const words = ["pear", "apple", "fig"];
  words.sort();
  say(8, `${sorted.join("")} ${reversed.join("")} ${words.join()} ${nums.reduce((a, b) => a + b, 0)} ${nums.reduce((a, b) => a * b)}`);
  const stack: int[] = [1, 2];
  stack.push(3);
  stack.push(4, 5);
  const top = stack.pop();
  const first = stack.shift();
  stack.unshift(9, 8);
  const cut = stack.splice(1, 2, 7);
  stack.push(...[6, 6]);
  say(9, `${top} ${first} ${stack.join()} ${cut.join()} ${stack.at(-1)} ${Math.max(...stack)} ${Math.min(...stack)}`);
  let text = "";
  nums.forEach((x, i) => { if (i < 3) text += x; });
  const squares = Array.from({ length: 4 }, (_, i) => i * i);
  say(10, `${text} ${squares.join()} ${Array.isArray(squares)} ${[...nums, 0, ...squares].length} ${[true, false].join()} ${[1.5, 0.1].join(";")}`);
}

function texts(): void {
  const s = "  Grand Turismo, the real driving simulator  ";
  const t = s.trim();
  say(11, `${t.toUpperCase()}`);
  say(12, `${t.split(" ").length} ${t.split(",")[1].trim()} ${t.startsWith("Grand")} ${t.endsWith("tor")} ${t.includes("real")} ${t.indexOf("r")} ${t.lastIndexOf("r")}`);
  say(13, `${t.replace("r", "R")} / ${t.replaceAll("r", "")} / ${t.slice(0, 5)} ${t.slice(-9)} ${t.substring(6, 13)} ${t.charAt(0)}${t[1]}${t.charAt(99)}.`);
  say(14, `${"7".padStart(3, "0")}|${"ab".padEnd(5, ".")}|${"ab".repeat(3)}|${"Éclair ñ".toUpperCase()}|${"ÄÖ".toLowerCase()}|${"né€".length}|${"né€"[2]}|${"abc".charCodeAt(1)}`);
  say(15, `${"a".localeCompare("b")} ${["b", "c", "a"].sort((a, b) => a.localeCompare(b)).join("")} ${"a,b,,c".split(",").length} ${[..."xyz"].reverse().join("")} ${String(12)}${String(true)} ${Number("42") + 1} ${parseInt("17px")} ${parseFloat("2.5kg")} ${Number.isNaN(Number("x"))}`);
}

function numbers(): void {
  const x = 0.5;
  const third = 1 / 3.0;
  const speed = 75.17077636;
  say(16, `${x} ${x + 0.25} ${0.1 + 0.2 > 0.3} ${2.0} ${-1.5} ${100.0 * 3} ${1000000.5}`);
  say(17, `${speed.toFixed(1)} ${speed.toFixed(0)} ${third.toFixed(4)} ${Math.round(speed)} ${Math.floor(speed)} ${Math.ceil(speed)} ${Math.round(-2.5)} ${Math.floor(-2.5)} ${Math.trunc(-2.5)} ${Math.round(2.5)}`);
  const n: int = 7;
  say(18, `${Math.floor(n / 2)} ${n.toFloat() / 2} ${n % 3} ${Math.abs(-n)} ${Math.abs(n)} ${Math.min(n, 3)} ${Math.max(n, 3, 10, 2)} ${Math.sign(-n)} ${Math.pow(2, 10)} ${2 ** 3} ${Math.sqrt(81)}`);
  say(19, `${Math.sin(0).toFixed(3)} ${Math.cos(Math.PI).toFixed(3)} ${Math.atan2(1, 1).toFixed(4)} ${(Math.PI * 2).toFixed(5)} ${Math.random() < 1}`);
}

function objects(): void {
  const car = { name: "Kei", price: 100 as int, power: 64 as int };
  const { name, price: cost, ...rest } = car;
  const better = { ...car, power: 80 as int, sold: true };
  const [a, b = 20, , d, ...others] = [1, undefined, 3, 4, 5, 6] as (int | undefined)[];
  let left: int = 1;
  let right: int = 2;
  [left, right] = [right, left];
  say(20, `${name} ${cost} ${rest.power} ${better.power} ${car.power} ${better.sold} ${a} ${b} ${d} ${others.join()} ${left} ${right}`);
  const wins: Record<string, int> = {};
  wins["b"] = 2;
  wins.a = 1;
  wins.a += 5;
  delete wins["b"];
  wins.c = 3;
  say(21, `${Object.keys(wins).join()} ${Object.values(wins).join()} ${"a" in wins} ${"b" in wins} ${wins["zz"] === undefined} ${wins.a}`);
  for (const [k, v] of Object.entries(wins)) say(22, `${k}:${v}`);
  const seen = new Map<string, Car>();
  seen.set("k", { name: "Kei", price: 1, power: 2, tags: [], kind: Kind.Road });
  const got = seen.get("k");
  if (got) got.price += 41;
  const set = new Set<string>();
  set.add("x").add("y").add("x");
  say(23, `${seen.get("k")?.price} ${seen.has("k")} ${seen.has("q")} ${seen.delete("k")} ${seen.size} ${set.size} ${set.has("y")} ${[...set].join()}`);
  say(24, `${greet("Ann")} ${greet("Bo", 2, "?")} ${total({ price: 5 })} ${total({ price: 5, power: 10 })}`);
}

// Top-level code that uses lists and texts runs when main() starts.
const parts = [1, 2, 3].map((x) => x * 2);
let title = `parts ${parts.join("+")}`;
for (const part of parts) title += `:${part}`;

let done = false;

export function main(): void {
  on("menu_open", (payload: EventPayload): EventsResult<nil> => {
    if (payload.kind == "menu_open" && payload.menuId == "GTTopRoot" && !done) {
      done = true;
      loops();
      switches();
      lists();
      texts();
      numbers();
      objects();
      say(25, title);
    }
    return { ok: true, value: null };
  });
}
