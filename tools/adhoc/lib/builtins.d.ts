// Adhoc v12 primitives for the TypeScript subset compiler.
// The optional brand properties keep the five numeric names distinct for the
// compiler while allowing ordinary numeric literals to type-check.
declare const __adhocNumericBrand: unique symbol;

type int = number & { readonly [__adhocNumericBrand]?: 'int' };
type long = number & { readonly [__adhocNumericBrand]?: 'long' };
type ulong = number & { readonly [__adhocNumericBrand]?: 'ulong' };
type float = number & { readonly [__adhocNumericBrand]?: 'float' };
type double = number & { readonly [__adhocNumericBrand]?: 'double' };

// Adhoc nil is a reference value (NIL_CONST); void is the absence of a return
// value (VOID_CONST). TypeScript's built-in void stays separate.
type nil = null;

// Runtime values decoded from Adhoc bytecode are dynamically typed at the
// TypeScript level. AdhocVal is a closed union of the runtime kinds (no `any`):
// primitive values and callable/indexable objects. Primitive wrapper
// interfaces are extended with the call/index operations Adhoc permits.
interface AdhocSlots {
  [key: string]: AdhocVal;
  [key: number]: AdhocVal;
}
interface AdhocCallable {
  (...args: AdhocVal[]): AdhocVal;
}
interface AdhocObject {
  [key: string]: AdhocVal;
  [key: number]: AdhocVal;
  (...args: AdhocVal[]): AdhocVal;
  toInt(): int;
  toFloat(): float;
  toDouble(): double;
  toLong(): long;
  format(...args: unknown[]): string;
}
interface Number {
  [key: string]: AdhocVal;
  (...args: AdhocVal[]): AdhocVal;
  toInt(): int;
  toFloat(): float;
  toDouble(): double;
  toLong(): long;
  format(...args: unknown[]): string;
}
interface String {
  [key: string]: AdhocVal;
  (...args: AdhocVal[]): AdhocVal;
  toInt(): int;
  toFloat(): float;
  toDouble(): double;
  toLong(): long;
  format(...args: unknown[]): string;
}
interface Boolean {
  [key: string]: AdhocVal;
  (...args: AdhocVal[]): AdhocVal;
  toInt(): int;
  toFloat(): float;
  toDouble(): double;
  toLong(): long;
  format(...args: unknown[]): string;
}
type AdhocVal = number | string | boolean | AdhocObject;

// gtts compiler/decompiler intrinsic declarations. Statement helpers take existing Adhoc
// runtime values; value-returning helpers return AdhocVal because the bytecode
// does not carry static return types. Callback arguments are typed with rest
// `never` parameters so decompiled methods of any Adhoc arity fit, while their
// own parameters are typed AdhocVal in the emitted body.
declare function __exactLayout(): void;
declare function __stmt(op: string, operands: unknown): void;
declare function __rawFunctionDefine(name: string, fn: (...args: never[]) => unknown): void;
declare function __rawMethodDefine(name: string, fn: (...args: never[]) => unknown): void;
declare function __rawFunctionConst(fn: (...args: never[]) => unknown): void;
declare function __rawMethodConst(fn: (...args: never[]) => unknown): void;
declare function __pushStmt(value: unknown): void;
declare function __state(mode: number): void;
declare function __leave(a: number, b: number): void;
declare function __module(syms: unknown): void;
declare function __sourceFile(sym: string): void;
declare function __import(mods: unknown, name: string, extra: string): void;
declare function __defineClass(name: string, bases: unknown): void;
declare function __defineAttribute(name: string, value: unknown): void;
declare function __static(name: string): void;
declare function __jump(target: number): void;
declare function __jumpIfFalseStmt(cond: unknown, target: number): void;
declare function __jumpIfTrueStmt(cond: unknown, target: number): void;
declare function __requireValue(value: unknown): void;
declare function __printValue(...values: unknown[]): void;
declare function __var(name: string, idx?: number): AdhocVal;
declare function __varSyms(syms: unknown, idx: number): AdhocVal;
declare function __attr(obj: unknown, name: string): AdhocVal;
declare function __attrSyms(obj: unknown, syms: unknown): AdhocVal;
declare function __sym(name: string): AdhocVal;
declare function __eval(value: unknown): AdhocVal;
declare function __str(...args: unknown[]): AdhocVal;
declare function __storeVarPop(name: string, idx: number, value: unknown): void;
declare function __storeVarExpr(name: string, idx: number, value: unknown): AdhocVal;
declare function __storeVarSymsPop(syms: unknown, idx: number, value: unknown): void;
declare function __storeVarSymsExpr(syms: unknown, idx: number, value: unknown): AdhocVal;
declare function __storeAttrSymsPop(obj: unknown, syms: unknown, value: unknown): void;
declare function __storeAttrSymsExpr(obj: unknown, syms: unknown, value: unknown): AdhocVal;
