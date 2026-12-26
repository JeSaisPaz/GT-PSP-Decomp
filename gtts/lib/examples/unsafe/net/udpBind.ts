import { udpBind } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const socket = udpBind(36001);
  if (!socket.ok) {
    return { ok: false, code: socket.code, message: "udpBind failed" };
  }

  const bad = udpBind(80);
  if (!bad.ok) {
    if (bad.code !== "invalid_endpoint") {
      return { ok: false, code: bad.code, message: "expected invalid_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "invalid_endpoint", message: "privileged UDP port must fail" };
}
