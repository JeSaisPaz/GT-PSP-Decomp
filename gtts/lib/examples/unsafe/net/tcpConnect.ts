import { tcpConnect, tcpListen } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const listener = tcpListen(35001);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  const connected = tcpConnect("127.0.0.1", 35001, 1000);
  if (!connected.ok) {
    return { ok: false, code: connected.code, message: "tcpConnect failed" };
  }

  const bad = tcpConnect("127.0.0.1", 80, 1000);
  if (!bad.ok) {
    if (bad.code !== "invalid_endpoint") {
      return { ok: false, code: bad.code, message: "expected invalid_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_endpoint", message: "privileged port must fail" };
}
