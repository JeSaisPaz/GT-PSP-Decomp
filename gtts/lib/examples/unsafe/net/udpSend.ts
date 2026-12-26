import { udpBind, udpSend } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const socket = udpBind(36002);
  if (!socket.ok) {
    return { ok: false, code: socket.code, message: "udpBind failed" };
  }
  const sent = udpSend(socket.value, "127.0.0.1", 36002, "hi");
  if (!sent.ok) {
    return { ok: false, code: sent.code, message: "udpSend failed" };
  }

  const bad = udpSend("missing", "127.0.0.1", 36002, "hi");
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown socket must fail" };
}
