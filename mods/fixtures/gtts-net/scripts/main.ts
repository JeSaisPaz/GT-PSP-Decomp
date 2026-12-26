import { tcpClose, tcpConnect, tcpListen } from "gtts:unsafe/net";

export function main(): GttsExampleResult {
  const listener = tcpListen(38000);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  const client = tcpConnect("127.0.0.1", 38000, 1000);
  if (!client.ok) {
    return { ok: false, code: client.code, message: "tcpConnect failed" };
  }
  const closed = tcpClose(client.value);
  if (!closed.ok) {
    return { ok: false, code: closed.code, message: "tcpClose failed" };
  }
  return { ok: true, value: null };
}
