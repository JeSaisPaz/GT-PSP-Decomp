export function bench(): int {
  function id(x: int): int {
    return x;
  }
  return id(6);
}
