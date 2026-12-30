// What the patches of the game's scripts share: line edits on a decompiled script, and our texts.

import { TEXTS } from './texts.mjs';

// `result()` names the methods changed, which are the only ones taken from the rebuilt script.
export function editor(ts) {
  const changed = [];
  const replace = (method, anchor, ...lines) => {
    if (ts.split(anchor).length !== 2) throw new Error(`anchor missing: ${method}: ${anchor.trim()}`);
    ts = ts.replace(anchor, () => lines.map((l) => l + '\n').join(''));
    if (!changed.includes(method)) changed.push(method);
  };
  return {
    replace,
    after: (method, anchor, ...lines) => replace(method, anchor, anchor.replace(/\n$/, ''), ...lines),
    before: (method, anchor, ...lines) => replace(method, anchor, ...lines, anchor.replace(/\n$/, '')),
    // The whole body of `method`, the first one defined after `from`.
    body: (method, from, head, ...lines) => {
      const module = ts.indexOf(from);
      const start = ts.indexOf(head, module) + head.length, end = ts.indexOf('\n});\n', start) + 1;
      if (module < 0 || start < head.length || end <= 0) throw new Error(`anchor missing: ${method}`);
      ts = ts.slice(0, start) + lines.map((l) => l + '\n').join('') + ts.slice(end);
      changed.push(method);
    },
    result: () => ({ ts, changed }),
  };
}

// The game cannot store a new attribute on a widget, so every method keeps the language in a local.
export const LANGUAGE = ['  let pc_lang!: AdhocVal;', '  pc_lang = __var("main::pdistd::MLocale::getLanguage", 0)();'];
// Our text in the game's language: the codes of those after English in texts.mjs.
const CODES = ['ES', 'FR', 'DE', 'IT', 'NL', 'PT', 'RU'];
export const say = (key) => {
  const [english, ...others] = TEXTS[key].map((s) => JSON.stringify(s));
  return others.reduce((rest, text, i) => (text === english ? rest : `(((pc_lang) == ("${CODES[i]}")) ? ${text} : ${rest})`), english);
};
