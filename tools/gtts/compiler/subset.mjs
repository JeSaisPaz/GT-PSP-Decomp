// TypeScript subset checker and front-end program setup for gtts build.
import { createRequire } from 'node:module';
import { dirname, join, relative, resolve, sep } from 'node:path';
import { readFileSync } from 'node:fs';

const require = createRequire(new URL('../../adhoc/package.json', import.meta.url));
export const ts = require('typescript');

export class CompileError extends Error {
  constructor(diagnostics) {
    super(diagnostics[0] ? diagnostics[0].message : 'compile failed');
    this.diagnostics = diagnostics;
  }
}

export function makeDiagnostic(file, line, col, code, message) {
  return { file, line, col, code, message };
}

export function diagAtNode(sourceFile, fileLabel, node, code, message) {
  const pos = sourceFile.getLineAndCharacterOfPosition(node.getStart(sourceFile));
  return makeDiagnostic(fileLabel, pos.line + 1, pos.character + 1, code, message);
}

// The file that `name`, imported in the file `from`, means.
export const importedPath = (from, name) => resolve(dirname(resolve(from)), name.replace(/(\.[tj]s)?$/, '.ts'));

// `root` is the folder a mod's script may import files from; those it does are `own`.
export function createFrontEnd(inputPath, sourceText, libPaths, fileLabel = inputPath, { noLib = false, root = null } = {}) {
  const absInput = resolve(inputPath);
  const absLibs = (Array.isArray(libPaths) ? libPaths : [libPaths]).filter(Boolean).map((p) => resolve(p));
  const options = {
    noEmit: true,
    noLib,
    strict: true,
    skipLibCheck: true,
    target: ts.ScriptTarget.ES2020,
    module: ts.ModuleKind.ESNext,
    allowImportingTsExtensions: true,
    moduleResolution: ts.ModuleResolutionKind.Node10,
  };
  const host = ts.createCompilerHost(options);
  const files = new Map([[absInput, sourceText]]);
  for (const absLib of absLibs) files.set(absLib, readFileSync(absLib, 'utf8'));
  const origGetSourceFile = host.getSourceFile.bind(host);
  const origFileExists = host.fileExists.bind(host);
  const origReadFile = host.readFile.bind(host);
  host.getSourceFile = (fileName, languageVersion, onError, shouldCreate) => {
    const key = resolve(fileName);
    if (files.has(key)) {
      return ts.createSourceFile(fileName, files.get(key), languageVersion, true, ts.ScriptKind.TS);
    }
    return origGetSourceFile(fileName, languageVersion, onError, shouldCreate);
  };
  host.fileExists = (fileName) => files.has(resolve(fileName)) || origFileExists(fileName);
  host.readFile = (fileName) => {
    const key = resolve(fileName);
    return files.has(key) ? files.get(key) : origReadFile(fileName);
  };
  const own = new Map();
  if (noLib) {
    // Nothing but the declarations, the script and the files it imports is read.
    host.fileExists = (fileName) => files.has(resolve(fileName));
    host.readFile = (fileName) => files.get(resolve(fileName));
    host.resolveModuleNames = (names, containing) => names.map((name) => {
      const path = importedPath(containing, name);
      if (!name.startsWith('.') || !root || !path.startsWith(resolve(root) + sep)) return undefined;
      if (!files.has(path)) {
        try {
          files.set(path, readFileSync(path, 'utf8'));
        } catch {
          return undefined;
        }
        own.set(path, join(dirname(fileLabel), relative(dirname(absInput), path)));
      }
      return { resolvedFileName: path.replaceAll('\\', '/'), extension: ts.Extension.Ts };
    });
  }
  const program = ts.createProgram([...absLibs, absInput], options, host);
  const sourceFile = program.getSourceFile(absInput);
  if (!sourceFile) {
    throw new CompileError([makeDiagnostic(fileLabel, 1, 1, 'READ_ERROR', 'could not parse input')]);
  }
  return { program, sourceFile, options, fileLabel, absInput, absLib: absLibs[0], absLibs,
    own: [...own].map(([path, label]) => ({ program, sourceFile: program.getSourceFile(path), fileLabel: label, absInput: path })) };
}

// What JavaScript has and a mod has not, with what to write instead.
const INSTEAD = {
  async: 'async and await do not exist in the game: a mod runs when the game calls it; to do something later or again and again use after() and every() of gtts:time',
  regexp: 'regular expressions are not available: use includes, indexOf, startsWith, endsWith, split, replace and slice of the text',
  Date: 'Date is not available: gtts:time tells the time in the game and how long something took',
  console: "console is not available: log() of gtts:devtools writes to the game's log",
  JSON: 'JSON is not available: gtts:json reads and writes it',
  errors: 'the game has no exceptions: a gtts function answers { ok: true, value } or { ok: false, code, message }, so test ok',
  generator: 'there are no generators: return a list',
  typeof: 'typeof is not available: what a value is, its declaration says; test for nothing with == null',
  network: 'a mod has no network and no files of the PC',
};

const HOST_APIS = new Set([
  'eval', 'Function', 'console', 'window', 'document', 'process', 'require',
  'module', 'exports', 'global', 'globalThis', 'setTimeout', 'setInterval',
  'clearTimeout', 'clearInterval', 'fetch', 'XMLHttpRequest', 'Date',
  'RegExp', 'JSON', 'Math', 'Promise', 'Symbol', 'Proxy', 'Reflect',
  'WeakMap', 'WeakSet', 'Map', 'Set',
]);

// Of those, what a mod's compiler writes with the game's own means (compiler/std.mjs).
const IN_A_MOD = new Set(['Math', 'Map', 'Set', 'String', 'Number', 'Boolean', 'Array', 'Object', 'parseInt', 'parseFloat',
  'isNaN', 'Infinity', 'NaN']);

const INSTEAD_OF = {
  Date: INSTEAD.Date, RegExp: INSTEAD.regexp, console: INSTEAD.console, JSON: INSTEAD.JSON, Promise: INSTEAD.async,
  setTimeout: INSTEAD.async, setInterval: INSTEAD.async, clearTimeout: INSTEAD.async, clearInterval: INSTEAD.async,
  fetch: INSTEAD.network, XMLHttpRequest: INSTEAD.network, Error: INSTEAD.errors,
};

// What the game's VM has nothing of, named so that the refusal says so.
const JS_GLOBALS = new Set([
  'String', 'Number', 'Boolean', 'Array', 'Object', 'Error', 'parseInt', 'parseFloat', 'isNaN', 'isFinite',
  'Infinity', 'NaN',
]);

const DENIED_STATEMENTS = [
  [ts.SyntaxKind.TryStatement, 'UNSUPPORTED_TRY', `try/catch is not supported: ${INSTEAD.errors}`],
  [ts.SyntaxKind.ThrowStatement, 'UNSUPPORTED_THROW', `throw is not supported: ${INSTEAD.errors}`],
  [ts.SyntaxKind.WithStatement, 'UNSUPPORTED_WITH', 'with is not supported'],
  [ts.SyntaxKind.DebuggerStatement, 'UNSUPPORTED_DEBUGGER', 'debugger is not supported'],
  [ts.SyntaxKind.ModuleDeclaration, 'UNSUPPORTED_NAMESPACE', 'namespaces are not supported'],
  [ts.SyntaxKind.ImportEqualsDeclaration, 'UNSUPPORTED_IMPORT', 'import = is not supported'],
];

const DENIED_EXPRESSIONS = [
  [ts.SyntaxKind.YieldExpression, 'UNSUPPORTED_GENERATOR', `yield is not supported: ${INSTEAD.generator}`],
  [ts.SyntaxKind.AwaitExpression, 'UNSUPPORTED_ASYNC', INSTEAD.async],
  [ts.SyntaxKind.RegularExpressionLiteral, 'UNSUPPORTED_REGEXP', INSTEAD.regexp],
  [ts.SyntaxKind.TaggedTemplateExpression, 'UNSUPPORTED_TAGGED_TEMPLATE', 'tagged templates are not supported'],
  [ts.SyntaxKind.TypeOfExpression, 'UNSUPPORTED_EXPRESSION', INSTEAD.typeof],
  [ts.SyntaxKind.VoidExpression, 'UNSUPPORTED_VOID_EXPR', 'void expressions are not supported'],
];

const MOD_ONLY = [
  [ts.SyntaxKind.EnumDeclaration, 'UNSUPPORTED_ENUM', 'enum is not supported'],
  [ts.SyntaxKind.SwitchStatement, 'UNSUPPORTED_SWITCH', 'switch is not supported'],
  [ts.SyntaxKind.ForInStatement, 'UNSUPPORTED_LOOP', 'for..in and for..of are not supported'],
  [ts.SyntaxKind.ForOfStatement, 'UNSUPPORTED_LOOP', 'for..in and for..of are not supported'],
  [ts.SyntaxKind.SpreadElement, 'UNSUPPORTED_SPREAD', 'spread elements are not supported'],
  [ts.SyntaxKind.SpreadAssignment, 'UNSUPPORTED_SPREAD', 'spread assignments are not supported'],
  [ts.SyntaxKind.TemplateExpression, 'UNSUPPORTED_TEMPLATE', 'template interpolation is not supported'],
  [ts.SyntaxKind.DeleteExpression, 'UNSUPPORTED_EXPRESSION', 'delete is not supported'],
];

function findDenied(table, kind) {
  for (const item of table) {
    if (item[0] === kind) return item;
  }
  return null;
}

export function checkSubset(sourceFile, fileLabel, options = {}) {
  const diagnostics = [];
  const exactMode = options.mode === 'exact';
  const library = options.module?.startsWith('gtts:'); // may name what the game's scripts hold
  const mod = !exactMode && !library;
  const declaredNames = new Set();
  const collectDeclared = (node) => {
    if (node.name && ts.isIdentifier(node.name)) {
      const k = node.kind;
      if (k === ts.SyntaxKind.VariableDeclaration || k === ts.SyntaxKind.Parameter ||
          k === ts.SyntaxKind.FunctionDeclaration || k === ts.SyntaxKind.ClassDeclaration) {
        declaredNames.add(node.name.text);
      }
    }
    ts.forEachChild(node, collectDeclared);
  };
  collectDeclared(sourceFile);
  const add = (node, code, message) => {
    diagnostics.push(diagAtNode(sourceFile, fileLabel, node, code, message));
  };

  const visit = (node) => {
    const kind = node.kind;
    if (node.modifiers) {
      for (const mod of node.modifiers) {
        if (mod.kind === ts.SyntaxKind.AsyncKeyword) {
          add(node, 'UNSUPPORTED_ASYNC', INSTEAD.async);
        }
        if (mod.kind === ts.SyntaxKind.Decorator) {
          add(mod, 'UNSUPPORTED_DECORATOR', 'decorators are not supported');
        }
      }
    }
    if (node.asteriskToken) {
      if (kind === ts.SyntaxKind.FunctionDeclaration || kind === ts.SyntaxKind.FunctionExpression ||
          kind === ts.SyntaxKind.MethodDeclaration) {
        add(node, 'UNSUPPORTED_GENERATOR', `generator functions are not supported: ${INSTEAD.generator}`);
      }
    }
    if (!mod && (kind === ts.SyntaxKind.VariableDeclaration || kind === ts.SyntaxKind.Parameter)) {
      if (node.name && ts.isObjectBindingPattern(node.name) || node.name && ts.isArrayBindingPattern(node.name)) {
        add(node.name, 'UNSUPPORTED_DESTRUCTURING', 'destructuring is not supported');
      }
    }
    // What the compiler writes for a mod, and not for the game's own scripts and library.
    if (!mod) {
      const newer = findDenied(MOD_ONLY, kind);
      if (newer) add(node, newer[1], newer[2]);
    }
    if (kind === ts.SyntaxKind.ClassExpression) {
      add(node, 'UNSUPPORTED_CLASS_EXPR', 'class expressions are not supported');
    }
    if (kind === ts.SyntaxKind.ComputedPropertyName) {
      const parent = node.parent;
      const inObjectLiteral = parent && ts.isPropertyAssignment(parent) && parent.name === node &&
        parent.parent && ts.isObjectLiteralExpression(parent.parent);
      const computedKey = mod && parent && ts.isBindingElement(parent);
      if (!inObjectLiteral && !computedKey) add(node, 'UNSUPPORTED_COMPUTED', 'computed property names are only supported in object literals');
    }
    const stmt = findDenied(DENIED_STATEMENTS, kind);
    if (stmt) add(node, stmt[1], stmt[2]);
    const expr = findDenied(DENIED_EXPRESSIONS, kind);
    if (expr) add(node, expr[1], expr[2]);
    if (kind === ts.SyntaxKind.Identifier) {
      const parent = node.parent;
      const isPropName = parent && (
        (parent.kind === ts.SyntaxKind.PropertyAccessExpression && parent.name === node) ||
        (parent.kind === ts.SyntaxKind.PropertyAssignment && parent.name === node) ||
        (parent.kind === ts.SyntaxKind.PropertyDeclaration && parent.name === node) ||
        (parent.kind === ts.SyntaxKind.MethodDeclaration && parent.name === node)
      );
      const inType = parent && (ts.isTypeReferenceNode(parent) || ts.isQualifiedName(parent) || ts.isTypeNode(parent));
      if (!exactMode && node.text.startsWith('__') && !isPropName && !inType && !((library && node.text === '__eval') || ((library || options.part) && node.text === '__var'))) {
        add(node, 'UNSUPPORTED_INTRINSIC', "internal compiler intrinsic '" + node.text + "' is not available in mod mode");
      } else if (node.text === 'eval' && !isPropName && !inType) {
        add(node, 'UNSUPPORTED_EVAL', 'eval is not allowed');
      } else if ((HOST_APIS.has(node.text) || (!exactMode && JS_GLOBALS.has(node.text))) && !isPropName && !inType &&
                 !declaredNames.has(node.text) && !(mod && IN_A_MOD.has(node.text))) {
        add(node, 'UNSUPPORTED_HOST_API', INSTEAD_OF[node.text] ?? "host JS API '" + node.text + "' is not available");
      }
    }
    ts.forEachChild(node, visit);
  };
  visit(sourceFile);
  return diagnostics;
}

function expressionIsBooleanAtStart(sourceFile, checker, start) {
  const booleanLike = ts.TypeFlags.Boolean | ts.TypeFlags.BooleanLiteral;
  let found = false;
  const visit = (node) => {
    if (found || node.end < start || node.pos > start) return;
    if (node.getStart(sourceFile) === start) {
      const type = checker.getTypeAtLocation(node);
      if ((type.flags & booleanLike) !== 0) {
        found = true;
        return;
      }
    }
    ts.forEachChild(node, visit);
  };
  visit(sourceFile);
  return found;
}

export function typescriptDiagnostics(frontEnd) {
  const result = [];
  const items = [
    ...frontEnd.program.getSyntacticDiagnostics(frontEnd.sourceFile),
    ...frontEnd.program.getSemanticDiagnostics(frontEnd.sourceFile),
  ];
  const checker = frontEnd.program.getTypeChecker();
  for (const d of items) {
    if (!d.file || resolve(d.file.fileName) !== frontEnd.absInput) continue;
    // The Adhoc builtins augment Boolean with a call signature so decompiled
    // code can invoke dynamic AdhocVal values. Under official strict TS that
    // makes any boolean truthiness check look like an uncalled function
    // (TS2774); suppress it only when the checked expression is boolean.
    if (d.code === 2774 && d.start !== undefined &&
        expressionIsBooleanAtStart(frontEnd.sourceFile, checker, d.start)) {
      continue;
    }
    let pos = { line: 0, character: 0 };
    if (d.start !== undefined) {
      pos = frontEnd.sourceFile.getLineAndCharacterOfPosition(d.start);
    }
    result.push(makeDiagnostic(
      frontEnd.fileLabel,
      pos.line + 1,
      pos.character + 1,
      'TS' + d.code,
      ts.flattenDiagnosticMessageText(d.messageText, ' ') +
        (d.code === 2307 && frontEnd.options.noLib ? " A script imports gtts: modules and .ts files of the mod's scripts folder." : ''),
    ));
  }
  return result;
}
