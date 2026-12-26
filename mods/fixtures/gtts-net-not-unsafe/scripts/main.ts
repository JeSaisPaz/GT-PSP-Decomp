import { tcpListen } from "gtts:unsafe/net";

export function main(): GttsExampleResult {
  const listener = tcpListen(38002);
  if (!listener.ok) {
    return { ok: false, code: listener.code, message: "tcpListen failed" };
  }
  return { ok: true, value: null };
}
