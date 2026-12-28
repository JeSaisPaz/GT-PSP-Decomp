// TypeScript's lists, texts, maps, sets, numbers, Math, Object and Array in a mod: most calls become a call
// of gtts:std (runtime/mod/gtts/std.ts), Math the game's own module, and a few a couple of instructions.
import { ts } from './subset.mjs';

// The kind of value `node` is, for the calls of its methods.
export function kindOf(checker, node) {
  return kindOfType(checker, checker.getTypeAtLocation(node));
}

export function kindOfType(checker, type) {
  if (type.isUnion()) {
    const some = type.types.filter((t) => !(t.flags & (ts.TypeFlags.Null | ts.TypeFlags.Undefined)));
    const kinds = new Set(some.map((t) => kindOfType(checker, t)));
    return kinds.size === 1 ? [...kinds][0] : null;
  }
  if (type.isIntersection()) return type.types.some((t) => t.flags & ts.TypeFlags.NumberLike) ? 'number' : null;
  if (type.flags & ts.TypeFlags.StringLike) return 'text';
  if (type.flags & ts.TypeFlags.NumberLike) return 'number';
  if (checker.isArrayType(type) || checker.isTupleType(type)) return 'list';
  const name = type.symbol?.getName();
  if ((name === 'Map' || name === 'Set') && isDeclaredByLibrary(type.symbol)) return name.toLowerCase();
  return null;
}

// Whether `symbol` is one of the language's own, not of the mod.
function isDeclaredByLibrary(symbol) {
  return Boolean(symbol?.declarations?.every((d) => d.getSourceFile().isDeclarationFile));
}

// `Math`, `Object` and the like, when the mod has not declared the name itself.
export function globalName(checker, node) {
  if (!ts.isIdentifier(node)) return null;
  const symbol = checker.getSymbolAtLocation(node);
  return symbol && isDeclaredByLibrary(symbol) ? node.text : null;
}

// method -> the function of gtts:std that does it, called with the value and the arguments as given.
const METHODS = {
  list: new Map(['map', 'filter', 'find', 'findIndex', 'findLast', 'some', 'every', 'forEach', 'indexOf', 'lastIndexOf',
    'includes', 'slice', 'at', 'shift', 'fill', 'entries'].map((name) => [name, 'list_' + name])),
  text: new Map(['charAt', 'at', 'charCodeAt', 'slice', 'substring', 'substr', 'indexOf', 'lastIndexOf', 'includes',
    'startsWith', 'endsWith', 'split', 'replace', 'replaceAll', 'toUpperCase', 'toLowerCase', 'trim', 'trimStart',
    'trimEnd', 'padStart', 'padEnd', 'repeat', 'localeCompare'].map((name) => [name, 'text_' + name])),
  map: new Map([['set', 'map_set'], ['has', 'map_has'], ['delete', 'map_delete'], ['clear', 'map_clear'],
    ['keys', 'map_keys'], ['values', 'map_values'], ['entries', 'map_entries'], ['forEach', 'map_forEach']]),
  set: new Map([['add', 'set_add'], ['has', 'map_has'], ['delete', 'map_delete'], ['clear', 'map_clear'],
    ['keys', 'map_keys'], ['values', 'map_keys'], ['forEach', 'set_forEach']]),
};
METHODS.text.set('toLocaleUpperCase', 'text_toUpperCase').set('toLocaleLowerCase', 'text_toLowerCase');

// Math functions of the game that answer a float, as TypeScript's answer numbers with a fraction.
const MATH = new Set(['sqrt', 'sin', 'cos', 'tan', 'asin', 'acos', 'atan', 'log', 'log10']);
// Those that answer a whole number.
const ROUNDING = new Set(['floor', 'ceil', 'round', 'trunc']);
export const CONSTANTS = { PI: Math.PI, E: Math.E };

const NOT_IN_A_MOD = {
  Math: 'a mod has floor, ceil, round, trunc, abs, sign, min, max, sqrt, pow, exp, sin, cos, tan, asin, acos, atan, atan2, log, log10, random, PI and E',
  Object: 'a mod has Object.keys, values, entries and assign',
  Array: 'a mod has Array.isArray and Array.from',
  Number: 'a mod has Number(), Number.isNaN, Number.parseFloat and Number.parseInt',
  list: 'a list has push, pop, shift, unshift, length, at, map, filter, find, findIndex, findLast, some, every, forEach, reduce, indexOf, lastIndexOf, includes, join, slice, splice, concat, reverse, sort and fill',
  text: 'a text has length, [i], at, charAt, charCodeAt, slice, substring, substr, indexOf, lastIndexOf, includes, startsWith, endsWith, split, replace, replaceAll, toUpperCase, toLowerCase, trim, padStart, padEnd, repeat, concat and localeCompare',
  number: 'a number has toFixed, toString, toInt and toFloat',
  map: 'a Map has get, set, has, delete, clear, size, keys, values, entries and forEach',
  set: 'a Set has add, has, delete, clear, size, values and forEach',
};

function refuse(lower, node, what, kind) {
  lower.error(node, 'UNSUPPORTED_MEMBER', `'${what}' is not available in a mod: ${NOT_IN_A_MOD[kind]}`);
}

// A data script runs at build, in a machine of its own that has neither gtts:std nor the game's Math.
function refuseData(lower, node) {
  if (lower.data) {
    lower.error(node, 'UNSUPPORTED_DATA', 'a data script runs when the mod is built, without the library this needs. It has loops over lists, push, ' +
      'pop and length of a list, texts joined with + or `${}`, and Math.min, max, abs, sign, trunc and pow: write a table as a list, such as [["car_id", 5000]]');
  }
}

// Calls gtts:std's `name` with what each of `values` pushes.
export function callStd(lower, ctx, node, name, values) {
  refuseData(lower, node);
  lower.usesStd = true;
  lower.emit(ctx, 'VARIABLE_EVAL', { syms: ['gtts:std', name, 'gtts:std::' + name], idx: 0 }, node);
  for (const value of values) value();
  lower.emit(ctx, 'CALL', { nargs: values.length }, node);
}

// Whether the call `node` is one of these, and then its code.
export function compileStdCall(lower, node, ctx) {
  const checker = lower.options.checker;
  const callee = node.expression;
  const args = [...(node.arguments ?? [])];
  const value = (arg) => () => lower.compileValue(arg, ctx);
  const slot = (arg) => () => lower.compileSlot(arg, ctx);
  const list = (items) => () => lower.compileList(items, ctx, node);
  const std = (name, values) => (callStd(lower, ctx, node, name, values), true);

  const plain = globalName(checker, callee);
  if (plain !== null) {
    if (plain === 'String') {
      // A number joined to a text becomes one.
      const text = kindOf(checker, args[0]) === 'text';
      if (!text) lower.emit(ctx, 'STRING_CONST', { str: '' }, node);
      lower.compileText(args[0], ctx);
      if (!text) lower.emit(ctx, 'BINARY_OPERATOR', { op: '__add__' }, node);
      return true;
    }
    if (plain === 'Number') return std('num_from', args.map(value));
    if (plain === 'parseInt') return std('num_parseInt', args.map(value));
    if (plain === 'parseFloat') return std('num_parseFloat', args.map(value));
    if (plain === 'isNaN') return std('num_isNaN', args.map(value));
    if (plain === 'Boolean' && args.length === 1) {
      lower.compileCondition(args[0], ctx);
      lower.emit(ctx, 'UNARY_OPERATOR', { op: '__not__' }, node);
      lower.emit(ctx, 'UNARY_OPERATOR', { op: '__not__' }, node);
      lower.asTruth(ctx, node);
      return true;
    }
    return false;
  }
  if (!ts.isPropertyAccessExpression(callee)) return false;
  const name = callee.name.text;
  const receiver = callee.expression;
  const spread = args.some(ts.isSpreadElement);
  const global = globalName(checker, receiver);
  if (global === 'Math') return mathCall(lower, node, ctx, name, args, std);
  if (global === 'Object') {
    if (name === 'keys' || name === 'values' || name === 'entries') {
      lower.requireRecord(args[0]);
      return std('map_' + name, [value(args[0])]);
    }
    if (name === 'assign' && args.length >= 1) {
      let target = value(args[0]);
      for (const source of args.slice(1)) {
        const to = target;
        target = () => callStd(lower, ctx, node, 'object_assign', [to, value(source)]);
      }
      target();
      return true;
    }
    refuse(lower, callee, 'Object.' + name, 'Object');
  }
  if (global === 'Array') {
    if (name === 'isArray') return std('list_isArray', args.map(value));
    if (name === 'from' && args.length >= 1) {
      const from = args[0];
      const length = ts.isObjectLiteralExpression(from) && from.properties.length === 1 &&
        ts.isPropertyAssignment(from.properties[0]) && from.properties[0].name.getText() === 'length';
      if (length && args[1]) return std('list_of', [value(from.properties[0].initializer), value(args[1])]);
      const items = () => lower.compileIterable(from, ctx);
      if (args[1]) return std('list_map', [items, value(args[1])]);
      return std('list_slice', [items]);
    }
    refuse(lower, callee, 'Array.' + name, 'Array');
  }
  if (global === 'Number') {
    if (name === 'isNaN') return std('num_isNaN', args.map(value));
    if (name === 'parseFloat') return std('num_parseFloat', args.map(value));
    if (name === 'parseInt') return std('num_parseInt', args.map(value));
    refuse(lower, callee, 'Number.' + name, 'Number');
  }

  const kind = kindOf(checker, receiver);
  if (kind === null) return false;
  if (node.questionDotToken || callee.questionDotToken) {
    lower.error(node, 'UNSUPPORTED_OPTIONAL_CALL', `'?.${name}' of a ${kind} is not supported: test for null first`);
  }
  const self = value(receiver);
  if (kind === 'number') {
    if (name === 'toFixed') return std('num_toFixed', [self, ...args.map(value)]);
    if (name === 'toString' && args.length === 0) {
      lower.emit(ctx, 'STRING_CONST', { str: '' }, node);
      lower.compileText(receiver, ctx);
      lower.emit(ctx, 'BINARY_OPERATOR', { op: '__add__' }, node);
      return true;
    }
    if (name === 'toInt' || name === 'toFloat') return false;
    refuse(lower, callee, '.' + name, kind);
  }
  if (kind === 'list') {
    if (name === 'push') {
      if (spread) {
        for (const arg of args) {
          const more = ts.isSpreadElement(arg) ? () => lower.compileIterable(arg.expression, ctx) : list([arg]);
          callStd(lower, ctx, node, 'list_append', [self, more]);
          if (arg !== args.at(-1)) lower.emit(ctx, 'POP', {}, node);
        }
        return true;
      }
      // One item is the game's own push.
      return args.length === 1 ? false : std('list_append', [self, list(args)]);
    }
    if (name === 'pop') return false;
    if (name === 'join') {
      // What the list holds, for the truths among them (std.ts).
      const element = checker.getIndexTypeOfType(checker.getTypeAtLocation(receiver), ts.IndexKind.Number);
      const parts = !element ? [] : element.isUnion() ? element.types : [element];
      const truths = parts.filter((t) => t.flags & ts.TypeFlags.BooleanLike).length;
      const open = parts.length === 0 || parts.some((t) => t.flags & (ts.TypeFlags.Any | ts.TypeFlags.Unknown));
      const nothing = parts.filter((t) => t.flags & (ts.TypeFlags.Null | ts.TypeFlags.Undefined)).length;
      const items = open ? 2 : truths === 0 ? 0 : truths + nothing === parts.length ? 1 : 2;
      return std('list_join', [self, args[0] ? value(args[0]) : () => lower.emit(ctx, 'NIL_CONST', {}, node),
        () => lower.emit(ctx, 'INT_CONST', { val: items }, node)]);
    }
    if (name === 'reverse') return std('list_reverse', [self]);
    if (name === 'sort') {
      if (args.length) return std('list_sort', [self, value(args[0])]);
      const element = checker.getIndexTypeOfType(checker.getTypeAtLocation(receiver), ts.IndexKind.Number);
      if (!element || kindOfType(checker, element) !== 'text') {
        lower.error(node, 'UNSUPPORTED_SORT', 'say how to sort: sort((a, b) => a - b); without a function only texts are sorted');
      }
      return std('list_sortText', [self]);
    }
    if (name === 'reduce') return std(args.length > 1 ? 'list_reduce' : 'list_reduceFirst', [self, ...args.map(value)]);
    if (name === 'concat') return std('list_concat', [self, list(args)]);
    if (name === 'unshift') return std('list_unshift', [self, list(args)]);
    if (name === 'splice') {
      const [from, count, ...items] = args;
      return std('list_splice', [self, value(from), count ? value(count) : () => lower.emit(ctx, 'NIL_CONST', {}, node),
        list(items)]);
    }
  }
  if (kind === 'text') {
    if (name === 'concat') return std('text_concat', [self, list(args)]);
    if (name === 'toString' && args.length === 0) return (self(), true);
  }
  if (kind === 'map' && name === 'get') {
    self();
    lower.compileValue(args[0], ctx);
    lower.emit(ctx, 'ELEMENT_EVAL', {}, node);
    return true;
  }
  const target = METHODS[kind]?.get(name);
  if (!target) refuse(lower, callee, '.' + name, kind);
  return std(target, [self, ...args.map(value)]);
}

function mathCall(lower, node, ctx, name, args, std) {
  const value = (arg) => () => lower.compileValue(arg, ctx);
  const game = (fn, values) => {
    refuseData(lower, node);
    lower.emit(ctx, 'VARIABLE_EVAL', { syms: ['Math', fn, 'Math::' + fn], idx: 0 }, node);
    for (const push of values) push();
    lower.emit(ctx, 'CALL', { nargs: values.length }, node);
  };
  const toInt = (push) => {
    push();
    const load = lower.keep(ctx, node);
    load();
    lower.emit(ctx, 'ATTRIBUTE_EVAL', { syms: ['toInt'] }, node);
    lower.emit(ctx, 'CALL', { nargs: 0 }, node);
  };
  const kept = (arg) => {
    lower.compileValue(arg, ctx);
    return lower.keep(ctx, node);
  };
  const compare = (op, a, b) => {
    a();
    b();
    lower.emit(ctx, 'BINARY_OPERATOR', { op }, node);
  };
  const zero = () => lower.emit(ctx, 'INT_CONST', { val: 0 }, node);
  if (ROUNDING.has(name) && args.length === 1) {
    const [x] = args;
    // A whole number is itself.
    if (lower.wholeNumber(x, { types: false })) return (lower.compileValue(x, ctx), true);
    if (!lower.library && lower.wholeNumber(x, { types: false, old: true })) {
      lower.warn(node, 'CHANGED_ROUNDING', `'${x.getText()}' may hold a fraction: mods built with GT Beyond 0.3.0 or older did not round here, this build does`);
    }
    if (name === 'trunc') toInt(value(x));
    else if (name === 'round') {
      // JavaScript rounds a half up: floor(x + 0.5).
      toInt(() => game('floor', [() => {
        lower.compileValue(x, ctx);
        lower.emit(ctx, 'FLOAT_CONST', { bits: 0x3f000000 }, node);
        lower.emit(ctx, 'BINARY_OPERATOR', { op: '__add__' }, node);
      }]));
    } else toInt(() => game(name, [value(x)]));
    return true;
  }
  if (MATH.has(name) && args.length === 1) return (game(name, [value(args[0])]), true);
  if (name === 'abs' && args.length === 1) {
    const x = kept(args[0]);
    compare('__lt__', x, zero);
    lower.either(ctx, node, () => {
      x();
      lower.emit(ctx, 'UNARY_OPERATOR', { op: '__uminus__' }, node);
    }, x);
    return true;
  }
  if (name === 'sign' && args.length === 1) {
    const x = kept(args[0]);
    const whole = (n) => () => lower.emit(ctx, 'INT_CONST', { val: n >>> 0 }, node);
    compare('__gt__', x, zero);
    lower.either(ctx, node, whole(1), () => {
      compare('__lt__', x, zero);
      lower.either(ctx, node, whole(-1), x);
    });
    return true;
  }
  if (name === 'min' || name === 'max') {
    if (args.length === 1 && ts.isSpreadElement(args[0])) {
      return std('list_' + name, [() => lower.compileIterable(args[0].expression, ctx)]);
    }
    if (args.length === 0 || args.some(ts.isSpreadElement)) {
      lower.error(node, 'UNSUPPORTED_SPREAD', `write Math.${name}(a, b) or Math.${name}(...list)`);
    }
    let best = kept(args[0]);
    for (const arg of args.slice(1)) {
      const previous = best;
      const next = kept(arg);
      compare(name === 'min' ? '__lt__' : '__gt__', next, previous);
      lower.either(ctx, node, next, previous);
      best = lower.keep(ctx, node);
    }
    best();
    return true;
  }
  if (name === 'pow' && args.length === 2) {
    compare('__pow__', value(args[0]), value(args[1]));
    return true;
  }
  if (name === 'exp' && args.length === 1) {
    compare('__pow__', () => lower.emitNumber(ctx, Math.E, node), value(args[0]));
    return true;
  }
  if (name === 'atan2' && args.length === 2) return std('math_atan2', args.map(value));
  if (name === 'random' && args.length === 0) return std('math_random', []);
  refuse(lower, node.expression, 'Math.' + name, 'Math');
  return false;
}
