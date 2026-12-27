import { resetScene, setScene } from "gtts:scene";

export function run(): GttsExampleResult {
  const dark = setScene({ fog: "#000000", fogStart: -200, fogEnd: 200 });
  if (!dark.ok) {
    return { ok: false, code: dark.code, message: dark.message };
  }
  const normal = resetScene();
  if (!normal.ok) {
    return { ok: false, code: normal.code, message: normal.message };
  }
  return { ok: true, value: null };
}
