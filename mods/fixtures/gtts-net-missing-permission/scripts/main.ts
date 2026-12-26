import { udpBind } from "gtts:unsafe/net";

export function main(): GttsExampleResult {
  const socket = udpBind(38001);
  if (!socket.ok) {
    return { ok: false, code: socket.code, message: "udpBind failed" };
  }
  return { ok: true, value: null };
}
