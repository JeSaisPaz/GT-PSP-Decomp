// List and map literals of every size, held, nested and passed on. The loader refuses the old
// one-instruction array, which a one-element literal used to become.
function first(list: int[]): int { return list[0]; }

export function main(): void {
  const none: int[] = [];
  const one: int[] = [1];
  const two: int[] = [1, 2];
  const nested: int[][] = [[1], [], [[2][0]]];
  const text: string[] = ["a"];
  const flag: boolean[] = [true];
  const n: int = first([3]) + first(one) + [4][0] + nested[0][0];
  const map = { a: [5], b: {} };
}
