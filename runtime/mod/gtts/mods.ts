// gtts:mods: which mods run, and messages between them.
type Any = any;

class Message {
  kind: string = "mod_message";
  from: string = "";
  name: string = "";
  data: string = "";
}

class Letter {
  to: int = -1;
  from: string = "";
  name: string = "";
  data: string = "";
}

// What was sent in this frame; it arrives in the next.
let sent: Letter[] = [];
let begun: boolean = false;

export function mods(): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("mods.list", []));
}

export function info(): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("mods.info", []));
}

export function send(modId: Any, name: Any, data: Any): Any {
  const told: Any = __var("gtts:events::host")("mods.send", [modId, name, data, sent.length]);
  const result: Any = __var("gtts:events::answer")(told);
  if (!result.ok) {
    return result;
  }
  if (!begun) {
    begun = true;
    __var("gtts:events::onFrame")(deliver);
  }
  const receivers: Any = result.value["to"];
  let i: int = 0;
  while (i < receivers.size) {
    const l: Letter = new Letter();
    l.to = receivers[i];
    l.from = result.value["from"];
    l.name = name;
    l.data = data;
    sent.push(l);
    i = i + 1;
  }
  return __var("gtts:events::success")(null);
}

function deliver(deltaMs: float): void {
  if (sent.length == 0) {
    return;
  }
  const letters: Letter[] = sent;
  sent = [];
  let i: int = 0;
  while (i < letters.length) {
    const l: Letter = letters[i];
    __var("gtts:events::emitTo")("mod_message", (mod: int): Any => {
      const m: Message = new Message();
      m.from = l.from;
      m.name = l.name;
      m.data = l.data;
      return m;
    }, l.to);
    i = i + 1;
  }
}
