#!/usr/bin/env node
// gtts build: TypeScript subset compiler to Adhoc v12 (.adc).
import { existsSync, readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { dirname, resolve, relative, basename } from 'node:path';
import { fileURLToPath } from 'node:url';
import { createFrontEnd, checkSubset, typescriptDiagnostics, CompileError } from './subset.mjs';
import { lowerModule } from './lower.mjs';
import { emitAdc } from './emit.mjs';
import { extractAnnotation, applyAnnotation } from '../../adhoc/lib/annotations.mjs';
import { optimize, PASS_NAMES } from './opt/index.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const repoRoot = resolve(here, '..', '..', '..');
const defaultLib = resolve(repoRoot, 'tools', 'adhoc', 'lib', 'builtins.d.ts');
// What a mod is written in, instead of TypeScript's libraries and the game's own declarations.
const modLib = resolve(repoRoot, 'api', 'gtts-lib.d.ts');
const partLib = resolve(repoRoot, 'runtime', 'mod', 'parts', 'part.d.ts');
const gttsApiPath = resolve(repoRoot, 'api', 'gtts-manifest.json');

function loadGttsApi() {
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
function runPasses(ir, mode, opt) {
  if (mode !== 'mod' || opt === 'off') return ir;
  const passes = opt === 'all' || opt === undefined || opt === null ? MOD_PASSES : String(opt);
  return optimize(ir, { passes });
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

function succeed(outputBytes, output, json, warnings) {
  if (output && outputBytes) {
    mkdirSync(dirname(output), { recursive: true });
    writeFileSync(output, outputBytes);
  }
  if (json) {
    const result = { ok: true, diagnostics: [] };
    if (warnings && warnings.length) result.warnings = warnings;
    process.stdout.write(JSON.stringify(result) + '\n');
  }
  process.exitCode = 0;
}

export function runBuild(argv) {
const args = parseArgs(argv);
if (args.help || !args.input) {
  console.error('usage: node tools/gtts/gtts.mjs build <in.ts> -o <out.adc> [--lib <d.ts>] [--mode exact|mod] [--opt off|all|<pass,...>] [--module <name>] [--json]');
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
succeed(result.bytes, output, args.json, result.warnings);
}

// The compiler without the command line around it: `sourceText` of the file `input`, compiled as
// `args` (from parseArgs) says. Either `bytes` is the .adc or `diagnostics` says why there is none.
export function compile(input, sourceText, args) {
let sourceName = relative(repoRoot, input).replaceAll('\\', '/');
if (sourceName.startsWith('..')) sourceName = basename(input);
let diagnostics = [];
const warnings = [];
try {
  const mode = args.mode || (sourceText.includes('__exactLayout(') ? 'exact' : 'mod');
  // A mod's language is gtts-lib.d.ts alone; the game's scripts and the library also have the game's names.
  const mod = mode === 'mod' && !args.module && args.libs[0] === defaultLib;
  const fe = createFrontEnd(input, sourceText, mod ? [modLib, ...(args.part ? [partLib] : []), ...args.libs.slice(1)] : args.libs, args.input, { noLib: mod });
  const annotation = extractAnnotation(sourceText);
  diagnostics = checkSubset(fe.sourceFile, args.input, { mode, part: args.part, module: args.module ?? undefined });
  // TypeScript's own word on what the subset check has refused would only repeat it.
  const refused = new Set(diagnostics.map((d) => `${d.line}:${d.col}`));
  diagnostics.push(...typescriptDiagnostics(fe).filter((d) => !refused.has(`${d.line}:${d.col}`)));
  if (diagnostics.length === 0) {
    const lower = () => runPasses(lowerModule(fe.sourceFile, args.input, sourceName, { warnings, mode, gtts: args.gtts, module: args.module ?? undefined, unsafe: args.unsafe, part: args.part, checker: fe.program.getTypeChecker() }), mode, args.opt);
    let ir = lower();
    const emitOptions = {};
    if (annotation && annotation.valid && annotation.hashMatches) {
      const applied = applyAnnotation(ir, annotation.payload);
      if (applied.ok) {
        emitOptions.symbolOrder = annotation.payload.symbolOrder;
        emitOptions.versionText = annotation.payload.module && annotation.payload.module.versionText;
      } else {
        warnings.push({
          code: 'ANNOTATION_MISMATCH',
          message: 'annotation layout does not match compiled body (' + applied.reason + '); emitting fresh layout',
        });
        warnings.length = 1;
        ir = lower();
      }
    } else if (annotation) {
      warnings.push({
        code: 'ANNOTATION_MISMATCH',
        message: 'TS body differs from @gtts annotation; emitting fresh layout',
      });
    }
    return { bytes: emitAdc(ir, emitOptions), diagnostics, warnings };
  }
} catch (err) {
  if (err instanceof CompileError) diagnostics = err.diagnostics;
  else diagnostics = [{ file: args.input, line: 1, col: 1, code: 'INTERNAL', message: String(err && err.message ? err.message : err) }];
}
return { bytes: null, diagnostics, warnings };
}
