import { setLapLimit } from "gtts:gameplay";
import type { GameplayResult } from "gtts:gameplay";

export function main(): GameplayResult<nil> {
  return setLapLimit(2);
}
