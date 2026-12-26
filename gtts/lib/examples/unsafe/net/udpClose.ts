import { udpBind, udpClose } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const socket = udpBind(36004);
  if (!socket.ok) {
    return { ok: false, code: socket.code, message: "udpBind failed" };
  }
  const closed = udpClose(socket.value);
  if (!closed.ok) {
    return { ok: false, code: closed.code, message: "udpClose failed" };
  }

  const bad = udpClose("missing");
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown socket must fail" };
}
