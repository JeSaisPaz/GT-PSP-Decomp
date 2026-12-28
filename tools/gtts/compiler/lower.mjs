// Lower a checked TypeScript subset to an Adhoc v12 ModuleIR.
import { ts, CompileError, diagAtNode, makeDiagnostic } from './subset.mjs';
import { OPCODES } from '../../adhoc/lib/opcodes.mjs';
import { MEMBERS, RESERVED } from './members.mjs';
import { sharedVariables } from './shared.mjs';
import { compileStdCall, kindOf, callStd, globalName, CONSTANTS } from './std.mjs';
import { languageMethods, bindingNames, isFractionLiteral } from './lang.mjs';
import { placeMethods, isSimple } from './places.mjs';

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
  // `own` is the name the VM keeps it under, where that differs from the one written.
  bindStatic(name, index, own = name) {
    const binding = { kind: 'static', index, name: own };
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
    const binding = { kind: 'captured', index, name, boxed: fromScope.bindings.get(name).boxed };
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
            return currentScope.bindExternal(moduleBinding.name);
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
    this.holds = 0;  // values stored by compileHeld, each under its own name
    this.classes = new Map();  // name -> { base, parameters of its constructor, whether it has one }
    this.declared = new Map();  // declaration -> binding, for those bound when their block begins
    this.warnings = [];
    this.library = Boolean(options.module?.startsWith('gtts:'));
    this.chain = null;  // the exits of the `?.` chain being compiled
    this.memberUses = [];
    this.memberNames = new Set();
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
    if (opName === 'ATTRIBUTE_EVAL' || opName === 'ATTRIBUTE_PUSH') {
      if (operands.syms.length === 1) this.memberUses.push({ name: operands.syms[0], node });
    } else if (opName === 'ATTRIBUTE_DEFINE') {
      this.memberNames.add(operands.sym);
    } else if (opName === 'METHOD_DEFINE') {
      this.memberNames.add(operands.name);
    } else if (opName === 'STRING_CONST') {
      this.memberNames.add(operands.str);
    }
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
    const { statements } = this.sourceFile;
    if (this.exact) {
      for (const stmt of statements) if (!isExactMarker(stmt)) this.compileModuleStatement(stmt, rootCtx);
    } else {
      this.data = this.sourceFile.statements.some((st) => ts.isImportDeclaration(st) && st.moduleSpecifier.text === 'gtts:data');
      this.shared = sharedVariables(this.sourceFile, this.options.checker);
      for (const write of this.shared.values()) {
        if (write) {
          this.warn(write, 'CHANGED_VARIABLE', `a function written inside uses '${write.text}': in mods built with GT Beyond 0.3.0 or older ` +
            'it kept the value from before this line, this build gives it the new one');
        }
      }
      // As in TypeScript, a name of the file may be used above the line that declares it, and its
      // functions are all there before the first statement runs.
      for (const stmt of statements) {
        const names = ts.isVariableStatement(stmt)
          ? stmt.declarationList.declarations.flatMap(bindingNames).map((d) => d.name)
          : ts.isFunctionDeclaration(stmt) || ts.isClassDeclaration(stmt) ? [stmt.name] : [];
        for (const name of names) {
          if (name && ts.isIdentifier(name) && !hasDeclareModifier(stmt)) {
            this.moduleScope.bindStatic(name.text, this.rootStaticNext++);
          }
        }
      }
      const order = (stmt) => (ts.isImportDeclaration(stmt) ? 0 : ts.isFunctionDeclaration(stmt) ? 1 : 2);
      const sorted = [...statements].sort((a, b) => order(a) - order(b));
      const later = this.options.deferTop ? sorted.filter((stmt) => isTopCode(stmt)) : [];
      for (const stmt of sorted) if (!later.includes(stmt)) this.compileModuleStatement(stmt, rootCtx);
      if (this.options.deferTop) this.compileDeferred(later, rootCtx);
      this.checkMembers(rootCtx);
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
      stack: 16,  // of a mod: verify.mjs counts it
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

  // gtts:std is not there while the game loads a mod, so top-level code that may need it runs when main()
  // starts: the variables are nil until then, and are set in the order they are written.
  compileDeferred(statements, rootCtx) {
    for (const declaration of statements.filter(ts.isVariableStatement)
      .flatMap((stmt) => [...stmt.declarationList.declarations]).flatMap(bindingNames)) {
      const name = declaration.name.text;
      this.emit(rootCtx, 'STATIC_DEFINE', { sym: name }, declaration);
      this.emit(rootCtx, 'NIL_CONST', {}, declaration);
      this.emit(rootCtx, 'VARIABLE_PUSH', { syms: [name, name], idx: 0 }, declaration);
      this.emit(rootCtx, 'ASSIGN_POP', {}, declaration);
    }
    const body = (ctx) => {
      ctx.moduleInit = true;
      this.hoist(ctx, statements.filter((stmt) => !ts.isVariableStatement(stmt)));
      for (const stmt of statements) {
        if (!ts.isVariableStatement(stmt)) {
          this.compileStmt(stmt, ctx);
          continue;
        }
        for (const declaration of stmt.declarationList.declarations) {
          const value = () => (declaration.initializer ? this.compileValue(declaration.initializer, ctx, numericKindFromType(declaration.type))
            : this.emit(ctx, 'NIL_CONST', {}, declaration));
          if (ts.isIdentifier(declaration.name)) this.bindName(ctx, declaration, value);
          else {
            value();
            this.bindPattern(ctx, declaration.name, this.keep(ctx, declaration));
          }
        }
      }
    };
    const child = this.compileFunctionLike(this.sourceFile, this.moduleScope, rootCtx, false, false, { parameters: [], body });
    this.emit(rootCtx, 'FUNCTION_DEFINE', { name: TOP_LEVEL }, null, child);
  }

  // The game's loader skips a mod that uses any other member (members.mjs). An unsafe mod the player
  // allows is not checked; gtts:data scripts run at build only.
  checkMembers(rootCtx) {
    if (this.options.unsafe || this.data) return;
    const read = [];
    // A field of a gtts type belongs to the function that answers it: the loader judges that one.
    const from = (node, test) => node.name && this.options.checker.getSymbolAtLocation(node.name)?.declarations?.some((d) => test(d.getSourceFile()));
    const ofLibrary = (node) => from(node, (file) => file.fileName.endsWith('/api/gtts.d.ts'));
    for (const { name, node } of this.memberUses) {
      if (ofLibrary(node)) continue;
      if (RESERVED.has(name)) this.error(node, 'UNSUPPORTED_MEMBER', `'${name}' is a reserved name; call it something else`);
      if (!this.memberNames.has(name) && !MEMBERS.has(name)) {
        // A field of an interface of the mod's own, which it reads from a JSON text: the loader takes the names
        // of members from the script's texts, so the name becomes one.
        if (from(node, (file) => file === this.sourceFile)) {
          this.memberNames.add(name);
          read.push(name);
          continue;
        }
        this.error(node, 'UNSUPPORTED_MEMBER', `'.${name}' is not available to a mod: of a list there are push, pop and length, ` +
          'of an object the members its class or literal declares; texts and numbers have none');
      }
    }
    if (read.length === 0) return;
    // A list of them, which nothing uses: the optimizer drops a text of its own.
    this.emit(rootCtx, 'ARRAY_CONST', { count: read.length }, null);
    for (const name of read) {
      this.emit(rootCtx, 'STRING_CONST', { str: name }, null);
      this.emit(rootCtx, 'ARRAY_PUSH', {}, null);
    }
    this.emit(rootCtx, 'POP', {}, null);
  }

  // The VM keeps a number, text or truth in an object of its own, which an assignment to a member or
  // item writes into, while `push`, a list literal and a first write to a field put the source's
  // object there: `l.push(a); l[0] = 5` would change `a`. So what goes into a member or item is a copy
  // (an item read is one already), and so is a member read that something else keeps.

  // Whether `node`, a number, text or truth, may be an object something else holds.
  shares(node) {
    while (ts.isParenthesizedExpression(node) || ts.isAsExpression(node) || ts.isTypeAssertionExpression(node) ||
           ts.isNonNullExpression(node) || ts.isSatisfiesExpression(node)) {
      node = node.expression;
    }
    if (ts.isElementAccessExpression(node)) return this.readsMember(node);
    if (ts.isLiteralExpression(node) || ts.isPrefixUnaryExpression(node) ||
        node.kind === ts.SyntaxKind.TrueKeyword || node.kind === ts.SyntaxKind.FalseKeyword ||
        node.kind === ts.SyntaxKind.NullKeyword) {
      return false;
    }
    if (ts.isBinaryExpression(node)) {
      const token = node.operatorToken.kind;
      if (token === ts.SyntaxKind.AmpersandAmpersandToken || token === ts.SyntaxKind.BarBarToken ||
          token === ts.SyntaxKind.QuestionQuestionToken || isAssignment(token)) {
        return this.primitive(node);
      }
      return false;
    }
    return this.primitive(node);
  }

  primitive(node) {
    const type = this.options.checker.getTypeAtLocation(node);
    const value = ts.TypeFlags.NumberLike | ts.TypeFlags.StringLike | ts.TypeFlags.BooleanLike |
      ts.TypeFlags.Null | ts.TypeFlags.Undefined | ts.TypeFlags.Any | ts.TypeFlags.Unknown;
    // `int` and `float` are numbers with a mark: `number & {...}`.
    const is = (t) => (t.isIntersection() ? t.types.some(is) : Boolean(t.flags & value));
    return (type.isUnion() ? type.types : [type]).every(is);
  }

  // Whether `node` hands on the object of a member.
  readsMember(node) {
    while (ts.isParenthesizedExpression(node) || ts.isAsExpression(node) || ts.isTypeAssertionExpression(node) ||
           ts.isNonNullExpression(node) || ts.isSatisfiesExpression(node)) {
      node = node.expression;
    }
    if (ts.isPropertyAccessExpression(node)) return this.primitive(node);
    // An item of a list is read as a copy, one of a map is not.
    if (ts.isElementAccessExpression(node)) {
      return !this.library && !['list', 'text'].includes(kindOf(this.options.checker, node.expression)) && this.primitive(node);
    }
    if (ts.isConditionalExpression(node)) return this.readsMember(node.whenTrue) || this.readsMember(node.whenFalse);
    if (ts.isBinaryExpression(node)) {
      const token = node.operatorToken.kind;
      if (token === ts.SyntaxKind.AmpersandAmpersandToken || token === ts.SyntaxKind.BarBarToken ||
          token === ts.SyntaxKind.QuestionQuestionToken) {
        return this.readsMember(node.left) || this.readsMember(node.right);
      }
    }
    return false;
  }

  // What `push` leaves on the stack, in an object of its own: an item of a list is read as a copy.
  emitCopy(ctx, node, push) {
    this.emit(ctx, 'ARRAY_CONST', { count: 1 }, node);
    push();
    this.emit(ctx, 'ARRAY_PUSH', {}, node);
    this.keep(ctx, node)();
    this.emit(ctx, 'INT_CONST', { val: 0 }, node);
    this.emit(ctx, 'ELEMENT_EVAL', {}, node);
  }

  // A value that goes into a member or item.
  compileSlot(node, ctx, expectedKind = null) {
    const value = () => this.compileApart(node, ctx, expectedKind);
    if (!this.exact && !this.library) this.warnShared(node, true);
    if (!this.exact && this.shares(node)) this.emitCopy(ctx, node, value);
    else value();
  }

  // A value that a variable, parameter or caller keeps.
  compileValue(node, ctx, expectedKind = null) {
    const value = () => this.compileApart(node, ctx, expectedKind);
    if (!this.exact && !this.library) this.warnShared(node, false);
    if (!this.exact && this.readsMember(node)) this.emitCopy(ctx, node, value);
    else value();
  }

  // Where the variable of `binding` itself is read and written.
  slotOf(binding, ctx, name = binding.name) {
    return this.isNamedRef(binding, ctx, name) ? { syms: [binding.name, binding.name], idx: 0 }
      : { syms: [name], idx: binding.index >>> 0 };
  }

  // The variable becomes a list of one, holding what `value` pushes.
  emitBox(ctx, binding, node, value) {
    this.emit(ctx, 'ARRAY_CONST', { count: 1 }, node);
    value();
    this.emit(ctx, 'ARRAY_PUSH', {}, node);
    this.emit(ctx, 'VARIABLE_PUSH', this.slotOf(binding, ctx), node);
    this.emit(ctx, 'ASSIGN_POP', {}, node);
    binding.boxed = true;
  }

  // Stores the value on the stack under a name no script can write, and returns what loads it.
  keep(ctx, node) {
    const name = '#' + this.holds++;
    let syms = [name];
    let idx = 0;
    // A function keeps it in a slot of its own; the top level names it, as it does its variables.
    if (ctx.kind === 'function') {
      idx = ctx.scope.nextLocal++;
    } else {
      syms = [name, name];
      this.emit(ctx, 'STATIC_DEFINE', { sym: name }, node);
    }
    this.emit(ctx, 'VARIABLE_PUSH', { syms, idx }, node);
    this.emit(ctx, 'ASSIGN_POP', {}, node);
    return () => this.emit(ctx, 'VARIABLE_EVAL', { syms, idx }, node);
  }

  // `load() == null ? whenNil() : otherwise()`
  unlessNil(ctx, node, load, whenNil, otherwise = load) {
    load();
    this.emit(ctx, 'NIL_CONST', {}, node);
    this.emit(ctx, 'BINARY_OPERATOR', { op: '__eq__' }, node);
    this.either(ctx, node, whenNil, otherwise);
  }

  // With a condition on the stack, one of two.
  either(ctx, node, then, otherwise) {
    const jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, node);
    then();
    const jumpEnd = this.emit(ctx, 'JUMP', { target: 0 }, node);
    this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
    otherwise();
    this.patchTarget(ctx, jumpEnd, ctx.instructions.length);
  }

  // A new variable of the block being compiled.
  declare(ctx, name, node) {
    if (ctx.kind !== 'module') return ctx.scope.bindLocal(name);
    // The top level has no slots: its variables are the module's, found by name.
    const own = ctx.scope.bindings.has(name) ? name + '#' + this.holds++ : name;
    this.emit(ctx, 'STATIC_DEFINE', { sym: own }, node);
    return ctx.scope.bindStatic(name, this.rootStaticNext++, own);
  }

  // What a block declares ends with it; a `var` stays.
  scoped(ctx, body) {
    if (this.exact) {
      body();
      return;
    }
    const outer = ctx.scope.bindings;
    ctx.scope.bindings = new Map(outer);
    body();
    for (const [name, binding] of ctx.scope.bindings) if (binding.isVar) outer.set(name, binding);
    ctx.scope.bindings = outer;
  }

  // What has to exist when a block begins: its functions, which can be called above their lines, and the shared
  // variables, which closures made before the declaration copy.
  hoist(ctx, statements) {
    const bind = (declaration, isVar = false) => {
      if (this.declared.has(declaration)) return;
      const binding = this.declare(ctx, declaration.name.text, declaration);
      binding.isVar = isVar;
      this.declared.set(declaration, binding);
      if (this.shared.has(declaration)) {
        this.emitBox(ctx, binding, declaration, () => this.emit(ctx, 'NIL_CONST', {}, declaration));
      }
    };
    // A `var` of a block inside is this one's, too.
    const variables = (node, own) => {
      if (ts.isFunctionLike(node)) return;
      if (ts.isVariableDeclarationList(node)) {
        const isVar = !(node.flags & (ts.NodeFlags.Let | ts.NodeFlags.Const));
        if (own || isVar) for (const decl of node.declarations.flatMap(bindingNames)) if (this.shared.has(decl)) bind(decl, isVar);
      }
      ts.forEachChild(node, (child) => variables(child, own && ts.isVariableStatement(node)));
    };
    const functions = statements.filter((stmt) => ts.isFunctionDeclaration(stmt) && stmt.name);
    for (const stmt of functions) bind(stmt);
    for (const stmt of statements) variables(stmt, true);
    for (const stmt of functions) {
      this.emitClosure(ctx, this.compileFunctionLike(stmt, ctx.scope, ctx, false), stmt);
      this.emitLValue(ctx, stmt.name, stmt);
      this.emit(ctx, 'ASSIGN_POP', {}, stmt);
    }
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
    if (decl.initializer) this.compileValue(decl.initializer, ctx, kind);
    else this.emit(ctx, 'NIL_CONST', {}, decl);
    if (this.isNamedRef(binding, ctx, nameNode.text)) {
      this.emit(ctx, 'VARIABLE_PUSH', { syms: [binding.name, binding.name], idx: 0 }, nameNode);
    } else {
      this.emit(ctx, 'VARIABLE_PUSH', { syms: [nameNode.text], idx: binding.index >>> 0 }, nameNode);
    }
    this.emit(ctx, discard ? 'ASSIGN_POP' : 'ASSIGN', {}, decl);
  }

  compileModuleStatement(stmt, ctx) {
    if (stmt.kind === ts.SyntaxKind.ExportDeclaration) return;
    if (ts.isInterfaceDeclaration(stmt) || ts.isTypeAliasDeclaration(stmt)) return;
    // Enum members are the constants they name (lang.mjs).
    if (hasDeclareModifier(stmt) || ts.isEnumDeclaration(stmt)) return;
    if (ts.isImportDeclaration(stmt)) {
      this.compileImport(stmt, ctx);
      return;
    }
    if (ts.isVariableStatement(stmt)) {
      for (const decl of stmt.declarationList.declarations) {
        if (!ts.isIdentifier(decl.name)) {
          if (!decl.initializer) this.error(decl, 'UNSUPPORTED_DESTRUCTURING', 'give the value to take apart');
          this.compileValue(decl.initializer, ctx);
          this.bindPattern(ctx, decl.name, this.keep(ctx, decl));
          continue;
        }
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
      const prologue = this.options.deferTop && name === 'main' && ((inner) => {
        this.emit(inner, 'VARIABLE_EVAL', { syms: [TOP_LEVEL, TOP_LEVEL], idx: 0 }, stmt);
        this.emit(inner, 'CALL', { nargs: 0 }, stmt);
        this.emit(inner, 'POP', {}, stmt);
      });
      const child = this.compileFunctionLike(stmt, this.moduleScope, ctx, false, false, { prologue });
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

  // The game's VM frees a value that nothing but its stack holds as soon as a member or item of it
  // is read, and then reads the freed memory: `f().ok` crashes where `const r = f(); r.ok` does not.
  // So such a value is first stored under a name no script can write, as that `const` would be.
  // Exact form is the game's own code and stays as written.
  compileHeld(node, ctx) {
    this.compileExpr(node, ctx, null);
    if (this.exact || !this.unheld(node)) return;
    this.keep(ctx, node)();
  }

  // Whether the value of `node` may be held by nothing but the VM's stack. A variable holds its
  // value, and an object or array its members and items; anything computed holds nothing.
  unheld(node) {
    while (ts.isParenthesizedExpression(node) || ts.isAsExpression(node) || ts.isTypeAssertionExpression(node) ||
           ts.isNonNullExpression(node) || ts.isSatisfiesExpression(node)) {
      node = node.expression;
    }
    if (ts.isIdentifier(node) || node.kind === ts.SyntaxKind.ThisKeyword) return false;
    // A text's character is made when it is read.
    if (ts.isElementAccessExpression(node)) return !this.exact && kindOf(this.options.checker, node.expression) === 'text';
    // A length or size is computed.
    if (ts.isPropertyAccessExpression(node)) {
      return (node.name.text === 'length' && this.attributeName(node) === 'size') ||
        (!this.exact && node.name.text === 'size' && ['map', 'set'].includes(kindOf(this.options.checker, node.expression)));
    }
    if (ts.isConditionalExpression(node)) return this.unheld(node.whenTrue) || this.unheld(node.whenFalse);
    if (ts.isBinaryExpression(node)) {
      const token = node.operatorToken.kind;
      // An assignment's value is held by its target.
      if (token === ts.SyntaxKind.EqualsToken || assignOpName(token)) return false;
      if (token === ts.SyntaxKind.AmpersandAmpersandToken || token === ts.SyntaxKind.BarBarToken) {
        return this.unheld(node.left) || this.unheld(node.right);
      }
    }
    return true;
  }

  // The game's arrays and strings count their items in `size`.
  attributeName(node) {
    const checker = this.options.checker;
    if (node.name.text === 'length' && checker) {
      const type = checker.getTypeAtLocation(node.expression);
      if (checker.isArrayType(type) || (!this.exact && checker.isTupleType(type)) || type.flags & ts.TypeFlags.StringLike) return 'size';
    }
    return node.name.text;
  }

  compileClass(node, ctx) {
    const name = node.name.text;
    const slot = this.rootStaticNext++;
    this.moduleScope.bindStatic(name, slot);
    const bases = [];
    for (const clause of node.heritageClauses || []) {
      if (clause.token !== ts.SyntaxKind.ExtendsKeyword) continue;
      for (const t of clause.types) {
        if (ts.isIdentifier(t.expression)) bases.push(t.expression.text);
      }
    }
    const base = bases[0] ?? null;
    if (!bases.length) bases.push('System', 'Object', 'System::Object');
    const info = this.exact ? null : this.describeClass(node, name, base);
    this.emit(ctx, 'CLASS_DEFINE', { name, bases }, node);
    for (const member of node.members) {
      if (ts.isPropertyDeclaration(member)) {
        const pname = memberName(member.name);
        if (member.initializer && !info?.fields.includes(member)) {
          this.compileExpr(member.initializer, ctx, numericKindFromType(member.type));
        } else {
          this.emit(ctx, 'NIL_CONST', {}, member);
        }
        this.emit(ctx, 'ATTRIBUTE_DEFINE', { sym: pname }, member);
        this.rootStaticNext++;
      } else if (ts.isConstructorDeclaration(member)) {
        // A parameter property is a field of the class like any other.
        for (const parameter of info ? member.parameters.filter((p) => p.modifiers?.length) : []) {
          this.emit(ctx, 'NIL_CONST', {}, parameter);
          this.emit(ctx, 'ATTRIBUTE_DEFINE', { sym: parameter.name.text }, parameter);
          this.rootStaticNext++;
        }
        const body = info && ((inner) => this.compileConstructorBody(member, info, inner));
        this.compileMethod('__init__', member, member.parameters, ctx, info, body);
      } else if (ts.isMethodDeclaration(member)) {
        this.compileMethod(memberName(member.name), member, member.parameters, ctx, info);
      } else if (ts.isAccessor(member)) {
        this.error(member, 'UNSUPPORTED_CLASS_MEMBER', 'get and set accessors are not supported; write a method');
      } else {
        this.error(member, 'UNSUPPORTED_CLASS_MEMBER', 'unsupported class member');
      }
    }
    // A class without a constructor gets one when it has fields to make: it runs the base's first,
    // with the parameters that one takes.
    if (info && info.fields.length && !node.members.some(ts.isConstructorDeclaration)) {
      this.compileMethod('__init__', node, info.parameters, ctx, info, (inner) => {
        if (this.classes.get(info.base)?.constructs) {
          this.emitSuper(inner, '__init__', node);
          for (const parameter of info.parameters) this.loadIdentifier(inner, parameter.name.text, node);
          this.emit(inner, 'CALL', { nargs: info.parameters.length }, node);
          this.emit(inner, 'POP', {}, node);
        }
        this.emitFields(info.fields, inner);
      });
    }
    this.emit(ctx, 'LEAVE', { a: 2, b: 1 }, node);
    this.emit(ctx, 'SET_STATE', { mode: 0 }, node);
    this.hadClass = true;
  }

  // What a class of a mod is, for itself and for those that extend it. `fields` are those whose
  // initializer is not a constant: TypeScript evaluates it for every instance, so the constructor
  // does, where the game would evaluate it once when the class is defined.
  describeClass(node, name, base) {
    const parent = base === null ? null : this.classes.get(base);
    if (base !== null && !parent) this.error(node, 'UNSUPPORTED_BASE', `${base} must be a class declared above ${name} in this file`);
    const fields = node.members.filter((m) => ts.isPropertyDeclaration(m) && m.initializer && !isConstant(m.initializer));
    for (const member of node.members) {
      if (member.modifiers?.some((m) => m.kind === ts.SyntaxKind.StaticKeyword)) {
        this.error(member, 'UNSUPPORTED_STATIC', 'static members are not supported; use a variable or a function of the file');
      }
    }
    const own = node.members.find(ts.isConstructorDeclaration);
    const parameters = own ? [...own.parameters] : (parent?.parameters ?? []);
    const info = { base, parameters, fields, constructs: Boolean(own || fields.length || parent?.constructs) };
    this.classes.set(name, info);
    return info;
  }

  // The fields made in every instance, and `this.x = x` for each parameter that declares a property.
  emitFields(fields, ctx) {
    for (const field of fields) {
      // An initializer does not see the constructor's parameters.
      const { bindings } = ctx.scope;
      ctx.scope.bindings = new Map([['self', bindings.get('self')]]);
      this.compileSlot(field.initializer, ctx, numericKindFromType(field.type));
      ctx.scope.bindings = bindings;
      this.loadIdentifier(ctx, 'self', field);
      this.emit(ctx, 'ATTRIBUTE_PUSH', { syms: [memberName(field.name)] }, field);
      this.emit(ctx, 'ASSIGN_POP', {}, field);
    }
  }

  compileConstructorBody(ctor, info, ctx) {
    const isSuper = (stmt) => ts.isExpressionStatement(stmt) && ts.isCallExpression(stmt.expression) &&
      stmt.expression.expression.kind === ts.SyntaxKind.SuperKeyword;
    const begin = () => {
      for (const parameter of ctor.parameters) {
        if (!parameter.modifiers?.length) continue;
        const name = parameter.name.text;
        const load = () => this.loadIdentifier(ctx, name, parameter);
        if (this.primitive(parameter)) this.emitCopy(ctx, parameter, load);
        else load();
        this.loadIdentifier(ctx, 'self', parameter);
        this.emit(ctx, 'ATTRIBUTE_PUSH', { syms: [name] }, parameter);
        this.emit(ctx, 'ASSIGN_POP', {}, parameter);
      }
      this.emitFields(info.fields, ctx);
    };
    const statements = ctor.body.statements;
    if (info.base !== null && !statements.some(isSuper)) {
      this.error(ctor, 'UNSUPPORTED_SUPER', 'call super(...) as a statement of the constructor itself, not inside a block');
    }
    if (info.base === null) begin();
    this.hoist(ctx, statements);
    for (const stmt of statements) {
      this.compileStmt(stmt, ctx);
      if (info.base !== null && isSuper(stmt)) begin();
    }
  }

  // The base class's method `name`, as the game's scripts call it.
  emitSuper(ctx, name, node) {
    this.emit(ctx, 'VARIABLE_EVAL', { syms: ['__super__', name, '__super__::' + name], idx: 0 }, node);
  }

  compileMethod(name, node, parameters, ctx, info, body = null) {
    const child = this.compileFunctionLike(node, ctx.scope, ctx, true, false, { parameters, body, base: info?.base });
    this.emitParamDefaults(parameters, ctx, node);
    this.emit(ctx, 'METHOD_DEFINE', { name }, node, child);
    this.rootStaticNext++;
  }

  compileFunction(fn, parentScope, outerCtx) {
    return this.compileFunctionLike(fn, parentScope, outerCtx, false);
  }

  // `extra` gives a method its parameters, its body when that is more than the node's, and its base class.
  compileFunctionLike(node, parentScope, outerCtx, isMethod, raw = false, extra = {}) {
    const scope = new Scope('function', parentScope, this.moduleScope);
    const patterns = [];  // parameters taken apart: [declaration, hidden name]
    if (isMethod) scope.bindLocal('self', 0);
    let parameters = [...(extra.parameters ?? node.parameters)];
    // In the game's frames slot 0 is `self` and arguments count from 1.
    scope.nextLocal = 1;
    // The decompiler lists a raw define's `self` as a parameter; it is not an argument.
    if (this.exact && raw && parameters[0]?.name.text === 'self') {
      scope.bindLocal('self', 0);
      parameters = parameters.slice(1);
    }
    for (const param of parameters) {
      if (!ts.isIdentifier(param.name) && this.exact) {
        this.error(param, 'UNSUPPORTED_DESTRUCTURING', 'destructuring parameters are not supported');
      }
      if (param.dotDotDotToken && !this.exact) {
        this.error(param, 'UNSUPPORTED_REST', 'rest parameters are not supported; take a list');
      }
      const name = ts.isIdentifier(param.name) ? param.name.text : '#p' + this.holds++;
      if (!ts.isIdentifier(param.name)) patterns.push([param, name]);
      const index = scope.nextLocal++;
      scope.bindLocal(name, index);
      scope.params.push([name, index]);
    }
    const bodyBlock = node.body && ts.isBlock(node.body) ? node.body : null;
    if (bodyBlock && this.exact) {
      for (const stmt of bodyBlock.statements) {
        if (ts.isFunctionDeclaration(stmt) && stmt.name && !scope.bindings.has(stmt.name.text)) {
          scope.bindLocal(stmt.name.text);
        }
      }
    }
    const returnKind = numericKindFromType(node.type);
    // `super` is only the method's own: a function inside it has a ctx without one.
    const ctx = { instructions: [], scope, kind: 'function', returnKind, base: extra.base ?? null };
    // The `?.` chain the function is written in is not its own.
    const chain = this.chain;
    this.chain = null;
    if (!this.exact) {
      for (const param of parameters) {
        if (!ts.isIdentifier(param.name) || !this.shared.has(param)) continue;
        const binding = scope.bindings.get(param.name.text);
        const load = () => this.loadIdentifier(ctx, param.name.text, param, true);
        this.emitBox(ctx, binding, param, this.primitive(param) ? () => this.emitCopy(ctx, param, load) : load);
      }
      for (const param of parameters) {
        if (!ts.isIdentifier(param.name) || !param.initializer) continue;
        // A constant is the VM's own default for what the call leaves out, not for an undefined it gives. Where null is
        // a value of its own, the two cannot be told apart.
        const type = param.type && this.options.checker.getTypeFromTypeNode(param.type);
        if (isConstant(param.initializer) && (this.library || (type?.isUnion() ? type.types : [type]).some((t) => t && t.flags & NULLABLE))) continue;
        this.loadIdentifier(ctx, param.name.text, param);
        this.emit(ctx, 'NIL_CONST', {}, param);
        this.emit(ctx, 'BINARY_OPERATOR', { op: '__eq__' }, param);
        const given = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, param);
        this.compileExpr(param.initializer, ctx, numericKindFromType(param.type));
        this.emitLValue(ctx, param.name, param);
        this.emit(ctx, 'ASSIGN_POP', {}, param);
        this.patchTarget(ctx, given, ctx.instructions.length);
      }
      for (const [param, hidden] of patterns) {
        let load = () => this.loadIdentifier(ctx, hidden, param);
        if (param.initializer) {
          const given = load;
          this.unlessNil(ctx, param, given, () => this.compileValue(param.initializer, ctx), given);
          load = this.keep(ctx, param);
        }
        this.bindPattern(ctx, param.name, load);
      }
      if (bodyBlock && !extra.body) this.hoist(ctx, bodyBlock.statements);
    }
    if (extra.prologue) extra.prologue(ctx);
    if (extra.body) {
      extra.body(ctx);
    } else if (node.body && ts.isBlock(node.body)) {
      for (const stmt of node.body.statements) this.compileStmt(stmt, ctx);
    } else if (node.body) {
      this.compileValue(node.body, ctx, returnKind);
      this.emit(ctx, 'SET_STATE', { mode: 1 }, node.body);
    }
    this.chain = chain;
    const instrs = ctx.instructions;
    const last = instrs[instrs.length - 1];
    // Behind a last `if (x) return;` the function goes on.
    const returns = last && last.op === OP.SET_STATE && last.operands.mode === 1 &&
      !instrs.some((ins) => ins.operands.target === instrs.length);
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
      stack: 16,  // of a mod: verify.mjs counts it
      local: Math.max(isMethod ? 1 : 0, scope.nextLocal),
      static: numberStatics(ctx.instructions),
      instructions: ctx.instructions,
    };
  }

  // `raw` loads the variable itself: of a shared one, the list that holds its value.
  loadIdentifier(ctx, name, node, raw = false) {
    const binding = ctx.scope.resolve(name, ctx.scope);
    if (!binding) {
      this.error(node, 'UNKNOWN_VARIABLE', ['Math', 'Object', 'Array', 'Number', 'String'].includes(name)
        ? `'${name}' is only for calls such as ${name}.name(...)` : "unknown variable '" + name + "'");
    }
    if (binding.kind === 'gtts') {
      // At a mod's top level, which the game runs while requiring it, the call faults the VM.
      if (ctx.kind === 'module') {
        this.error(node, 'GTTS_AT_TOP_LEVEL', `use '${name}' inside a function (for example main), not at the top level`);
      }
      this.emit(ctx, 'VARIABLE_EVAL', { syms: [...binding.path, binding.path.join('::')], idx: 0 }, node);
    } else {
      this.emit(ctx, 'VARIABLE_EVAL', this.slotOf(binding, ctx, name), node);
      if (binding.boxed && !raw) {
        this.emit(ctx, 'INT_CONST', { val: 0 }, node);
        this.emit(ctx, 'ELEMENT_EVAL', {}, node);
      }
    }
    return binding;
  }

  emitParamDefaults(parameters, ctx, node) {
    for (const param of parameters || []) {
      // The definition's defaults are evaluated once, there; any but a constant is the function's to give.
      if (param.initializer && ts.isIdentifier(param.name) && (this.exact || isConstant(param.initializer))) {
        this.compileExpr(param.initializer, ctx, null);
      } else this.emit(ctx, 'NIL_CONST', {}, node);
    }
  }

  emitClosure(ctx, child, node) {
    this.emitParamDefaults(node && node.parameters, ctx, node);
    for (const cap of child.captured) this.loadIdentifier(ctx, cap.name, node, true);
    this.emit(ctx, 'FUNCTION_CONST', {}, node, child);
  }

  emitNumericLiteral(ctx, node, kind) {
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
    const k = kind || (isFractionLiteral(node) ? 'double' : 'int');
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
    // The library's own mod-form modules may read a name of the game; its slot is numbered like the others.
    if (!this.exact && !((name === '__var' || name === '__eval') && this.moduleName.startsWith('gtts:')) &&
        !(name === '__var' && this.options.part)) {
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

  // `a?.b.c`: from the first `?.` whose value is null, the whole chain is null.
  compileChain(node, ctx, expectedKind) {
    const exits = this.chain = [];
    this.compileExpr(node, ctx, expectedKind);
    this.chain = null;
    if (!exits.length) return;
    const end = this.emit(ctx, 'JUMP', { target: 0 }, node);
    for (const exit of exits) this.patchTarget(ctx, exit, ctx.instructions.length);
    this.emit(ctx, 'NIL_CONST', {}, node);
    this.patchTarget(ctx, end, ctx.instructions.length);
  }

  // After the value `?.` is written behind.
  optional(ctx, node, token) {
    if (!token || !this.chain) return;
    const load = this.keep(ctx, node);
    load();
    this.emit(ctx, 'NIL_CONST', {}, node);
    this.emit(ctx, 'BINARY_OPERATOR', { op: '__eq__' }, node);
    const some = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, node);
    this.chain.push(this.emit(ctx, 'JUMP', { target: 0 }, node));
    this.patchTarget(ctx, some, ctx.instructions.length);
    load();
  }

  // An argument or index inside a chain has chains of its own.
  compileApart(node, ctx, expectedKind = null) {
    const chain = this.chain;
    this.chain = null;
    this.compileExpr(node, ctx, expectedKind);
    this.chain = chain;
  }

  compileExpr(node, ctx, expectedKind = null) {
    if (!this.exact && !this.chain && ts.isOptionalChain(node)) return this.compileChain(node, ctx, expectedKind);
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
      if (!this.exact && !ctx.scope.resolve(node.text, ctx.scope)) {
        if (node.text === 'undefined') return void this.emit(ctx, 'NIL_CONST', {}, node);
        if (node.text === 'NaN' || node.text === 'Infinity') return void this.emitNumber(ctx, Number(node.text), node);
      }
      if (node.text === 'undefined') this.error(node, 'UNSUPPORTED_VALUE', 'undefined is not supported; write null');
      this.loadIdentifier(ctx, node.text, node);
      return;
    }
    if (ts.isArrayLiteralExpression(node)) {
      this.compileList([...node.elements], ctx, node);
      return;
    }
    if (ts.isObjectLiteralExpression(node)) {
      if (!this.exact && node.properties.some(ts.isSpreadAssignment)) return this.compileObjectSpread(node, ctx);
      this.emit(ctx, 'MAP_CONST', {}, node);
      for (const prop of node.properties) this.compileProperty(prop, ctx);
      return;
    }
    if (ts.isTemplateExpression(node) && !this.exact) {
      this.compileTemplate(node, ctx);
      return;
    }
    if (ts.isDeleteExpression(node) && !this.exact) {
      this.compileDelete(node, ctx);
      return;
    }
    if (ts.isPropertyAccessExpression(node)) {
      if (!this.exact && !this.library) {
        const constant = this.enumValue(node);
        if (typeof constant === 'string') return void this.emit(ctx, 'STRING_CONST', { str: constant }, node);
        if (constant !== undefined) return this.emitNumber(ctx, constant, node);
        if (globalName(this.options.checker, node.expression) === 'Math' && node.name.text in CONSTANTS) {
          return this.emitNumber(ctx, CONSTANTS[node.name.text], node);
        }
        // A text's length counts its characters.
        if (node.name.text === 'length' && kindOf(this.options.checker, node.expression) === 'text') {
          let text = () => this.compileApart(node.expression, ctx);
          if (node.questionDotToken) {
            this.compileHeld(node.expression, ctx);
            this.optional(ctx, node, node.questionDotToken);
            text = this.keep(ctx, node);
          }
          callStd(this, ctx, node, 'text_length', [text]);
          return;
        }
        if (this.isRecordAccess(node)) {
          this.compileHeld(node.expression, ctx);
          this.optional(ctx, node, node.questionDotToken);
          this.emit(ctx, 'STRING_CONST', { str: node.name.text }, node);
          this.emit(ctx, 'ELEMENT_EVAL', {}, node);
          return;
        }
      }
      this.compileHeld(node.expression, ctx);
      this.optional(ctx, node, node.questionDotToken);
      this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: [this.attributeName(node)] }, node);
      return;
    }
    if (ts.isElementAccessExpression(node)) {
      if (!this.exact && !this.library && kindOf(this.options.checker, node.expression) === 'text') {
        let text = () => this.compileApart(node.expression, ctx);
        if (node.questionDotToken) {
          this.compileHeld(node.expression, ctx);
          this.optional(ctx, node, node.questionDotToken);
          text = this.keep(ctx, node);
        }
        callStd(this, ctx, node, 'text_item', [text, () => this.compileApart(node.argumentExpression, ctx)]);
        return;
      }
      this.compileHeld(node.expression, ctx);
      this.optional(ctx, node, node.questionDotToken);
      this.compileApart(node.argumentExpression, ctx);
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
      if (isAssignment(node.operatorToken.kind)) {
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

  compileProperty(prop, ctx) {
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

  // `delete record[key]` and `delete record.key`.
  compileDelete(node, ctx) {
    const target = node.expression;
    const record = (ts.isElementAccessExpression(target) && kindOf(this.options.checker, target.expression) === null) ||
      (ts.isPropertyAccessExpression(target) && this.isRecordAccess(target));
    if (!record) this.error(node, 'UNSUPPORTED_EXPRESSION', 'delete takes a key out of a record: delete record[key]');
    callStd(this, ctx, node, 'map_delete', [
      () => this.compileApart(target.expression, ctx),
      () => ts.isElementAccessExpression(target) ? this.compileApart(target.argumentExpression, ctx)
        : this.emit(ctx, 'STRING_CONST', { str: target.name.text }, node),
    ]);
  }

  compileCall(node, ctx) {
    const callee = node.expression;
    if (!this.exact && !this.library) {
      if (ts.isNewExpression(node) && this.compileStdNew(node, ctx)) return;
      if (ts.isCallExpression(node) && compileStdCall(this, node, ctx)) return;
      if (node.arguments?.some(ts.isSpreadElement)) {
        this.error(node, 'UNSUPPORTED_SPREAD', 'spread in a call is only for push(...list), Math.max(...list) and Math.min(...list)');
      }
    }
    const toSuper = callee.kind === ts.SyntaxKind.SuperKeyword ? '__init__'
      : ts.isPropertyAccessExpression(callee) && callee.expression.kind === ts.SyntaxKind.SuperKeyword
        ? callee.name.text : null;
    if (toSuper !== null) {
      if (this.exact || !ctx.base) this.error(node, 'UNSUPPORTED_SUPER', 'super is only for a method of a class that extends another, not for a function inside it');
      // A base without a constructor has nothing to run; TypeScript gives such a super() no arguments.
      if (toSuper === '__init__' && !this.classes.get(ctx.base).constructs) {
        this.emit(ctx, 'VOID_CONST', {}, node);
        return;
      }
      this.emitSuper(ctx, toSuper, node);
    } else if (ts.isPropertyAccessExpression(callee)) {
      this.compileHeld(callee.expression, ctx);
      this.optional(ctx, node, callee.questionDotToken);
      if (this.isRecordAccess(callee)) {
        this.emit(ctx, 'STRING_CONST', { str: callee.name.text }, callee);
        this.emit(ctx, 'ELEMENT_EVAL', {}, callee);
      } else {
        this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: [callee.name.text] }, callee);
      }
      this.optional(ctx, node, node.questionDotToken);
    } else {
      this.compileHeld(callee, ctx);
      this.optional(ctx, node, node.questionDotToken);
    }
    const args = node.arguments || [];
    // `push` puts its arguments' objects into the list.
    const stored = !this.exact && ts.isPropertyAccessExpression(callee) && callee.name.text === 'push' &&
      this.options.checker.isArrayType(this.options.checker.getTypeAtLocation(callee.expression));
    for (const arg of args) {
      if (stored) this.compileSlot(arg, ctx);
      else this.compileValue(arg, ctx);
    }
    this.emit(ctx, 'CALL', { nargs: args.length }, node);
  }

  // `new Map()`, `new Set(items)` and `new Array()`, which are the game's maps and lists.
  compileStdNew(node, ctx) {
    const name = globalName(this.options.checker, node.expression);
    const [from, ...more] = node.arguments ?? [];
    if (name === 'Array') {
      if (from) this.error(node, 'UNSUPPORTED_NEW', 'write a list as [] or Array.from({ length: n }, ...)');
      this.emit(ctx, 'ARRAY_CONST', { count: 0 }, node);
      return true;
    }
    if (name !== 'Map' && name !== 'Set') return false;
    if (more.length) return false;
    if (!from) this.emit(ctx, 'MAP_CONST', {}, node);
    else callStd(this, ctx, node, name === 'Map' ? 'map_of' : 'set_of', [() => this.compileIterable(from, ctx)]);
    return true;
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
      this.compileCondition(node.operand, ctx);
      this.emit(ctx, 'UNARY_OPERATOR', { op: '__not__' }, node);
      this.asTruth(ctx, node);
      return;
    }
    if (op === ts.SyntaxKind.TildeToken) {
      this.compileBits(node.operand, ctx, expectedKind);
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

  // `push` pushes the left side of `node`: of a class's field or a record's item that the right side changes, a copy, as
  // the read gives the object that is changed.
  leftOf(node, ctx, push) {
    const { left } = node;
    const live = !this.exact && !this.library && (ts.isPropertyAccessExpression(left)
      ? this.options.classFields.has(left.name.text) || this.isRecordAccess(left)
      : ts.isElementAccessExpression(left) && !['list', 'text'].includes(kindOf(this.options.checker, left.expression)));
    if (!live || !this.primitive(left) || !this.changes(left, node.right)) return push();
    if (this.surelyChanges(node.left, node.right)) this.warnOrder(node);
    this.emitCopy(ctx, node.left, push);
  }

  compileBinary(node, ctx, expectedKind) {
    const token = node.operatorToken.kind;
    if (token === ts.SyntaxKind.AmpersandAmpersandToken || token === ts.SyntaxKind.BarBarToken) {
      // The game's `&&` gives false, not the 0 that stopped it.
      const number = token === ts.SyntaxKind.AmpersandAmpersandToken && !this.exact && !this.library &&
        kindOf(this.options.checker, node.left) === 'number';
      if (number || this.truthKind(node.left) !== 'vm') return this.compileLogical(node, ctx, expectedKind);
      const opName = token === ts.SyntaxKind.AmpersandAmpersandToken ? 'LOGICAL_AND' : 'LOGICAL_OR';
      this.compileExpr(node.left, ctx, expectedKind);
      const jump = this.emit(ctx, opName, { target: 0 }, node);
      this.compileExpr(node.right, ctx, expectedKind);
      this.patchTarget(ctx, jump, ctx.instructions.length);
      return;
    }
    if (token === ts.SyntaxKind.QuestionQuestionToken && !this.exact) {
      this.compileApart(node.left, ctx, expectedKind);
      const load = this.keep(ctx, node);
      this.unlessNil(ctx, node, load, () => this.compileApart(node.right, ctx, expectedKind));
      return;
    }
    if (token === ts.SyntaxKind.InKeyword && !this.exact) {
      this.requireRecord(node.right);
      callStd(this, ctx, node, 'map_has', [() => this.compileApart(node.right, ctx), () => this.compileApart(node.left, ctx)]);
      return;
    }
    const opName = binaryOpName(token);
    if (!opName) this.error(node, 'UNSUPPORTED_BINARY', `the '${ts.tokenToString(token)}' operator is not supported`);
    this.warnDivision(node);
    if (token === ts.SyntaxKind.PlusToken && !this.exact && this.isText(node)) {
      this.leftOf(node, ctx, () => this.compileText(node.left, ctx));
      this.compileText(node.right, ctx);
      this.emit(ctx, 'BINARY_OPERATOR', { op: opName }, node);
      return;
    }
    let operandKind = expectedKind;
    let compares = false;
    if (token === ts.SyntaxKind.LessThanToken || token === ts.SyntaxKind.LessThanEqualsToken ||
        token === ts.SyntaxKind.GreaterThanToken || token === ts.SyntaxKind.GreaterThanEqualsToken ||
        token === ts.SyntaxKind.EqualsEqualsToken || token === ts.SyntaxKind.EqualsEqualsEqualsToken ||
        token === ts.SyntaxKind.ExclamationEqualsToken || token === ts.SyntaxKind.ExclamationEqualsEqualsToken) {
      operandKind = null;
      compares = !(this.isText(node.left) && this.isText(node.right));
      // A function that returns nothing gives the VM a value that is not equal to null.
      for (const side of this.exact ? [] : [node.left, node.right]) {
        if (this.options.checker.getTypeAtLocation(side).flags & ts.TypeFlags.Void) {
          this.error(side, 'UNSUPPORTED_VOID', 'a function that returns nothing has no value to compare');
        }
      }
    }
    if (BIT_OPS.has(opName)) {
      this.compileBits(node.left, ctx, operandKind);
      this.compileBits(node.right, ctx, operandKind);
    } else {
      this.leftOf(node, ctx, () => this.compileExpr(node.left, ctx, operandKind));
      this.compileExpr(node.right, ctx, operandKind);
    }
    this.emit(ctx, 'BINARY_OPERATOR', { op: opName }, node);
    if (compares) this.asTruth(ctx, node);
  }

  isText(node) {
    const type = this.options.checker.getTypeAtLocation(node);
    return (type.isUnion() ? type.types : [type]).some((t) => t.flags & ts.TypeFlags.StringLike);
  }

  // An operand of `+` that joins texts. The game's VM makes the whole text nil when one is, and
  // counts truths as 1 and 0, so those are written out as TypeScript does.
  compileText(node, ctx) {
    while (ts.isParenthesizedExpression(node)) node = node.expression;
    const operand = ts.isPrefixUnaryExpression(node) && node.operator === ts.SyntaxKind.MinusToken ? node.operand : node;
    const joins = ts.isBinaryExpression(node) && node.operatorToken.kind === ts.SyntaxKind.PlusToken && this.isText(node);
    if (ts.isStringLiteral(node) || ts.isNoSubstitutionTemplateLiteral(node) || ts.isNumericLiteral(operand) || joins ||
        ts.isTemplateExpression(node)) {
      this.compileExpr(node, ctx, null);
      return;
    }
    this.warnDivision(node, true);
    const type = this.options.checker.getTypeAtLocation(node);
    const parts = type.isUnion() ? type.types : [type];
    // What the value is, the code does not say: a truth is to be written as one.
    if (!this.exact && !this.library && parts.some((t) => t.flags & (ts.TypeFlags.Any | ts.TypeFlags.Unknown))) {
      callStd(this, ctx, node, 'text_of', [() => this.compileApart(node, ctx)]);
      return;
    }
    if (parts.some((t) => t.flags & (ts.TypeFlags.Object | ts.TypeFlags.NonPrimitive))) {
      this.error(node, 'UNSUPPORTED_TEXT', 'a list, an object or a function cannot be joined into a text; join its values');
    }
    const nothing = ts.TypeFlags.Null | ts.TypeFlags.Undefined;
    const some = parts.filter((t) => !(t.flags & nothing));
    const truth = some.length > 0 && some.every((t) => t.flags & ts.TypeFlags.BooleanLike);
    this.compileExpr(node, ctx, null);
    const load = this.keep(ctx, node);
    const text = (str) => () => this.emit(ctx, 'STRING_CONST', { str }, node);
    this.unlessNil(ctx, node, load, text('null'), !truth ? load : () => {
      load();
      this.either(ctx, node, text('true'), text('false'));
    });
  }

  compileConditional(node, ctx, expectedKind) {
    this.compileCondition(node.condition, ctx);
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
      if (binding.boxed) {
        this.emit(ctx, 'VARIABLE_EVAL', this.slotOf(binding, ctx, target.text), target);
        this.emit(ctx, 'INT_CONST', { val: 0 }, target);
        this.emit(ctx, 'ELEMENT_PUSH', {}, target);
      } else {
        this.emit(ctx, 'VARIABLE_PUSH', this.slotOf(binding, ctx, target.text), target);
      }
      return;
    }
    if (ts.isPropertyAccessExpression(target)) {
      this.compileHeld(target.expression, ctx);
      if (this.isRecordAccess(target)) {
        this.emit(ctx, 'STRING_CONST', { str: target.name.text }, target);
        this.emit(ctx, 'ELEMENT_PUSH', {}, target);
      } else {
        this.emit(ctx, 'ATTRIBUTE_PUSH', { syms: [target.name.text] }, target);
      }
      return;
    }
    if (ts.isElementAccessExpression(target)) {
      this.compileHeld(target.expression, ctx);
      this.compileExpr(target.argumentExpression, ctx, null);
      this.emit(ctx, 'ELEMENT_PUSH', {}, target);
      return;
    }
    this.error(target, 'UNSUPPORTED_LVALUE', 'unsupported assignment target');
  }

  compileDestructure(ctx, node, discard) {
    const elements = node.left.elements;
    const targets = elements.map((el) => (ts.isSpreadElement(el) ? el.expression : el)).filter((el) => !ts.isOmittedExpression(el));
    if (targets.some((target) => this.placing(target, null, ctx) !== 'plain')) return this.assignList(ctx, node, discard);
    this.compileExpr(node.right, ctx, null);
    for (const el of elements) {
      if (ts.isOmittedExpression(el)) this.emit(ctx, 'NIL_CONST', {}, el);
      else this.emitLValue(ctx, ts.isSpreadElement(el) ? el.expression : el, el);
    }
    this.emit(ctx, 'LIST_ASSIGN', { count: elements.length, rest: elements.some(ts.isSpreadElement) ? 1 : 0 }, node);
    if (discard) this.emit(ctx, 'POP', {}, node);
  }

  compileAssignmentExpr(node, ctx, discard) {
    const token = node.operatorToken.kind;
    if (token === ts.SyntaxKind.EqualsToken && ts.isArrayLiteralExpression(node.left)) {
      this.compileDestructure(ctx, node, discard);
      return;
    }
    if (token === ts.SyntaxKind.EqualsToken && ts.isObjectLiteralExpression(node.left) && !this.exact) {
      this.compileObjectAssignment(ctx, node, discard);
      return;
    }
    if (token === ts.SyntaxKind.EqualsToken) {
      this.assign(ctx, node, node.left, node.right, discard);
      return;
    }
    if (!this.exact && LOGICAL_ASSIGN.has(token)) {
      this.compileLogicalAssign(node, ctx, discard);
      return;
    }
    const op = assignOpName(token);
    if (!op) this.error(node, 'UNSUPPORTED_ASSIGN', `the '${ts.tokenToString(token)}' operator is not supported`);
    this.assignWith(ctx, node, op, discard);
  }

  // The value `target = node` assigns.
  compileStored(target, node, ctx) {
    while (ts.isParenthesizedExpression(target) || ts.isNonNullExpression(target)) target = target.expression;
    const boxed = ts.isIdentifier(target) && ctx.scope.resolve(target.text, ctx.scope)?.boxed;
    if (boxed || ts.isPropertyAccessExpression(target) || ts.isElementAccessExpression(target)) this.compileSlot(node, ctx);
    else this.compileValue(node, ctx);
  }

  // `a ??= b`, `a ||= b`, `a &&= b`: assigns only when the test of `a` says so.
  compileLogicalAssign(node, ctx, discard) {
    const { left, right } = node;
    const token = node.operatorToken.kind;
    // The target is read and then written, so reaching it may not do anything.
    if (!isSimple(left)) this.error(node, 'UNSUPPORTED_ASSIGN', `'${ts.tokenToString(token)}' needs a variable, member or item as its target`);
    const assign = () => this.assign(ctx, node, left, right, true);
    const nothing = () => {};
    if (token === ts.SyntaxKind.QuestionQuestionEqualsToken) this.compileExpr(left, ctx, null);
    else this.compileCondition(left, ctx);
    if (token === ts.SyntaxKind.QuestionQuestionEqualsToken) {
      this.emit(ctx, 'NIL_CONST', {}, node);
      this.emit(ctx, 'BINARY_OPERATOR', { op: '__eq__' }, node);
      this.either(ctx, node, assign, nothing);
    } else if (token === ts.SyntaxKind.AmpersandAmpersandEqualsToken) {
      this.either(ctx, node, assign, nothing);
    } else {
      this.either(ctx, node, nothing, assign);
    }
    if (!discard) this.compileExpr(left, ctx, null);
  }

  compileLocalVarDecl(ctx, decl) {
    if (!ts.isIdentifier(decl.name)) {
      if (this.exact || !decl.initializer) this.error(decl, 'UNSUPPORTED_DESTRUCTURING', 'give the value to take apart');
      this.compileValue(decl.initializer, ctx);
      this.bindPattern(ctx, decl.name, this.keep(ctx, decl));
      return;
    }
    const name = decl.name.text;
    let binding = this.exact ? ctx.scope.bindings.get(name) : this.declared.get(decl);
    // The initializer is read before the name is the block's new one.
    const fresh = !binding;
    if (this.exact && fresh) binding = ctx.scope.bindLocal(name);
    if (this.exact && !decl.initializer) return;
    const kind = numericKindFromType(decl.type);
    const value = () => {
      if (!decl.initializer) this.emit(ctx, 'NIL_CONST', {}, decl);
      else if (binding?.boxed) this.compileSlot(decl.initializer, ctx, kind);
      else this.compileValue(decl.initializer, ctx, kind);
    };
    if (binding?.boxed) {
      value();
      this.emitLValue(ctx, decl.name, decl);
    } else {
      value();
      if (fresh && !this.exact) {
        binding = this.declare(ctx, name, decl);
        binding.isVar = !(decl.parent.flags & (ts.NodeFlags.Let | ts.NodeFlags.Const));
      }
      this.emit(ctx, 'VARIABLE_PUSH', this.exact ? { syms: [name], idx: binding.index >>> 0 } : this.slotOf(binding, ctx, name), decl.name);
    }
    this.emit(ctx, 'ASSIGN_POP', {}, decl);
  }

  compileStmt(stmt, ctx) {
    if (ts.isBlock(stmt)) {
      this.scoped(ctx, () => {
        if (!this.exact) this.hoist(ctx, stmt.statements);
        for (const s of stmt.statements) this.compileStmt(s, ctx);
      });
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
      if (ts.isBinaryExpression(e) && isAssignment(e.operatorToken.kind)) {
        this.compileAssignmentExpr(e, ctx, true);
      } else {
        this.compileExpr(e, ctx, null);
        this.emit(ctx, 'POP', {}, stmt);
      }
      return;
    }
    if (ts.isReturnStatement(stmt)) {
      if (stmt.expression) this.compileValue(stmt.expression, ctx, ctx.returnKind);
      else this.emit(ctx, 'VOID_CONST', {}, stmt);
      this.emit(ctx, 'SET_STATE', { mode: 1 }, stmt);
      return;
    }
    if (ts.isEmptyStatement(stmt) || ts.isInterfaceDeclaration(stmt) || ts.isTypeAliasDeclaration(stmt) ||
        ts.isEnumDeclaration(stmt)) return;
    if ((ts.isForOfStatement(stmt) || ts.isForInStatement(stmt)) && !this.exact) {
      this.compileForOf(stmt, ctx);
      return;
    }
    if (ts.isSwitchStatement(stmt) && !this.exact) {
      this.compileSwitch(stmt, ctx);
      return;
    }
    if (ts.isIfStatement(stmt)) {
      this.compileCondition(stmt.expression, ctx);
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
      this.compileCondition(stmt.expression, ctx);
      const jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, stmt);
      const loop = this.compileLoopBody(stmt, ctx);
      this.emit(ctx, 'JUMP', { target: start }, stmt);
      this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
      this.patchLoop(ctx, loop, start);
      return;
    }
    if (ts.isDoStatement(stmt)) {
      const start = ctx.instructions.length;
      const loop = this.compileLoopBody(stmt, ctx);
      const next = ctx.instructions.length;
      this.compileCondition(stmt.expression, ctx);
      const jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, stmt);
      this.emit(ctx, 'JUMP', { target: start }, stmt);
      this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
      this.patchLoop(ctx, loop, next);
      return;
    }
    if (ts.isForStatement(stmt)) {
      this.scoped(ctx, () => this.compileFor(stmt, ctx));
      return;
    }
    if (ts.isBreakStatement(stmt) || ts.isContinueStatement(stmt)) {
      // A switch takes `break`, and leaves `continue` to the loop around it.
      const loop = ts.isBreakStatement(stmt) ? ctx.loops?.at(-1) : ctx.loops?.findLast((l) => l.continues);
      if (stmt.label || !loop) this.error(stmt, 'UNSUPPORTED_LABEL', 'labels are not supported; break and continue act on the innermost loop');
      const jump = this.emit(ctx, 'JUMP', { target: 0 }, stmt);
      (ts.isBreakStatement(stmt) ? loop.breaks : loop.continues).push(jump);
      return;
    }
    if (ts.isFunctionDeclaration(stmt)) {
      if (!stmt.name) this.error(stmt, 'UNSUPPORTED_FUNCTION', 'anonymous function declaration');
      if (!this.exact) return;  // made where its block begins: hoist()
      const name = stmt.name.text;
      const binding = ctx.scope.bindings.get(name) ?? this.declare(ctx, name, stmt);
      const child = this.compileFunctionLike(stmt, ctx.scope, ctx, false);
      this.emitClosure(ctx, child, stmt);
      this.emit(ctx, 'VARIABLE_PUSH', { syms: [name], idx: binding.index >>> 0 }, stmt.name);
      this.emit(ctx, 'ASSIGN_POP', {}, stmt);
      return;
    }
    if (ts.isClassDeclaration(stmt)) this.error(stmt, 'UNSUPPORTED_STATEMENT', 'a class can only be declared at the top level of the file');
    if (ts.isLabeledStatement(stmt)) this.error(stmt, 'UNSUPPORTED_LABEL', 'labels are not supported');
    this.error(stmt, 'UNSUPPORTED_STATEMENT', `${ts.SyntaxKind[stmt.kind]} is not supported`);
  }

  compileLoopBody(stmt, ctx) {
    const loop = { breaks: [], continues: [] };
    (ctx.loops ??= []).push(loop);
    this.compileStmt(stmt.statement, ctx);
    ctx.loops.pop();
    return loop;
  }

  // `break` goes here, `continue` to `next`.
  patchLoop(ctx, loop, next) {
    for (const jump of loop.continues) this.patchTarget(ctx, jump, next);
    for (const jump of loop.breaks) this.patchTarget(ctx, jump, ctx.instructions.length);
  }

  compileFor(stmt, ctx) {
    const shared = [];  // the loop's variables that closures share
    if (stmt.initializer) {
      if (ts.isVariableDeclarationList(stmt.initializer)) {
        for (const decl of stmt.initializer.declarations) {
          if (!this.exact && this.shared.has(decl) && !this.declared.has(decl)) {
            const binding = this.declare(ctx, decl.name.text, decl);
            this.declared.set(decl, binding);
            this.emitBox(ctx, binding, decl, () => this.emit(ctx, 'NIL_CONST', {}, decl));
            shared.push({ binding, decl });
          }
          this.compileLocalVarDecl(ctx, decl);
        }
      } else {
        this.compileExpr(stmt.initializer, ctx, null);
        this.emit(ctx, 'POP', {}, stmt.initializer);
      }
    }
    const start = ctx.instructions.length;
    let jumpFalse = -1;
    if (stmt.condition) {
      this.compileCondition(stmt.condition, ctx);
      jumpFalse = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, stmt.condition);
    }
    const loop = this.compileLoopBody(stmt, ctx);
    const next = ctx.instructions.length;
    // As `let` does: the closures of one round keep its variables, the next round has its own.
    for (const { binding, decl } of shared) {
      this.emitBox(ctx, binding, decl, () => this.loadIdentifier(ctx, decl.name.text, decl));
    }
    if (stmt.incrementor) {
      this.compileExpr(stmt.incrementor, ctx, null);
      this.emit(ctx, 'POP', {}, stmt.incrementor);
    }
    this.emit(ctx, 'JUMP', { target: start }, stmt);
    if (jumpFalse >= 0) this.patchTarget(ctx, jumpFalse, ctx.instructions.length);
    this.patchLoop(ctx, loop, next);
  }
}


export const BIT_OPS = new Set(['__and__', '__or__', '__xor__', '__lshift__', '__rshift__']);

const NULLABLE = ts.TypeFlags.Null | ts.TypeFlags.Undefined | ts.TypeFlags.Any | ts.TypeFlags.Unknown;

const LOGICAL_ASSIGN = new Set([
  ts.SyntaxKind.QuestionQuestionEqualsToken, ts.SyntaxKind.BarBarEqualsToken, ts.SyntaxKind.AmpersandAmpersandEqualsToken,
]);

function isAssignment(kind) {
  return kind === ts.SyntaxKind.EqualsToken || Boolean(assignOpName(kind)) || LOGICAL_ASSIGN.has(kind);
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
    case ts.SyntaxKind.AsteriskAsteriskEqualsToken: return '__pow__';
    case ts.SyntaxKind.CaretEqualsToken: return '__xor__';
    case ts.SyntaxKind.LessThanLessThanEqualsToken: return '__lshift__';
    case ts.SyntaxKind.GreaterThanGreaterThanEqualsToken: return '__rshift__';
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

// Whether an initializer gives the same value however often it is evaluated: a literal.
function isConstant(node) {
  while (ts.isParenthesizedExpression(node) || ts.isAsExpression(node) || ts.isTypeAssertionExpression(node) ||
         ts.isNonNullExpression(node) || ts.isSatisfiesExpression(node)) {
    node = node.expression;
  }
  if (ts.isPrefixUnaryExpression(node) && node.operator === ts.SyntaxKind.MinusToken) node = node.operand;
  return ts.isNumericLiteral(node) || ts.isBigIntLiteral(node) || ts.isStringLiteral(node) ||
    ts.isNoSubstitutionTemplateLiteral(node) || node.kind === ts.SyntaxKind.TrueKeyword ||
    node.kind === ts.SyntaxKind.FalseKeyword || node.kind === ts.SyntaxKind.NullKeyword;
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

// The name of the function that runs the top level's code where main() does it: no script can write it.
const TOP_LEVEL = '#top';

// Whether a statement of the file runs something, and does not only declare.
function isTopCode(stmt) {
  return !(ts.isImportDeclaration(stmt) || ts.isExportDeclaration(stmt) || ts.isFunctionDeclaration(stmt) ||
    ts.isClassDeclaration(stmt) || ts.isInterfaceDeclaration(stmt) || ts.isTypeAliasDeclaration(stmt) ||
    ts.isEnumDeclaration(stmt) || hasDeclareModifier(stmt));
}

Object.assign(Lowerer.prototype, languageMethods, placeMethods);

// The module's bytecode; what to warn of is pushed into `options.warnings`.
export function lowerModule(sourceFile, fileLabel, sourceName, options = {}) {
  let lowerer = new Lowerer(sourceFile, fileLabel, sourceName, options);
  let ir = lowerer.run();
  // A call at the top level, or a use of the library there, when the file uses it at all.
  const main = sourceFile.statements.some((stmt) => ts.isFunctionDeclaration(stmt) && stmt.name?.text === 'main');
  if (lowerer.usesStd && !lowerer.library && main && ir.root.instructions.some((ins) => ins.op === OP.CALL)) {
    lowerer = new Lowerer(sourceFile, fileLabel, sourceName, { ...options, deferTop: true });
    ir = lowerer.run();
  }
  options.warnings?.push(...lowerer.warnings);
  return ir;
}
