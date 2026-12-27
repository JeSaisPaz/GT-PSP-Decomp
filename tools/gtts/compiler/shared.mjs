// The variables a function has to share with the functions written inside it. The game's VM copies a
// captured value into the closure when it makes it, so a variable that changes afterwards, or that has
// no value yet, is kept in a list of one, which the closure copies instead.
import { ts } from './subset.mjs';

// The function `node` is written in, or null at the top level.
function functionOf(node) {
  for (let p = node.parent; p; p = p.parent) if (ts.isFunctionLike(p)) return p;
  return null;
}

// Whether `node` is what an assignment, ++ or -- writes to.
function isWritten(node) {
  let target = node;
  for (let p = target.parent; p; target = p, p = p.parent) {
    if (ts.isParenthesizedExpression(p) || ts.isNonNullExpression(p) || ts.isAsExpression(p) ||
        ts.isSatisfiesExpression(p) || ts.isArrayLiteralExpression(p) || ts.isSpreadElement(p)) {
      continue;
    }
    if (ts.isBinaryExpression(p)) {
      const kind = p.operatorToken.kind;
      return p.left === target && kind >= ts.SyntaxKind.FirstAssignment && kind <= ts.SyntaxKind.LastAssignment;
    }
    return (ts.isPrefixUnaryExpression(p) || ts.isPostfixUnaryExpression(p)) &&
      (p.operator === ts.SyntaxKind.PlusPlusToken || p.operator === ts.SyntaxKind.MinusMinusToken);
  }
  return false;
}

// The declarations (variables, parameters and functions inside functions) to keep in a list of one.
// The top level's variables need none: the VM finds them by name.
export function sharedVariables(sourceFile, checker) {
  const found = new Map();  // declaration -> { captured, written, early }
  const visit = (node) => {
    ts.forEachChild(node, visit);
    if (!ts.isIdentifier(node)) return;
    const symbol = ts.isShorthandPropertyAssignment(node.parent) && node.parent.name === node
      ? checker.getShorthandAssignmentValueSymbol(node.parent)
      : checker.getSymbolAtLocation(node);
    const declaration = symbol?.valueDeclaration;
    if (!declaration || declaration.name === node || declaration.getSourceFile() !== sourceFile) return;
    if (!ts.isVariableDeclaration(declaration) && !ts.isParameter(declaration) &&
        !ts.isFunctionDeclaration(declaration) && !ts.isBindingElement(declaration)) {
      return;
    }
    const owner = functionOf(declaration);
    if (owner === null) return;
    let use = found.get(declaration);
    if (!use) found.set(declaration, use = { captured: false, written: false, early: false });
    if (isWritten(node)) use.written = true;
    let closure = null;
    for (let f = functionOf(node); f && f !== owner; f = functionOf(f)) closure = f;
    if (closure) {
      use.captured = true;
      // Made before the declaration is done: the function itself, or one written above it.
      if (closure.pos < declaration.end) use.early = true;
    }
  };
  visit(sourceFile);
  return new Set([...found].filter(([, use]) => use.captured && (use.written || use.early)).map(([d]) => d));
}
