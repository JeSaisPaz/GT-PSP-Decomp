#!/usr/bin/env node
// Generate api/gtts.d.ts, api/gtts-manifest.json, api/gtts-docs.md and
// api/gtts-registry.json and the lists the game is built with (api/gtts-*.inc) from gtts/lib/manifest.json and its examples.
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import {
  ManifestError, apiDir, exampleFile, examplesRoot, generatedFiles, loadManifest, repoRoot,
} from './manifest.mjs';
import {
  renderDeclarations, renderDocs, renderManifestJson, renderMembers, renderProvided, renderRegistryJson, renderVersion,
} from './types.mjs';

export function readExampleSources(manifest, root = examplesRoot) {
  const sources = {};
  for (const mod of manifest.modules) {
    for (const fn of mod.functions) {
      const path = exampleFile(manifest, mod, fn, root);
      if (existsSync(path)) sources[fn.example] = readFileSync(path, 'utf8');
    }
  }
  return sources;
}

export function loadDataCatalog() {
  const read = (rel) => JSON.parse(readFileSync(resolve(repoRoot, rel), 'utf8'));
  return {
    specdb: read('schemas/patches/specdb.json'),
    xml: read('runtime/mod/tables/table_schemas.json'),
  };
}

export function renderAll(manifest, root = examplesRoot, catalog = loadDataCatalog()) {
  const exampleSources = readExampleSources(manifest, root);
  return {
    'gtts.d.ts': renderDeclarations(manifest),
    'gtts-manifest.json': renderManifestJson(manifest),
    'gtts-docs.md': renderDocs(manifest, exampleSources, catalog),
    'gtts-registry.json': renderRegistryJson(manifest),
    'gtts-provided.inc': renderProvided(manifest),
    'gtts-members.inc': renderMembers(manifest),
    'gtts-version.inc': renderVersion(manifest),
  };
}

export function generatedDir(manifest, outDir) {
  return resolve(outDir || apiDir);
}

export function generate(manifest, { outDir, root = examplesRoot, check = false, log = console.log } = {}) {
  const dir = resolve(outDir || apiDir);
  const missing = [];
  for (const mod of manifest.modules) {
    for (const fn of mod.functions) {
      if (!existsSync(exampleFile(manifest, mod, fn, root))) {
        missing.push(`missing example for ${mod.id}.${fn.name}: gtts/lib/examples/${fn.example}.ts`);
      }
    }
  }
  if (missing.length) {
    for (const m of missing) log('FAIL: ' + m);
    return { ok: false, drift: [] };
  }
  const outputs = renderAll(manifest, root, loadDataCatalog());
  const drift = [];
  for (const name of generatedFiles) {
    const path = resolve(dir, name);
    const next = outputs[name];
    const prev = existsSync(path) ? readFileSync(path, 'utf8') : null;
    if (prev !== next) {
      drift.push(name);
      if (!check) {
        mkdirSync(dirname(path), { recursive: true });
        writeFileSync(path, next);
      }
    }
  }
  if (check) {
    if (drift.length) {
      log('FAIL: generated GTTS files out of sync: ' + drift.join(', ') + ' (run node tools/gtts/lib/gen.mjs)');
      return { ok: false, drift };
    }
    log('generated in sync: ' + generatedFiles.join(', '));
    return { ok: true, drift };
  }
  log('generated ' + generatedFiles.join(', ') + ' in ' + dir);
  return { ok: true, drift };
}

function main() {
  const argv = process.argv.slice(2);
  let check = false;
  let outDir = apiDir;
  for (let i = 0; i < argv.length; i++) {
    if (argv[i] === '--check') check = true;
    else if (argv[i] === '--out') outDir = resolve(argv[++i]);
    else if (argv[i] === '-h' || argv[i] === '--help') {
      console.log('usage: node tools/gtts/lib/gen.mjs [--check] [--out <dir>]');
      return;
    } else {
      console.error('unknown argument: ' + argv[i]);
      process.exit(2);
    }
  }
  try {
    const manifest = loadManifest();
    const result = generate(manifest, { outDir, check });
    if (!result.ok) process.exitCode = 1;
  } catch (err) {
    if (err instanceof ManifestError) {
      for (const d of err.diagnostics) console.error('FAIL: ' + d);
    } else {
      console.error('FAIL: ' + (err && err.stack ? err.stack : err));
    }
    process.exitCode = 1;
  }
}

if (resolve(process.argv[1] || '') === fileURLToPath(import.meta.url)) main();
