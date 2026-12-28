// A script and the files of its mod that it imports. The game loads each script for itself, so they are joined into
// one source: what a file imports stands above it, as its top level runs first in TypeScript, too.
import { ts, diagAtNode, importedPath } from './subset.mjs';
import { bindingNames } from './lang.mjs';

const isOwn = (stmt) => Boolean(stmt.moduleSpecifier) && stmt.moduleSpecifier.text.startsWith('.');

/** The files of `frontEnd`, each behind those it imports, the script last. */
export function inOrder(frontEnd) {
  const files = new Map([frontEnd, ...frontEnd.own].map((file) => [file.absInput, file]));
  const seen = new Set();
  const order = [];
  const visit = (file) => {
    if (!file || seen.has(file)) return;
    seen.add(file);
    for (const stmt of file.sourceFile.statements.filter(isOwn)) visit(files.get(importedPath(file.absInput, stmt.moduleSpecifier.text)));
    order.push(file);
  };
  visit(frontEnd);
  return order;
}

/** `files` as one text, or what keeps them apart. `where(line)` tells the file and line a line of it is from. */
export function join(files) {
  const diagnostics = [];
  const lines = [];
  const names = new Map();     // a name of a file's own -> the file
  const imported = new Map();  // a name out of the library -> what it is
  const values = new Set();    // of those, the ones some file imports as more than a type
  const gtts = files.map(({ sourceFile }) => sourceFile.statements.filter((stmt) => ts.isImportDeclaration(stmt) && !isOwn(stmt)));
  const itemsOf = (stmt) => {
    const items = stmt.importClause?.namedBindings;
    return items && ts.isNamedImports(items) ? items.elements : [];
  };
  for (const stmt of gtts.flat()) {
    for (const item of itemsOf(stmt)) if (!stmt.importClause.isTypeOnly && !item.isTypeOnly) values.add(item.name.text);
  }
  let text = '';
  files.forEach(({ sourceFile, fileLabel }, i) => {
    const refuse = (node, code, message) => diagnostics.push(diagAtNode(sourceFile, fileLabel, node, code, message));
    const taken = (name, what) => {
      const other = names.get(name.text) ?? imported.get(name.text);
      if (other === undefined || other === what) return;
      refuse(name, 'NAME_TAKEN', name.text === 'main' && !what.includes('::')
        ? `${names.get('main')} has a main() and is a script of its own: put what both use into a file without one`
        : `'${name.text}' is a name of ${other}, too: the files of a script become one, so call one of the two something else`);
    };
    let from = 0;
    const own = [];
    const replace = (node, by) => {
      const start = node.getStart(sourceFile);
      own.push(sourceFile.text.slice(from, start), by, sourceFile.text.slice(start, node.end).replace(/[^\n]/g, ''));
      from = node.end;
    };
    for (const stmt of sourceFile.statements) {
      if (stmt.modifiers?.some((m) => m.kind === ts.SyntaxKind.DefaultKeyword) || ts.isExportAssignment(stmt) || stmt.importClause?.name) {
        refuse(stmt, 'UNSUPPORTED_IMPORT', "'default' is not supported between files: export and import by name");
      }
      const items = stmt.importClause?.namedBindings ?? stmt.exportClause;
      if (ts.isExportDeclaration(stmt) || (ts.isImportDeclaration(stmt) && isOwn(stmt))) {
        const renamed = items && (ts.isNamespaceImport(items) || ts.isNamespaceExport(items) ? items : items.elements.find((e) => e.propertyName));
        if (renamed) refuse(renamed, 'UNSUPPORTED_IMPORT', "'as' is not supported between files: use the name the other file gives it");
        if (ts.isExportDeclaration(stmt) && stmt.moduleSpecifier && !isOwn(stmt)) {
          refuse(stmt, 'UNSUPPORTED_IMPORT', `import from ${stmt.moduleSpecifier.text} in the file that uses it`);
        }
        replace(stmt, '');
      } else if (gtts[i].includes(stmt)) {
        const spec = stmt.moduleSpecifier.text;
        const left = itemsOf(stmt).filter(({ name, propertyName }) => {
          const what = `${spec}::${(propertyName ?? name).text}`;
          taken(name, what);
          return !imported.has(name.text) && imported.set(name.text, what);
        }).map(({ name, propertyName }) => `${values.has(name.text) ? '' : 'type '}${propertyName ? `${propertyName.text} as ` : ''}${name.text}`);
        if (itemsOf(stmt).length) replace(stmt, left.length ? `import { ${left.join(', ')} } from ${JSON.stringify(spec)};` : '');
      } else {
        const declared = ts.isVariableStatement(stmt) ? stmt.declarationList.declarations.flatMap(bindingNames).map((d) => d.name) : [stmt.name];
        for (const name of declared.filter(Boolean)) {
          taken(name, fileLabel);
          names.set(name.text, fileLabel);
        }
      }
    }
    text += own.join('') + sourceFile.text.slice(from) + '\n';
    for (let line = 1; line <= sourceFile.getLineStarts().length; ++line) lines.push({ file: fileLabel, line });
  });
  return { text, diagnostics, where: (line) => lines[line - 1] ?? { line } };
}
