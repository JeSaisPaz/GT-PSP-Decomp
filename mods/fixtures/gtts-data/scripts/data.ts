import { specdbUpsert, xmlListUpsert, textKeySet } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const car = specdbUpsert("GENERIC_CAR", "ka_01", { "price": 38900 });
  if (!car.ok) {
    return car;
  }
  const list = xmlListUpsert("makerlist", "ac", { "car_count": 1 });
  if (!list.ok) {
    return list;
  }
  const text = textKeySet("UnistrDB", "4", "6400");
  if (!text.ok) {
    return text;
  }
  return { ok: true, value: null };
}
