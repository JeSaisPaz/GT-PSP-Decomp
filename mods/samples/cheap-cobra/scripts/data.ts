// The AC 427 S/C costs 1,000 credits instead of 423,200.
import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const price = specdbUpsert("GENERIC_CAR", "ac_427_sc_66", { price: 1000 });
  if (!price.ok) {
    return price;
  }
  return { ok: true, value: null };
}
