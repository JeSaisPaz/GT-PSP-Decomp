#!/usr/bin/env node
// gtts: unified GTTS CLI.
//   gtts build       compile the GTTS TypeScript subset to Adhoc v12 (.adc)
//   gtts decompile   decompile an Adhoc v12 (.adc) module to annotated TypeScript
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { parseModule } from '../adhoc/lib/adc.mjs';
import { embedAnnotation } from '../adhoc/lib/annotations.mjs';
import { decompileIR } from './decompiler/decompile.mjs';
import { runBuild } from './compiler/build.mjs';

const HELP = `usage: node tools/gtts/gtts.mjs <subcommand> [args]

subcommands:
  build       Compile a GTTS TypeScript subset source to Adhoc v12 (.adc)
  decompile   Decompile an Adhoc v12 (.adc) module to annotated TypeScript (.ts)

run 'gtts <subcommand> --help' for subcommand flags.
`;

function runDecompile(argv) {
  const out = { input: null, output: null };
  for (let i = 0; i < argv.length; i++) {
    const arg = argv[i];
    if (arg === '-o' || arg === '--out') out.output = argv[++i];
    else if (arg === '-h' || arg === '--help') out.help = true;
    else if (!out.input) out.input = arg;
    else throw new Error('unexpected argument: ' + arg);
  }
  if (out.help || !out.input || !out.output) {
    console.error('usage: node tools/gtts/gtts.mjs decompile <in.adc> -o <out.ts>');
    process.exit(2);
  }
  const data = new Uint8Array(readFileSync(resolve(out.input)));
  const ir = parseModule(data);
  const body = decompileIR(ir);
  const output = embedAnnotation(body, ir);
  const outPath = resolve(out.output);
  mkdirSync(dirname(outPath), { recursive: true });
  writeFileSync(outPath, output);
}

const [sub, ...rest] = process.argv.slice(2);
if (sub === 'build') {
  runBuild(rest);
} else if (sub === 'decompile') {
  runDecompile(rest);
} else if (sub === '-h' || sub === '--help' || sub === 'help') {
  process.stdout.write(HELP);
  process.exit(0);
} else if (sub === undefined) {
  process.stderr.write(HELP);
  process.exit(2);
} else {
  process.stderr.write('unknown subcommand: ' + sub + '\n\n' + HELP);
  process.exit(2);
}
