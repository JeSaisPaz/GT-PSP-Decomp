// The AC 427 S/C costs 1,000 credits.
import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  return specdbUpsert("GENERIC_CAR", "ac_427_sc_66", { price: 1000 });
}
