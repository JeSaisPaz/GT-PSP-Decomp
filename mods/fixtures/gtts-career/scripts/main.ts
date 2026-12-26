import { addCredits } from "gtts:career";
import type { CareerResult } from "gtts:career";

export function main(): CareerResult<nil> {
  const added = addCredits(100);
  if (!added.ok) {
    return added;
  }
  return { ok: true, value: null };
}
