// Members of object literals: read, written, nested, in a list, of a returned object and of one
// nothing else holds. The game's VM answers them by the key.
interface Point { x: int; y: int; }
interface Line { from: Point; to: Point; }

function make(): Point { return { x: 3, y: 4 }; }

export function main(): void {
  const line: Line = { from: { x: 1, y: 2 }, to: make() };
  line.to.x = line.from.y + make().y;
  const points: Point[] = [make(), { x: 5, y: 6 }];
  points[1].x += points[0].x;
  const q: int = ({ q: 9 } as { q: int }).q;
}
