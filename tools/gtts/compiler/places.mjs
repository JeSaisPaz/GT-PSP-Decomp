// Assignments. A variable of the file, a variable that closures share, an item of a list and a field of a class keep
// the kind of the first number, text or truth they get: the game's VM converts what is written there later, and a
// fraction written over a whole number is cut. Only nil gives way to any kind. So where the kinds may differ, nil is
// written first. A place that holds a fraction keeps that kind: a whole number there is one that `/` does not cut.
// The VM also runs the right side before it reaches the place, which is turned round where it matters.
// Methods of the Lowerer.
import { ts } from './subset.mjs';
import { kindOfType, callStd } from './std.mjs';
import { BIT_OPS } from './lower.mjs';
import { brandOf, INTEGER_BRANDS, isFractionLiteral, unwrapped } from './lang.mjs';

const T = ts.SyntaxKind;
const isAssign = (kind) => kind >= T.FirstAssignment && kind <= T.LastAssignment;

// The declaration of the variable or field `node` names; of an item, the one of its list.
function declarationOf(checker, node) {
  node = unwrapped(node);
  if (ts.isElementAccessExpression(node)) return declarationOf(checker, node.expression);
  const name = ts.isPropertyAccessExpression(node) ? node.name : node;
  if (!ts.isIdentifier(name)) return undefined;
  const symbol = ts.isShorthandPropertyAssignment(name.parent) ? checker.getShorthandAssignmentValueSymbol(name.parent)
    : checker.getSymbolAtLocation(name);
  return symbol?.valueDeclaration;
}

/** The names of the fields, and of the fields and methods, that the classes of `files` declare. */
export function classNames(files) {
  const classFields = new Set();
  const classMembers = new Set();
  const visit = (node) => {
    const field = ts.isPropertyDeclaration(node) || (ts.isParameter(node) && node.modifiers);
    if ((field || ts.isMethodDeclaration(node)) && ts.isIdentifier(node.name)) {
      if (field) classFields.add(node.name.text);
      classMembers.add(node.name.text);
    }
    ts.forEachChild(node, visit);
  };
  files.forEach(visit);
  return { classFields, classMembers };
}

/** Every write of `files`: the declaration written to -> [{ target, item, op, value }], `value` null where a pattern, a
 * loop or ++ writes. */
export function collectWrites(files, checker) {
  const writes = new Map();
  const add = (target, op, value) => {
    const declaration = declarationOf(checker, target);
    if (!declaration) return;
    if (!writes.has(declaration)) writes.set(declaration, []);
    writes.get(declaration).push({ target, item: ts.isElementAccessExpression(unwrapped(target)), op, value });
  };
  const pattern = (node) => {
    node = unwrapped(node);
    if (ts.isArrayLiteralExpression(node)) node.elements.forEach((e) => pattern(ts.isSpreadElement(e) ? e.expression : e));
    else if (ts.isObjectLiteralExpression(node)) {
      for (const p of node.properties) if (p.initializer ?? p.name) pattern(p.initializer ?? p.name);
    } else if (ts.isBinaryExpression(node)) pattern(node.left);
    else if (!ts.isOmittedExpression(node)) add(node, T.EqualsToken, null);
  };
  const visit = (node) => {
    if (ts.isBinaryExpression(node) && isAssign(node.operatorToken.kind)) {
      const left = unwrapped(node.left);
      if (ts.isArrayLiteralExpression(left) || ts.isObjectLiteralExpression(left)) pattern(left);
      else add(left, node.operatorToken.kind, node.right);
    } else if ((ts.isPrefixUnaryExpression(node) || ts.isPostfixUnaryExpression(node)) &&
               (node.operator === T.PlusPlusToken || node.operator === T.MinusMinusToken)) {
      add(node.operand, node.operator, null);
    } else if ((ts.isForOfStatement(node) || ts.isForInStatement(node)) && !ts.isVariableDeclarationList(node.initializer)) {
      pattern(node.initializer);
    }
    ts.forEachChild(node, visit);
  };
  files.forEach(visit);
  return writes;
}

// What `node` does beside giving a value, the functions written in it aside: calls, and the places it writes itself.
function effectsOf(node) {
  const calls = [];
  const targets = [];
  const visit = (n) => {
    if (ts.isFunctionLike(n)) return;
    if (ts.isCallExpression(n) || ts.isNewExpression(n)) calls.push(n);
    if (ts.isBinaryExpression(n) && isAssign(n.operatorToken.kind)) targets.push(n.left);
    if ((ts.isPrefixUnaryExpression(n) || ts.isPostfixUnaryExpression(n)) &&
        (n.operator === T.PlusPlusToken || n.operator === T.MinusMinusToken)) targets.push(n.operand);
    if (ts.isDeleteExpression(n)) targets.push(n.expression);
    ts.forEachChild(n, visit);
  };
  visit(node);
  return { calls, targets, any: calls.length + targets.length > 0 };
}

// An expression that can be written out twice: names, fields and items by names.
export function isSimple(e) {
  e = unwrapped(e);
  return ts.isIdentifier(e) || e.kind === T.ThisKeyword || ts.isStringLiteral(e) || ts.isNumericLiteral(e) ||
    (ts.isPropertyAccessExpression(e) && !e.questionDotToken && isSimple(e.expression)) ||
    (ts.isElementAccessExpression(e) && !e.questionDotToken && isSimple(e.expression) && isSimple(e.argumentExpression));
}

const isLiteral = (node) => {
  node = unwrapped(node);
  if (ts.isPrefixUnaryExpression(node)) node = node.operand;
  return ts.isLiteralExpression(node) || node.kind === T.TrueKeyword || node.kind === T.FalseKeyword || node.kind === T.NullKeyword;
};

const partsOf = (target) => (ts.isPropertyAccessExpression(target) ? [target.expression]
  : ts.isElementAccessExpression(target) ? [target.expression, target.argumentExpression] : []);

export const placeMethods = {
  writesTo(node) {
    const declaration = declarationOf(this.options.checker, node);
    return (declaration && this.options.writes.get(declaration)) ?? [];
  },

  // How a value of `value` (null: any its type allows) goes into `target`: 'plain', 'anew' (nil first), or 'check'
  // (nil first when the place holds a whole number).
  placing(target, value, ctx) {
    if (this.exact || this.library) return 'plain';
    target = unwrapped(target);
    const { checker } = this.options;
    if (ts.isIdentifier(target)) {
      const binding = ctx.scope.resolve(target.text, ctx.scope);
      if (!binding || !(binding.boxed || this.isNamedRef(binding, ctx, target.text))) return 'plain';
    } else if (ts.isElementAccessExpression(target)) {
      const type = checker.getTypeAtLocation(target.expression);
      // The game's maps, which records are, take any value.
      if (kindOfType(checker, type) !== 'list' && type.flags & ts.TypeFlags.Object) return 'plain';
    } else if (!ts.isPropertyAccessExpression(target) || !this.options.classFields.has(target.name.text)) return 'plain';
    const type = checker.getTypeAtLocation(target);
    const kinds = new Set((type.isUnion() ? type.types : [type]).map((t) => this.kindOfPlace(t)));
    kinds.delete('nil');
    if (kinds.size > 1 || kinds.has('any')) return 'anew';
    if (!kinds.has('number')) return 'plain';
    if (value && this.wholeNumber(value)) return 'plain';
    return ts.isIdentifier(target) && this.beginsAsFraction(target) ? 'plain' : 'check';
  },

  kindOfPlace(type) {
    const { flags } = type;
    if (flags & (ts.TypeFlags.Null | ts.TypeFlags.Undefined | ts.TypeFlags.Void)) return 'nil';
    if (INTEGER_BRANDS.has(brandOf(type, this.options.checker)) || flags & ts.TypeFlags.BigIntLike) return 'whole';
    if (kindOfType(this.options.checker, type) === 'number') return 'number';
    if (flags & ts.TypeFlags.StringLike) return 'text';
    if (flags & ts.TypeFlags.BooleanLike) return 'truth';
    return flags & (ts.TypeFlags.Object | ts.TypeFlags.NonPrimitive) ? 'object' : 'any';
  },

  // A variable whose first value is a number with a point, and that is never null.
  beginsAsFraction(target) {
    const declaration = declarationOf(this.options.checker, target);
    if (!declaration || !ts.isVariableDeclaration(declaration) || !declaration.initializer) return false;
    const type = this.options.checker.getTypeAtLocation(declaration);
    let first = unwrapped(declaration.initializer);
    if (ts.isPrefixUnaryExpression(first)) first = first.operand;
    return ts.isNumericLiteral(first) && !type.isUnion() &&
      (isFractionLiteral(first) || /^(float|double)$/.test(brandOf(type, this.options.checker) ?? ''));
  },

  // Whether running `value` may change what `node` reads.
  changes(node, value) {
    const effects = effectsOf(value);
    if (!effects.any) return false;
    const { checker } = this.options;
    const written = new Set(effects.targets.map((t) => declarationOf(checker, t)));
    let found = false;
    const visit = (n) => {
      if (found || ts.isFunctionLike(n)) return;
      if (ts.isPropertyAccessExpression(n) || ts.isIdentifier(n)) {
        const declaration = declarationOf(checker, n);
        const field = ts.isPropertyAccessExpression(n) || ts.isElementAccessExpression(n.parent);
        const seen = declaration && (field || !ts.isVariableDeclaration(declaration) || this.shared.has(declaration) ||
          ts.isSourceFile(declaration.parent.parent.parent));
        if (written.has(declaration) || (effects.calls.length && seen && this.options.writes.has(declaration))) found = true;
        if (ts.isPropertyAccessExpression(n)) visit(n.expression);
        return;
      }
      ts.forEachChild(n, visit);
    };
    visit(node);
    return found;
  },

  // Whether that is sure enough to tell the author: `value` writes it itself, or calls a function of the mod that does.
  surelyChanges(node, value) {
    const { checker } = this.options;
    const effects = effectsOf(value);
    const called = effects.calls.map((call) => checker.getResolvedSignature(call)?.declaration).filter(Boolean);
    const inside = (n, outer) => n.getSourceFile() === outer.getSourceFile() && n.pos >= outer.pos && n.end <= outer.end;
    let found = false;
    const visit = (n) => {
      if (ts.isPropertyAccessExpression(n) || ts.isIdentifier(n)) {
        found ||= this.writesTo(n).some(({ target }) => effects.targets.includes(target) || called.some((f) => inside(target, f)));
      }
      ts.forEachChild(n, visit);
    };
    visit(node);
    return found;
  },

  warnOrder(node) {
    this.warn(node, 'CHANGED_ORDER', 'mods built with GT Beyond 0.3.0 or older ran the right side of this line before the left; ' +
      'this build goes from left to right, as TypeScript does');
  },

  // The place `target`, its parts evaluated now: what loads it, and what pushes it for a write. With `hold` nothing
  // that runs later moves it.
  reach(ctx, target, hold = false) {
    const part = (node) => {
      if (isLiteral(node) || unwrapped(node).kind === T.ThisKeyword || (!hold && isSimple(node))) return () => this.compileHeld(node, ctx);
      this.compileValue(node, ctx);
      return this.keep(ctx, node);
    };
    if (ts.isPropertyAccessExpression(target)) {
      const object = part(target.expression);
      const key = this.isRecordAccess(target);
      const of = (op) => () => {
        object();
        if (key) this.emit(ctx, 'STRING_CONST', { str: target.name.text }, target);
        this.emit(ctx, `${key ? 'ELEMENT' : 'ATTRIBUTE'}_${op}`, key ? {} : { syms: [target.name.text] }, target);
      };
      return { load: of('EVAL'), push: of('PUSH') };
    }
    if (ts.isElementAccessExpression(target)) {
      const object = part(target.expression);
      const index = part(target.argumentExpression);
      const of = (op) => () => {
        object();
        index();
        this.emit(ctx, 'ELEMENT_' + op, {}, target);
      };
      return { load: of('EVAL'), push: of('PUSH'), object, index };
    }
    return { load: () => this.compileExpr(target, ctx), push: () => this.emitLValue(ctx, target, target) };
  },

  // The value on the stack goes into `place`, which stays or takes the value's kind as `how` says.
  store(ctx, node, how, place, discard) {
    if (how !== 'plain') {
      const jumps = [];
      const unless = () => jumps.push(this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, node));
      if (how === 'check') {
        if (place.index) {  // an item behind the end cannot be read
          place.index();
          place.object();
          this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: ['size'] }, node);
          this.emit(ctx, 'BINARY_OPERATOR', { op: '__lt__' }, node);
          unless();
        }
        // The VM has `|` for whole numbers only, and answers nil for the others.
        place.load();
        this.emit(ctx, 'INT_CONST', { val: 0 }, node);
        this.emit(ctx, 'BINARY_OPERATOR', { op: '__or__' }, node);
        this.emit(ctx, 'NIL_CONST', {}, node);
        this.emit(ctx, 'BINARY_OPERATOR', { op: '__ne__' }, node);
        unless();
      }
      this.emit(ctx, 'NIL_CONST', {}, node);
      place.push();
      this.emit(ctx, 'ASSIGN_POP', {}, node);
      for (const jump of jumps) this.patchTarget(ctx, jump, ctx.instructions.length);
    }
    place.push();
    this.emit(ctx, discard ? 'ASSIGN_POP' : 'ASSIGN', {}, node);
  },

  // `target = value`; `push` pushes the value, by default the one of the expression `value`, which is null for a pattern's.
  assign(ctx, node, target, value, discard, push = () => this.compileStored(target, value, ctx)) {
    if (!this.exact) target = unwrapped(target);
    const how = this.placing(target, value, ctx);
    let place = null;
    if (value && !this.exact && !this.library) {
      const parts = partsOf(target);
      const moves = parts.some((part) => effectsOf(part).any);
      if ((moves && !isLiteral(value)) || parts.some((part) => this.changes(part, value))) {
        if (moves || parts.some((part) => this.surelyChanges(part, value))) this.warnOrder(node);
        place = this.reach(ctx, target, true);
      }
      this.warnKind(node, target, value, how);
    }
    push();
    if (!place) {
      place = how === 'plain' ? { push: () => this.emitLValue(ctx, target, node) } : this.reach(ctx, target);
    }
    this.store(ctx, node, how, place, discard);
  },

  // `target op= right`.
  assignWith(ctx, node, op, discard) {
    const target = this.exact ? node.left : unwrapped(node.left);
    const text = op === '__add__' && !this.exact && this.isText(node.left);
    let how = this.placing(target, null, ctx);
    if (how === 'check' && this.wholeNumber(node.right)) how = 'plain';
    const moved = !this.exact && !this.library && this.changes(target, node.right);
    // Whole numbers only, both sides: see compileBits.
    const bits = BIT_OPS.has(op) && !this.exact && !this.library && [target, node.right].some((side) => !this.wholeNumber(side, { types: false }));
    if (how === 'plain' && !moved && !bits) {
      this.emitLValue(ctx, target, node);
      if (text) this.compileText(node.right, ctx);
      else this.compileExpr(node.right, ctx, null);
      this.emit(ctx, 'BINARY_ASSIGN_OPERATOR', { op }, node);
      if (discard) this.emit(ctx, 'POP', {}, node);
      return;
    }
    if (moved && this.surelyChanges(target, node.right)) this.warnOrder(node);
    this.warnKind(node, target, node.right, how);
    const place = this.reach(ctx, target, moved);
    const side = bits ? (n) => this.compileBits(n, ctx) : (n) => this.compileExpr(n, ctx, null);
    if (bits && !moved && isSimple(target)) side(target);
    else if (text && !moved && isSimple(target)) this.compileText(target, ctx);
    // A field gives the object that a write to it changes.
    else if (moved) this.emitCopy(ctx, node, place.load);
    else place.load();
    if (text) this.compileText(node.right, ctx);
    else side(node.right);
    this.emit(ctx, 'BINARY_OPERATOR', { op }, node);
    this.store(ctx, node, how, place, discard);
  },

  // Older versions of the compiler gave a list, field (`slot`) or variable the object of the record itself. Told where one
  // of the two changes in place.
  warnShared(node, slot) {
    node = unwrapped(node);
    if (!ts.isElementAccessExpression(node) || !this.readsMember(node)) return;
    const { checker } = this.options;
    const { parent } = node;
    const changes = (n, all) => this.writesTo(n).some(({ target, op, item }) => op !== T.EqualsToken ||
      (all && (item || ts.isPropertyAccessExpression(target))));
    let holder = null;
    if (ts.isVariableDeclaration(parent) && ts.isIdentifier(parent.name)) holder = parent.name;
    // What has a value keeps its own object: a field does from its first write on.
    else if (ts.isBinaryExpression(parent) && parent.right === node && this.writesTo(parent.left)[0]?.target === parent.left) holder = parent.left;
    else if (ts.isArrayLiteralExpression(parent) && ts.isVariableDeclaration(parent.parent)) holder = parent.parent.name;
    else if (ts.isCallExpression(parent) && slot && ts.isPropertyAccessExpression(parent.expression)) holder = parent.expression.expression;
    else if (ts.isCallExpression(parent)) {
      holder = checker.getResolvedSignature(parent)?.declaration?.parameters[parent.arguments.indexOf(node)]?.name;
    }
    if (holder && ((ts.isIdentifier(holder) || !ts.isBindingName(holder)) && changes(holder, slot) || changes(node, false))) {
      this.warn(node, 'CHANGED_SHARED', `'${node.getText()}' is taken as a value of its own: in mods built with GT Beyond 0.3.0 or older ` +
        'a change of one of the two changed the other');
    }
  },

  // Whether `node` is a number with a fraction, as far as the code tells.
  fractionNumber(node) {
    node = unwrapped(node);
    if (ts.isNumericLiteral(node)) return isFractionLiteral(node);
    if (ts.isPrefixUnaryExpression(node)) return this.fractionNumber(node.operand);
    if (ts.isConditionalExpression(node)) return this.fractionNumber(node.whenTrue) || this.fractionNumber(node.whenFalse);
    if (ts.isBinaryExpression(node)) {
      return [T.PlusToken, T.MinusToken, T.AsteriskToken, T.SlashToken, T.PercentToken].includes(node.operatorToken.kind) &&
        (this.fractionNumber(node.left) || this.fractionNumber(node.right));
    }
    const brand = brandOf(this.options.checker.getTypeAtLocation(node), this.options.checker);
    if (brand) return !INTEGER_BRANDS.has(brand);
    const declaration = ts.isIdentifier(node) ? declarationOf(this.options.checker, node) : undefined;
    return Boolean(declaration && ts.isVariableDeclaration(declaration) && !declaration.type && declaration.initializer &&
      ts.isNumericLiteral(declaration.initializer) && isFractionLiteral(declaration.initializer));
  },

  // Older versions of the compiler cut the fraction here, or made one kind of the other: told where a value the place
  // holds before shows it.
  warnKind(node, target, value, how) {
    if (how === 'plain') return;
    const { checker } = this.options;
    const declaration = declarationOf(checker, target);
    if (!declaration) return;
    const item = ts.isElementAccessExpression(target);
    const given = this.writesTo(target).filter((write) => write.op === T.EqualsToken && write.item === item && write.value && write.value !== value);
    const isNull = (n) => unwrapped(n).kind === T.NullKeyword;
    // Nil between the two has always made room.
    if (given.some((write) => isNull(write.value))) return;
    // A field's first value is its class's, and the first write gives the object one of its own.
    const own = !ts.isPropertyDeclaration(declaration) || item ? declaration.initializer : null;
    const typed = !item && own && /^(float|double)$/.test(brandOf(checker.getTypeAtLocation(declaration), checker) ?? '');
    const before = own && !isNull(own) ? (typed ? [] : [own]) : given.map((write) => write.value);
    const name = target.getText();
    if (how === 'anew') {
      const kind = (n) => this.kindOfPlace(checker.getBaseTypeOfLiteralType(checker.getTypeAtLocation(n))).replace('whole', 'number');
      const to = kind(value);
      const from = item ? undefined : before.map(kind).find((k) => k !== to && ['number', 'text', 'truth'].includes(k));
      if (from && NAMES[to]) {
        this.warn(node, 'CHANGED_KIND', `'${name}' holds a ${NAMES[from]} before: mods built with GT Beyond 0.3.0 or older made one of ` +
          `the ${NAMES[to]} written here, this build keeps it as it is`);
      }
      return;
    }
    const numbers = [];
    const collect = (n) => {
      if (ts.isNumericLiteral(n)) numbers.push(n);
      ts.forEachChild(n, collect);
    };
    before.forEach(collect);
    if (numbers.length && !numbers.some(isFractionLiteral) && this.fractionNumber(value)) {
      this.warn(node, 'CHANGED_FRACTION', `'${name}' holds a whole number before: mods built with GT Beyond 0.3.0 or older dropped the ` +
        'fraction written here, this build keeps it. For whole numbers write Math.floor(...)');
    }
  },

  // `[a, b.c, ...rest] = list`, where a kind may change: each name gets its item in turn.
  assignList(ctx, node, discard) {
    this.compileExpr(node.right, ctx, null);
    const list = this.keep(ctx, node);
    node.left.elements.forEach((element, i) => {
      if (ts.isOmittedExpression(element)) return;
      const rest = ts.isSpreadElement(element);
      this.assign(ctx, element, rest ? element.expression : element, null, true,
        () => callStd(this, ctx, element, rest ? 'list_slice' : 'list_at', [list, () => this.emitNumber(ctx, i, element)]));
    });
    if (!discard) list();
  },
};

const NAMES = { number: 'number', text: 'text', truth: 'truth', object: 'list or object' };
