// The game's side of the library's scripts, for tests that run them as plain JavaScript.
import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';

const ts = createRequire(new URL('../../../adhoc/package.json', import.meta.url))('typescript');

// The VM's own classes know what they are.
for (const [type, is] of [[String, () => 'String'], [Number, (value) => (Number.isInteger(value) ? 'Int' : 'Double')]]) {
  Object.defineProperty(type.prototype, 'isInstanceOf', { value(wanted) { return wanted === is(this.valueOf()); } });
}

const names = {
  'System::String': 'String',
  'System::Int': 'Int',
  'main::GlobalStatus::game_context': { course: 7 },
  'main::gtengine::MSpecDB::getCourseLabel': (code) => 'course_' + code,
  'main::pdiext::MSystemPatch::pcHost': (name, args) =>
    ({ 'core.callable': () => typeof args[0] === 'function', 'core.own': () => true, 'core.frame': () => 16 })[name]?.(),
};

/** The functions of runtime/mod/gtts/<name>, exported or not; `more` adds to the names of the game it reaches. */
export function load(name, more = {}) {
  const source = readFileSync(new URL('../../../../runtime/mod/gtts/' + name, import.meta.url), 'utf8');
  const options = { compilerOptions: { module: ts.ModuleKind.CommonJS, target: ts.ScriptTarget.ES2022 } };
  const module = { exports: {} };
  const own = [...source.matchAll(/^function (\w+)/gm)].map(([, f]) => `exports.${f} = ${f};`).join('');
  new Function('exports', '__var', ts.transpileModule(source, options).outputText + '\n' + own)(module.exports, (wanted) => (wanted in more ? more : names)[wanted]);
  return module.exports;
}
