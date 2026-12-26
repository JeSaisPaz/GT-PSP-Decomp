// The compiler inside the launcher's window, for the lessons. It runs as packed by
// rust/launcher/ui/tools/pack-compiler.mjs, which puts node.js (stand-ins for the Node calls the
// compiler makes) beside it and `typescript` in the global `ts`.
import { files } from '../../../node.js';
import { ts } from './subset.mjs';
import { compile, parseArgs } from './build.mjs';

const root = new URL('../../../', import.meta.url);
const rootPath = decodeURIComponent(root.pathname).replace(/\/$/, '');

/** Loads the declarations the compiler reads; once, before the first compileScript(). */
export async function load(readText) {
  const packed = JSON.parse(await readText(new URL('files.json', root)));
  for (const [path, text] of Object.entries(packed)) files.set(`${rootPath}/${path}`, text);
}

/** A mod script's source to its `.adc`, or the errors with line and column. `messages` is a language's
 * TypeScript diagnostic pack (the keys of diagnosticMessages.generated.json), or nothing for English. */
export function compileScript(sourceText, messages) {
  ts.setLocalizedDiagnosticMessages(messages ?? null);
  const input = `${rootPath}/lesson.ts`;
  const args = parseArgs([input]);
  args.input = 'lesson.ts';
  return compile(input, sourceText, args);
}
