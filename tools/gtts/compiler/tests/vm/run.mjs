#!/usr/bin/env node
// The language of mods against JavaScript, on the game's own script machine (vm.cpp, no game is started).
//   node tools/gtts/compiler/tests/vm/run.mjs [part of a case's name]
// Needs what only the owner's build has: gt_game.bin (GT_GAME_BIN, or work/game/gt_game.bin) and the decrypted
// EBOOT (GT_EBOOT, or build/EBOOT.dec.BIN). Without them it says so, and the programs are only built.
//
// cases/*.txt: `### name`, then the lines of main(); a line `---` parts lines of the file's own above them. What the
// program logs has to be what Node logs, compiled with and without the optimizer. After a line `===` stands what a mod
// logs instead where it differs, `REFUSED line: CODE` when it does not build. `warns line: CODE` before that names a
// warning. `>>> file.ts` begins another file of the mod.
import { execFile, spawnSync } from 'node:child_process';
import { existsSync, mkdtempSync, mkdirSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { cpus, tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { promisify } from 'node:util';
import { compile, parseArgs } from '../../build.mjs';
import { ts } from '../../subset.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const root = resolve(here, '../../../../..');
const game = process.env.GT_GAME_BIN ?? join(root, 'work/game/gt_game.bin');
const eboot = process.env.GT_EBOOT ?? join(root, 'build/EBOOT.dec.BIN');
const missing = [game, eboot].filter((file) => !existsSync(file));
if (missing.length) console.log(`vm tests: there is no ${missing.join(' and no ')}: the programs are built, RUNNING THEM IS SKIPPED`);

const dir = mkdtempSync(join(tmpdir(), 'gtts-vm-'));
process.on('exit', () => rmSync(dir, { recursive: true, force: true }));
const machine = join(dir, 'vm');
const runtime = join(root, 'runtime');
if (!missing.length) {
  const built = spawnSync(process.env.CXX ?? 'g++', ['-std=c++20', '-O1', '-static-pie', '-fPIE', `-I${runtime}`, `-I${runtime}/native`, `-I${root}`,
    join(here, 'vm.cpp'), ...['script_values.cpp', 'script_mods.cpp', 'api/host_text.cpp'].map((f) => join(runtime, 'mod', f)),
    // script_mods.cpp is here for its check of a script; what else it needs is never called.
    '-Wl,--unresolved-symbols=ignore-all', '-o', machine], { encoding: 'utf8' });
  if (built.status !== 0) {
    console.error('vm tests: vm.cpp does not build\n' + built.stderr);
    process.exit(1);
  }
}

function build(input, text, more = []) {
  return compile(input, text, { ...parseArgs([input, '--mode', 'mod', ...more]), input: 'main.ts' });
}

// The library's functions a case may use; its host is the machine's `call`.
const library = [
  ['host', 'export const x: any = 1;\n'],
  ['std', readFileSync(join(runtime, 'mod/gtts/std.ts'), 'utf8').replaceAll('main::pdiext::MSystemPatch::pcHost', 'gtts:host::call')],
  ['devtools', 'export function log(text: any): void { __var("gtts:host::call")("log", [text]); }\n'],
].map(([name, text]) => {
  const { bytes, diagnostics } = build(join(root, `${name}.ts`), text, ['--module', `gtts:${name}`, '--unsafe']);
  if (!bytes) throw new Error(`${name}: ${JSON.stringify(diagnostics)}`);
  writeFileSync(join(dir, `${name}.adc`), bytes);
  return join(dir, `${name}.adc`);
});
writeFileSync(join(dir, 'start.adc'), build(join(root, 'start.ts'), '__var("gtmod0::main")();\n', ['--module', 'gtts:start', '--unsafe']).bytes);

const run = promisify(execFile);
async function inGame(bytes, name) {
  const [script, ready] = [join(dir, `${name}.adc`), join(dir, `${name}.ready.adc`)];
  writeFileSync(script, bytes);
  const answer = (promise) => promise.then(({ stdout }) => stdout, (e) => (e.stdout ?? '') + (e.signal ? `KILLED ${e.signal}` : e.stdout ? '' : e.message));
  const checked = await answer(run(machine, ['--check', script, ready]));
  return (checked || await answer(run(machine, [game, eboot, ...library, ready, join(dir, 'start.adc')], { timeout: 60000 }))).trimEnd();
}

function inNode(files) {
  const out = [];
  Number.prototype.toInt = function toInt() { return Math.trunc(this); };
  Number.prototype.toFloat = function toFloat() { return +this; };
  const modules = {};
  const load = (name, from = '.') => {
    if (name === 'gtts:devtools') return { log: (text) => out.push(String(text)) };
    const file = join(from, name).replace(/(\.ts)?$/, '.ts');
    if (modules[file]) return modules[file].exports;
    const module = modules[file] = { exports: {} };
    const { outputText } = ts.transpileModule(files[file], { compilerOptions: { module: ts.ModuleKind.CommonJS, target: ts.ScriptTarget.ES2022 } });
    new Function('require', 'exports', 'module', outputText)((other) => load(other, dirname(file)), module.exports, module);
    return module.exports;
  };
  try {
    load('./main.ts').main();
  } catch (e) {
    out.push(`THROWS ${e.message}`);
  }
  return out.join('\n');
}

const cases = [];
for (const file of readdirSync(join(here, 'cases')).sort()) {
  for (const part of readFileSync(join(here, 'cases', file), 'utf8').split(/^### /m).slice(1)) {
    const name = part.slice(0, part.indexOf('\n'));
    let [text, expected] = part.slice(part.indexOf('\n') + 1).split(/^===\n/m);
    const warnings = [];
    text = text.replace(/^warns (.*)\n/gm, (_, w) => (warnings.push(w), ''));
    const [main, ...others] = text.split(/^>>> /m);
    let [above, body] = main.split(/^---\n/m);
    if (body === undefined) [above, body] = ['', above];
    const files = { 'main.ts': `import { log } from "gtts:devtools";\n${above}export function main(): void {\n${body}}\n` };
    for (const other of others) files[other.slice(0, other.indexOf('\n'))] = other.slice(other.indexOf('\n') + 1);
    cases.push({ name: `${file.slice(0, -4)}: ${name}`, files, expected: expected?.trimEnd(), warnings });
  }
}

let failed = 0;
let count = 0;
async function check({ name, files, expected, warnings }, number) {
  const want = expected ?? (missing.length ? '' : inNode(files));
  const folder = join(dir, String(number));
  mkdirSync(folder);
  for (const [file, text] of Object.entries(files)) {
    mkdirSync(dirname(join(folder, file)), { recursive: true });
    writeFileSync(join(folder, file), text);
  }
  const problems = [];
  for (const opt of ['off', 'all']) {
    const result = build(join(folder, 'main.ts'), files['main.ts'], ['--opt', opt]);
    const got = result.bytes ? missing.length ? want : await inGame(result.bytes, `${number}.${opt}`)
      : 'REFUSED ' + result.diagnostics.map((d) => `${d.line}: ${d.code}`).join(', ');
    if (got !== want || (result.bytes && want.startsWith('REFUSED'))) {
      problems.push(`  --opt ${opt} gives ${got.replaceAll('\n', ' ; ')}${result.bytes ? '' : ` (${result.diagnostics[0].message})`}\n  and not      ${want.replaceAll('\n', ' ; ')}`);
    }
    const warned = result.warnings.filter((w) => w.code !== 'WHOLE_DIVISION').map((w) => `${w.line}: ${w.code}`).join(', ');
    if (opt === 'all' && warned !== warnings.join(', ')) problems.push(`  warns of [${warned}] and not [${warnings.join(', ')}]`);
  }
  ++count;
  if (problems.length) {
    ++failed;
    console.error(`FAIL: ${name}\n${problems.join('\n')}`);
  }
}

const wanted = cases.map((c, i) => [c, i]).filter(([c]) => !process.argv[2] || c.name.includes(process.argv[2]));
await Promise.all(Array.from({ length: Math.min(4, cpus().length) }, async () => {
  while (wanted.length) await check(...wanted.shift());
}));
console.log(`vm tests: cases=${count}${missing.length ? ' (built only)' : ''} failures=${failed}`);
process.exitCode = failed ? 1 : 0;
