// The language of a mod: all of JavaScript that GT Beyond runs, and nothing else, so that an editor shows
// the errors the build shows. The compiler and a mod's tsconfig.json use it with `noLib`, together with
// gtts.d.ts. What each call does is JavaScript's, except where a comment here says otherwise.

// ---- the game's numbers ----

declare const __gttsNumber: unique symbol;

/** A whole number. `int / int` is a whole number too: 7 / 2 is 3. */
type int = number & { readonly [__gttsNumber]?: 'int' };
type long = number & { readonly [__gttsNumber]?: 'long' };
type ulong = number & { readonly [__gttsNumber]?: 'ulong' };
/** A number with a fraction, of single precision. */
type float = number & { readonly [__gttsNumber]?: 'float' };
type double = number & { readonly [__gttsNumber]?: 'double' };
type nil = null | undefined;
type AdhocVal = number | string | boolean | AdhocObject;
interface AdhocObject {
  [key: string]: AdhocVal;
}

interface Number {
  /** The whole part. */
  toInt(): int;
  /** The number with a fraction: `a.toFloat() / b` divides two whole numbers as fractions. */
  toFloat(): float;
  toDouble(): double;
  toLong(): long;
  /** The number with `digits` places after the point (0 to 20). */
  toFixed(digits?: number): string;
  toString(): string;
  valueOf(): number;
}

interface NumberConstructor {
  (value: unknown): number;
  isNaN(value: unknown): boolean;
  parseFloat(text: string): number;
  parseInt(text: string, radix?: number): int;
}
declare var Number: NumberConstructor;
declare function parseInt(text: string, radix?: number): int;
declare function parseFloat(text: string): number;
declare function isNaN(value: unknown): boolean;
declare var NaN: number;
declare var Infinity: number;

interface Math {
  readonly PI: number;
  readonly E: number;
  abs<T extends number>(x: T): T;
  sign(x: number): int;
  floor(x: number): int;
  ceil(x: number): int;
  round(x: number): int;
  trunc(x: number): int;
  min<T extends number>(...values: T[]): T;
  max<T extends number>(...values: T[]): T;
  sqrt(x: number): number;
  pow(base: number, exponent: number): number;
  exp(x: number): number;
  log(x: number): number;
  log10(x: number): number;
  /** Angles are in radians. */
  sin(x: number): number;
  cos(x: number): number;
  tan(x: number): number;
  asin(x: number): number;
  acos(x: number): number;
  atan(x: number): number;
  atan2(y: number, x: number): number;
  random(): number;
}
declare var Math: Math;

// ---- texts ----

interface String {
  /** The number of characters. */
  readonly length: number;
  readonly [index: number]: string;
  at(index: number): string | undefined;
  charAt(index: number): string;
  charCodeAt(index: number): int;
  concat(...texts: string[]): string;
  endsWith(text: string, end?: number): boolean;
  includes(text: string, from?: number): boolean;
  indexOf(text: string, from?: number): int;
  lastIndexOf(text: string, from?: number): int;
  /** -1, 0 or 1, by the characters' numbers. */
  localeCompare(other: string): int;
  padEnd(length: number, fill?: string): string;
  padStart(length: number, fill?: string): string;
  repeat(count: number): string;
  replace(what: string, replacement: string): string;
  replaceAll(what: string, replacement: string): string;
  slice(start?: number, end?: number): string;
  split(separator?: string, limit?: number): string[];
  startsWith(text: string, from?: number): boolean;
  substr(start: number, length?: number): string;
  substring(start: number, end?: number): string;
  toLowerCase(): string;
  toLocaleLowerCase(): string;
  toUpperCase(): string;
  toLocaleUpperCase(): string;
  toString(): string;
  trim(): string;
  trimEnd(): string;
  trimStart(): string;
  valueOf(): string;
  [Symbol.iterator](): IterableIterator<string>;
}
interface StringConstructor {
  (value: unknown): string;
}
declare var String: StringConstructor;

interface Boolean {
  valueOf(): boolean;
}
interface BooleanConstructor {
  <T>(value?: T): boolean;
}
declare var Boolean: BooleanConstructor;

// ---- lists ----

interface ReadonlyArray<T> {
  readonly length: number;
  readonly [index: number]: T;
  at(index: number): T | undefined;
  concat(...items: (T | ConcatArray<T>)[]): T[];
  entries(): IterableIterator<[int, T]>;
  every<S extends T>(test: (value: T, index: int, list: readonly T[]) => value is S): this is readonly S[];
  every(test: (value: T, index: int, list: readonly T[]) => unknown): boolean;
  filter<S extends T>(test: (value: T, index: int, list: readonly T[]) => value is S): S[];
  filter(test: (value: T, index: int, list: readonly T[]) => unknown): T[];
  find<S extends T>(test: (value: T, index: int, list: readonly T[]) => value is S): S | undefined;
  find(test: (value: T, index: int, list: readonly T[]) => unknown): T | undefined;
  findIndex(test: (value: T, index: int, list: readonly T[]) => unknown): int;
  findLast(test: (value: T, index: int, list: readonly T[]) => unknown): T | undefined;
  forEach(run: (value: T, index: int, list: readonly T[]) => void): void;
  includes(item: T): boolean;
  indexOf(item: T, from?: number): int;
  join(separator?: string): string;
  lastIndexOf(item: T): int;
  map<U>(change: (value: T, index: int, list: readonly T[]) => U): U[];
  reduce(add: (total: T, value: T, index: int, list: readonly T[]) => T): T;
  reduce(add: (total: T, value: T, index: int, list: readonly T[]) => T, start: T): T;
  reduce<U>(add: (total: U, value: T, index: int, list: readonly T[]) => U, start: U): U;
  slice(start?: number, end?: number): T[];
  some(test: (value: T, index: int, list: readonly T[]) => unknown): boolean;
  [Symbol.iterator](): IterableIterator<T>;
}

interface Array<T> {
  length: number;
  [index: number]: T;
  at(index: number): T | undefined;
  concat(...items: (T | ConcatArray<T>)[]): T[];
  entries(): IterableIterator<[int, T]>;
  every<S extends T>(test: (value: T, index: int, list: T[]) => value is S): this is S[];
  every(test: (value: T, index: int, list: T[]) => unknown): boolean;
  fill(item: T): this;
  filter<S extends T>(test: (value: T, index: int, list: T[]) => value is S): S[];
  filter(test: (value: T, index: int, list: T[]) => unknown): T[];
  find<S extends T>(test: (value: T, index: int, list: T[]) => value is S): S | undefined;
  find(test: (value: T, index: int, list: T[]) => unknown): T | undefined;
  findIndex(test: (value: T, index: int, list: T[]) => unknown): int;
  findLast(test: (value: T, index: int, list: T[]) => unknown): T | undefined;
  forEach(run: (value: T, index: int, list: T[]) => void): void;
  includes(item: T): boolean;
  indexOf(item: T, from?: number): int;
  join(separator?: string): string;
  lastIndexOf(item: T): int;
  map<U>(change: (value: T, index: int, list: T[]) => U): U[];
  pop(): T | undefined;
  push(...items: T[]): int;
  reduce(add: (total: T, value: T, index: int, list: T[]) => T): T;
  reduce(add: (total: T, value: T, index: int, list: T[]) => T, start: T): T;
  reduce<U>(add: (total: U, value: T, index: int, list: T[]) => U, start: U): U;
  reverse(): T[];
  shift(): T | undefined;
  slice(start?: number, end?: number): T[];
  some(test: (value: T, index: int, list: T[]) => unknown): boolean;
  /** Without a function only texts are sorted. Equal items keep their order. */
  sort(compare?: (a: T, b: T) => number): this;
  splice(start: number, count?: number, ...items: T[]): T[];
  unshift(...items: T[]): int;
  [Symbol.iterator](): IterableIterator<T>;
}
interface ConcatArray<T> {
  readonly length: number;
  readonly [index: number]: T;
  join(separator?: string): string;
  slice(start?: number, end?: number): T[];
}
interface ArrayLike<T> {
  readonly length: number;
  readonly [index: number]: T;
}
interface ArrayConstructor {
  new <T>(): T[];
  isArray(value: unknown): value is unknown[];
  from<T>(items: Iterable<T> | ArrayLike<T>): T[];
  from<T, U>(items: Iterable<T> | ArrayLike<T>, change: (value: T, index: int) => U): U[];
}
declare var Array: ArrayConstructor;

// ---- maps, sets and objects ----

// The game keeps a Map, a Set and an object's keys in the order of the keys, not of their setting: going
// through one visits them sorted. Keys are texts or whole numbers.

interface Map<K, V> {
  readonly size: number;
  get(key: K): V | undefined;
  set(key: K, value: V): this;
  has(key: K): boolean;
  delete(key: K): boolean;
  clear(): void;
  forEach(run: (value: V, key: K, map: Map<K, V>) => void): void;
  keys(): IterableIterator<K>;
  values(): IterableIterator<V>;
  entries(): IterableIterator<[K, V]>;
  [Symbol.iterator](): IterableIterator<[K, V]>;
}
interface MapConstructor {
  new <K, V>(entries?: Iterable<readonly [K, V]> | null): Map<K, V>;
}
declare var Map: MapConstructor;

interface Set<T> {
  readonly size: number;
  add(value: T): this;
  has(value: T): boolean;
  delete(value: T): boolean;
  clear(): void;
  forEach(run: (value: T, same: T, set: Set<T>) => void): void;
  keys(): IterableIterator<T>;
  values(): IterableIterator<T>;
  [Symbol.iterator](): IterableIterator<T>;
}
interface SetConstructor {
  new <T>(values?: Iterable<T> | null): Set<T>;
}
declare var Set: SetConstructor;

interface Object {}
interface ObjectConstructor {
  keys(record: object): string[];
  values<T>(record: { [key: string]: T } | ArrayLike<T>): T[];
  values(record: object): any[];
  entries<T>(record: { [key: string]: T } | ArrayLike<T>): [string, T][];
  entries(record: object): [string, any][];
  assign<T extends object, U>(target: T, source: U): T & U;
  assign<T extends object, U, V>(target: T, first: U, second: V): T & U & V;
}
declare var Object: ObjectConstructor;

// ---- what TypeScript itself needs ----

interface SymbolConstructor {
  readonly iterator: unique symbol;
}
declare var Symbol: SymbolConstructor;

interface IteratorYieldResult<T> {
  done?: false;
  value: T;
}
interface IteratorReturnResult<T> {
  done: true;
  value: T;
}
type IteratorResult<T, R = any> = IteratorYieldResult<T> | IteratorReturnResult<R>;
interface Iterator<T, R = any, N = any> {
  next(...args: [] | [N]): IteratorResult<T, R>;
}
interface Iterable<T, R = any, N = any> {
  [Symbol.iterator](): Iterator<T, R, N>;
}
interface IterableIterator<T, R = any, N = any> extends Iterator<T, R, N> {
  [Symbol.iterator](): IterableIterator<T, R, N>;
}
interface Function {}
interface CallableFunction extends Function {}
interface NewableFunction extends Function {}
interface IArguments {}
interface RegExp {}
interface TemplateStringsArray extends ReadonlyArray<string> {
  readonly raw: readonly string[];
}

type PropertyKey = string | number | symbol;
type Partial<T> = { [P in keyof T]?: T[P] };
type Required<T> = { [P in keyof T]-?: T[P] };
type Readonly<T> = { readonly [P in keyof T]: T[P] };
type Pick<T, K extends keyof T> = { [P in K]: T[P] };
type Record<K extends keyof any, T> = { [P in K]: T };
type Exclude<T, U> = T extends U ? never : T;
type Extract<T, U> = T extends U ? T : never;
type Omit<T, K extends keyof any> = Pick<T, Exclude<keyof T, K>>;
type NonNullable<T> = T & {};
type Parameters<T extends (...args: any) => any> = T extends (...args: infer P) => any ? P : never;
type ReturnType<T extends (...args: any) => any> = T extends (...args: any) => infer R ? R : any;
type ConstructorParameters<T extends abstract new (...args: any) => any> = T extends abstract new (...args: infer P) => any
  ? P : never;
type InstanceType<T extends abstract new (...args: any) => any> = T extends abstract new (...args: any) => infer R ? R : any;
interface ThisType<T> {}
type Uppercase<S extends string> = intrinsic;
type Lowercase<S extends string> = intrinsic;
type Capitalize<S extends string> = intrinsic;
type Uncapitalize<S extends string> = intrinsic;
type NoInfer<T> = intrinsic;
