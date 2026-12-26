import { udpBind, udpReceive, udpSend } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const socket = udpBind(36003);
  if (!socket.ok) {
    return { ok: false, code: socket.code, message: "udpBind failed" };
  }
  const sent = udpSend(socket.value, "127.0.0.1", 36003, "hello");
  if (!sent.ok) {
    return { ok: false, code: sent.code, message: "udpSend failed" };
  }
  const received = udpReceive(socket.value, 1000);
  if (!received.ok) {
    return { ok: false, code: received.code, message: "udpReceive failed" };
  }
  if (received.value.data !== "hello" || received.value.port !== 36003 || received.value.host !== "127.0.0.1") {
    return { ok: false, code: "timeout", message: "unexpected UDP packet" };
  }

  const bad = udpReceive("missing", 1000);
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown socket must fail" };
}
