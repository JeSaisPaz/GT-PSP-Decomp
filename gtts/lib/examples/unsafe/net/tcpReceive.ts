import { tcpAccept, tcpConnect, tcpListen, tcpReceive, tcpSend } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const listener = tcpListen(35003);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  const connected = tcpConnect("127.0.0.1", 35003, 1000);
  if (!connected.ok) {
    return { ok: false, code: connected.code, message: "tcpConnect failed" };
  }
  const accepted = tcpAccept(listener.value, 1000);
  if (!accepted.ok) {
    return { ok: false, code: accepted.code, message: "tcpAccept failed" };
  }
  const sent = tcpSend(connected.value, "pong");
  if (!sent.ok) {
    return { ok: false, code: sent.code, message: "tcpSend failed" };
  }
  const received = tcpReceive(accepted.value, 16, 1000);
  if (!received.ok) {
    return { ok: false, code: received.code, message: "tcpReceive failed" };
  }
  if (received.value !== "pong") {
    return { ok: false, code: "timeout", message: "unexpected received message" };
  }

  const bad = tcpReceive("missing", 16, 1000);
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown connection must fail" };
}
