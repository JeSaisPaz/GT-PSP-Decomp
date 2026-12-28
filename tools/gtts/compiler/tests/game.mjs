// The game's side of the library's scripts, for tests that run them as plain JavaScript.
import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';

const ts = createRequire(new URL('../../../adhoc/package.json', import.meta.url))('typescript');

// The VM's own classes know what they are.
for (const [type, is] of [[String, () => 'String'], [Number, (value) => (Number.isInteger(value) ? 'Int' : 'Double')]]) {
  Object.defineProperty(type.prototype, 'isInstanceOf', { value(wanted) { return wanted === is(this.valueOf()); } });
}

// The mod whose code runs: the one the library last named, as no script's calls are here for the host to look at.
let mod = -1;

const names = {
  'System::String': 'String',
  'System::Int': 'Int', 'System::Long': 'Long', 'System::Float': 'Float', 'System::Double': 'Double', 'System::Map': 'Map',
  'main::GlobalStatus::game_context': { course: 7 },
  'main::gtengine::MSpecDB::getCourseLabel': (code) => 'course_' + code,
  'main::pdiext::MSystemPatch::pcHost': (name, args) =>
    ({ 'core.callable': () => typeof args[0] === 'function', 'core.own': () => { mod = args[0]; return true; }, 'core.mod': () => mod, 'core.most': () => 36, 'core.frame': () => 16 })[name]?.(),
};

/** A whole number as the game counts credits and days in. */
export const long = (value) => ({ valueOf: () => value, toInt: () => value, isInstanceOf: (wanted) => wanted === 'Long' });

/** The functions of runtime/mod/gtts/<name>, exported or not; `more` adds to the names of the game it reaches. */
export function load(name, more = {}) {
  let source = readFileSync(new URL('../../../../runtime/mod/gtts/' + name, import.meta.url), 'utf8');
  // The compiler's exact form (gameplay.ts), as the functions and variables it stands for.
  if (source.includes('__exactLayout();')) {
    source = source.replace(/^__rawFunctionDefine\("(\w+)", /gm, 'exports.$1 = $1 = (').replace(/^__storeVarSymsPop\(\["(\w+)", "\w+"\], \d+, /gm, '$1 = (')
      .replace(/^__define(Class|Attribute)\(.*$|^__(exactLayout|module|static|state|pushStmt)\(.*$/gm, '');
  }
  const options = { compilerOptions: { module: ts.ModuleKind.CommonJS, target: ts.ScriptTarget.ES2022 } };
  const module = { exports: {} };
  const own = [...source.matchAll(/^function (\w+)/gm)].map(([, f]) => `exports.${f} = ${f};`).join('');
  new Function('exports', '__var', ts.transpileModule(source, options).outputText + '\n' + own)(module.exports, (wanted) => (wanted in more ? more : names)[wanted]);
  return module.exports;
}
