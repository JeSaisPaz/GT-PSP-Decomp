import { resetCamera, setView } from "gtts:camera";

export function run(): GttsExampleResult {
  const roof = setView("roof");
  if (!roof.ok) {
    return { ok: false, code: roof.code, message: roof.message };
  }
  const own = resetCamera();
  if (!own.ok) {
    return { ok: false, code: own.code, message: own.message };
  }
  return { ok: true, value: null };
}
