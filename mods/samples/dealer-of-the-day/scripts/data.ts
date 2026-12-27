// The brand and its cars, written into the game's tables when the mod is built.
import { addCar, addMaker, addToDealer } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const maker = addMaker("halden", { name: "Halden Motors", country: "SE", logo: "logo.png" });
  if (!maker.ok) {
    return maker;
  }
  const fjord = addCar("halden_fjord", "elise_111r_04", { name: "Halden Fjord '26", makerId: "halden", price: 38000, year: 2026,
    tables: { CHASSIS: { mass: 820 } } });
  if (!fjord.ok) {
    return fjord;
  }
  const saga = addCar("halden_saga", "s2000_99", { name: "Halden Saga '26", makerId: "halden", price: 31000, year: 2026 });
  if (!saga.ok) {
    return saga;
  }
  const tor = addCar("halden_tor", "r34_gtr_v_99", { name: "Halden Tor '26", makerId: "halden", price: 64000, year: 2026,
    tables: { CHASSIS: { mass: 1380 } } });
  if (!tor.ok) {
    return tor;
  }
  return addToDealer("halden", {});
}
