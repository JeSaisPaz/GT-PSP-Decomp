// Fields that make something are made by the constructor, for every instance; `super` calls the
// base class as the game's own scripts do.
class Base {
  list: int[] = [];
  map = { a: 1 };
  plain: int = 3;
  constructor(public step: int = 1) {}
  f(): int { return this.step; }
}
class Middle extends Base {
  other: Base = new Base(2);
}
class Last extends Middle {
  constructor() { super(4); }
  f(): int { return super.f() + 1; }
}

export function main(): void {
  const n: int = new Last().f() + new Middle(5).other.list.length;
}
