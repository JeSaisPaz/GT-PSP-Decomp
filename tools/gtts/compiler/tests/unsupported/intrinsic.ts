// Regression (V11 C2): internal compiler intrinsic must be rejected in mod mode.
export function main(): void {
  const f = __var("gtts_unsafe_fs_readText");
  f("readme.txt");
}
