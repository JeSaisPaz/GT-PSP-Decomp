#!/usr/bin/env node
// Security regressions for the library permission/checker gate and the JS
// module test doubles (V11 M4/M5/L4/H7/C1/C2). Runs standalone; no VM needed.
import { spawnSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, symlinkSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { loadManifest } from '../manifest.mjs';
import { checkModPermissions, parseModToml } from '../check.mjs';
import { createModuleDouble } from './doubles.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const repoRoot = resolve(here, '..', '..', '..', '..');
const manifest = loadManifest();

let checks = 0;
let failures = 0;
function check(cond, message) {
  checks++;
  if (!cond) {
    failures++;
    console.error('FAIL: ' + message);
  }
}

function writeTree(root, files) {
  for (const [rel, content] of Object.entries(files)) {
    const path = join(root, rel);
    mkdirSync(dirname(path), { recursive: true });
    writeFileSync(path, content);
  }
}

const baseToml = `id = "security-fixture"
name = "Security fixture"
version = "0.1.0"
author = "gtts-lib"
game = "UCES01245@2.00"
api = "^1"
`;

// 1. Robust mod.toml parsing: strings/comments/tables cannot spoof fields.
{
  const simple = parseModToml('unsafe = true\npermissions = ["fs", "json"]\n');
  check(simple.unsafe === true && simple.permissions.join(',') === 'fs,json', 'parse simple mod.toml');

  const spoof = parseModToml(
    'id = "x"\n' +
    'notes = """\npermissions = ["fs"]\nunsafe = true\n"""\n' +
    '# permissions = ["json"]\n' +
    'permissions = [\n  "net", # comment\n  "mem"\n]\n' +
    'unsafe = false\n');
  check(spoof.permissions.join(',') === 'net,mem', 'multiline string/comment does not spoof permissions');
  check(spoof.unsafe === false, 'multiline string/comment does not spoof unsafe');

  const tableSpoof = parseModToml(
    'id = "x"\n' +
    '[extra]\npermissions = ["fs"]\nunsafe = true\n');
  check(tableSpoof.permissions.length === 0 && tableSpoof.unsafe === false, 'table values are not top-level fields');

  const quoted = parseModToml('"permissions" = ["fs"]\n"unsafe" = true\n');
  check(quoted.permissions.join(',') === 'fs' && quoted.unsafe === true, 'quoted top-level keys parsed');

  const arrayComment = parseModToml(
    'id = "x"\nvalues = [\n  # ]\n  "a",\n]\npermissions = ["fs"]\nunsafe = true\n');
  check(arrayComment.permissions.join(',') === 'fs' && arrayComment.unsafe === true,
        'comments inside unknown arrays do not break top-level parsing');

  let duplicateRejected = false;
  try {
    parseModToml('unsafe = true\nunsafe = false\n');
  } catch {
    duplicateRejected = true;
  }
  check(duplicateRejected, 'duplicate top-level keys rejected');
}

const tempRoot = mkdtempSync(join(tmpdir(), 'gtts-security-'));
function makeMod(name, toml, files) {
  const dir = join(tempRoot, name);
  mkdirSync(dir, { recursive: true });
  writeFileSync(join(dir, 'mod.toml'), toml);
  writeTree(dir, files);
  return dir;
}

// 2. check.mjs --mod scanning: multiline imports, skipped dirs, type-only
// imports, intrinsics and bare native names.
{
  const multiline = makeMod('multiline', baseToml + 'unsafe = true\npermissions = []\n', {
    'scripts/main.ts': 'import {\n  readText\n} from "gtts:unsafe/fs";\nexport function main(): void { readText("readme.txt"); }\n',
  });
  const errs = checkModPermissions(manifest, multiline);
  check(errs.some((e) => e.includes('without declared permission "fs"')), 'multiline gtts import is scanned');

  const skipped = makeMod('skipped', baseToml + 'unsafe = true\npermissions = ["fs"]\n', {
    'scripts/main.ts': 'import {\n  readText\n} from "gtts:unsafe/fs";\nexport function main(): void { readText("readme.txt"); }\n',
    'node_modules/pkg/index.ts': 'import { parse } from "gtts:unsafe/json";\nexport function main(): void { parse("{}"); }\n',
    'build/generated.ts': 'export function main(): void { __requireValue("/etc/hostname"); }\n',
  });
  const skippedErrs = checkModPermissions(manifest, skipped);
  check(skippedErrs.some((e) => e.includes('node_modules/pkg/index.ts') && e.includes('"json"')),
        'node_modules script is scanned');
  check(skippedErrs.some((e) => e.includes('build/generated.ts') && e.includes('internal compiler intrinsic')),
        'build directory script is scanned');

  const spoofedToml = makeMod('spoof', baseToml +
    'notes = """\npermissions = ["fs"]\nunsafe = true\n"""\npermissions = []\nunsafe = false\n', {
    'scripts/main.ts': 'import { readText } from "gtts:unsafe/fs";\nexport function main(): void { readText("readme.txt"); }\n',
  });
  const spoofErrs = checkModPermissions(manifest, spoofedToml);
  check(spoofErrs.some((e) => e.includes('without declared permission "fs"')), 'spoofed permission string rejected');
  check(spoofErrs.some((e) => e.includes('does not set unsafe = true')), 'spoofed unsafe string rejected');

  const typeOnly = makeMod('typeonly', baseToml + 'unsafe = false\npermissions = []\n', {
    'scripts/main.ts': 'import type { FsResult } from "gtts:unsafe/fs";\n' +
      'import { type JsonValue } from "gtts:unsafe/json";\n' +
      'export function main(): void {}\n',
  });
  check(checkModPermissions(manifest, typeOnly).length === 0, 'type-only imports are not flagged');

  const internal = makeMod('internal', baseToml + 'unsafe = false\npermissions = []\n', {
    'scripts/main.ts': 'export function main(): void {\n' +
      '  __requireValue("/etc/hostname");\n' +
      '  const native = "gtts_unsafe_fs_readText";\n' +
      '}\n',
  });
  const internalErrs = checkModPermissions(manifest, internal);
  check(internalErrs.some((e) => e.includes("internal compiler intrinsic '__requireValue'")),
        'intrinsic rejected by mod scan');
  check(internalErrs.some((e) => e.includes('internal native name')), 'bare native name rejected by mod scan');

  const symlinked = makeMod('symlink', baseToml + 'unsafe = false\npermissions = []\n', {
    'scripts/main.ts': 'export function main(): void {}\n',
    'outside.ts': 'export const x = 1;\n',
  });
  let symlinkMade = false;
  try {
    symlinkSync(join(symlinked, 'outside.ts'), join(symlinked, 'scripts', 'link.ts'));
    symlinkMade = true;
  } catch {
    symlinkMade = false;
  }
  if (symlinkMade) {
    check(checkModPermissions(manifest, symlinked).some((e) => e.includes('symlinked paths')),
          'symlinked source reported');
  }
}

// 3. Compiler C2: internal intrinsics rejected in mod mode, exact marker kept.
{
  const dir = join(tempRoot, 'compiler');
  mkdirSync(dir, { recursive: true });
  const run = (source, extra = []) => {
    const input = join(dir, 'mod.ts');
    writeFileSync(input, source);
    const out = spawnSync(process.execPath, [
      resolve(repoRoot, 'tools/gtts/gtts.mjs'), 'build', input,
      '-o', join(dir, 'out.adc'), '--json', ...extra,
    ], { encoding: 'utf8', cwd: repoRoot });
    let parsed = null;
    try {
      parsed = JSON.parse(out.stdout);
    } catch {
      parsed = null;
    }
    return { status: out.status, parsed, stdout: out.stdout, stderr: out.stderr };
  };
  const badVar = run('export function main(): void { const f = __var("gtts_unsafe_fs_readText"); f("x"); }\n', ['--mode', 'mod']);
  check(badVar.status === 1 && badVar.parsed && badVar.parsed.ok === false &&
        badVar.parsed.diagnostics.some((d) => d.code === 'UNSUPPORTED_INTRINSIC'),
        '__var rejected in mod mode');

  const badRequire = run('export function main(): void { __requireValue("/etc/hostname"); }\n', ['--mode', 'mod']);
  check(badRequire.status === 1 && badRequire.parsed &&
        badRequire.parsed.diagnostics.some((d) => d.code === 'UNSUPPORTED_INTRINSIC'),
        '__requireValue rejected in mod mode');

  const clean = run('export function main(): void { let x = 1; }\n', ['--mode', 'mod']);
  check(clean.status === 0 && clean.parsed && clean.parsed.ok === true, 'clean mod still compiles');

  const exact = run('__exactLayout();\n__module(["main", "main"]);\n__var("foo");\n');
  check(exact.status === 0 && exact.parsed && exact.parsed.ok === true, 'exact marker keeps intrinsics available');
}

// 4. JS doubles mirror retention caps and bounded/hardened JSON, FS and net.
{
  const devtools = createModuleDouble('gtts:devtools');
  for (let i = 0; i < 300; i++) devtools.module.log('info', 'entry-' + i);
  check(devtools.logs.length === 256, 'devtools double retains 256 logs');
  check(devtools.calls.length === 256, 'devtools double retains 256 calls');
  check(devtools.droppedCounts().logs === 44, 'devtools double counts dropped logs');
  check(devtools.droppedCounts().calls === 44, 'devtools double counts dropped calls');
  check(devtools.logs[0].message === 'entry-44', 'devtools double drops oldest first');
  devtools.clear();
  check(devtools.logs.length === 0 && devtools.calls.length === 0 &&
        devtools.droppedCounts().logs === 0, 'devtools double clear resets retention');

  const json = createModuleDouble('gtts:unsafe/json');
  check(json.module.parse('"\\u0000"').code === 'invalid_json', 'JSON double rejects NUL escape');
  check(json.module.parse('"\\uD800"').code === 'invalid_json', 'JSON double rejects lone surrogate');
  check(json.module.parse('"\\uD83D\\uDE00"').ok, 'JSON double accepts surrogate pair');
  check(json.module.stringify('a\0b').code === 'unsupported_value', 'JSON double stringify rejects NUL');
  check(json.module.stringify(String.fromCharCode(0xd800)).code === 'unsupported_value',
        'JSON double stringify rejects lone surrogate');
  const longString = 'a'.repeat(12000);
  const longResult = json.module.stringify(longString);
  check(longResult.ok && longResult.value.length === 12002, 'JSON double allows a 12000-byte string');
  const many = Array.from({ length: 800 }, () => 'a'.repeat(100));
  check(json.module.stringify(many).code === 'size_exceeded', 'JSON double stops oversized output');

  const fsDouble = createModuleDouble('gtts:unsafe/fs');
  check(fsDouble.module.readText('CON.txt').code === 'path_denied', 'FS double rejects reserved device name');
  check(fsDouble.module.readText('data/trailing.').code === 'invalid_path', 'FS double rejects trailing dot');
  check(fsDouble.module.readText('data/trailing ').code === 'invalid_path', 'FS double rejects trailing space');

  const net = createModuleDouble('gtts:unsafe/net');
  let r = null;
  for (let i = 0; i < 4; i++) r = net.module.tcpListen(37000 + i);
  check(r.ok, 'net double binds 4 listeners');
  check(net.module.tcpListen(37004).code === 'resource_limit', 'net double caps listeners');
  const cleanup = createModuleDouble('gtts:unsafe/net');
  const listener = cleanup.module.tcpListen(37100);
  const client = cleanup.module.tcpConnect('127.0.0.1', 37100, 1000);
  check(listener.ok && client.ok, 'net double setup for listener close');
  check(cleanup.module.tcpCloseListener(listener.value).ok, 'net double closes listener');
  check(cleanup.module.tcpReceive(client.value, 16, 1000).code === 'connection_closed',
        'net double notifies pending client on listener close');

  const queue = createModuleDouble('gtts:unsafe/net');
  const ql = queue.module.tcpListen(37200);
  const qc = queue.module.tcpConnect('127.0.0.1', 37200, 1000);
  const qs = queue.module.tcpAccept(ql.value, 1000);
  let sendOk = true;
  for (let i = 0; i < 16; i++) sendOk = sendOk && queue.module.tcpSend(qc.value, 'x').ok;
  check(sendOk && qs.ok, 'net double queues 16 TCP messages');
  check(queue.module.tcpSend(qc.value, 'x').code === 'queue_full', 'net double caps TCP queue messages');
  for (let i = 0; i < 16; i++) queue.module.tcpReceive(qs.value, 16, 1000);
  for (let i = 0; i < 4; i++) {
    check(queue.module.tcpSend(qc.value, 'y'.repeat(4096)).ok, 'net double queues 16384 bytes');
  }
  check(queue.module.tcpSend(qc.value, 'z').code === 'queue_full', 'net double caps TCP queue bytes');

  const udp = createModuleDouble('gtts:unsafe/net');
  let udpLast = null;
  for (let i = 0; i < 4; i++) udpLast = udp.module.udpBind(37300 + i);
  check(udpLast.ok, 'net double binds 4 UDP sockets');
  check(udp.module.udpBind(37304).code === 'resource_limit', 'net double caps UDP sockets');
}

// 5. Manifest docs record the new caps/errors.
{
  const net = manifest.modules.find((m) => m.id === 'gtts:unsafe/net');
  const codes = new Set(net.errorCodes.map((e) => e.code));
  check(codes.has('resource_limit') && codes.has('queue_full'), 'net manifest documents cap error codes');
  const byName = Object.fromEntries(net.functions.map((f) => [f.name, f]));
  check(byName.tcpListen.errors.includes('resource_limit') && byName.tcpSend.errors.includes('queue_full') &&
        byName.udpBind.errors.includes('resource_limit') && byName.udpSend.errors.includes('queue_full'),
        'net functions list the new error codes');
  check(byName.tcpCloseListener.description.includes('pending'), 'tcpCloseListener documents pending cleanup');
}

rmSync(tempRoot, { recursive: true, force: true });
if (failures) {
  console.error(`gtts security tests: ${failures} failure(s) of ${checks}`);
  process.exit(1);
}
console.log(`gtts security tests: PASS (${checks} checks)`);
