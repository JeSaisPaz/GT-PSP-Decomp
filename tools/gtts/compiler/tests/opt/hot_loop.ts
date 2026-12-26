export function bench(): int {
  let total: int = 0;
  let i: int = 0;
  while (i < 5) {
    total = total + (2 + 3) * 4;
    i = i + 1;
  }
  if (false) {
    total = total + 1000;
  }
  return total;
}
