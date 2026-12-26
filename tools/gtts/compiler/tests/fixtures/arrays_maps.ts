export function pick(): int {
  const a: int[] = [1, 2, 3];
  const m: { [key: string]: int } = { "a": 1, "b": 2 };
  return a[0] + m["a"];
}
