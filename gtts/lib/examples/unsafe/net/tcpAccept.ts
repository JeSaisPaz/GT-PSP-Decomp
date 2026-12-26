import { tcpAccept, tcpConnect, tcpListen } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const listener = tcpListen(35005);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  const connected = tcpConnect("127.0.0.1", 35005, 1000);
  if (!connected.ok) {
    return { ok: false, code: connected.code, message: "tcpConnect failed" };
  }
  const accepted = tcpAccept(listener.value, 1000);
  if (!accepted.ok) {
    return { ok: false, code: accepted.code, message: "tcpAccept failed" };
  }

  const bad = tcpAccept("missing", 1000);
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown listener must fail" };
}
