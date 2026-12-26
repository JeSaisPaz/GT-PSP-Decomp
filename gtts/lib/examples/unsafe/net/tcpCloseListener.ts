import { tcpCloseListener, tcpListen } from "gtts:unsafe/net";

export function run(): GttsExampleResult {
  const listener = tcpListen(35006);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  const closed = tcpCloseListener(listener.value);
  if (!closed.ok) {
    return { ok: false, code: closed.code, message: "tcpCloseListener failed" };
  }

  const bad = tcpCloseListener("missing");
  if (!bad.ok) {
    if (bad.code !== "unknown_endpoint") {
      return { ok: false, code: bad.code, message: "expected unknown_endpoint" };
    }
    return { ok: true, value: null };
  }
  return { ok: false, code: "unknown_endpoint", message: "unknown listener must fail" };
}
