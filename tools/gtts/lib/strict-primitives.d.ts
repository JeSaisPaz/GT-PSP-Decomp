// Strict-checking primitives for GTTS declarations: the branded Adhoc numeric
// types and nil, matching tools/adhoc/lib/builtins.d.ts without its runtime
// interface augmentations (which are intentionally skipped in builtins).
declare const __gttsNumericBrand: unique symbol;

type int = number & { readonly [__gttsNumericBrand]?: "int" };
type long = number & { readonly [__gttsNumericBrand]?: "long" };
type ulong = number & { readonly [__gttsNumericBrand]?: "ulong" };
type float = number & { readonly [__gttsNumericBrand]?: "float" };
type double = number & { readonly [__gttsNumericBrand]?: "double" };
type nil = null;
