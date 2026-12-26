import { tcpConnect, tcpListen, tcpSend } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const listener = tcpListen(35002);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  const connected = tcpConnect("127.0.0.1", 35002, 1000);
  if (!connected.ok) {
    return { ok: false, code: connected.code, message: "tcpConnect failed" };
  }
  const sent = tcpSend(connected.value, "ping");
  if (!sent.ok) {
    return { ok: false, code: sent.code, message: "tcpSend failed" };
  }

  const bad = tcpSend("missing", "x");
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown connection must fail" };
}
