import { tcpListen } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const listener = tcpListen(35004);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }

  const bad = tcpListen(80);
  if (!bad.ok) {
    if (bad.code !== "invalid_endpoint") {
      return { ok: false, code: bad.code, message: "expected invalid_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_endpoint", message: "privileged listen port must fail" };
}
