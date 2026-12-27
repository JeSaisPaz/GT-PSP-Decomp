// gtts:json: texts from plain maps, lists, texts, numbers, true/false and nil, and back.
type Any = any;

export function parse(text: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("json.parse", [text]));
}

export function stringify(value: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")("json.stringify", [value]));
}
