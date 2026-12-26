// Lower a checked TypeScript subset to an Adhoc v12 ModuleIR.
import { ts, CompileError, diagAtNode, makeDiagnostic } from './subset.mjs';
import { OPCODES } from '../../adhoc/lib/opcodes.mjs';

const OP = Object.fromEntries(OPCODES.map((entry) => [entry.name, entry.op]));

class Symbols {
  constructor() {
    this.list = [];
    this.map = new Map();
  }
  add(name) {
    if (!this.map.has(name)) {
      this.map.set(name, this.list.length);
      this.list.push(name);
    }
    return this.map.get(name);
  }
}

function lineOf(sourceFile, node) {
  if (!node) return 0;
  const pos = node.getStart(sourceFile);
  return sourceFile.getLineAndCharacterOfPosition(pos).line + 1;
}

function toU32(value) {
  if (typeof value === 'bigint') return Number(BigInt.asUintN(32, value));
  const n = Number(value);
  if (!Number.isFinite(n)) throw new Error(`non-finite u32: ${value}`);
  if (!Number.isInteger(n)) return Number(BigInt.asUintN(32, BigInt(Math.trunc(n))));
  return Number(BigInt.asUintN(32, BigInt(n)));
}

function toU64(value) {
  if (typeof value === 'bigint') return BigInt.asUintN(64, value);
  const n = Number(value);
  if (!Number.isFinite(n)) throw new Error(`non-finite u64: ${value}`);
  if (!Number.isInteger(n)) return BigInt.asUintN(64, BigInt(Math.trunc(n)));
  return BigInt.asUintN(64, BigInt(n));
}

const f32View = new DataView(new ArrayBuffer(4));
function f32Bits(value) {
  f32View.setFloat32(0, Number(value), true);
  return f32View.getUint32(0, true);
}

const f64View = new DataView(new ArrayBuffer(8));
function f64Bits(value) {
  f64View.setFloat64(0, Number(value), true);
  return f64View.getBigUint64(0, true);
}

function numericKindFromType(typeNode) {
  if (!typeNode) return null;
  if (
    ts.isTypeReferenceNode(typeNode) &&
    ts.isIdentifier(typeNode.typeName)
  ) {
    const name = typeNode.typeName.text;
    if (['int', 'long', 'ulong', 'float', 'double'].includes(name)) return name;
  }
  if (ts.isParenthesizedTypeNode(typeNode)) return numericKindFromType(typeNode.type);
  return null;
}

const U32 = 0xffffffff;
const f32Out = new DataView(new ArrayBuffer(4));
const f64Out = new DataView(new ArrayBuffer(8));

function hasDeclareModifier(node) {
  return Boolean(node.modifiers && node.modifiers.some((m) => m.kind === ts.SyntaxKind.DeclareKeyword));
}

function chainFromName(name) {
  if (name.includes('::')) return [...name.split('::'), name];
  return [name];
}

function isIntrinsicCall(node) {
  if (!node || !ts.isCallExpression(node)) return null;
  if (!ts.isIdentifier(node.expression)) return null;
  const name = node.expression.text;
  return name.startsWith('__') ? name : null;
}

function isExactMarker(stmt) {
  return ts.isExpressionStatement(stmt) && isIntrinsicCall(stmt.expression) === '__exactLayout';
}

const STATEMENT_INTRINSICS = new Set([
  '__exactLayout', '__stmt', '__op', '__leave', '__state', '__module', '__sourceFile',
  '__defineFunction', '__defineMethod', '__defineClass', '__defineAttribute',
  '__import', '__require', '__print', '__setVarPop', '__setAttrPop', '__setElemPop',
  '__compoundVarPop', '__compoundAttrPop', '__incVarPop', '__incAttrPop',
  '__jump', '__jumpIfFalseStmt', '__jumpIfTrueStmt',
  '__rawFunctionDefine', '__rawMethodDefine', '__rawFunctionConst', '__rawMethodConst',
  '__methodConst', '__pushStmt', '__requireValue', '__printValue', '__static',
  '__storeVarPop', '__storeVarExpr', '__storeVarSymsPop', '__storeVarSymsExpr',
  '__storeAttrSymsPop', '__storeAttrSymsExpr',
]);

// The game's VM caches each by-name reference ([x, x]) in a static slot of its frame, so two
// different names must not share one. Returns the number of slots.
function numberStatics(instructions) {
  const slots = new Map();
  for (const { operands } of instructions) {
    if (!(operands?.syms?.length > 1) || operands.idx === undefined) continue;
    const key = operands.syms.join('\0');
    if (!slots.has(key)) slots.set(key, slots.size);
    operands.idx = slots.get(key);
  }
  return slots.size;
}

class Scope {
  constructor(kind, parent = null, moduleScope = null) {
    this.kind = kind;
    this.parent = parent;
    this.moduleScope = moduleScope || (kind === 'module' ? this : parent.moduleScope);
    this.bindings = new Map();
    this.nextLocal = kind === 'module' ? 1 : 0;
    this.capturedOrder = [];
    this.captureMap = new Map();
    this.externalMap = new Map();
    this.externalCount = 0;
    this.params = [];
  }
  bindLocal(name, index = null) {
    const actual = index === null ? this.nextLocal++ : index;
    if (actual >= this.nextLocal) this.nextLocal = actual + 1;
    const binding = { kind: 'local', index: actual, name };
    this.bindings.set(name, binding);
    return binding;
  }
  bindStatic(name, index) {
    const binding = { kind: 'static', index, name };
    this.bindings.set(name, binding);
    return binding;
  }
  // A gtts:* import: referenced by its full path, as the game's scripts call another module.
  bindGtts(name, path) {
    this.bindings.set(name, { kind: 'gtts', path, name });
  }
  bindCaptured(name, fromScope) {
    if (this.captureMap.has(name)) return this.captureMap.get(name);
    const index = (-1 - this.capturedOrder.length) >>> 0;
    const binding = { kind: 'captured', index, name };
    this.captureMap.set(name, binding);
    this.capturedOrder.push(name);
    return binding;
  }
  bindExternal(name) {
    if (this.externalMap.has(name)) return this.externalMap.get(name);
    const index = this.externalCount++;
    const binding = { kind: 'static', index, name };
    this.externalMap.set(name, binding);
    return binding;
  }
  resolve(name, currentScope) {
    let s = currentScope;
    while (s) {
      if (s.bindings.has(name)) {
        const binding = s.bindings.get(name);
        if (s === currentScope || binding.kind === 'gtts') return binding;
        if (s.kind === 'module') {
          const moduleBinding = s.bindings.get(name);
          if (currentScope.kind === 'function') {
            return currentScope.bindExternal(name);
          }
          return moduleBinding;
        }
        if (currentScope.kind === 'function') {
          return currentScope.bindCaptured(name, s);
        }
        return binding;
      }
      s = s.parent;
    }
    return null;
  }
}

class Lowerer {
  constructor(sourceFile, fileLabel, sourceName, options = {}) {
    this.sourceFile = sourceFile;
    this.fileLabel = fileLabel;
    this.sourceName = sourceName;
    this.moduleName = options.module ?? sourceName.split('/').pop().replace(/\.[^.]+$/, '');
    this.moduleScope = new Scope('module');
    this.rootStaticNext = 0;
    this.hadClass = false;
    const marker = this.sourceFile.statements.some(isExactMarker);
    this.options = options;
    this.mode = options.mode === 'exact' || options.mode === 'mod'
      ? options.mode
      : (marker ? 'exact' : 'mod');
    this.exact = this.mode === 'exact';
  }

  literalValue(node) {
    if (!node) return null;
    if (ts.isParenthesizedExpression(node) || ts.isAsExpression(node) || ts.isTypeAssertionExpression(node)) {
      return this.literalValue(node.expression);
    }
    if (ts.isStringLiteral(node) || ts.isNoSubstitutionTemplateLiteral(node)) return node.text;
    if (ts.isNumericLiteral(node)) return Number(node.text.replace(/_/g, ''));
    if (ts.isBigIntLiteral(node)) return BigInt(node.text.replace(/_/g, '').replace(/n$/, ''));
    if (node.kind === ts.SyntaxKind.TrueKeyword) return true;
    if (node.kind === ts.SyntaxKind.FalseKeyword) return false;
    if (node.kind === ts.SyntaxKind.NullKeyword) return null;
    if (ts.isPrefixUnaryExpression(node) && node.operator === ts.SyntaxKind.MinusToken) {
      return -this.literalValue(node.operand);
    }
    if (ts.isArrayLiteralExpression(node)) {
      return node.elements.map((el) => this.literalValue(el));
    }
    if (ts.isObjectLiteralExpression(node)) {
      const out = {};
      for (const prop of node.properties) {
        if (ts.isPropertyAssignment(prop)) out[memberName(prop.name)] = this.literalValue(prop.initializer);
        else if (ts.isShorthandPropertyAssignment(prop)) out[prop.name.text] = this.literalValue(prop.name);
        else this.error(prop, 'UNSUPPORTED_OPERAND', 'unsupported operand literal');
      }
      return out;
    }
    if (ts.isIdentifier(node)) {
      if (node.text === 'undefined') return undefined;
      if (node.text === 'NaN') return NaN;
      if (node.text === 'Infinity') return Infinity;
    }
    this.error(node, 'UNSUPPORTED_OPERAND', 'operand must be a literal');
  }

  error(node, code, message) {
    throw new CompileError([diagAtNode(this.sourceFile, this.fileLabel, node, code, message)]);
  }

  line(node) {
    return node ? lineOf(this.sourceFile, node) : 1;
  }

  emit(ctx, opName, operands = {}, node = null, child = null) {
    const op = OP[opName];
    if (op === undefined) throw new Error('unknown op ' + opName);
    const index = ctx.instructions.length;
    const ins = { line: this.line(node), op, operands };
    if (child) ins.child = child;
    ctx.instructions.push(ins);
    return index;
  }

  patchTarget(ctx, index, target) {
    ctx.instructions[index].operands.target = target;
  }

  run() {
    const rootScope = this.moduleScope;
    const rootCtx = {
      instructions: [],
      scope: rootScope,
      kind: 'module',
      returnKind: null,
    };
    if (!this.exact) this.emit(rootCtx, 'MODULE_DEFINE', { syms: [this.moduleName] }, null);
    for (const stmt of this.sourceFile.statements) {
      if (this.exact && isExactMarker(stmt)) continue;
      this.compileModuleStatement(stmt, rootCtx);
    }
    if (!this.exact) {
      // MODULE_DEFINE pushes a scope control entry; unwind it, then the root frame.
      if (this.hadClass) this.emit(rootCtx, 'LEAVE', { a: 1, b: 1 }, null);
      this.emit(rootCtx, 'SET_STATE', { mode: 0 }, null);
      this.emit(rootCtx, 'SET_STATE', { mode: 0 }, null);
    }
    const rootFrame = {
      hasDebug: true,
      version: 12,
      source: this.sourceName,
      hasRest: false,
      params: [],
      captured: [],
      unknown: 0,
      stack: 16,
      local: Math.max(1, rootScope.nextLocal),
      static: this.exact ? this.rootStaticNext : numberStatics(rootCtx.instructions),
      instructions: rootCtx.instructions,
    };
    const symbols = new Symbols();
    symbols.add(this.sourceName);
    collectSymbols(rootFrame, symbols);
    return {
      magic: 'ADCH',
      version: 12,
      versionText: '012',
      symbols: symbols.list,
      root: rootFrame,
    };
  }

  isNamedRef(binding, ctx, name) {
    // Statics and module-scope bindings resolve by name through the scope chain
    // (the VM reserves indexed slots for frame locals/captured values).
    if (binding.kind === 'static') return true;
    if (binding.kind === 'local' && ctx.kind === 'module' && name) return true;
    return false;
  }

  compileAssignment(ctx, decl, nameNode, typeNode, binding, discard) {
    const kind = numericKindFromType(typeNode);
    if (decl.initializer) this.compileExpr(decl.initializer, ctx, kind);
    else this.emit(ctx, 'NIL_CONST', {}, decl);
    if (this.isNamedRef(binding, ctx, nameNode.text)) {
      this.emit(ctx, 'VARIABLE_PUSH', { syms: [nameNode.text, nameNode.text], idx: 0 }, nameNode);
    } else {
      this.emit(ctx, 'VARIABLE_PUSH', { syms: [nameNode.text], idx: binding.index >>> 0 }, nameNode);
    }
    this.emit(ctx, discard ? 'ASSIGN_POP' : 'ASSIGN', {}, decl);
  }

  compileModuleStatement(stmt, ctx) {
    if (stmt.kind === ts.SyntaxKind.ExportDeclaration) return;
    if (ts.isInterfaceDeclaration(stmt) || ts.isTypeAliasDeclaration(stmt)) return;
    if (hasDeclareModifier(stmt)) return;
    if (ts.isImportDeclaration(stmt)) {
      this.compileImport(stmt, ctx);
      return;
    }
    if (ts.isVariableStatement(stmt)) {
      for (const decl of stmt.declarationList.declarations) {
        if (!ts.isIdentifier(decl.name)) this.error(decl, 'UNSUPPORTED_DESTRUCTURING', 'destructuring is not supported');
        const slot = this.rootStaticNext++;
        const name = decl.name.text;
        const binding = this.moduleScope.bindStatic(name, slot);
        if (this.exact && !decl.initializer) continue;
        this.emit(ctx, 'STATIC_DEFINE', { sym: name }, decl);
        this.compileAssignment(ctx, decl, decl.name, decl.type, binding, true);
      }
      return;
    }
    if (ts.isFunctionDeclaration(stmt)) {
      if (!stmt.name) this.error(stmt, 'UNSUPPORTED_FUNCTION', 'anonymous top-level function');
      const name = stmt.name.text;
      const slot = this.rootStaticNext++;
      this.moduleScope.bindStatic(name, slot);
      const child = this.compileFunction(stmt, this.moduleScope, ctx);
      this.emitParamDefaults(stmt.parameters, ctx, stmt);
      this.emit(ctx, 'FUNCTION_DEFINE', { name }, stmt, child);
      return;
    }
    if (ts.isClassDeclaration(stmt)) {
      if (!stmt.name) this.error(stmt, 'UNSUPPORTED_CLASS', 'anonymous class');
      this.compileClass(stmt, ctx);
      return;
    }
    if (ts.isExpressionStatement(stmt)) {
      this.compileStmt(stmt, ctx);
      return;
    }
    this.compileStmt(stmt, ctx);
  }


  compileImport(stmt, ctx) {
    const spec = stmt.moduleSpecifier.text;
    const clause = stmt.importClause;
    // Type-only imports are erased before bytecode; gtts:* modules are validated
    // against the generated API manifest and bound by the runtime gtts native table.
    if (clause && clause.isTypeOnly) return;
    if (spec.startsWith('gtts:')) {
      this.compileGttsImport(stmt, ctx, spec);
      return;
    }
    if (!clause) {
      this.emit(ctx, 'IMPORT', { mods: [spec, spec], name: 'nil', extra: 'nil' }, stmt);
      return;
    }
    const addImport = (local, imported) => {
      this.moduleScope.bindLocal(local);
      this.emit(ctx, 'IMPORT', {
        mods: [spec, spec],
        name: imported,
        extra: local === imported ? 'nil' : local,
      }, stmt);
    };
    if (clause.name) addImport(clause.name.text, clause.name.text);
    const nb = clause.namedBindings;
    if (nb && ts.isNamespaceImport(nb)) addImport(nb.name.text, nb.name.text);
    else if (nb && ts.isNamedImports(nb)) {
      for (const el of nb.elements) {
        if (el.isTypeOnly) continue;
        const local = el.name.text;
        const imported = el.propertyName ? el.propertyName.text : local;
        addImport(local, imported);
      }
    }
  }

  compileGttsImport(stmt, ctx, spec) {
    const gtts = this.options && this.options.gtts;
    if (!gtts || !gtts.modules) {
      this.error(stmt, 'GTTS_API_UNAVAILABLE', 'GTTS API manifest is not available (run node tools/gtts/lib/gen.mjs)');
    }
    const mod = gtts.modules[spec];
    if (!mod) this.error(stmt, 'UNKNOWN_GTTS_MODULE', `unknown GTTS module '${spec}'`);
    for (const perm of mod.permissions || []) {
      if (!(gtts.permissions || []).includes(perm)) {
        this.error(stmt, 'MISSING_PERMISSION', `importing ${spec} requires declared permission "${perm}"`);
      }
    }
    const clause = stmt.importClause;
    if (!clause) return;
    if (clause.name) {
      this.error(stmt, 'UNSUPPORTED_GTTS_IMPORT', `default imports from ${spec} are not supported`);
    }
    const nb = clause.namedBindings;
    if (!nb) return;
    if (ts.isNamespaceImport(nb)) {
      this.error(stmt, 'UNSUPPORTED_GTTS_IMPORT', `namespace imports from ${spec} are not supported`);
    }
    const typeNames = new Set(mod.types || []);
    const functions = new Map();
    for (const fn of mod.functions || []) functions.set(fn.name, fn);
    for (const el of nb.elements) {
      if (el.isTypeOnly) continue;
      const local = el.name.text;
      const imported = el.propertyName ? el.propertyName.text : local;
      if (typeNames.has(imported)) continue;
      const fn = functions.get(imported);
      if (!fn) this.error(el, 'UNKNOWN_GTTS_EXPORT', `'${imported}' is not exported by ${spec}`);
      this.moduleScope.bindGtts(local, [spec, imported]);
    }
  }

  // The game's arrays count their items in `size`.
  attributeName(node) {
    const checker = this.options.checker;
    if (node.name.text === 'length' && checker && checker.isArrayType(checker.getTypeAtLocation(node.expression))) {
      return 'size';
    }
    return node.name.text;
  }

  compileClass(node, ctx) {
    const name = node.name.text;
    const slot = this.rootStaticNext++;
    this.moduleScope.bindStatic(name, slot);
    const bases = [];
    for (const clause of node.heritageClauses || []) {
      for (const t of clause.types) {
        if (ts.isIdentifier(t.expression)) bases.push(t.expression.text);
      }
    }
    if (!bases.length) bases.push('System', 'Object', 'System::Object');
    this.emit(ctx, 'CLASS_DEFINE', { name, bases }, node);
    for (const member of node.members) {
      if (ts.isPropertyDeclaration(member)) {
        const pname = memberName(member.name);
        if (member.initializer) {
          this.compileExpr(member.initializer, ctx, numericKindFromType(member.type));
        } else {
          this.emit(ctx, 'NIL_CONST', {}, member);
        }
        this.emit(ctx, 'ATTRIBUTE_DEFINE', { sym: pname }, member);
        this.rootStaticNext++;
      } else if (ts.isConstructorDeclaration(member) || ts.isMethodDeclaration(member)) {
        const mname = ts.isConstructorDeclaration(member) ? '__init__' : memberName(member.name);
        const child = this.compileMethod(member, ctx.scope, ctx);
        this.emitParamDefaults(member.parameters, ctx, member);
        this.emit(ctx, 'METHOD_DEFINE', { name: mname }, member, child);
        this.rootStaticNext++;
      } else {
        this.error(member, 'UNSUPPORTED_CLASS_MEMBER', 'unsupported class member');
      }
    }
    this.emit(ctx, 'LEAVE', { a: 2, b: 1 }, node);
    this.emit(ctx, 'SET_STATE', { mode: 0 }, node);
    this.hadClass = true;
  }

  compileMethod(member, parentScope, outerCtx) {
    return this.compileFunctionLike(member, parentScope, outerCtx, true);
  }

  compileFunction(fn, parentScope, outerCtx) {
    return this.compileFunctionLike(fn, parentScope, outerCtx, false);
  }

  compileFunctionLike(node, parentScope, outerCtx, isMethod, raw = false) {
    const scope = new Scope('function', parentScope, this.moduleScope);
    if (isMethod) scope.bindLocal('self', 0);
    let parameters = [...node.parameters];
    // In the game's frames slot 0 is `self` and arguments count from 1.
    scope.nextLocal = 1;
    // The decompiler lists a raw define's `self` as a parameter; it is not an argument.
    if (this.exact && raw && parameters[0]?.name.text === 'self') {
      scope.bindLocal('self', 0);
      parameters = parameters.slice(1);
    }
    for (const param of parameters) {
      if (!ts.isIdentifier(param.name)) {
        this.error(param, 'UNSUPPORTED_DESTRUCTURING', 'destructuring parameters are not supported');
      }
      const name = param.name.text;
      const index = scope.nextLocal++;
      scope.bindLocal(name, index);
      scope.params.push([name, index]);
    }
    const bodyBlock = node.body && ts.isBlock(node.body) ? node.body : null;
    if (bodyBlock) {
      for (const stmt of bodyBlock.statements) {
        if (ts.isFunctionDeclaration(stmt) && stmt.name && !scope.bindings.has(stmt.name.text)) {
          scope.bindLocal(stmt.name.text);
        }
      }
    }
    const returnKind = numericKindFromType(node.type);
    const ctx = { instructions: [], scope, kind: 'function', returnKind };
    if (node.body && ts.isBlock(node.body)) {
      for (const stmt of node.body.statements) this.compileStmt(stmt, ctx);
    } else if (node.body) {
      this.compileExpr(node.body, ctx, returnKind);
      this.emit(ctx, 'SET_STATE', { mode: 1 }, node.body);
    }
    const instrs = ctx.instructions;
    const last = instrs[instrs.length - 1];
    const returns = last && last.op === OP.SET_STATE && last.operands.mode === 1;
    if (!returns && !this.exact) {
      this.emit(ctx, 'VOID_CONST', {}, node);
      this.emit(ctx, 'SET_STATE', { mode: 1 }, node);
    }
    return {
      hasDebug: true,
      version: 12,
      source: this.sourceName,
      hasRest: false,
      params: scope.params.map(([name, index]) => ({ name, index })),
      captured: scope.capturedOrder.map((name, k) => ({ name, index: (-1 - k) >>> 0 })),
      unknown: 0,
      stack: 16,
      local: Math.max(isMethod ? 1 : 0, scope.nextLocal),
      static: numberStatics(ctx.instructions),
      instructions: ctx.instructions,
    };
  }

  loadIdentifier(ctx, name, node) {
    const binding = ctx.scope.resolve(name, ctx.scope);
    if (!binding) this.error(node, 'UNKNOWN_VARIABLE', "unknown variable '" + name + "'");
    if (binding.kind === 'gtts') {
      // At a mod's top level, which the game runs while requiring it, the call faults the VM.
      if (ctx.kind === 'module') {
        this.error(node, 'GTTS_AT_TOP_LEVEL', `use '${name}' inside a function (for example main), not at the top level`);
      }
      this.emit(ctx, 'VARIABLE_EVAL', { syms: [...binding.path, binding.path.join('::')], idx: 0 }, node);
    } else if (this.isNamedRef(binding, ctx, name)) {
      this.emit(ctx, 'VARIABLE_EVAL', { syms: [name, name], idx: 0 }, node);
    } else {
      this.emit(ctx, 'VARIABLE_EVAL', { syms: [name], idx: binding.index >>> 0 }, node);
    }
    return binding;
  }

  emitParamDefaults(parameters, ctx, node) {
    for (const param of parameters || []) {
      if (param.initializer) this.compileExpr(param.initializer, ctx, null);
      else this.emit(ctx, 'NIL_CONST', {}, node);
    }
  }

  emitClosure(ctx, child, node) {
    this.emitParamDefaults(node && node.parameters, ctx, node);
    for (const cap of child.captured) this.loadIdentifier(ctx, cap.name, node);
    this.emit(ctx, 'FUNCTION_CONST', {}, node, child);
  }

  emitNumericLiteral(ctx, node, kind) {
    const text = node.getText(this.sourceFile);
    let value;
    let big = null;
    if (ts.isBigIntLiteral(node)) {
      big = BigInt(node.text.replace(/_/g, '').replace(/n$/, ''));
      value = Number(big);
    } else {
      value = Number(node.text);
      if (Number.isInteger(value) && /^[0-9]+$/.test(node.text.replace(/_/g, ''))) {
        big = BigInt(node.text.replace(/_/g, '').replace(/n$/, ''));
      }
    }
    const k = kind || (/[.eE]/.test(text) ? 'double' : 'int');
    if (k === 'int') this.emit(ctx, 'INT_CONST', { val: toU32(big !== null ? big : value) }, node);
    else if (k === 'long') this.emit(ctx, 'LONG_CONST', { val: toU64(big !== null ? big : value) }, node);
    else if (k === 'ulong') this.emit(ctx, 'ULONG_CONST', { val: toU64(big !== null ? big : value) }, node);
    else if (k === 'float') this.emit(ctx, 'FLOAT_CONST', { bits: f32Bits(value) }, node);
    else if (k === 'double') this.emit(ctx, 'DOUBLE_CONST', { val: f64Bits(value) }, node);
    else this.error(node, 'UNSUPPORTED_TYPE', 'unknown numeric type ' + k);
  }

  emitTypedNumeric(node, ctx, kind) {
    let n = node;
    while (ts.isParenthesizedExpression(n)) n = n.expression;
    let neg = false;
    if (ts.isPrefixUnaryExpression(n) && n.operator === ts.SyntaxKind.MinusToken) {
      neg = true;
      n = n.operand;
      while (ts.isParenthesizedExpression(n)) n = n.expression;
    }
    let big = null;
    let value;
    if (ts.isBigIntLiteral(n)) {
      big = BigInt(n.text.replace(/_/g, '').replace(/n$/, ''));
      value = Number(big);
    } else if (ts.isNumericLiteral(n)) {
      value = Number(n.text.replace(/_/g, ''));
      if (Number.isInteger(value) && /^[0-9]+$/.test(n.text.replace(/_/g, ''))) {
        big = BigInt(n.text.replace(/_/g, '').replace(/n$/, ''));
      }
    } else {
      return this.compileExpr(node, ctx, kind);
    }
    if (neg) {
      value = -value;
      if (big !== null) big = -big;
    }
    if (kind === 'int') this.emit(ctx, 'INT_CONST', { val: toU32(big !== null ? big : value) }, node);
    else if (kind === 'long') this.emit(ctx, 'LONG_CONST', { val: toU64(big !== null ? big : value) }, node);
    else if (kind === 'ulong') this.emit(ctx, 'ULONG_CONST', { val: toU64(big !== null ? big : value) }, node);
    else if (kind === 'float') this.emit(ctx, 'FLOAT_CONST', { bits: f32Bits(value) }, node);
    else if (kind === 'double') this.emit(ctx, 'DOUBLE_CONST', { val: f64Bits(value) }, node);
    else this.error(node, 'UNSUPPORTED_TYPE', 'unknown numeric type ' + kind);
  }

  emitRawOperands(opName, raw) {
    const operands = {};
    for (const [k, v] of Object.entries(raw || {})) {
      if ((opName === 'LONG_CONST' || opName === 'ULONG_CONST') && k === 'val') {
        operands[k] = typeof v === 'bigint' ? v : BigInt(String(v));
      } else if (opName === 'INT_CONST' && k === 'val') {
        operands[k] = toU32(v);
      } else {
        operands[k] = v;
      }
    }
    return operands;
  }

  compileFunctionArg(node) {
    return this.compileFunctionLike(node, this.currentScope, this.currentCtx, false);
  }

  compileIntrinsic(node, ctx, name, statementContext = false) {
    if (!this.exact) {
      this.error(node, 'UNSUPPORTED_INTRINSIC', "internal compiler intrinsic '" + name + "' is not available in mod mode");
    }
    const args = node.arguments || [];
    const lit = (i) => this.literalValue(args[i]);
    const rawOp = (opName) => this.emit(ctx, opName, this.emitRawOperands(opName, lit(1) || {}), node);
    switch (name) {
      case '__exactLayout':
        return;
      case '__op':
      case '__stmt':
        rawOp(lit(0));
        return;
      case '__var': {
        const idx = args.length > 1 ? Number(lit(1)) : 0;
        this.emit(ctx, 'VARIABLE_EVAL', { syms: chainFromName(lit(0)), idx }, node);
        return;
      }
      case '__varSyms':
        this.emit(ctx, 'VARIABLE_EVAL', { syms: [...lit(0)], idx: Number(lit(1)) }, node);
        return;
      case '__pushStmt':
        this.compileExpr(args[0], ctx, null);
        return;
      case '__attr':
        this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: chainFromName(lit(1)) }, node);
        return;
      case '__attrSyms':
        this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: [...lit(1)] }, node);
        return;
      case '__storeVarPop':
      case '__storeVarExpr':
        this.compileExpr(args[2], ctx, null);
        this.emit(ctx, 'VARIABLE_PUSH', { syms: chainFromName(lit(0)), idx: Number(lit(1)) }, node);
        this.emit(ctx, name === '__storeVarPop' ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
        return;
      case '__storeVarSymsPop':
      case '__storeVarSymsExpr':
        this.compileExpr(args[2], ctx, null);
        this.emit(ctx, 'VARIABLE_PUSH', { syms: [...lit(0)], idx: Number(lit(1)) }, node);
        this.emit(ctx, name === '__storeVarSymsPop' ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
        return;
      case '__storeAttrSymsPop':
      case '__storeAttrSymsExpr':
        this.compileExpr(args[2], ctx, null);
        this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'ATTRIBUTE_PUSH', { syms: [...lit(1)] }, node);
      this.emit(ctx, name === '__storeAttrSymsPop' ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
        return;
      case '__sym':
        this.emit(ctx, 'SYMBOL_CONST', { sym: lit(0) }, node);
        return;
      case '__leave':
        this.emit(ctx, 'LEAVE', { a: lit(0), b: lit(1) }, node);
        return;
      case '__state':
        this.emit(ctx, 'SET_STATE', { mode: lit(0) }, node);
        return;
      case '__module':
        this.emit(ctx, 'MODULE_DEFINE', { syms: lit(0) }, node);
        return;
      case '__sourceFile':
        this.emit(ctx, 'SOURCE_FILE', { sym: lit(0) }, node);
        return;
      case '__import':
        this.emit(ctx, 'IMPORT', { mods: lit(0), name: lit(1), extra: lit(2) }, node);
        return;
      case '__require':
      case '__requireValue':
        if (args.length > 0) this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'REQUIRE', {}, node);
        return;
      case '__print':
        this.emit(ctx, 'PRINT', { n: lit(0) }, node);
        return;
      case '__printValue':
        for (const a of args) this.compileExpr(a, ctx, null);
        this.emit(ctx, 'PRINT', { n: args.length }, node);
        return;
      case '__str':
        for (const a of args) this.compileExpr(a, ctx, null);
        this.emit(ctx, 'STRING_PUSH', { n: args.length }, node);
        return;
      case '__push':
        this.compileExpr(args[0], ctx, null);
        return;
      case '__static':
        this.emit(ctx, 'STATIC_DEFINE', { sym: lit(0) }, node);
        return;
      case '__eval':
        if (args.length > 0) this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'EVAL', {}, node);
        return;
      case '__selector':
        if (args[0]) this.compileExpr(args[0], ctx, null);
        if (args[1]) this.compileExpr(args[1], ctx, null);
        this.emit(ctx, 'OBJECT_SELECTOR', {}, node);
        return;
      case '__defineFunction':
      case '__defineMethod': {
        const fnNode = args[1];
        const child = this.compileFunctionLike(fnNode, ctx.scope, ctx, false);
        this.emitParamDefaults(fnNode.parameters, ctx, node);
        const opName = name === '__defineMethod' ? 'METHOD_DEFINE' : 'FUNCTION_DEFINE';
        this.emit(ctx, opName, { name: lit(0) }, node, child);
        return;
      }
      case '__defineClass':
        this.emit(ctx, 'CLASS_DEFINE', { name: lit(0), bases: lit(1) }, node);
        return;
      case '__defineAttribute':
        this.compileExpr(args[1], ctx, null);
        this.emit(ctx, 'ATTRIBUTE_DEFINE', { sym: lit(0) }, node);
        return;
      case '__defineStatic':
        this.emit(ctx, 'STATIC_DEFINE', { sym: lit(0) }, node);
        this.compileExpr(args[1], ctx, null);
        this.emit(ctx, 'VARIABLE_PUSH', { syms: chainFromName(lit(0)), idx: 0 }, node);
        this.emit(ctx, 'ASSIGN_POP', {}, node);
        return;
      case '__setVar':
      case '__setVarPop':
        this.compileExpr(args[1], ctx, null);
        this.emit(ctx, 'VARIABLE_PUSH', { syms: chainFromName(lit(0)), idx: 0 }, node);
        this.emit(ctx, name === '__setVarPop' ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
        return;
      case '__setAttr':
      case '__setAttrPop':
        this.compileExpr(args[2], ctx, null);
        this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'ATTRIBUTE_PUSH', { syms: chainFromName(lit(1)) }, node);
        this.emit(ctx, name === '__setAttrPop' ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
        return;
      case '__setElem':
      case '__setElemPop':
        this.compileExpr(args[2], ctx, null);
        this.compileExpr(args[0], ctx, null);
        this.compileExpr(args[1], ctx, null);
        this.emit(ctx, 'ELEMENT_PUSH', {}, node);
        this.emit(ctx, name === '__setElemPop' ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
        return;
      case '__jump':
        this.emit(ctx, 'JUMP', { target: lit(0) }, node);
        return;
      case '__jumpIfFalseStmt':
        this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'JUMP_IF_FALSE', { target: lit(1) }, node);
        return;
      case '__jumpIfTrueStmt':
        this.compileExpr(args[0], ctx, null);
        this.emit(ctx, 'JUMP_IF_TRUE', { target: lit(1) }, node);
        return;
      case '__methodConst': {
        this.compileExpr(args[0], ctx, null);
        const child = this.compileFunctionLike(args[1], ctx.scope, ctx, false);
        this.emit(ctx, 'METHOD_CONST', {}, node, child);
        return;
      }
      case '__rawFunctionDefine':
      case '__rawMethodDefine': {
        const child = this.compileFunctionLike(args[1], ctx.scope, ctx, false, true);
        const opName = name === '__rawMethodDefine' ? 'METHOD_DEFINE' : 'FUNCTION_DEFINE';
        this.emit(ctx, opName, { name: lit(0) }, node, child);
        return;
      }
      case '__rawFunctionConst': {
        const child = this.compileFunctionLike(args[0], ctx.scope, ctx, false, true);
        this.emit(ctx, 'FUNCTION_CONST', {}, node, child);
        return;
      }
      case '__rawMethodConst': {
        const child = this.compileFunctionLike(args[0], ctx.scope, ctx, false, true);
        this.emit(ctx, 'METHOD_CONST', {}, node, child);
        return;
      }
      default:
        this.error(node, 'UNSUPPORTED_INTRINSIC', 'unsupported intrinsic ' + name);
    }
  }

  compileExpr(node, ctx, expectedKind = null) {
    if (ts.isParenthesizedExpression(node) || ts.isNonNullExpression(node) ||
        ts.isSatisfiesExpression(node)) {
      return this.compileExpr(node.expression, ctx, expectedKind);
    }
    if (ts.isAsExpression(node) || ts.isTypeAssertionExpression(node)) {
      const kind = numericKindFromType(node.type);
      if (kind) {
        let inner = node.expression;
        while (ts.isParenthesizedExpression(inner)) inner = inner.expression;
        const innerOperand = ts.isPrefixUnaryExpression(inner) && inner.operator === ts.SyntaxKind.MinusToken ? inner.operand : inner;
        if (ts.isNumericLiteral(innerOperand) || ts.isBigIntLiteral(innerOperand)) {
          return this.emitTypedNumeric(inner, ctx, kind);
        }
        return this.compileExpr(node.expression, ctx, kind);
      }
      return this.compileExpr(node.expression, ctx, expectedKind);
    }
    const intrin = isIntrinsicCall(node);
    if (intrin) {
      return this.compileIntrinsic(node, ctx, intrin, false);
    }
    if (ts.isParenthesizedExpression(node) || ts.isAsExpression(node) ||
        ts.isTypeAssertionExpression(node) || ts.isNonNullExpression(node) ||
        ts.isSatisfiesExpression(node)) {
      return this.compileExpr(node.expression, ctx, expectedKind);
    }
    if (ts.isNumericLiteral(node) || ts.isBigIntLiteral(node)) {
      return this.emitNumericLiteral(ctx, node, expectedKind);
    }
    if (ts.isStringLiteral(node) || ts.isNoSubstitutionTemplateLiteral(node)) {
      this.emit(ctx, 'STRING_CONST', { str: node.text }, node);
      return;
    }
    if (node.kind === ts.SyntaxKind.TrueKeyword || node.kind === ts.SyntaxKind.FalseKeyword) {
      this.emit(ctx, 'BOOL_CONST', { val: node.kind === ts.SyntaxKind.TrueKeyword ? 1 : 0 }, node);
      return;
    }
    if (node.kind === ts.SyntaxKind.NullKeyword) {
      this.emit(ctx, 'NIL_CONST', {}, node);
      return;
    }
    if (node.kind === ts.SyntaxKind.ThisKeyword) {
      this.loadIdentifier(ctx, 'self', node);
      return;
    }
    if (ts.isIdentifier(node)) {
      if (node.text === 'undefined') this.error(node, 'UNSUPPORTED_VALUE', 'undefined is not Adhoc nil');
      this.loadIdentifier(ctx, node.text, node);
      return;
    }
    if (ts.isArrayLiteralExpression(node)) {
      this.emit(ctx, 'ARRAY_CONST', { count: node.elements.length }, node);
      for (const el of node.elements) {
        this.compileExpr(el, ctx, null);
        this.emit(ctx, 'ARRAY_PUSH', {}, el);
      }
      return;
    }
    if (ts.isObjectLiteralExpression(node)) {
      this.emit(ctx, 'MAP_CONST', {}, node);
      for (const prop of node.properties) {
        if (ts.isPropertyAssignment(prop)) {
          if (ts.isComputedPropertyName(prop.name)) {
            this.compileExpr(prop.name.expression, ctx, null);
          } else {
            this.emit(ctx, 'STRING_CONST', { str: memberName(prop.name) }, prop.name);
          }
          this.compileExpr(prop.initializer, ctx, null);
          this.emit(ctx, 'MAP_INSERT', {}, prop);
        } else if (ts.isShorthandPropertyAssignment(prop)) {
          this.emit(ctx, 'STRING_CONST', { str: prop.name.text }, prop.name);
          this.loadIdentifier(ctx, prop.name.text, prop.name);
          this.emit(ctx, 'MAP_INSERT', {}, prop);
        } else {
          this.error(prop, 'UNSUPPORTED_OBJECT_MEMBER', 'unsupported object literal member');
        }
      }
      return;
    }
    if (ts.isPropertyAccessExpression(node)) {
      this.compileExpr(node.expression, ctx, null);
      this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: [this.attributeName(node)] }, node);
      return;
    }
    if (ts.isElementAccessExpression(node)) {
      this.compileExpr(node.expression, ctx, null);
      this.compileExpr(node.argumentExpression, ctx, null);
      this.emit(ctx, 'ELEMENT_EVAL', {}, node);
      return;
    }
    if (ts.isCallExpression(node) || ts.isNewExpression(node)) {
      this.compileCall(node, ctx);
      return;
    }
    if (ts.isPrefixUnaryExpression(node)) {
      this.compilePrefix(node, ctx, expectedKind);
      return;
    }
    if (ts.isPostfixUnaryExpression(node)) {
      this.emitLValue(ctx, node.operand, node.operand);
      const op = node.operator === ts.SyntaxKind.PlusPlusToken ? '__post_incr__' : '__post_decr__';
      this.emit(ctx, 'UNARY_ASSIGN_OPERATOR', { op }, node);
      return;
    }
    if (ts.isBinaryExpression(node)) {
      if (node.operatorToken.kind === ts.SyntaxKind.EqualsToken ||
          assignOpName(node.operatorToken.kind)) {
        this.compileAssignmentExpr(node, ctx, false);
        return;
      }
      this.compileBinary(node, ctx, expectedKind);
      return;
    }
    if (ts.isConditionalExpression(node)) {
      this.compileConditional(node, ctx, expectedKind);
      return;
    }
    if (ts.isFunctionExpression(node) || ts.isArrowFunction(node)) {
      const child = this.compileFunctionLike(node, ctx.scope, ctx, false);
      this.emitClosure(ctx, child, node);
      return;
    }
    if (ts.isOmittedExpression(node)) {
      this.emit(ctx, 'NIL_CONST', {}, node);
      return;
    }
    this.error(node, 'UNSUPPORTED_EXPRESSION', 'unsupported expression');
  }

  compileCall(node, ctx) {
    const callee = node.expression;
    if (ts.isPropertyAccessExpression(callee)) {
      this.compileExpr(callee.expression, ctx, null);
      this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: [callee.name.text] }, callee);
    } else {
      this.compileExpr(callee, ctx, null);
    }
    const args = node.arguments || [];
    for (const arg of args) this.compileExpr(arg, ctx, null);
    this.emit(ctx, 'CALL', { nargs: args.length }, node);
  }

  compilePrefix(node, ctx, expectedKind) {
    const op = node.operator;
    if (op === ts.SyntaxKind.PlusToken) {
      this.compileExpr(node.operand, ctx, expectedKind);
      return;
    }
    if (op === ts.SyntaxKind.MinusToken) {
      this.compileExpr(node.operand, ctx, expectedKind);
      this.emit(ctx, 'UNARY_OPERATOR', { op: '__uminus__' }, node);
      return;
    }
    if (op === ts.SyntaxKind.ExclamationToken) {
      this.compileExpr(node.operand, ctx, null);
      this.emit(ctx, 'UNARY_OPERATOR', { op: '__not__' }, node);
      return;
    }
    if (op === ts.SyntaxKind.TildeToken) {
      this.compileExpr(node.operand, ctx, expectedKind);
      this.emit(ctx, 'UNARY_OPERATOR', { op: '__invert__' }, node);
      return;
    }
    if (op === ts.SyntaxKind.PlusPlusToken || op === ts.SyntaxKind.MinusMinusToken) {
      this.emitLValue(ctx, node.operand, node.operand);
      this.emit(ctx, 'UNARY_ASSIGN_OPERATOR', { op: op === ts.SyntaxKind.PlusPlusToken ? '__pre_incr__' : '__pre_decr__' }, node);
      return;
    }
    this.error(node, 'UNSUPPORTED_UNARY', 'unsupported unary operator');
  }

  compileBinary(node, ctx, expectedKind) {
    const token = node.operatorToken.kind;
    if (token === ts.SyntaxKind.AmpersandAmpersandToken || token === ts.SyntaxKind.BarBarToken) {
      const opName = token === ts.SyntaxKind.AmpersandAmpersandToken ? 'LOGICAL_AND' : 'LOGICAL_OR';
      this.compileExpr(node.left, ctx, expectedKind);
      const jump = this.emit(ctx, opName, { target: 0 }, node);
      this.compileExpr(node.right, ctx, expectedKind);
      this.patchTarget(ctx, jump, ctx.instructions.length);
      return;
    }
    const opName = binaryOpName(token);
    if (!opName) this.error(node, 'UNSUPPORTED_BINARY', 'unsupported binary operator');
    let operandKind = expectedKind;
    if (token === ts.SyntaxKind.LessThanToken || token === ts.SyntaxKind.LessThanEqualsToken ||
        token === ts.SyntaxKind.GreaterThanToken || token === ts.SyntaxKind.GreaterThanEqualsToken ||
        token === ts.SyntaxKind.EqualsEqualsToken || token === ts.SyntaxKind.EqualsEqualsEqualsToken ||
        token === ts.SyntaxKind.ExclamationEqualsToken || token === ts.SyntaxKind.ExclamationEqualsEqualsToken) {
      operandKind = null;
    }
    this.compileExpr(node.left, ctx, operandKind);
    this.compileExpr(node.right, ctx, operandKind);
    this.emit(ctx, 'BINARY_OPERATOR', { op: opName }, node);
  }

  compileConditional(node, ctx, expectedKind) {
    this.compileExpr(node.condition, ctx, null);
    const jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, node);
    this.compileExpr(node.whenTrue, ctx, expectedKind);
    const jumpEnd = this.emit(ctx, 'JUMP', { target: 0 }, node);
    // Game scripts carry an unreachable POP after each conditional expression's true branch.
    if (this.exact) this.emit(ctx, 'POP', {}, null);
    this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
    this.compileExpr(node.whenFalse, ctx, expectedKind);
    this.patchTarget(ctx, jumpEnd, ctx.instructions.length);
  }

  emitLValue(ctx, target, node) {
    while (ts.isParenthesizedExpression(target) || ts.isAsExpression(target) || ts.isTypeAssertionExpression(target) ||
           ts.isNonNullExpression(target) || ts.isSatisfiesExpression(target)) {
      target = target.expression;
    }
    if (ts.isIdentifier(target)) {
      const binding = ctx.scope.resolve(target.text, ctx.scope);
      if (!binding) this.error(node, 'UNKNOWN_VARIABLE', "unknown variable '" + target.text + "'");
      if (this.isNamedRef(binding, ctx, target.text)) {
        this.emit(ctx, 'VARIABLE_PUSH', { syms: [target.text, target.text], idx: 0 }, target);
      } else {
        this.emit(ctx, 'VARIABLE_PUSH', { syms: [target.text], idx: binding.index >>> 0 }, target);
      }
      return;
    }
    if (ts.isPropertyAccessExpression(target)) {
      this.compileExpr(target.expression, ctx, null);
      this.emit(ctx, 'ATTRIBUTE_PUSH', { syms: [target.name.text] }, target);
      return;
    }
    if (ts.isElementAccessExpression(target)) {
      this.compileExpr(target.expression, ctx, null);
      this.compileExpr(target.argumentExpression, ctx, null);
      this.emit(ctx, 'ELEMENT_PUSH', {}, target);
      return;
    }
    this.error(target, 'UNSUPPORTED_LVALUE', 'unsupported assignment target');
  }

  compileDestructure(ctx, node, discard) {
    this.compileExpr(node.right, ctx, null);
    const elements = node.left.elements;
    let rest = 0;
    for (const el of elements) {
      if (ts.isSpreadElement(el)) {
        rest = 1;
        this.emitLValue(ctx, el.expression, el);
      } else if (ts.isOmittedExpression(el)) {
        this.emit(ctx, 'NIL_CONST', {}, el);
      } else {
        this.emitLValue(ctx, el, el);
      }
    }
    this.emit(ctx, 'LIST_ASSIGN', { count: elements.length, rest }, node);
    if (discard) this.emit(ctx, 'POP', {}, node);
  }

  compileAssignmentExpr(node, ctx, discard) {
    const token = node.operatorToken.kind;
    if (token === ts.SyntaxKind.EqualsToken && ts.isArrayLiteralExpression(node.left)) {
      this.compileDestructure(ctx, node, discard);
      return;
    }
    if (token === ts.SyntaxKind.EqualsToken) {
      this.compileExpr(node.right, ctx, null);
      this.emitLValue(ctx, node.left, node);
      this.emit(ctx, discard ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
      return;
    }
    const op = assignOpName(token);
    if (!op) this.error(node, 'UNSUPPORTED_ASSIGN', 'unsupported compound assignment');
    this.emitLValue(ctx, node.left, node);
    this.compileExpr(node.right, ctx, null);
    this.emit(ctx, 'BINARY_ASSIGN_OPERATOR', { op }, node);
    if (discard) this.emit(ctx, 'POP', {}, node);
  }

  compileLocalVarDecl(ctx, decl) {
    if (!ts.isIdentifier(decl.name)) this.error(decl, 'UNSUPPORTED_DESTRUCTURING', 'destructuring is not supported');
    const name = decl.name.text;
    let binding = ctx.scope.bindings.get(name);
    if (!binding) binding = ctx.scope.bindLocal(name);
    if (this.exact && !decl.initializer) return;
    const kind = numericKindFromType(decl.type);
    if (decl.initializer) this.compileExpr(decl.initializer, ctx, kind);
    else this.emit(ctx, 'NIL_CONST', {}, decl);
    this.emit(ctx, 'VARIABLE_PUSH', { syms: [name], idx: binding.index >>> 0 }, decl.name);
    this.emit(ctx, 'ASSIGN_POP', {}, decl);
  }

  compileStmt(stmt, ctx) {
    if (ts.isBlock(stmt)) {
      for (const s of stmt.statements) this.compileStmt(s, ctx);
      return;
    }
    if (ts.isVariableStatement(stmt)) {
      for (const decl of stmt.declarationList.declarations) {
        this.compileLocalVarDecl(ctx, decl);
      }
      return;
    }
    if (ts.isExpressionStatement(stmt)) {
      const e = stmt.expression;
      const intrin = isIntrinsicCall(e);
      if (intrin && STATEMENT_INTRINSICS.has(intrin)) {
        this.compileIntrinsic(e, ctx, intrin, true);
        return;
      }
      if (ts.isBinaryExpression(e) &&
          (e.operatorToken.kind === ts.SyntaxKind.EqualsToken || assignOpName(e.operatorToken.kind))) {
        this.compileAssignmentExpr(e, ctx, true);
      } else {
        this.compileExpr(e, ctx, null);
        this.emit(ctx, 'POP', {}, stmt);
      }
      return;
    }
    if (ts.isReturnStatement(stmt)) {
      if (stmt.expression) this.compileExpr(stmt.expression, ctx, ctx.returnKind);
      else this.emit(ctx, 'VOID_CONST', {}, stmt);
      this.emit(ctx, 'SET_STATE', { mode: 1 }, stmt);
      return;
    }
    if (ts.isEmptyStatement(stmt) || ts.isInterfaceDeclaration(stmt) || ts.isTypeAliasDeclaration(stmt)) return;
    if (ts.isIfStatement(stmt)) {
      this.compileExpr(stmt.expression, ctx, null);
      const jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, stmt);
      this.compileStmt(stmt.thenStatement, ctx);
      if (stmt.elseStatement) {
        const jumpEnd = this.emit(ctx, 'JUMP', { target: 0 }, stmt);
        this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
        this.compileStmt(stmt.elseStatement, ctx);
        this.patchTarget(ctx, jumpEnd, ctx.instructions.length);
      } else {
        this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
      }
      return;
    }
    if (ts.isWhileStatement(stmt)) {
      const start = ctx.instructions.length;
      this.compileExpr(stmt.expression, ctx, null);
      const jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, stmt);
      this.compileStmt(stmt.statement, ctx);
      this.emit(ctx, 'JUMP', { target: start }, stmt);
      this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
      return;
    }
    if (ts.isForStatement(stmt)) {
      if (stmt.initializer) {
        if (ts.isVariableDeclarationList(stmt.initializer)) {
          for (const decl of stmt.initializer.declarations) this.compileLocalVarDecl(ctx, decl);
        } else {
          this.compileExpr(stmt.initializer, ctx, null);
          this.emit(ctx, 'POP', {}, stmt.initializer);
        }
      }
      const start = ctx.instructions.length;
      let jumpFalse = -1;
      if (stmt.condition) {
        this.compileExpr(stmt.condition, ctx, null);
        jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, stmt.condition);
      }
      this.compileStmt(stmt.statement, ctx);
      if (stmt.incrementor) {
        this.compileExpr(stmt.incrementor, ctx, null);
        this.emit(ctx, 'POP', {}, stmt.incrementor);
      }
      this.emit(ctx, 'JUMP', { target: start }, stmt);
      if (jumpFalse >= 0) this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
      return;
    }
    if (ts.isFunctionDeclaration(stmt)) {
      if (!stmt.name) this.error(stmt, 'UNSUPPORTED_FUNCTION', 'anonymous function declaration');
      const name = stmt.name.text;
      let binding = ctx.scope.bindings.get(name);
      if (!binding) binding = ctx.scope.bindLocal(name);
      const child = this.compileFunctionLike(stmt, ctx.scope, ctx, false);
      this.emitClosure(ctx, child, stmt);
      this.emit(ctx, 'VARIABLE_PUSH', { syms: [name], idx: binding.index >>> 0 }, stmt.name);
      this.emit(ctx, 'ASSIGN_POP', {}, stmt);
      return;
    }
    this.error(stmt, 'UNSUPPORTED_STATEMENT', 'unsupported statement kind');
  }
}


function assignOpName(kind) {
  switch (kind) {
    case ts.SyntaxKind.PlusEqualsToken: return '__add__';
    case ts.SyntaxKind.MinusEqualsToken: return '__sub__';
    case ts.SyntaxKind.AsteriskEqualsToken: return '__mul__';
    case ts.SyntaxKind.SlashEqualsToken: return '__div__';
    case ts.SyntaxKind.PercentEqualsToken: return '__mod__';
    case ts.SyntaxKind.AmpersandEqualsToken: return '__and__';
    case ts.SyntaxKind.BarEqualsToken: return '__or__';
    default: return null;
  }
}

function binaryOpName(kind) {
  switch (kind) {
    case ts.SyntaxKind.PlusToken: return '__add__';
    case ts.SyntaxKind.MinusToken: return '__sub__';
    case ts.SyntaxKind.AsteriskToken: return '__mul__';
    case ts.SyntaxKind.SlashToken: return '__div__';
    case ts.SyntaxKind.PercentToken: return '__mod__';
    case ts.SyntaxKind.AsteriskAsteriskToken: return '__pow__';
    case ts.SyntaxKind.AmpersandToken: return '__and__';
    case ts.SyntaxKind.BarToken: return '__or__';
    case ts.SyntaxKind.CaretToken: return '__xor__';
    case ts.SyntaxKind.LessThanLessThanToken: return '__lshift__';
    case ts.SyntaxKind.GreaterThanGreaterThanToken: return '__rshift__';
    case ts.SyntaxKind.EqualsEqualsToken: return '__eq__';
    case ts.SyntaxKind.EqualsEqualsEqualsToken: return '__eq__';
    case ts.SyntaxKind.ExclamationEqualsToken: return '__ne__';
    case ts.SyntaxKind.ExclamationEqualsEqualsToken: return '__ne__';
    case ts.SyntaxKind.LessThanToken: return '__lt__';
    case ts.SyntaxKind.LessThanEqualsToken: return '__le__';
    case ts.SyntaxKind.GreaterThanToken: return '__gt__';
    case ts.SyntaxKind.GreaterThanEqualsToken: return '__ge__';
    default: return null;
  }
}

function memberName(node) {
  if (ts.isIdentifier(node)) return node.text;
  if (ts.isStringLiteral(node) || ts.isNoSubstitutionTemplateLiteral(node)) return node.text;
  if (ts.isNumericLiteral(node)) return node.text;
  return node.getText ? node.getText() : String(node);
}

function collectSymbols(frame, symbols) {
  if (frame.source) symbols.add(frame.source);
  for (const p of frame.params) symbols.add(p.name);
  for (const c of frame.captured) symbols.add(c.name);
  for (const ins of frame.instructions) {
    for (const value of Object.values(ins.operands)) {
      if (typeof value === 'string') symbols.add(value);
      else if (Array.isArray(value)) {
        for (const item of value) if (typeof item === 'string') symbols.add(item);
      }
    }
    if (ins.child) collectSymbols(ins.child, symbols);
  }
}

export function lowerModule(sourceFile, fileLabel, sourceName, options = {}) {
  const lowerer = new Lowerer(sourceFile, fileLabel, sourceName, options);
  return lowerer.run();
}
