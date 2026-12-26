export function bench(): int {
  function addOne(x: int): int {
    return x + 1;
  }
  return addOne(4);
}
