#!/usr/bin/env node
// GTTS library check: manifest validation, example coverage, generated-file
// sync, strict TypeScript declarations, subset checks and permission imports.
import { existsSync, lstatSync, readFileSync, readdirSync, statSync } from 'node:fs';
import { dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { createRequire } from 'node:module';
import {
  ManifestError, apiDir, exampleFile, examplesRoot, findModule, generatedFiles,
  loadManifest, manifestPath, repoRoot, resultNames, validateManifest,
} from './manifest.mjs';
import { generate, readExampleSources, renderAll } from './gen.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const require = createRequire(new URL('../../adhoc/package.json', import.meta.url));
const ts = require('typescript');

export const strictPrimitivesPath = resolve(here, 'strict-primitives.d.ts');

export function checkStrictDeclarations(manifest, root = examplesRoot, extraFiles = [], dir = apiDir) {
  const rootFiles = [strictPrimitivesPath, resolve(dir, 'gtts.d.ts')];
  for (const mod of manifest.modules) {
    for (const fn of mod.functions) rootFiles.push(exampleFile(manifest, mod, fn, root));
  }
  for (const f of extraFiles) rootFiles.push(resolve(f));
  const options = {
    noEmit: true,
    strict: true,
    skipLibCheck: false,
    target: ts.ScriptTarget.ES2020,
    module: ts.ModuleKind.ESNext,
    moduleResolution: ts.ModuleResolutionKind.Node10,
    lib: ['lib.es2020.d.ts'],
  };
  const host = ts.createCompilerHost(options);
  const program = ts.createProgram(rootFiles, options, host);
  const diagnostics = [];
  for (const file of rootFiles) {
    const sf = program.getSourceFile(file);
    if (!sf) {
      diagnostics.push(`${relative(repoRoot, file)}:1:1: TS0: could not load file`);
      continue;
    }
    const items = [
      ...program.getSyntacticDiagnostics(sf),
      ...program.getSemanticDiagnostics(sf),
    ];
    for (const d of items) {
      const pos = d.start !== undefined ? sf.getLineAndCharacterOfPosition(d.start) : { line: 0, character: 0 };
      diagnostics.push(`${relative(repoRoot, file)}:${pos.line + 1}:${pos.character + 1}: TS${d.code}: ${ts.flattenDiagnosticMessageText(d.messageText, ' ')}`);
    }
  }
  return diagnostics;
}

export function checkExamples(manifest, root = examplesRoot) {
  const errors = [];
  const sources = {};
  const declaredExamples = new Set();
  for (const mod of manifest.modules) {
    for (const fn of mod.functions) {
      const rel = fn.example;
      declaredExamples.add(rel);
      const path = resolve(root, rel + '.ts');
      if (!existsSync(path)) {
        errors.push(`missing example for ${mod.id}.${fn.name}: gtts/lib/examples/${rel}.ts`);
        continue;
      }
      const src = readFileSync(path, 'utf8');
      sources[rel] = src;
      const label = relative(repoRoot, path);
      if (!new RegExp(`export\\s+function\\s+run\\s*\\(`).test(src)) {
        errors.push(`${label}: example must export function run()`);
      }
      const runSig = src.match(/export\s+function\s+run\s*\([^)]*\)\s*:\s*([A-Za-z0-9_<>]+)/);
      const allowedReturn = new Set(['GttsExampleResult', `${resultNames(mod).result}<nil>`, resultNames(mod).result]);
      if (!runSig || !allowedReturn.has(runSig[1])) {
        errors.push(`${label}: example run() must declare return type GttsExampleResult or ${resultNames(mod).result}<nil>`);
      }
      if (fn.errors.length > 0) {
        const hasErrorPath = fn.errors.some((code) => src.includes(`"${code}"`));
        if (!hasErrorPath) {
          errors.push(`${label}: example must include a negative path referencing one of ${fn.errors.join(', ')}`);
        }
      }
      const ast = ts.createSourceFile(path, src, ts.ScriptTarget.ES2020, true, ts.ScriptKind.TS);
      let bad = null;
      const visit = (node) => {
        if (bad) return;
        if (node.kind === ts.SyntaxKind.ThrowStatement) bad = 'throw is not allowed';
        else if (node.kind === ts.SyntaxKind.TryStatement) bad = 'try/catch is not allowed';
        else ts.forEachChild(node, visit);
      };
      visit(ast);
      if (bad) errors.push(`${label}: ${bad}`);
      if (!src.includes(`"gtts:`) && !src.includes(`'gtts:`)) {
        errors.push(`${label}: example must import its gtts module`);
      }
    }
    // Orphan example files are a drift between manifest and examples/.
    if (root === examplesRoot) {
      const dir = resolve(root, mod.exampleDir || mod.key);
      if (existsSync(dir)) {
        for (const name of readdirSync(dir).filter((n) => n.endsWith('.ts')).sort()) {
          const rel = `${mod.exampleDir || mod.key}/${name.replace(/\.ts$/, '')}`;
          if (!declaredExamples.has(rel)) {
            errors.push(`orphan example gtts/lib/examples/${rel}.ts has no manifest function entry`);
          }
        }
      }
    }
  }
  return { errors, sources };
}

export function checkGeneratedSync(manifest, root = examplesRoot, dir = apiDir) {
  const outputs = renderAll(manifest, root);
  const drift = [];
  for (const name of generatedFiles) {
    const path = resolve(dir, name);
    const prev = existsSync(path) ? readFileSync(path, 'utf8') : null;
    if (prev !== outputs[name]) drift.push(name);
  }
  return drift;
}

// Minimal TOML scanner for the top-level fields the permission gate needs.
// It understands comments, basic/literal/multiline strings, arrays, inline
// tables and table headers so values inside strings or tables cannot spoof
// top-level `permissions` / `unsafe` declarations.
export function parseModToml(text) {
  const out = { permissions: [], unsafe: false };
  const seen = new Set();
  let i = 0;
  const n = text.length;
  let inTable = false;
  const fail = (message) => {
    throw new Error('mod.toml: ' + message);
  };
  const isWs = (c) => c === ' ' || c === '\t' || c === '\r' || c === '\n';
  const skipLineRest = () => {
    while (i < n && text[i] !== '\n') i++;
  };
  const skipWsComments = () => {
    while (i < n) {
      if (isWs(text[i])) {
        i++;
      } else if (text[i] === '#') {
        skipLineRest();
      } else {
        break;
      }
    }
  };
  const parseString = () => {
    if (text.startsWith('"""', i)) {
      i += 3;
      let value = '';
      while (i < n) {
        if (text.startsWith('"""', i)) {
          i += 3;
          return value;
        }
        if (text[i] === '\\') {
          if (i + 1 >= n) fail('unterminated escape');
          value += text[i + 1];
          i += 2;
          continue;
        }
        value += text[i++];
      }
      fail('unterminated multiline string');
    }
    if (text.startsWith("'''", i)) {
      i += 3;
      const end = text.indexOf("'''", i);
      if (end < 0) fail('unterminated multiline string');
      const value = text.slice(i, end);
      i = end + 3;
      return value;
    }
    if (text[i] === '"') {
      i++;
      let value = '';
      while (i < n && text[i] !== '"') {
        if (text[i] === '\n' || text[i] === '\r') fail('newline in string');
        if (text[i] === '\\') {
          const next = text[i + 1];
          if (next === undefined) fail('unterminated escape');
          if (next === 'u' || next === 'U') {
            const width = next === 'u' ? 4 : 8;
            const hex = text.slice(i + 2, i + 2 + width);
            if (!new RegExp('^[0-9a-fA-F]{' + width + '}$').test(hex)) fail('invalid unicode escape');
            const cp = parseInt(hex, 16);
            if (cp > 0x10ffff || (cp >= 0xd800 && cp <= 0xdfff)) fail('invalid unicode escape');
            value += String.fromCodePoint(cp);
            i += 2 + width;
            continue;
          }
          const map = { b: '\b', t: '\t', n: '\n', f: '\f', r: '\r', '"': '"', '\\': '\\' };
          if (!(next in map)) fail('unsupported string escape');
          value += map[next];
          i += 2;
          continue;
        }
        value += text[i++];
      }
      if (i >= n) fail('unterminated string');
      i++;
      return value;
    }
    if (text[i] === "'") {
      i++;
      const start = i;
      while (i < n && text[i] !== "'") {
        if (text[i] === '\n' || text[i] === '\r') fail('newline in string');
        i++;
      }
      if (i >= n) fail('unterminated string');
      const value = text.slice(start, i);
      i++;
      return value;
    }
    fail('expected string');
    return '';
  };
  const skipValue = () => {
    if (text[i] === '"' || text[i] === "'") {
      parseString();
      return;
    }
    let depth = 0;
    while (i < n) {
      const c = text[i];
      if (c === '"' || c === "'") {
        parseString();
        continue;
      }
      if (c === '#') {
        skipLineRest();
        if (depth === 0) return;
        continue;
      }
      if (c === '\n' && depth === 0) return;
      if (c === '[' || c === '{') {
        depth++;
        i++;
        continue;
      }
      if (c === ']' || c === '}') {
        if (depth === 0) return;
        depth--;
        i++;
        if (depth === 0) return;
        continue;
      }
      if (c === ',' && depth === 0) return;
      i++;
    }
  };

  while (i < n) {
    skipWsComments();
    if (i >= n) break;
    if (text[i] === '[') {
      skipLineRest();
      inTable = true;
      continue;
    }
    let key;
    if (text[i] === '"' || text[i] === "'") {
      key = parseString();
    } else {
      const start = i;
      while (i < n && /[A-Za-z0-9_-]/.test(text[i])) i++;
      if (i === start) fail('expected key');
      key = text.slice(start, i);
    }
    while (i < n && (text[i] === ' ' || text[i] === '\t')) i++;
    if (text[i] !== '=') fail(`expected = after key ${key}`);
    i++;
    while (i < n && (text[i] === ' ' || text[i] === '\t')) i++;
    if (inTable) {
      skipValue();
      continue;
    }
    if (key === 'permissions') {
      if (seen.has('permissions')) fail('duplicate permissions key');
      seen.add('permissions');
      if (text[i] !== '[') fail('permissions must be an array of strings');
      i++;
      const permissions = [];
      while (true) {
        skipWsComments();
        if (i >= n) fail('unterminated permissions array');
        if (text[i] === ']') {
          i++;
          break;
        }
        if (text[i] !== '"' && text[i] !== "'") fail('permissions entries must be strings');
        permissions.push(parseString());
        skipWsComments();
        if (text[i] === ',') {
          i++;
          continue;
        }
        if (text[i] === ']') {
          i++;
          break;
        }
        fail('expected , or ] in permissions');
      }
      out.permissions = permissions;
      while (i < n && (text[i] === ' ' || text[i] === '\t' || text[i] === '\r')) i++;
      if (i < n && text[i] !== '\n' && text[i] !== '#') fail('trailing characters after permissions');
      continue;
    }
    if (key === 'unsafe') {
      if (seen.has('unsafe')) fail('duplicate unsafe key');
      seen.add('unsafe');
      if (text.startsWith('true', i)) {
        out.unsafe = true;
        i += 4;
      } else if (text.startsWith('false', i)) {
        out.unsafe = false;
        i += 5;
      } else {
        fail('unsafe must be true or false');
      }
      while (i < n && (text[i] === ' ' || text[i] === '\t' || text[i] === '\r')) i++;
      if (i < n && text[i] !== '\n' && text[i] !== '#') fail('trailing characters after unsafe');
      continue;
    }
    skipValue();
  }
  return out;
}

function walkTs(dir, out = [], errors = [], root = dir) {
  if (!existsSync(dir)) return out;
  for (const name of readdirSync(dir).sort()) {
    if (name === '.git') continue;
    const path = join(dir, name);
    const st = lstatSync(path);
    if (st.isSymbolicLink()) {
      errors.push(`${relative(repoRoot, path)}: symlinked paths are not scanned for gtts permissions`);
      continue;
    }
    if (st.isDirectory()) {
      // Do not silently skip build/node_modules/other directories: a script
      // referenced from mod.toml could live in any directory of the mod.
      walkTs(path, out, errors, root);
    } else if (name.endsWith('.ts')) {
      out.push(path);
    }
  }
  return out;
}

export function checkDataPath(manifest, repo = repoRoot) {
  const errors = [];
  const dataMod = findModule(manifest, 'gtts:data');
  if (!dataMod) return ['gtts:data module is missing from the manifest'];
  if (dataMod.path !== 'build') errors.push('gtts:data module path must be "build"');
  for (const fn of dataMod.functions) {
    if (fn.path !== 'build') errors.push(`gtts:data.${fn.name}: path must be "build", got "${fn.path}"`);
  }
  for (const mod of manifest.modules) {
    for (const fn of mod.functions) {
      if (mod.path === 'build' && fn.path !== 'build') {
        errors.push(`${mod.id}.${fn.name}: build-path module cannot expose a live function`);
      }
      if (mod.path === 'live' && fn.path === 'build') {
        // Static declarations through gtts:data use the data module; live modules stay live.
        errors.push(`${mod.id}.${fn.name}: live module cannot expose a build-only function (use gtts:data)`);
      }
    }
  }
  // No live-table mutation native may exist in the build implementation/double,
  // and the runtime native table must not register gtts:data.
  const files = ['runtime/mod/api/gtts_data.cpp', 'runtime/mod/api/gtts_data_build_double.cpp'];
  for (const rel of files) {
    const path = resolve(repo, rel);
    if (!existsSync(path)) { errors.push(`missing ${rel}`); continue; }
    const src = readFileSync(path, 'utf8');
    if (/\bNativeBinding\b|\bnative_bindings\b|\bregister_gtts_natives\b/.test(src)) {
      errors.push(`${rel}: build-time data code must not define a runtime native binding`);
    }
    if (/\b(live_table|write_table|mutate_table|specdb_write_live)\b/.test(src)) {
      errors.push(`${rel}: build-time data code must not contain a live-table mutation path`);
    }
  }
  const gttsCpp = resolve(repo, 'runtime/mod/api/gtts.cpp');
  if (existsSync(gttsCpp)) {
    const src = readFileSync(gttsCpp, 'utf8');
    if (/"gtts:data"/.test(src)) errors.push('runtime/mod/api/gtts.cpp must not register gtts:data natives');
  }
  return errors;
}

export function checkModPermissions(manifest, modDir, { root = examplesRoot } = {}) {
  const errors = [];
  const modPath = resolve(modDir);
  const tomlPath = resolve(modPath, 'mod.toml');
  if (!existsSync(tomlPath)) {
    return [`${relative(repoRoot, tomlPath)}: missing mod.toml`];
  }
  let modInfo;
  try {
    modInfo = parseModToml(readFileSync(tomlPath, 'utf8'));
  } catch (error) {
    return [`${relative(repoRoot, tomlPath)}: ${error.message}`];
  }
  const declared = new Set(modInfo.permissions);
  const files = walkTs(modPath, [], errors, modPath);
  for (const file of files) {
    const text = readFileSync(file, 'utf8');
    const ast = ts.createSourceFile(file, text, ts.ScriptTarget.ES2020, true, ts.ScriptKind.TS);
    const lineOf = (node) => {
      const pos = ast.getLineAndCharacterOfPosition(node.getStart(ast));
      return `${relative(repoRoot, file)}:${pos.line + 1}`;
    };
    const checkImport = (specNode) => {
      const spec = specNode.text;
      if (!spec.startsWith('gtts:')) return;
      const label = lineOf(specNode);
      const mod = findModule(manifest, spec);
      if (!mod) {
        errors.push(`${label}: unknown GTTS module "${spec}"`);
        return;
      }
      for (const perm of mod.permissions || []) {
        if (!declared.has(perm)) {
          errors.push(`${label}: imports ${spec} without declared permission "${perm}" (mod.toml permissions)`);
        }
      }
      if (mod.unsafe && !modInfo.unsafe) {
        errors.push(`${label}: imports ${spec} but mod.toml does not set unsafe = true`);
      }
    };
    const isTypeOnly = (node) => {
      if (ts.isImportDeclaration(node)) {
        const clause = node.importClause;
        if (!clause) return false;
        if (clause.isTypeOnly) return true;
        if (clause.name) return false;
        const bindings = clause.namedBindings;
        if (bindings && ts.isNamedImports(bindings)) {
          return bindings.elements.length > 0 && bindings.elements.every((e) => e.isTypeOnly);
        }
        return false;
      }
      if (ts.isExportDeclaration(node)) {
        if (node.isTypeOnly) return true;
        if (node.exportClause && ts.isNamedExports(node.exportClause)) {
          return node.exportClause.elements.length > 0 && node.exportClause.elements.every((e) => e.isTypeOnly);
        }
        return false;
      }
      return false;
    };
    const visit = (node) => {
      if ((ts.isImportDeclaration(node) || ts.isExportDeclaration(node)) && node.moduleSpecifier &&
          ts.isStringLiteral(node.moduleSpecifier)) {
        if (!isTypeOnly(node)) checkImport(node.moduleSpecifier);
      }
      if (ts.isIdentifier(node)) {
        const parent = node.parent;
        const isPropName = parent && (
          (parent.kind === ts.SyntaxKind.PropertyAccessExpression && parent.name === node) ||
          (parent.kind === ts.SyntaxKind.PropertyAssignment && parent.name === node) ||
          (parent.kind === ts.SyntaxKind.PropertyDeclaration && parent.name === node) ||
          (parent.kind === ts.SyntaxKind.MethodDeclaration && parent.name === node) ||
          (parent.kind === ts.SyntaxKind.QualifiedName && parent.right === node)
        );
        const inType = parent && (ts.isTypeReferenceNode(parent) || ts.isQualifiedName(parent) || ts.isTypeNode(parent));
        if (!isPropName && !inType && node.text.startsWith('__')) {
          errors.push(`${lineOf(node)}: internal compiler intrinsic '${node.text}' is not available in mod mode`);
        }
      }
      if (ts.isStringLiteral(node) && node.text.startsWith('gtts_unsafe_')) {
        errors.push(`${lineOf(node)}: internal native name '${node.text}' is not available in mod sources`);
      }
      ts.forEachChild(node, visit);
    };
    visit(ast);
  }
  return errors;
}

export function runCheck(argv = process.argv.slice(2), { log = console.log, error = console.error } = {}) {
  let manifestFile = manifestPath;
  let modDir = null;
  let root = examplesRoot;
  let outDir = apiDir;
  let quiet = false;
  let checkData = false;
  for (let i = 0; i < argv.length; i++) {
    const arg = argv[i];
    if (arg === '--manifest') manifestFile = resolve(argv[++i]);
    else if (arg === '--mod') modDir = resolve(argv[++i]);
    else if (arg === '--examples') root = resolve(argv[++i]);
    else if (arg === '--api') outDir = resolve(argv[++i]);
    else if (arg === '--check-data-path') checkData = true;
    else if (arg === '--quiet') quiet = true;
    else if (arg === '-h' || arg === '--help') {
      log('usage: node tools/gtts/lib/check.mjs [--manifest <json>] [--mod <dir>] [--examples <dir>] [--api <dir>]');
      return 0;
    } else {
      error('FAIL: unknown argument ' + arg);
      return 2;
    }
  }
  const errors = [];
  let manifest;
  try {
    manifest = loadManifest(manifestFile);
  } catch (err) {
    if (err instanceof ManifestError) {
      for (const d of err.diagnostics) error('FAIL: ' + d);
      return 1;
    }
    throw err;
  }
  errors.push(...validateManifest(manifest).map((e) => 'manifest: ' + e));

  const examples = checkExamples(manifest, root);
  errors.push(...examples.errors);

  // Generated outputs must match a fresh generation (or an explicit --api dir).
  const outputs = renderAll(manifest, root);
  const drift = [];
  for (const name of generatedFiles) {
    const path = resolve(outDir, name);
    const prev = existsSync(path) ? readFileSync(path, 'utf8') : null;
    if (prev !== outputs[name]) drift.push(name);
  }
  for (const name of drift) errors.push(`generated file drift: api/${name} (run node tools/gtts/lib/gen.mjs)`);

  let strictDiagnostics = [];
  if (root === examplesRoot && outDir === apiDir) {
    strictDiagnostics = checkStrictDeclarations(manifest, root);
    errors.push(...strictDiagnostics);
  }

  // Public declarations must not leak banned names.
  const decl = outputs['gtts.d.ts'];
  if (/\bnamespace\s+gt\b/.test(decl)) errors.push('api/gtts.d.ts must not declare namespace gt');
  if (/\bAdhocGame\b|\bAdhocVal\b|\bany\b/.test(decl)) errors.push('api/gtts.d.ts contains a forbidden public type');

  if (modDir) errors.push(...checkModPermissions(manifest, modDir, { root }));
  if (checkData) errors.push(...checkDataPath(manifest));

  if (errors.length) {
    for (const e of errors) error('FAIL: ' + e);
    if (!quiet) error(`gtts lib check: strictDiagnostics=${strictDiagnostics.length} errors=${errors.length}`);
    return 1;
  }
  const fnCount = manifest.modules.reduce((n, m) => n + m.functions.length, 0);
  if (!quiet) {
    log(`gtts lib check: strictDiagnostics=0 examples=${fnCount} generated=in-sync modules=${manifest.modules.length}` +
      (modDir ? ` mod=${relative(repoRoot, modDir)} permissions=ok` : '') +
      (checkData ? ' dataPath=ok' : ''));
  }
  return 0;
}

function main() {
  process.exitCode = runCheck();
}

if (resolve(process.argv[1] || '') === fileURLToPath(import.meta.url)) main();
