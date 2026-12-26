import { tcpClose, tcpConnect, tcpListen } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const listener = tcpListen(35010);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  const connected = tcpConnect("127.0.0.1", 35010, 1000);
  if (!connected.ok) {
    return { ok: false, code: connected.code, message: "tcpConnect failed" };
  }
  const closed = tcpClose(connected.value);
  if (!closed.ok) {
    return { ok: false, code: closed.code, message: "tcpClose failed" };
  }

  const bad = tcpClose("missing");
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown connection must fail" };
}
