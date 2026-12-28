import { twice } from "./lib/numbers";

const LIMIT = 3;

export function sum(): number {
  let s = 0;
  let i = 0;
  while (i < LIMIT) {
    s = s + twice(i);
    i = i + 1;
  }
  return s;
}

export function main(): void {
  sum();
}
