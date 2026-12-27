// Every way a value nothing else holds is used further. Indexes are constants, so that the base of an
// item is two instructions before it.
class Box {
  value: int = 7;
  items: int[] = [];
  me(): Box { return this; }
}

function make(): Box { return new Box(); }
function list(): int[] { return [4, 5]; }
function none(): Box | nil { return null; }

let atTop: int = make().value;

export function main(yes: boolean = make().value == 7): void {
  let n: int = make().value + new Box().value + list()[0] + list().length;
  n = make().me().me().value + make().items[0] + [1, 2][1];
  if (make().value == n) { n = (yes ? make() : new Box()).value; }
  while ((none() || make()).value == n) { n = n + 1; }
  make().value = 1;
  make().value += 2;
  make().value++;
  list()[0] = 3;
  const s: string = "n" + make().value;
  const f = (): int => make().value;
  n = f() + [n].length;
}
