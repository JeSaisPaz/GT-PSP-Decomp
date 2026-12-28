import { log } from "gtts:devtools";
import { pace } from "./pace";

export function main(): void {
  log(pace(400.0, 12.5));
}
