// The Ford Ka costs 5,000 credits instead of 12,920 and weighs 700 kg instead of 965.
import { specdbUpsert } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const price = specdbUpsert("GENERIC_CAR", "ka_01", { price: 5000 });
  if (!price.ok) {
    return price;
  }
  const weight = specdbUpsert("CHASSIS", "ch_ka_01_a", { mass: 700 });
  if (!weight.ok) {
    return weight;
  }
  return { ok: true, value: null };
}
