import { resetPhysics, setPhysics } from "gtts:physics";

export function run(): GttsExampleResult {
  // Slow motion, and back.
  const slow = setPhysics({ gameSpeed: 0.5 });
  if (!slow.ok) {
    return { ok: false, code: slow.code, message: slow.message };
  }
  const normal = resetPhysics();
  if (!normal.ok) {
    return { ok: false, code: normal.code, message: normal.message };
  }
  return { ok: true, value: null };
}
