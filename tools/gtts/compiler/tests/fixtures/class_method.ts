export class Counter {
  value: int = 0;
  constructor(initial: int) {
    this.value = initial;
  }
  inc(by: int): int {
    this.value = this.value + by;
    return this.value;
  }
}
