// gtts:std: what TypeScript's lists, texts, maps and numbers can do, for the calls the compiler makes of
// them (tools/gtts/compiler/std.mjs). A mod cannot import it. In a library script a list of type any has
// `size`, not `length`, and the game's own list methods.
type Any = any;

function host(name: string, args: Any): Any {
  return __var("main::pdiext::MSystemPatch::pcHost")(name, args);
}

// Whether TypeScript takes `value` for true, where its type does not say what it is. The game's `!` answers
// no truth for a text, list or object and ends a mod for a function or null, so the class is asked first.
// A double is of no class of its own: its text tells zero.
export function truthy(value: Any): Any {
  if (value == null) {
    return false;
  }
  if (value.isInstanceOf(__var("System::String"))) {
    return value != "";
  }
  if (value.isInstanceOf(__var("System::Bool")) || value.isInstanceOf(__var("System::Int")) ||
      value.isInstanceOf(__var("System::Float"))) {
    return value ? true : false;
  }
  if (value.isInstanceOf(__var("System::Map")) || value.isInstanceOf(__var("System::Array"))) {
    return true;
  }
  const text: Any = value.toString();
  return text != "0" && text != "NaN";
}

// ---- lists ----

export function list_map(list: Any, f: Any): Any {
  const out: Any = [];
  let i: int = 0;
  while (i < list.size) {
    out.push(f(list[i], i, list));
    i++;
  }
  return out;
}

export function list_filter(list: Any, f: Any): Any {
  const out: Any = [];
  let i: int = 0;
  while (i < list.size) {
    const item: Any = list[i];
    const answer: Any = f(item, i, list);
    if (answer == true || (answer != false && truthy(answer))) {
      out.push(item);
    }
    i++;
  }
  return out;
}

export function list_findIndex(list: Any, f: Any): Any {
  let i: int = 0;
  while (i < list.size) {
    const answer: Any = f(list[i], i, list);
    if (answer == true || (answer != false && truthy(answer))) {
      return i;
    }
    i++;
  }
  return -1;
}

export function list_find(list: Any, f: Any): Any {
  let i: int = 0;
  while (i < list.size) {
    const item: Any = list[i];
    const answer: Any = f(item, i, list);
    if (answer == true || (answer != false && truthy(answer))) {
      return item;
    }
    i++;
  }
  return null;
}

export function list_findLast(list: Any, f: Any): Any {
  let i: int = list.size - 1;
  while (i >= 0) {
    const item: Any = list[i];
    const answer: Any = f(item, i, list);
    if (answer == true || (answer != false && truthy(answer))) {
      return item;
    }
    i--;
  }
  return null;
}

export function list_some(list: Any, f: Any): Any {
  return list_findIndex(list, f) >= 0;
}

export function list_every(list: Any, f: Any): Any {
  let i: int = 0;
  while (i < list.size) {
    const answer: Any = f(list[i], i, list);
    if (answer != true && (answer == false || !truthy(answer))) {
      return false;
    }
    i++;
  }
  return true;
}

export function list_forEach(list: Any, f: Any): void {
  let i: int = 0;
  while (i < list.size) {
    f(list[i], i, list);
    i++;
  }
}

export function list_reduce(list: Any, f: Any, start: Any): Any {
  let total: Any = start;
  let i: int = 0;
  while (i < list.size) {
    total = f(total, list[i], i, list);
    i++;
  }
  return total;
}

// reduce without a start value: the first item is it; null for an empty list.
export function list_reduceFirst(list: Any, f: Any): Any {
  if (list.size == 0) {
    return null;
  }
  let total: Any = list[0];
  let i: int = 1;
  while (i < list.size) {
    total = f(total, list[i], i, list);
    i++;
  }
  return total;
}

export function list_indexOf(list: Any, item: Any, from: Any): Any {
  let i: int = from == null ? 0 : from;
  if (i < 0) {
    i = i + list.size < 0 ? 0 : i + list.size;
  }
  while (i < list.size) {
    if (list[i] == item) {
      return i;
    }
    i++;
  }
  return -1;
}

export function list_lastIndexOf(list: Any, item: Any): Any {
  let i: int = list.size - 1;
  while (i >= 0) {
    if (list[i] == item) {
      return i;
    }
    i--;
  }
  return -1;
}

export function list_includes(list: Any, item: Any): Any {
  return list_indexOf(list, item, null) >= 0;
}

// As JavaScript: null is empty, truths are words. `items` says what the list holds: 0 texts or numbers,
// 1 truths, which the game counts as 1 and 0, 2 anything.
export function list_join(list: Any, sep: Any, items: Any): Any {
  const between: Any = sep == null ? "," : sep;
  let out: Any = "";
  let i: int = 0;
  while (i < list.size) {
    const item: Any = list[i];
    if (i > 0) {
      out = out + between;
    }
    if (item != null) {
      if (items == 1 || (items == 2 && item.isInstanceOf(__var("System::Bool")))) {
        out = out + (item ? "true" : "false");
      } else {
        out = out + item;
      }
    }
    i++;
  }
  return out;
}

// A position counted from the end when negative, inside the list.
function place(i: Any, size: int): int {
  if (i < 0) {
    return i + size < 0 ? 0 : i + size;
  }
  return i > size ? size : i;
}

export function list_slice(list: Any, from: Any, to: Any): Any {
  const size: int = list.size;
  const out: Any = [];
  let i: int = from == null ? 0 : place(from, size);
  const end: int = to == null ? size : place(to, size);
  while (i < end) {
    out.push(list[i]);
    i++;
  }
  return out;
}

export function list_append(list: Any, more: Any): Any {
  let i: int = 0;
  const count: int = more.size;
  while (i < count) {
    list.push(more[i]);
    i++;
  }
  return list;
}

// Each of `more` is a list, whose items are added, or an item.
export function list_concat(list: Any, more: Any): Any {
  const out: Any = list_slice(list, null, null);
  let i: int = 0;
  while (i < more.size) {
    const part: Any = more[i];
    if (part != null && part.isInstanceOf(__var("System::Array"))) {
      list_append(out, part);
    } else {
      out.push(part);
    }
    i++;
  }
  return out;
}

export function list_reverse(list: Any): Any {
  let i: int = 0;
  let j: int = list.size - 1;
  while (i < j) {
    const item: Any = list[i];
    list[i] = null;
    list[i] = list[j];
    list[j] = null;
    list[j] = item;
    i++;
    j--;
  }
  return list;
}

// JavaScript's sort with a function: in place, and equal items keep their order (a merge sort).
export function list_sort(list: Any, compare: Any): Any {
  const n: int = list.size;
  // A list in order, as one sorted every frame mostly is, takes one pass.
  let sorted: int = 1;
  while (sorted < n && compare(list[sorted - 1], list[sorted]) <= 0) {
    sorted++;
  }
  if (sorted >= n) {
    return list;
  }
  let from: Any = list_slice(list, null, null);
  let to: Any = list_slice(list, null, null);
  let width: int = 1;
  while (width < n) {
    let low: int = 0;
    while (low < n) {
      const middle: int = low + width < n ? low + width : n;
      const high: int = low + width + width < n ? low + width + width : n;
      let a: int = low;
      let b: int = middle;
      let k: int = low;
      while (k < high) {
        // An item takes a value of another kind only when it is nil: a whole number would cut a fraction.
        to[k] = null;
        if (a < middle && (b >= high || compare(from[a], from[b]) <= 0)) {
          to[k] = from[a];
          a++;
        } else {
          to[k] = from[b];
          b++;
        }
        k++;
      }
      low = low + width + width;
    }
    const swap: Any = from;
    from = to;
    to = swap;
    width = width + width;
  }
  let i: int = 0;
  while (i < n) {
    list[i] = null;
    list[i] = from[i];
    i++;
  }
  return list;
}

// Texts sorted as sort() does them.
export function list_sortText(list: Any): Any {
  list.sort();
  return list;
}

export function list_pop(list: Any): Any {
  return list.size == 0 ? null : list.pop();
}

export function list_shift(list: Any): Any {
  return list.size == 0 ? null : list.shift();
}

export function list_unshift(list: Any, items: Any): Any {
  let i: int = items.size - 1;
  while (i >= 0) {
    list.unshift(items[i]);
    i--;
  }
  return list.size;
}

// Takes `count` items out at `from` (all after it when count is null), puts `items` there, answers what it took.
export function list_splice(list: Any, from: Any, count: Any, items: Any): Any {
  const size: int = list.size;
  const start: int = place(from, size);
  let take: int = count == null ? size - start : count;
  take = take < 0 ? 0 : take > size - start ? size - start : take;
  const out: Any = list_slice(list, start, start + take);
  const rest: Any = list_slice(list, start + take, null);
  while (list.size > start) {
    list.pop();
  }
  list_append(list, items);
  list_append(list, rest);
  return out;
}

export function list_at(list: Any, i: Any): Any {
  const k: int = i < 0 ? i + list.size : i;
  return k >= 0 && k < list.size ? list[k] : null;
}

// Math.min(...list) and Math.max(...list); null for an empty list.
export function list_min(list: Any): Any {
  return list_reduceFirst(list, (a: Any, b: Any): Any => b < a ? b : a);
}

export function list_max(list: Any): Any {
  return list_reduceFirst(list, (a: Any, b: Any): Any => b > a ? b : a);
}

// Array.from({ length: n }, f) and Array<T>(n).fill(x).
export function list_of(count: Any, f: Any): Any {
  const out: Any = [];
  let i: int = 0;
  while (i < count) {
    out.push(f(null, i));
    i++;
  }
  return out;
}

export function list_fill(list: Any, item: Any): Any {
  let i: int = 0;
  while (i < list.size) {
    list[i] = null;
    list[i] = item;
    i++;
  }
  return list;
}

export function list_entries(list: Any): Any {
  const out: Any = [];
  let i: int = 0;
  while (i < list.size) {
    out.push([i, list[i]]);
    i++;
  }
  return out;
}

export function list_isArray(value: Any): Any {
  return value != null && value.isInstanceOf(__var("System::Array"));
}

// ---- maps, sets and object literals: the game's maps, kept in the order of their keys ----

export function map_has(map: Any, key: Any): Any {
  return map.find(key) != null;
}

export function map_delete(map: Any, key: Any): Any {
  if (map.find(key) == null) {
    return false;
  }
  map.erase(key);
  return true;
}

export function map_clear(map: Any): void {
  map.clear();
}

// The entries of a map as [key, value], by the game's own iterator: `fetch_next` moves it on and
// __eval() reads where it is. The size says how often: at the end fetch_next is nil, which is no condition.
export function map_entries(map: Any): Any {
  const out: Any = [];
  const it: Any = map.iterator;
  let left: int = map.size;
  while (left > 0) {
    const more: Any = it.fetch_next;
    const entry: Any = __eval(it);
    out.push([entry[0], entry[1]]);
    left--;
  }
  return out;
}

export function map_keys(map: Any): Any {
  const out: Any = [];
  const it: Any = map.iterator;
  let left: int = map.size;
  while (left > 0) {
    const more: Any = it.fetch_next;
    const entry: Any = __eval(it);
    out.push(entry[0]);
    left--;
  }
  return out;
}

export function map_values(map: Any): Any {
  const out: Any = [];
  const it: Any = map.iterator;
  let left: int = map.size;
  while (left > 0) {
    const more: Any = it.fetch_next;
    const entry: Any = __eval(it);
    out.push(entry[1]);
    left--;
  }
  return out;
}

export function map_forEach(map: Any, f: Any): void {
  const entries: Any = map_entries(map);
  let i: int = 0;
  while (i < entries.size) {
    f(entries[i][1], entries[i][0], map);
    i++;
  }
}

export function set_forEach(set: Any, f: Any): void {
  const keys: Any = map_keys(set);
  let i: int = 0;
  while (i < keys.size) {
    f(keys[i], keys[i], set);
    i++;
  }
}

export function set_add(set: Any, value: Any): Any {
  set[value] = true;
  return set;
}

export function set_of(values: Any): Any {
  const out: Any = {};
  let i: int = 0;
  while (i < values.size) {
    out[values[i]] = true;
    i++;
  }
  return out;
}

export function map_set(map: Any, key: Any, value: Any): Any {
  map[key] = value;
  return map;
}

export function map_of(entries: Any): Any {
  const out: Any = {};
  let i: int = 0;
  while (i < entries.size) {
    out[entries[i][0]] = entries[i][1];
    i++;
  }
  return out;
}

// Object spread and Object.assign: the keys of `from` set on `to`.
export function object_assign(to: Any, from: Any): Any {
  if (from != null) {
    const it: Any = from.iterator;
    let left: int = from.size;
    while (left > 0) {
      const more: Any = it.fetch_next;
      const entry: Any = __eval(it);
      to[entry[0]] = entry[1];
      left--;
    }
  }
  return to;
}

// The rest of an object literal after `{ a, b, ...rest }`.
export function object_without(from: Any, keys: Any): Any {
  const out: Any = object_assign({}, from);
  let i: int = 0;
  while (i < keys.size) {
    map_delete(out, keys[i]);
    i++;
  }
  return out;
}

// ---- texts ----

// A value the code gives no type, as a text.
export function text_of(value: Any): Any {
  if (value == null) {
    return "null";
  }
  if (value.isInstanceOf(__var("System::Bool"))) {
    return value ? "true" : "false";
  }
  return "" + value;
}

export function text_length(s: Any): Any { return host("text.length", [s]); }
export function text_at(s: Any, i: Any): Any { return host("text.at", [s, i]); }
export function text_charAt(s: Any, i: Any): Any { return host("text.charAt", [s, i]); }
export function text_item(s: Any, i: Any): Any { return host("text.item", [s, i]); }
export function text_charCodeAt(s: Any, i: Any): Any { return host("text.charCodeAt", [s, i]); }
export function text_slice(s: Any, a: Any, b: Any): Any { return host("text.slice", [s, a, b]); }
export function text_substring(s: Any, a: Any, b: Any): Any { return host("text.substring", [s, a, b]); }
export function text_substr(s: Any, a: Any, b: Any): Any { return host("text.substr", [s, a, b]); }
export function text_indexOf(s: Any, what: Any, from: Any): Any { return host("text.indexOf", [s, what, from]); }
export function text_lastIndexOf(s: Any, what: Any, from: Any): Any { return host("text.lastIndexOf", [s, what, from]); }
export function text_includes(s: Any, what: Any, from: Any): Any { return host("text.includes", [s, what, from]); }
export function text_startsWith(s: Any, what: Any, from: Any): Any { return host("text.startsWith", [s, what, from]); }
export function text_endsWith(s: Any, what: Any, end: Any): Any { return host("text.endsWith", [s, what, end]); }
export function text_split(s: Any, sep: Any, limit: Any): Any { return host("text.split", [s, sep, limit]); }
export function text_replace(s: Any, what: Any, with_: Any): Any { return host("text.replace", [s, what, with_]); }
export function text_replaceAll(s: Any, what: Any, with_: Any): Any { return host("text.replaceAll", [s, what, with_]); }
export function text_toUpperCase(s: Any): Any { return host("text.upper", [s]); }
export function text_toLowerCase(s: Any): Any { return host("text.lower", [s]); }
export function text_trim(s: Any): Any { return host("text.trim", [s]); }
export function text_trimStart(s: Any): Any { return host("text.trimStart", [s]); }
export function text_trimEnd(s: Any): Any { return host("text.trimEnd", [s]); }
export function text_padStart(s: Any, n: Any, fill: Any): Any { return host("text.padStart", [s, n, fill]); }
export function text_padEnd(s: Any, n: Any, fill: Any): Any { return host("text.padEnd", [s, n, fill]); }
export function text_repeat(s: Any, n: Any): Any { return host("text.repeat", [s, n]); }
export function text_localeCompare(a: Any, b: Any): Any { return host("text.compare", [a, b]); }
export function text_concat(s: Any, more: Any): Any { return s + list_join(more, "", 0); }

// ---- numbers ----

export function num_toFixed(x: Any, digits: Any): Any { return host("num.fixed", [x, digits]); }
export function num_from(x: Any): Any { return host("num.from", [x]); }
export function num_parseFloat(x: Any): Any { return host("num.parseFloat", [x]); }
export function num_parseInt(x: Any, radix: Any): Any { return host("num.parseInt", [x, radix]); }
export function num_isNaN(x: Any): Any { return x != x; }
export function math_random(): Any { return host("math.random", []); }
export function math_atan2(y: Any, x: Any): Any { return host("math.atan2", [y, x]); }
