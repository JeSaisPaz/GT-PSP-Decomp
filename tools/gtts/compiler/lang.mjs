// The parts of TypeScript the game's bytecode has nothing for, written as what it has: for..of and
// for..in, switch, template literals, destructuring, spread, enums and objects used as records; and the
// warning for a whole number divided by one where a fraction is meant. Methods of the Lowerer.
import { ts } from './subset.mjs';
import { callStd, kindOf, kindOfType } from './std.mjs';

// The names a variable's or parameter's declaration binds, each with the declaration that binds it.
export function bindingNames(declaration) {
  const { name } = declaration;
  if (!name) return [];
  if (ts.isIdentifier(name)) return [declaration];
  return name.elements.filter((e) => !ts.isOmittedExpression(e)).flatMap(bindingNames);
}

export const unwrapped = (node) => {
  while (ts.isParenthesizedExpression(node) || ts.isAsExpression(node) || ts.isTypeAssertionExpression(node) ||
         ts.isNonNullExpression(node) || ts.isSatisfiesExpression(node)) {
    node = node.expression;
  }
  return node;
};

export const INTEGER_BRANDS = new Set(['int', 'long', 'ulong']);
const ARITHMETIC = new Set([ts.SyntaxKind.PlusToken, ts.SyntaxKind.MinusToken, ts.SyntaxKind.AsteriskToken,
  ts.SyntaxKind.SlashToken, ts.SyntaxKind.PercentToken]);

// Whether a number is written with a point or an exponent, which the game takes for a double.
export const isFractionLiteral = (node) => /[.eE]/.test(node.getText()) && !/^0[xXbBoO]/.test(node.getText());

const BITS = new Set([ts.SyntaxKind.AmpersandToken, ts.SyntaxKind.BarToken, ts.SyntaxKind.CaretToken,
  ts.SyntaxKind.LessThanLessThanToken, ts.SyntaxKind.GreaterThanGreaterThanToken]);

// What every map of the game has of its own, before a key of that name.
const MAPS_OWN = new Set(['each', 'clear', 'empty', 'erase', 'find', 'insert', 'size', 'iterator', 'self', 'dump', 'serialize',
  'isInstanceOf', 'toString', 'toBool', 'toInt', 'toUInt', 'toLong', 'toULong', 'toFloat', 'toDouble']);

export const languageMethods = {
  // A constant number, int when it is whole.
  emitNumber(ctx, value, node) {
    if (Number.isInteger(value) && Math.abs(value) < 0x80000000) this.emit(ctx, 'INT_CONST', { val: value >>> 0 }, node);
    else {
      const view = new DataView(new ArrayBuffer(8));
      view.setFloat64(0, value);
      this.emit(ctx, 'DOUBLE_CONST', { val: view.getBigUint64(0) }, node);
    }
  },

  // A temporary that can be written again.
  temporary(ctx, node) {
    const load = this.keep(ctx, node);
    const last = ctx.instructions.at(-2).operands;
    return { load, push: () => this.emit(ctx, 'VARIABLE_PUSH', last, node) };
  },

  // ---- a name of a declaration gets a value ----

  // `declaration` binds an identifier; `value` pushes what it gets. `fresh` for a loop's variable,
  // which is new in every round, with its own list when functions share it.
  bindName(ctx, declaration, value, fresh = false) {
    const name = declaration.name.text;
    if (ctx.kind === 'module') {
      // The top level's names are bound before the first statement.
      let binding = ctx.scope.bindings.get(name);
      if (!binding || fresh) binding = this.declare(ctx, name, declaration);
      else this.emit(ctx, 'STATIC_DEFINE', { sym: binding.name }, declaration);
      value();
      this.emit(ctx, 'VARIABLE_PUSH', { syms: [binding.name, binding.name], idx: 0 }, declaration.name);
      this.emit(ctx, 'ASSIGN_POP', {}, declaration);
      return;
    }
    if (ctx.moduleInit && isTopLevel(declaration)) {
      value();
      this.emitLValue(ctx, declaration.name, declaration);
      this.emit(ctx, 'ASSIGN_POP', {}, declaration);
      return;
    }
    const isLet = declarationFlags(declaration) & (ts.NodeFlags.Let | ts.NodeFlags.Const);
    const hoisted = fresh && isLet ? undefined : this.declared.get(declaration);
    if (hoisted?.boxed) {
      value();
      this.emitLValue(ctx, declaration.name, declaration);
      this.emit(ctx, 'ASSIGN_POP', {}, declaration);
      return;
    }
    const binding = hoisted ?? this.declare(ctx, name, declaration);
    binding.isVar = !isLet;
    if (this.shared.has(declaration)) {
      this.emitBox(ctx, binding, declaration, value);
      return;
    }
    value();
    this.emit(ctx, 'VARIABLE_PUSH', this.slotOf(binding, ctx, name), declaration.name);
    this.emit(ctx, 'ASSIGN_POP', {}, declaration);
  },

  // `[a, b]` or `{ x, y: z, ...rest }` of a declaration or parameter, taken apart from what `load` pushes.
  bindPattern(ctx, pattern, load, fresh = false) {
    const array = ts.isArrayBindingPattern(pattern);
    const taken = [];
    pattern.elements.forEach((element, index) => {
      if (ts.isOmittedExpression(element)) return;
      let value;
      if (element.dotDotDotToken) {
        value = array
          ? () => callStd(this, ctx, element, 'list_slice', [load, () => this.emitNumber(ctx, index, element)])
          : () => callStd(this, ctx, element, 'object_without', [load, () => {
            this.emit(ctx, 'ARRAY_CONST', { count: taken.length }, element);
            for (const key of taken) {
              this.emit(ctx, 'STRING_CONST', { str: key }, element);
              this.emit(ctx, 'ARRAY_PUSH', {}, element);
            }
          }]);
      } else if (array && element.initializer) {
        // The list may be shorter.
        value = () => callStd(this, ctx, element, 'list_at', [load, () => this.emitNumber(ctx, index, element)]);
      } else if (array) {
        value = () => {
          load();
          this.emitNumber(ctx, index, element);
          this.emit(ctx, 'ELEMENT_EVAL', {}, element);
        };
      } else {
        const property = element.propertyName ?? element.name;
        if (ts.isComputedPropertyName(property) || !(ts.isIdentifier(property) || ts.isStringLiteral(property))) {
          this.error(element, 'UNSUPPORTED_DESTRUCTURING', 'write the names of the fields to take out');
        }
        const key = property.text;
        taken.push(key);
        value = () => this.readField(ctx, pattern, key, load, element);
      }
      if (element.initializer) {
        const read = value;
        value = () => {
          read();
          const got = this.keep(ctx, element);
          this.unlessNil(ctx, element, got, () => this.compileValue(element.initializer, ctx), got);
        };
      }
      if (ts.isIdentifier(element.name)) {
        this.bindName(ctx, element, value, fresh);
      } else {
        value();
        this.bindPattern(ctx, element.name, this.keep(ctx, element), fresh);
      }
    });
  },

  // The field `key` of the object `load` pushes, whose type is the one of `typed`.
  readField(ctx, typed, key, load, node) {
    const type = this.options.checker.getTypeAtLocation(typed);
    const field = () => this.emitField(ctx, type, key, load, node);
    // What keeps a member's number or text gets its own.
    if (this.options.checker.getPropertyOfType(type, key) && this.primitive(node.name ?? node)) this.emitCopy(ctx, node, field);
    else field();
  },

  emitField(ctx, type, key, load, node) {
    load();
    if (this.isRecordKey(type, key)) {
      this.emit(ctx, 'STRING_CONST', { str: key }, node);
      this.emit(ctx, 'ELEMENT_EVAL', {}, node);
    } else {
      this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: [key] }, node);
    }
  },

  // `({ a: x.y, b } = value)`.
  compileObjectAssignment(ctx, node, discard) {
    this.compileValue(node.right, ctx);
    const source = this.keep(ctx, node);
    const type = this.options.checker.getTypeAtLocation(node.right);
    for (const property of node.left.properties) {
      let target;
      let key;
      if (ts.isShorthandPropertyAssignment(property) && !property.objectAssignmentInitializer) {
        target = property.name;
        key = property.name.text;
      } else if (ts.isPropertyAssignment(property) && !ts.isComputedPropertyName(property.name)) {
        target = property.initializer;
        key = property.name.text;
      } else {
        this.error(property, 'UNSUPPORTED_DESTRUCTURING', 'assign each field to a name: ({ a, b: c } = value)');
      }
      this.assign(ctx, property, target, null, true, () => this.emitCopy(ctx, property, () => this.emitField(ctx, type, key, source, property)));
    }
    if (!discard) source();
  },

  // ---- conditions ----

  // The game takes a text, list, object or function for false, and nil for true or false ends the mod. So
  // a condition on anything but a truth or number is written out as TypeScript means it.
  truthKind(node) {
    if (this.exact || this.library) return 'vm';
    const type = this.options.checker.getTypeAtLocation(node);
    const parts = type.isUnion() ? type.types : [type];
    const nothing = ts.TypeFlags.Null | ts.TypeFlags.Undefined | ts.TypeFlags.Void;
    const some = parts.filter((t) => !(t.flags & nothing));
    const optional = some.length < parts.length || this.mayBeMissing(node);
    const all = (test) => some.length > 0 && some.every(test);
    const number = (t) => Boolean(t.flags & ts.TypeFlags.NumberLike) || (t.isIntersection() && t.types.some(number));
    if (all((t) => t.flags & ts.TypeFlags.BooleanLike)) return optional ? 'maybeTruth' : 'vm';
    if (all(number)) return optional ? 'maybeNumber' : 'vm';
    if (all((t) => t.flags & ts.TypeFlags.StringLike)) return 'text';
    if (all((t) => t.flags & (ts.TypeFlags.Object | ts.TypeFlags.NonPrimitive) && !(t.getFlags() & ts.TypeFlags.Any))) {
      return 'object';
    }
    return 'any';
  },

  // Whether `node` reads a key that a record need not have, or a variable that got one: its type does not say so.
  mayBeMissing(node) {
    const { checker } = this.options;
    node = unwrapped(node);
    if (ts.isElementAccessExpression(node)) {
      const key = unwrapped(node.argumentExpression);
      return !['list', 'text'].includes(kindOf(checker, node.expression)) &&
        !(ts.isStringLiteralLike(key) && checker.getPropertyOfType(checker.getTypeAtLocation(node.expression), key.text));
    }
    if (ts.isPropertyAccessExpression(node)) return this.isIndexKey(checker.getTypeAtLocation(node.expression), node.name.text);
    const declaration = ts.isIdentifier(node) && checker.getSymbolAtLocation(node)?.valueDeclaration;
    if (!declaration) return false;
    if (ts.isBindingElement(declaration) && ts.isObjectBindingPattern(declaration.parent)) {
      return !declaration.initializer &&
        this.isIndexKey(checker.getTypeAtLocation(declaration.parent), (declaration.propertyName ?? declaration.name).getText());
    }
    return ts.isVariableDeclaration(declaration) && Boolean(declaration.initializer) && this.mayBeMissing(declaration.initializer);
  },

  // Pushes a value the VM's jumps take as TypeScript takes `node`.
  compileCondition(node, ctx) {
    const inner = unwrapped(node);
    if (ts.isBinaryExpression(inner) && !this.exact &&
        (inner.operatorToken.kind === ts.SyntaxKind.AmpersandAmpersandToken ||
         inner.operatorToken.kind === ts.SyntaxKind.BarBarToken)) {
      const op = inner.operatorToken.kind === ts.SyntaxKind.AmpersandAmpersandToken ? 'LOGICAL_AND' : 'LOGICAL_OR';
      this.compileCondition(inner.left, ctx);
      const jump = this.emit(ctx, op, { target: 0 }, inner);
      this.compileCondition(inner.right, ctx);
      this.patchTarget(ctx, jump, ctx.instructions.length);
      return;
    }
    const kind = this.truthKind(node);
    if (kind === 'vm') {
      this.asCondition = inner;
      this.compileExpr(node, ctx, null);
      return;
    }
    if (kind === 'any') {
      callStd(this, ctx, node, 'truthy', [() => this.compileApart(node, ctx)]);
      return;
    }
    this.compileHeld(node, ctx);
    this.truthOf(ctx, node, kind);
  },

  // The game's comparison of two whole numbers, and its `!` of one, give 1 or 0, which is no truth to a function or a
  // record that keeps it. Its `&&` gives false or the other side; in a condition the number will do.
  asTruth(ctx, node) {
    if (this.exact || this.asCondition === node) return;
    const jump = this.emit(ctx, 'LOGICAL_AND', { target: 0 }, node);
    this.emit(ctx, 'BOOL_CONST', { val: 1 }, node);
    this.patchTarget(ctx, jump, ctx.instructions.length);
  },

  // The value on the stack, of `kind`, as a condition.
  truthOf(ctx, node, kind) {
    const compare = (op, push) => {
      push();
      this.emit(ctx, 'BINARY_OPERATOR', { op }, node);
    };
    if (kind === 'object') return compare('__ne__', () => this.emit(ctx, 'NIL_CONST', {}, node));
    if (kind === 'maybeTruth') return compare('__eq__', () => this.emit(ctx, 'BOOL_CONST', { val: 1 }, node));
    const value = this.keep(ctx, node);
    this.unlessNil(ctx, node, value, () => this.emit(ctx, 'BOOL_CONST', { val: 0 }, node), () => {
      value();
      if (kind === 'text') compare('__ne__', () => this.emit(ctx, 'STRING_CONST', { str: '' }, node));
    });
  },

  // `a && b` and `a || b` give one of the two values: which, TypeScript's truth of `a` says.
  compileLogical(node, ctx, expectedKind) {
    this.compileValue(node.left, ctx, expectedKind);
    const left = this.keep(ctx, node);
    const kind = this.truthKind(node.left);
    if (kind === 'any') callStd(this, ctx, node, 'truthy', [left]);
    else {
      left();
      this.truthOf(ctx, node, kind);
    }
    const right = () => this.compileValue(node.right, ctx, expectedKind);
    if (node.operatorToken.kind === ts.SyntaxKind.AmpersandAmpersandToken) this.either(ctx, node, right, left);
    else this.either(ctx, node, left, right);
  },

  // ---- records: an object whose keys are data ----

  // Whether `.key` of a value of `type` is an item of the game's map: a key of a record, or a field of an object literal
  // whose name the map has for itself.
  isRecordKey(type, key) {
    if (this.exact || this.library) return false;
    if (this.isIndexKey(type, key)) return true;
    const some = type.isUnion() ? type.types.find((t) => !(t.flags & (ts.TypeFlags.Null | ts.TypeFlags.Undefined))) : type;
    return MAPS_OWN.has(key) && Boolean(some) && Boolean(some.flags & ts.TypeFlags.Object) && kindOfType(this.options.checker, some) === null &&
      Boolean(this.options.checker.getPropertyOfType(some, key)) && !this.options.classMembers.has(key);
  },

  // Whether `.key` of a value of `type` is a key of a record (Record<string, T>, { [k: string]: T }).
  isIndexKey(type, key) {
    if (this.exact || this.library) return false;
    const checker = this.options.checker;
    const some = type.isUnion() ? type.types.find((t) => !(t.flags & (ts.TypeFlags.Null | ts.TypeFlags.Undefined))) : type;
    if (!some || !(some.flags & ts.TypeFlags.Object) || checker.getPropertyOfType(some, key)) return false;
    const index = checker.getIndexInfoOfType(some, ts.IndexKind.String);
    return Boolean(index) && !index.declaration?.getSourceFile().isDeclarationFile;
  },

  isRecordAccess(node) {
    return !this.exact && !this.library && this.isRecordKey(this.options.checker.getTypeAtLocation(node.expression), node.name.text);
  },

  // Object.keys and the like, and spread, need the game's map: a class's object is none.
  requireRecord(node) {
    const type = this.options.checker.getTypeAtLocation(node);
    const isClass = (type.isUnion() ? type.types : [type]).some((t) => t.symbol?.declarations?.some(ts.isClassDeclaration));
    if (isClass) {
      this.error(node, 'UNSUPPORTED_SPREAD', "the fields of a class's object cannot be listed; name the ones you need");
    }
  },

  // ---- lists and what for..of walks ----

  // Pushes `node` as a list: itself, a text's characters, a Map's entries or a Set's values.
  compileIterable(node, ctx) {
    const kind = kindOf(this.options.checker, node);
    const value = () => this.compileApart(node, ctx);
    if (kind === 'text') callStd(this, ctx, node, 'text_split', [value, () => this.emit(ctx, 'STRING_CONST', { str: '' }, node)]);
    else if (kind === 'map') callStd(this, ctx, node, 'map_entries', [value]);
    else if (kind === 'set') callStd(this, ctx, node, 'map_keys', [value]);
    else {
      const type = this.options.checker.getTypeAtLocation(node);
      if (kind === 'number' || type.symbol?.declarations?.some(ts.isClassDeclaration)) {
        this.error(node, 'UNSUPPORTED_LOOP', 'for..of and ... walk a list, a text, a Map or a Set');
      }
      this.compileExpr(node, ctx);
    }
  },

  // A list literal of `items`, some of which may be spread.
  compileList(items, ctx, node) {
    const first = items.findIndex(ts.isSpreadElement);
    const literal = (some) => {
      this.emit(ctx, 'ARRAY_CONST', { count: some.length }, node);
      for (const item of some) {
        this.compileSlot(item, ctx);
        this.emit(ctx, 'ARRAY_PUSH', {}, item);
      }
    };
    if (first < 0) return literal(items);
    let value = () => literal(items.slice(0, first));
    for (let i = first; i < items.length;) {
      const before = value;
      let more;
      if (ts.isSpreadElement(items[i])) {
        const spread = items[i++].expression;
        more = () => this.compileIterable(spread, ctx);
      } else {
        const from = i;
        while (i < items.length && !ts.isSpreadElement(items[i])) ++i;
        const run = items.slice(from, i);
        more = () => literal(run);
      }
      value = () => callStd(this, ctx, node, 'list_append', [before, more]);
    }
    value();
  },

  // `{ a, ...b, c: 1 }`: the map of the fields before the first spread, then each part set on it.
  compileObjectSpread(node, ctx) {
    const properties = node.properties;
    const first = properties.findIndex(ts.isSpreadAssignment);
    const literal = (some) => {
      this.emit(ctx, 'MAP_CONST', {}, node);
      for (const property of some) this.compileProperty(property, ctx);
    };
    let value = () => literal(properties.slice(0, first));
    for (let i = first; i < properties.length;) {
      const before = value;
      if (ts.isSpreadAssignment(properties[i])) {
        const spread = properties[i++].expression;
        this.requireRecord(spread);
        value = () => callStd(this, ctx, node, 'object_assign', [before, () => this.compileApart(spread, ctx)]);
      } else {
        const from = i;
        while (i < properties.length && !ts.isSpreadAssignment(properties[i])) ++i;
        const run = properties.slice(from, i);
        value = () => {
          before();
          const object = this.keep(ctx, node);
          for (const property of run) this.setProperty(property, object, ctx);
          object();
        };
      }
    }
    value();
  },

  // `object.key = value` for a property of an object literal.
  setProperty(property, object, ctx) {
    if (ts.isPropertyAssignment(property)) this.compileSlot(property.initializer, ctx);
    else if (ts.isShorthandPropertyAssignment(property)) {
      const load = () => this.loadIdentifier(ctx, property.name.text, property.name);
      if (this.primitive(property.name)) this.emitCopy(ctx, property, load);
      else load();
    } else this.error(property, 'UNSUPPORTED_OBJECT_MEMBER', 'unsupported object literal member');
    object();
    if (ts.isComputedPropertyName(property.name)) this.compileExpr(property.name.expression, ctx, null);
    else this.emit(ctx, 'STRING_CONST', { str: property.name.text }, property.name);
    this.emit(ctx, 'ELEMENT_PUSH', {}, property);
    this.emit(ctx, 'ASSIGN_POP', {}, property);
  },

  // ---- statements ----

  compileForOf(stmt, ctx) {
    const list = ts.isForInStatement(stmt)
      ? () => {
        const kind = kindOf(this.options.checker, stmt.expression);
        if (kind !== null) this.error(stmt, 'UNSUPPORTED_LOOP', 'for..in walks the keys of an object; walk a list, text, Map or Set with for..of');
        this.requireRecord(stmt.expression);
        callStd(this, ctx, stmt, 'map_keys', [() => this.compileApart(stmt.expression, ctx)]);
      }
      : () => this.compileIterable(stmt.expression, ctx);
    if (stmt.awaitModifier) this.error(stmt, 'UNSUPPORTED_ASYNC', ASYNC);
    list();
    const items = this.keep(ctx, stmt);
    this.emit(ctx, 'INT_CONST', { val: 0 }, stmt);
    const at = this.temporary(ctx, stmt);
    const start = ctx.instructions.length;
    at.load();
    items();
    this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: ['size'] }, stmt);
    this.emit(ctx, 'BINARY_OPERATOR', { op: '__lt__' }, stmt);
    const done = this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, stmt);
    const item = () => {
      items();
      at.load();
      this.emit(ctx, 'ELEMENT_EVAL', {}, stmt);
    };
    const loop = { breaks: [], continues: [] };
    this.scoped(ctx, () => {
      const target = stmt.initializer;
      if (ts.isVariableDeclarationList(target)) {
        const declaration = target.declarations[0];
        if (ts.isIdentifier(declaration.name)) this.bindName(ctx, declaration, item, true);
        else {
          item();
          this.bindPattern(ctx, declaration.name, this.keep(ctx, stmt), true);
        }
      } else {
        this.assign(ctx, target, target, null, true, item);
      }
      (ctx.loops ??= []).push(loop);
      this.compileStmt(stmt.statement, ctx);
      ctx.loops.pop();
    });
    const next = ctx.instructions.length;
    at.push();
    this.emit(ctx, 'UNARY_ASSIGN_OPERATOR', { op: '__post_incr__' }, stmt);
    this.emit(ctx, 'POP', {}, stmt);
    this.emit(ctx, 'JUMP', { target: start }, stmt);
    this.patchTarget(ctx, done, ctx.instructions.length);
    this.patchLoop(ctx, loop, next);
  },

  compileSwitch(stmt, ctx) {
    this.compileValue(stmt.expression, ctx);
    const subject = this.keep(ctx, stmt);
    const clauses = stmt.caseBlock.clauses;
    // `continue` in a switch is the loop's around it.
    const loop = { breaks: [], continues: null };
    this.scoped(ctx, () => {
      this.hoist(ctx, clauses.flatMap((clause) => [...clause.statements]));
      // The tests, in order; each jumps to its body.
      const jumps = clauses.map((clause) => {
        if (ts.isDefaultClause(clause)) return null;
        subject();
        this.compileApart(clause.expression, ctx);
        this.emit(ctx, 'BINARY_OPERATOR', { op: '__ne__' }, clause);
        return this.emit(ctx, 'JUMP_IF_FALSE', { target: 0 }, clause);
      });
      const otherwise = this.emit(ctx, 'JUMP', { target: 0 }, stmt);
      (ctx.loops ??= []).push(loop);
      let fallback = null;
      clauses.forEach((clause, i) => {
        if (jumps[i] === null) fallback = ctx.instructions.length;
        else this.patchTarget(ctx, jumps[i], ctx.instructions.length);
        for (const statement of clause.statements) this.compileStmt(statement, ctx);
      });
      ctx.loops.pop();
      this.patchTarget(ctx, otherwise, fallback ?? ctx.instructions.length);
    });
    for (const jump of loop.breaks) this.patchTarget(ctx, jump, ctx.instructions.length);
  },

  // `a${b}c` is "a" + b + "c".
  compileTemplate(node, ctx) {
    this.emit(ctx, 'STRING_CONST', { str: node.head.text }, node);
    for (const span of node.templateSpans) {
      this.warnDivision(span.expression, true);
      this.compileText(span.expression, ctx);
      this.emit(ctx, 'BINARY_OPERATOR', { op: '__add__' }, span);
      if (span.literal.text) {
        this.emit(ctx, 'STRING_CONST', { str: span.literal.text }, span);
        this.emit(ctx, 'BINARY_OPERATOR', { op: '__add__' }, span);
      }
    }
  },

  // The value of `Enum.member`, or undefined.
  enumValue(node) {
    const symbol = this.options.checker.getSymbolAtLocation(node.name);
    if (!symbol || !(symbol.flags & ts.SymbolFlags.EnumMember)) return undefined;
    // Of the member itself: of an access TypeScript tells the value only for a `const enum`.
    const value = this.options.checker.getConstantValue(symbol.valueDeclaration);
    if (value === undefined) this.error(node, 'UNSUPPORTED_ENUM', 'the members of an enum are numbers or texts written out');
    return value;
  },

  // ---- `int / int` ----

  // Whether the game holds `node` as a whole number, as far as the code tells. `types`: also where only its type
  // says so, which TypeScript does not hold a number to. `old`: as versions up to 0.3.0 saw it.
  wholeNumber(node, { types = true, old = false } = {}, seen = new Set()) {
    const whole = (n) => this.wholeNumber(n, { types, old }, seen);
    node = unwrapped(node);
    if (ts.isNumericLiteral(node)) return !isFractionLiteral(node);
    if (ts.isPrefixUnaryExpression(node)) return node.operator !== ts.SyntaxKind.ExclamationToken && whole(node.operand);
    if (ts.isBinaryExpression(node)) {
      const op = node.operatorToken.kind;
      return (!old && BITS.has(op)) || (ARITHMETIC.has(op) && whole(node.left) && whole(node.right));
    }
    if (ts.isPropertyAccessExpression(node) && (node.name.text === 'length' || node.name.text === 'size')) return true;
    const checker = this.options.checker;
    const type = checker.getTypeAtLocation(node);
    if (types && brandOf(type, checker)) return INTEGER_BRANDS.has(brandOf(type, checker));
    // `let n = 5` holds an int although TypeScript calls it a number, as long as nothing else is written to it.
    if (!ts.isIdentifier(node)) return false;
    const declaration = checker.getSymbolAtLocation(node)?.valueDeclaration;
    if (!declaration || !ts.isVariableDeclaration(declaration) || declaration.type || !declaration.initializer) return false;
    if (seen.has(declaration)) return !old;
    seen.add(declaration);
    return whole(declaration.initializer) && (old || this.writesTo(node).every(({ op, value, item }) =>
      item || op === ts.SyntaxKind.PlusPlusToken || op === ts.SyntaxKind.MinusMinusToken || Boolean(value && whole(value))));
  },

  // Pushes `node` as a side of `&`, `|`, `^`, `<<`, `>>` or `~`, which the VM has for whole numbers only.
  compileBits(node, ctx, expectedKind) {
    this.compileExpr(node, ctx, this.exact || INTEGER_BRANDS.has(expectedKind) ? expectedKind : null);
    if (this.exact || this.library || kindOf(this.options.checker, node) !== 'number' || this.wholeNumber(node, { types: false })) return;
    this.keep(ctx, node)();
    this.emit(ctx, 'ATTRIBUTE_EVAL', { syms: ['toInt'] }, node);
    this.emit(ctx, 'CALL', { nargs: 0 }, node);
  },

  // Warns for `a / b` of two whole numbers whose result is used as a fraction: a variable, field or
  // parameter written as number or float, arithmetic with a fraction, a later `*` (done / total * 100),
  // toFixed, or a text.
  warnDivision(node, shown = false) {
    if (this.exact || this.library) return;
    node = unwrapped(node);
    if (!ts.isBinaryExpression(node) || node.operatorToken.kind !== ts.SyntaxKind.SlashToken) return;
    // What is written as int is meant to stay whole, in a text, too.
    const rule = { types: !shown };
    if (!this.wholeNumber(node.left, rule) || !this.wholeNumber(node.right, rule)) return;
    if (!shown && !this.fractionUse(node)) return;
    this.warn(node, 'WHOLE_DIVISION', `both sides of '${node.getText()}' are whole numbers, so the result is cut to a whole ` +
      'number (7 / 2 is 3): for a fraction write a.toFloat() / b, or Math.floor(a / b) if the whole number is meant');
  },

  fractionUse(node) {
    let child = node;
    let parent = node.parent;
    while (ts.isParenthesizedExpression(parent) || ts.isNonNullExpression(parent)) {
      child = parent;
      parent = parent.parent;
    }
    const checker = this.options.checker;
    const fraction = (type) => {
      if (!type) return false;
      const brand = brandOf(type, checker);
      return brand ? !INTEGER_BRANDS.has(brand) : Boolean(type.flags & ts.TypeFlags.Number);
    };
    if (ts.isBinaryExpression(parent)) {
      const op = parent.operatorToken.kind;
      const other = parent.left === child ? parent.right : parent.left;
      if (op === ts.SyntaxKind.AsteriskToken || op === ts.SyntaxKind.AsteriskEqualsToken) return true;
      if (op === ts.SyntaxKind.EqualsToken) return fraction(checker.getTypeAtLocation(parent.left)) && !this.wholeNumber(parent.left);
      if (ARITHMETIC.has(op)) {
        return ts.isNumericLiteral(other) && isFractionLiteral(other) || /^(float|double)$/.test(brandOf(checker.getTypeAtLocation(other), checker) ?? '');
      }
      return false;
    }
    if (ts.isVariableDeclaration(parent) || ts.isPropertyDeclaration(parent) || ts.isPropertyAssignment(parent)) {
      const contextual = ts.isPropertyAssignment(parent) ? checker.getContextualType(node) : parent.type && checker.getTypeFromTypeNode(parent.type);
      return fraction(contextual);
    }
    // Math.floor(a / b) says the whole number is meant.
    if (ts.isCallExpression(parent) && /^Math\.(floor|ceil|round|trunc)$/.test(parent.expression.getText())) return false;
    if (ts.isCallExpression(parent) || ts.isNewExpression(parent) || ts.isReturnStatement(parent)) {
      return fraction(checker.getContextualType(child));
    }
    return ts.isPropertyAccessExpression(parent) && parent.name.text === 'toFixed';
  },

  warn(node, code, message) {
    const { line, character } = this.sourceFile.getLineAndCharacterOfPosition(node.getStart(this.sourceFile));
    this.warnings.push({ file: this.fileLabel, line: line + 1, col: character + 1, code, message });
  },
};

export const ASYNC = 'async and await do not exist in the game: a mod runs when the game calls it; to do something ' +
  'later or again and again use after() and every() of gtts:time';

// The mark of an `int`, `float` and the like on a number type, or null.
export function brandOf(type, checker) {
  if (type.isUnion()) return null;
  if (!type.isIntersection()) return null;
  for (const part of type.types) {
    for (const property of checker.getPropertiesOfType(part)) {
      const mark = checker.getTypeOfSymbol(property);
      const literal = (mark.isUnion() ? mark.types : [mark]).find((t) => t.isStringLiteral());
      if (literal && /adhocNumericBrand|__gttsNumber/.test(property.getName())) return literal.value;
    }
  }
  return null;
}

// Whether `declaration` is one of the file's own, not of a block in it.
function isTopLevel(declaration) {
  let node = declaration;
  while (node && !ts.isVariableStatement(node)) node = node.parent;
  return Boolean(node) && ts.isSourceFile(node.parent);
}

function declarationFlags(declaration) {
  let node = declaration;
  while (node && !ts.isVariableDeclarationList(node)) node = node.parent;
  // A parameter is its function's, as a `let` of it.
  return node ? node.flags : ts.NodeFlags.Let;
}
