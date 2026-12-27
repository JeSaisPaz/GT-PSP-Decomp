// GTTS standard library manifest: load and validate the single source of truth.
import { readFileSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..');
export const manifestPath = resolve(repoRoot, 'gtts', 'lib', 'manifest.json');
export const examplesRoot = resolve(repoRoot, 'gtts', 'lib', 'examples');
export const apiDir = resolve(repoRoot, 'api');
export const generatedFiles = ['gtts.d.ts', 'gtts-manifest.json', 'gtts-docs.md', 'gtts-registry.json',
  'gtts-provided.inc', 'gtts-members.inc', 'gtts-version.inc'];

const IDENT = /^[A-Za-z_$][A-Za-z0-9_$]*$/;
const MODULE_ID = /^gtts:[a-z][a-z0-9-]*(?:\/[a-z][a-z0-9-]*)?$/;
const ERROR_CODE = /^[a-z][a-z0-9_]*$/;
const PERMISSIONS = new Set(['fs', 'json', 'net', 'mem']);

const FORBIDDEN_TYPE_TEXT = [
  [/\bany\b/, 'any is not allowed in public signatures'],
  [/\bunknown\b/, 'unknown is not allowed in public signatures'],
  [/\bAdhocVal\b/, 'AdhocVal is not allowed in public signatures'],
  [/\bAdhocGame\b/, 'game script classes are not allowed in public signatures'],
  [/\b(?:HObject|HValue|HModule|HThread|HClass|HInst|Ctx|GuestPtr)\b/, 'raw handles and guest pointers are not allowed in public signatures'],
];

export class ManifestError extends Error {
  constructor(diagnostics) {
    super(diagnostics[0] || 'invalid manifest');
    this.diagnostics = diagnostics;
  }
}

function forbiddenType(text) {
  const out = [];
  for (const [re, why] of FORBIDDEN_TYPE_TEXT) {
    if (re.test(text)) out.push(why);
  }
  return out;
}

function nonEmpty(value) {
  return typeof value === 'string' && value.trim().length > 0;
}

export function resultNames(mod) {
  const key = String(mod.key || '').split(/[^A-Za-z0-9]+/).filter(Boolean)
    .map((s) => s[0].toUpperCase() + s.slice(1)).join('');
  if (!key) return null;
  return {
    ok: `${key}Ok`,
    error: `${key}Error`,
    result: `${key}Result`,
    code: `${key}ErrorCode`,
  };
}

export function validateManifest(manifest) {
  const errors = [];
  const fail = (msg) => errors.push(msg);
  if (!manifest || typeof manifest !== 'object') {
    fail('manifest must be a JSON object');
    return errors;
  }
  if (manifest.schema !== 'gtts.manifest.v1') fail('schema must be "gtts.manifest.v1"');
  if (manifest.name !== 'gtts') fail('name must be "gtts"');
  if (!/^\d+\.\d+\.\d+$/.test(String(manifest.apiVersion || ''))) fail('apiVersion must be semver');
  if (manifest.apiRange !== '^' + String(manifest.apiVersion || '').split('.')[0]) fail('apiRange must match apiVersion major (^N)');
  if (!nonEmpty(manifest.nativeTable)) fail('nativeTable is required');
  if (!Array.isArray(manifest.modules) || manifest.modules.length === 0) {
    fail('modules must be a non-empty array');
    return errors;
  }
  const moduleIds = new Set();
  const moduleKeys = new Set();
  const examplePaths = new Set();
  for (const mod of manifest.modules) {
    const label = mod && mod.id ? mod.id : '<module>';
    if (!mod || typeof mod !== 'object') { fail('module entries must be objects'); continue; }
    if (!MODULE_ID.test(mod.id || '')) fail(`${label}: id must match gtts:<name>[/<name>]`);
    if (moduleIds.has(mod.id)) fail(`${label}: duplicate module id`);
    moduleIds.add(mod.id);
    if (!IDENT.test(mod.key || '')) fail(`${label}: key must be an identifier`);
    if (moduleKeys.has(mod.key)) fail(`${label}: duplicate module key`);
    moduleKeys.add(mod.key);
    const names = resultNames(mod);
    if (!names) fail(`${label}: key must yield result type names`);
    if (!nonEmpty(mod.title)) fail(`${label}: title is required`);
    if (!nonEmpty(mod.description)) fail(`${label}: description is required`);
    if (mod.path !== 'live' && mod.path !== 'build') fail(`${label}: path must be "live" or "build"`);
    if (!Array.isArray(mod.permissions)) fail(`${label}: permissions must be an array`);
    for (const p of mod.permissions || []) {
      if (!PERMISSIONS.has(p)) fail(`${label}: unknown permission "${p}"`);
    }
    if (typeof mod.unsafe !== 'boolean') fail(`${label}: unsafe must be boolean`);
    const isUnsafe = typeof mod.id === 'string' && mod.id.startsWith('gtts:unsafe/');
    if (isUnsafe) {
      if (mod.unsafe !== true) fail(`${label}: unsafe modules must set unsafe: true`);
      if (!Array.isArray(mod.permissions) || mod.permissions.length === 0) fail(`${label}: unsafe modules must declare permissions`);
    } else {
      if (mod.unsafe !== false) fail(`${label}: high-level modules must set unsafe: false`);
      if (Array.isArray(mod.permissions) && mod.permissions.length > 0) fail(`${label}: high-level modules must not declare permissions`);
    }
    if (!IDENT.test(mod.nativePrefix || '')) fail(`${label}: nativePrefix must be an identifier`);
    const exampleDir = mod.exampleDir || mod.key;
    if (!nonEmpty(exampleDir)) fail(`${label}: exampleDir must be non-empty`);

    const errorCodes = new Map();
    if (!Array.isArray(mod.errorCodes)) fail(`${label}: errorCodes must be an array`);
    for (const ec of mod.errorCodes || []) {
      if (!ec || !ERROR_CODE.test(ec.code || '')) fail(`${label}: error code must be snake_case`);
      if (ec && errorCodes.has(ec.code)) fail(`${label}: duplicate error code ${ec.code}`);
      if (!nonEmpty(ec && ec.when)) fail(`${label}: error code ${ec && ec.code} needs a when description`);
      if (ec) errorCodes.set(ec.code, ec);
    }

    const typeNames = new Set();
    if (!Array.isArray(mod.types)) fail(`${label}: types must be an array`);
    for (const t of mod.types || []) {
      if (!t || !IDENT.test(t.name || '')) { fail(`${label}: type name must be an identifier`); continue; }
      if (typeNames.has(t.name)) fail(`${label}: duplicate type ${t.name}`);
      typeNames.add(t.name);
      if (names && t.name.startsWith(names.result) && t.name !== names.result && t.name !== names.ok && t.name !== names.error) {
        fail(`${label}: type ${t.name} collides with generated result type names`);
      }
      if (!nonEmpty(t.doc)) fail(`${label}.${t.name}: doc is required`);
      if (t.kind === 'interface') {
        if (!Array.isArray(t.fields) || t.fields.length === 0) fail(`${label}.${t.name}: interface needs fields`);
        for (const f of t.fields || []) {
          if (!IDENT.test(f.name || '')) fail(`${label}.${t.name}: field name must be an identifier`);
          if (!nonEmpty(f.type)) fail(`${label}.${t.name}.${f.name}: type is required`);
          if (!nonEmpty(f.doc)) fail(`${label}.${t.name}.${f.name}: doc is required`);
          for (const why of forbiddenType(String(f.type || ''))) fail(`${label}.${t.name}.${f.name}: ${why}`);
        }
      } else if (t.kind === 'union' || t.kind === 'stringUnion') {
        if (!Array.isArray(t.members) || t.members.length === 0) fail(`${label}.${t.name}: union needs members`);
        for (const m of t.members || []) {
          if (typeof m !== 'string' || !m.trim()) fail(`${label}.${t.name}: union member must be non-empty`);
        }
      } else if (t.kind === 'alias') {
        if (!nonEmpty(t.type)) fail(`${label}.${t.name}: alias needs type`);
        for (const why of forbiddenType(String(t.type || ''))) fail(`${label}.${t.name}: ${why}`);
      } else {
        fail(`${label}.${t.name}: kind must be interface, alias, union or stringUnion`);
      }
    }

    const functionNames = new Set();
    if (!Array.isArray(mod.functions) || mod.functions.length === 0) fail(`${label}: functions must be a non-empty array`);
    for (const fn of mod.functions || []) {
      const fl = `${label}.${fn && fn.name ? fn.name : '<fn>'}`;
      if (!fn || !IDENT.test(fn.name || '')) { fail(`${fl}: name must be an identifier`); continue; }
      if (functionNames.has(fn.name)) fail(`${fl}: duplicate function`);
      functionNames.add(fn.name);
      if (!nonEmpty(fn.summary)) fail(`${fl}: summary is required`);
      if (!nonEmpty(fn.description)) fail(`${fl}: description is required`);
      if (fn.path !== 'live' && fn.path !== 'build') fail(`${fl}: path must be "live" or "build"`);
      if (!Array.isArray(fn.params)) fail(`${fl}: params must be an array`);
      const paramNames = new Set();
      for (const p of fn.params || []) {
        if (!IDENT.test(p.name || '')) fail(`${fl}: parameter name must be an identifier`);
        if (paramNames.has(p.name)) fail(`${fl}: duplicate parameter ${p.name}`);
        paramNames.add(p.name);
        if (!nonEmpty(p.type)) fail(`${fl}: parameter ${p.name} needs a type`);
        if (!nonEmpty(p.doc)) fail(`${fl}: parameter ${p.name} needs doc`);
        for (const why of forbiddenType(String(p.type || ''))) fail(`${fl}.${p.name}: ${why}`);
      }
      if (!fn.returns || !nonEmpty(fn.returns.type)) fail(`${fl}: returns.type is required`);
      if (!fn.returns || !nonEmpty(fn.returns.doc)) fail(`${fl}: returns.doc is required`);
      for (const why of forbiddenType(String(fn.returns && fn.returns.type || ''))) fail(`${fl}: return type: ${why}`);
      if (!Array.isArray(fn.errors)) fail(`${fl}: errors must be an array`);
      for (const code of fn.errors || []) {
        if (!errorCodes.has(code)) fail(`${fl}: error code "${code}" is not in module errorCodes`);
      }
      if (fn.native !== `${mod.nativePrefix}_${fn.name}`) fail(`${fl}: native must be ${mod.nativePrefix}_${fn.name}`);
      const expectedExample = `${exampleDir}/${fn.name}`;
      if (fn.example !== expectedExample) fail(`${fl}: example must be "${expectedExample}"`);
      if (examplePaths.has(fn.example)) fail(`${fl}: duplicate example "${fn.example}"`);
      examplePaths.add(fn.example);
    }

    if (mod.events !== undefined) {
      if (!Array.isArray(mod.events)) fail(`${label}: events must be an array`);
      const seen = new Set();
      for (const ev of mod.events || []) {
        if (!ERROR_CODE.test(String(ev || ''))) fail(`${label}: event name must be snake_case`);
        if (seen.has(ev)) fail(`${label}: duplicate event ${ev}`);
        seen.add(ev);
      }
    }
  }
  return errors;
}

export function loadManifest(path = manifestPath) {
  let raw;
  try {
    raw = JSON.parse(readFileSync(path, 'utf8'));
  } catch (err) {
    throw new ManifestError([`cannot read manifest ${path}: ${err.message}`]);
  }
  const errors = validateManifest(raw);
  if (errors.length) throw new ManifestError(errors);
  return raw;
}

export function moduleKeyFromId(id) {
  const rest = id.replace(/^gtts:/, '');
  return rest.replace(/[^A-Za-z0-9]+/g, '-').replace(/^-|-$/g, '');
}

export function findModule(manifest, id) {
  return manifest.modules.find((m) => m.id === id) || null;
}

export function exampleFile(manifest, mod, fn, root = examplesRoot) {
  return resolve(root, fn.example + '.ts');
}
