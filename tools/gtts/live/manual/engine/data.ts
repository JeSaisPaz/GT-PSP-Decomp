// Two engines: the S2000 has one of my own recordings, and the Fiat 500 that of a Viper, higher and louder at the back.
import { setCarModel } from "gtts:data";
import type { DataResult } from "gtts:data";

export function main(): DataResult<nil> {
  const own = setCarModel("s2000_99", {
    engine: {
      on: [
        { rpm: 1000, file: "sounds/engine/s2000/on_1000.wav" },
        { rpm: 3000, file: "sounds/engine/s2000/on_3000.wav" },
        { rpm: 8000, file: "sounds/engine/s2000/on_8000.wav" },
      ],
      off: [
        { rpm: 1000, file: "sounds/engine/s2000/off_1000.wav" },
        { rpm: 8000, file: "sounds/engine/s2000/off_8000.wav" },
      ],
    },
  });
  if (!own.ok) {
    return own;
  }
  return setCarModel("_500_f_65", { engine: { like: "viper_gts_99", pitch: 1.3, exhaust: 1.5 } });
}
