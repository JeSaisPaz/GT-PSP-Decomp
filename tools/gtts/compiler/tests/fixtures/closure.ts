export function makeAdder(base: int): int {
  let total: int = base;
  const add = (x: int): int => total + x;
  return add(3);
}
