#!/usr/bin/env node
// gtts build: TypeScript subset compiler to Adhoc v12 (.adc).
import { existsSync, readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { dirname, resolve, relative, basename } from 'node:path';
import { fileURLToPath } from 'node:url';
import { createFrontEnd, checkSubset, typescriptDiagnostics, makeDiagnostic, CompileError } from './subset.mjs';
import { lowerModule } from './lower.mjs';
import { emitAdc } from './emit.mjs';
import { inOrder, join } from './files.mjs';
import { classNames, collectWrites } from './places.mjs';
import { verify } from './verify.mjs';
import { extractAnnotation, applyAnnotation } from '../../adhoc/lib/annotations.mjs';
import { optimize, PASS_NAMES } from './opt/index.mjs';
import { ensureSymbols, walkFrames } from './opt/helpers.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const repoRoot = resolve(here, '..', '..', '..');
const defaultLib = resolve(repoRoot, 'tools', 'adhoc', 'lib', 'builtins.d.ts');
// What a mod is written in, instead of TypeScript's libraries and the game's own declarations.
const modLib = resolve(repoRoot, 'api', 'gtts-lib.d.ts');
const partLib = resolve(repoRoot, 'runtime', 'mod', 'parts', 'part.d.ts');
const gttsApiPath = resolve(repoRoot, 'api', 'gtts-manifest.json');

let gttsApi = null;  // read once
function loadGttsApi() {
  gttsApi ??= readGttsApi();
  return gttsApi && { ...gttsApi };
}

function readGttsApi() {
  if (!existsSync(gttsApiPath)) return null;
  const api = JSON.parse(readFileSync(gttsApiPath, 'utf8'));
  const modules = {};
  for (const mod of api.modules || []) {
    const types = new Set((mod.types || []).map((t) => t.name));
    if (mod.resultType) {
      types.add(mod.resultType);
      types.add(mod.resultType.replace(/Result$/, 'Ok'));
      types.add(mod.resultType.replace(/Result$/, 'Error'));
    }
    if (mod.errorCodeType) types.add(mod.errorCodeType);
    modules[mod.id] = {
      id: mod.id,
      permissions: mod.permissions || [],
      unsafe: Boolean(mod.unsafe),
      types: [...types],
      functions: (mod.functions || []).map((fn) => ({ name: fn.name, native: fn.native, errorCodes: fn.errors || [] })),
    };
  }
  return { apiVersion: api.apiVersion, nativeTable: api.nativeTable, modules };
}

function parsePermissions(text) {
  if (!text) return [];
  return String(text).split(/[,\s]+/).map((s) => s.trim()).filter(Boolean);
}

export function parseArgs(argv) {
  const out = { input: null, output: null, lib: defaultLib, json: false, mode: null, permissions: [], opt: 'all', module: null, unsafe: false, part: false, gtts: loadGttsApi() };
  for (let i = 0; i < argv.length; i++) {
    const arg = argv[i];
    if (arg === '--json') out.json = true;
    else if (arg === '-o' || arg === '--out') out.output = argv[++i];
    else if (arg === '--lib') out.lib = argv[++i];
    else if (arg === '--mode') out.mode = argv[++i];
    else if (arg === '--permissions') out.permissions = parsePermissions(argv[++i]);
    else if (arg === '--unsafe') out.unsafe = true;
    // A part of the game (runtime/mod/parts): a mod that may read the game's and the library's names with __var().
    else if (arg === '--part') out.part = out.unsafe = true;
    else if (arg === '--opt') out.opt = argv[++i];
    else if (arg === '--root') out.root = argv[++i];
    else if (arg === '--module') out.module = argv[++i];
    else if (arg === '-h' || arg === '--help') out.help = true;
    else if (!out.input) out.input = arg;
    else throw new Error(`unexpected argument: ${arg}`);
  }
  if (out.mode !== null && out.mode !== 'exact' && out.mode !== 'mod') {
    throw new Error('invalid --mode ' + out.mode + ' (expected exact or mod)');
  }
  // gtts declarations are loaded only when the generated API exists.
  out.libs = [resolve(out.lib)];
  if (existsSync(gttsApiPath)) out.libs.push(resolve(repoRoot, 'api', 'gtts.d.ts'));
  if (out.gtts) out.gtts.permissions = out.permissions;
  return out;
}

// Optimisation pipeline hook: mod mode runs the G6 passes; exact never runs passes.
const MOD_PASSES = PASS_NAMES;
function runPasses(ir, mode, opt, warn) {
  if (mode !== 'mod' || opt === 'off') return ir;
  const passes = opt === 'all' || opt === undefined || opt === null ? MOD_PASSES : String(opt);
  return optimize(ir, { passes, warn });
}

function fail(diagnostics, json) {
  if (json) {
    process.stdout.write(JSON.stringify({ ok: false, diagnostics }, null, 2) + '\n');
  } else {
    for (const d of diagnostics) {
      process.stderr.write(`${d.file}:${d.line}:${d.col}: ${d.code}: ${d.message}\n`);
    }
  }
  process.exitCode = 1;
}

function succeed(outputBytes, output, json, warnings, parts) {
  if (output && outputBytes) {
    mkdirSync(dirname(output), { recursive: true });
    writeFileSync(output, outputBytes);
  }
  if (json) {
    const result = { ok: true, diagnostics: [] };
    if (warnings && warnings.length) result.warnings = warnings;
    if (parts.length) result.parts = parts;
    process.stdout.write(JSON.stringify(result) + '\n');
  }
  process.exitCode = 0;
}

export function runBuild(argv) {
const args = parseArgs(argv);
if (args.help || !args.input) {
  console.error('usage: node tools/gtts/gtts.mjs build <in.ts> -o <out.adc> [--lib <d.ts>] [--mode exact|mod] [--opt off|all|<pass,...>] [--module <name>] [--root <scripts folder>] [--json]');
  process.exit(2);
}
const input = resolve(args.input);
const output = args.output ? resolve(args.output) : null;
const result = compile(input, readFileSync(input, 'utf8'), args);
if (result.diagnostics.length > 0) {
  fail(result.diagnostics, args.json);
  return;
}
for (const warning of result.warnings) {
  if (!args.json) {
    const at = warning.line ? `${warning.file}:${warning.line}:${warning.col}: ` : '';
    process.stderr.write(`${at}warning: ${warning.message}\n`);
  }
}
succeed(result.bytes, output, args.json, result.warnings, result.parts);
}

// The line where most brackets are open.
function deepestLine(text) {
  let [line, depth, most, found] = [1, 0, 0, 1];
  for (const c of text) {
    if (c === '\n') line++;
    else if ('([{'.includes(c)) depth++;
    else if (')]}'.includes(c)) depth--;
    if (depth > most) [most, found] = [depth, line];
  }
  return found;
}

// The compiler without the command line around it: `sourceText` of the file `input`, compiled as
// `args` (from parseArgs) says. Either `bytes` is the .adc or `diagnostics` says why there is none.
export function compile(input, sourceText, args) {
let sourceName = relative(repoRoot, input).replaceAll('\\', '/');
if (sourceName.startsWith('..')) sourceName = basename(input);
let diagnostics = [];
const warnings = [];
let parts = [];
// Where a line of the script is, when it is several files.
let where = null;
const placed = (d) => (where && d.line ? { ...d, ...where(d.line) } : d);
try {
  const mode = args.mode || (sourceText.includes('__exactLayout(') ? 'exact' : 'mod');
  // A mod's language is gtts-lib.d.ts alone; the game's scripts and the library also have the game's names.
  const mod = mode === 'mod' && !args.module && args.libs[0] === defaultLib;
  const libs = mod ? [modLib, ...(args.part ? [partLib] : []), ...args.libs.slice(1)] : args.libs;
  const root = args.root ?? dirname(input);
  let fe = createFrontEnd(input, sourceText, libs, args.input, { noLib: mod, root });
  const annotation = extractAnnotation(sourceText);
  const files = inOrder(fe);
  for (const file of files) {
    const found = checkSubset(file.sourceFile, file.fileLabel, { mode, part: args.part, module: args.module ?? undefined });
    // TypeScript's own word on what the subset check has refused would only repeat it.
    const refused = new Set(found.map((d) => `${d.line}:${d.col}`));
    diagnostics.push(...found, ...typescriptDiagnostics(file).filter((d) => !refused.has(`${d.line}:${d.col}`)));
  }
  parts = files.slice(0, -1).map((file) => file.fileLabel);
  if (parts.length && diagnostics.length === 0) {
    const joined = join(files);
    diagnostics = joined.diagnostics;
    if (diagnostics.length === 0) {
      where = joined.where;
      fe = createFrontEnd(input, joined.text, libs, args.input, { noLib: mod });
      diagnostics = typescriptDiagnostics(fe).map(placed);
    }
  }
  if (diagnostics.length === 0) {
    const warn = (line, name) => warnings.push({ file: args.input, line, col: 1, code: 'CHANGED_FUNCTION',
      message: `'${name}' gets another function: mods built with GT Beyond 0.3.0 or older called the wrong one here, this build calls the one it holds` });
    const checker = fe.program.getTypeChecker();
    const facts = { checker, writes: collectWrites([fe.sourceFile], checker), ...classNames([fe.sourceFile]) };
    const lower = () => runPasses(lowerModule(fe.sourceFile, args.input, sourceName, { warnings, mode, gtts: args.gtts, module: args.module ?? undefined, unsafe: args.unsafe, part: args.part, ...facts }), mode, args.opt, warn);
    let ir = lower();
    const emitOptions = {};
    if (annotation && annotation.valid && annotation.hashMatches) {
      const applied = applyAnnotation(ir, annotation.payload);
      if (applied.ok) {
        emitOptions.symbolOrder = annotation.payload.symbolOrder;
        emitOptions.versionText = annotation.payload.module && annotation.payload.module.versionText;
      } else {
        warnings.length = 0;  // lower() gives its own again
        warnings.push({
          code: 'ANNOTATION_MISMATCH',
          message: 'annotation layout does not match compiled body (' + applied.reason + '); emitting fresh layout',
        });
        ir = lower();
      }
    } else if (annotation) {
      warnings.push({
        code: 'ANNOTATION_MISMATCH',
        message: 'TS body differs from @gtts annotation; emitting fresh layout',
      });
    }
    const wrong = mode === 'mod' && verify(ir);
    if (wrong) throw new CompileError([makeDiagnostic(args.input, wrong[1] || 1, 1, 'INTERNAL', `the compiler made ${wrong[0]}: please report this script`)]);
    if (where) {
      const folder = dirname(resolve(root));
      walkFrames(ir.root, (frame) => {
        const first = frame.instructions.find((ins) => ins.line);
        const { file } = first ? where(first.line) : {};
        // A function names the file it is written in; the top level and the script itself keep the script's name.
        if (frame !== ir.root && parts.includes(file)) frame.source = relative(folder, resolve(file)).replaceAll('\\', '/');
        for (const ins of frame.instructions) if (ins.line) ins.line = where(ins.line).line;
      });
      ir = ensureSymbols(ir);
    }
    return { bytes: emitAdc(ir, emitOptions), diagnostics, warnings: warnings.map(placed), parts };
  }
} catch (err) {
  if (err instanceof CompileError) diagnostics = err.diagnostics.map(placed);
  // The parser, the checker and the compiler all go into what is nested by calling themselves.
  else if (err instanceof RangeError && /call stack/.test(err.message)) {
    diagnostics = [makeDiagnostic(args.input, deepestLine(sourceText), 1, 'NESTED_TOO_DEEPLY', 'too many brackets, blocks or operators inside each other: split this into functions or variables')];
  }
  else diagnostics = [{ file: args.input, line: 1, col: 1, code: 'INTERNAL', message: String(err && err.message ? err.message : err) }];
}
return { bytes: null, diagnostics, warnings };
}
