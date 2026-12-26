import { read } from "gtts:unsafe/fs";

export function run(): string {
  const result = read("own.txt");
  if (!result.ok) {
    return "denied";
  }
  return result.value;
}
