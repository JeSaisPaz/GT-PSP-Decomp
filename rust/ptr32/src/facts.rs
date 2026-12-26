//! `gt-ptr32 facts`: what the native (x86-64) build makes of every canonical rewrite file, one JSON object
//! per TU: the definition's ABI classes, every direct and indirect call with its argument classes and
//! source spans, and every expression that reads or writes a *native* pointer (8 bytes) in storage that is
//! not a plain local variable. tools/native/abi.py joins this with the EBOOT bytes.
#![allow(non_upper_case_globals)] // libclang cursor kinds as match patterns
use crate::clang::{self, *};
use clang_sys::*;
use serde_json::{json, Value};
use std::collections::BTreeMap;
use std::io::Write;
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::Mutex;

/// (class, size) of a by-value type: int/ptr/float/agg/void/unknown.
fn class_of(t: CXType) -> (&'static str, i64) {
    let c = unsafe { clang_getCanonicalType(t) };
    let size = unsafe { clang_Type_getSizeOf(c) };
    let cls = match c.kind {
        CXType_Void => return ("void", 0),
        CXType_Pointer | CXType_FunctionProto | CXType_FunctionNoProto | CXType_ConstantArray
        | CXType_IncompleteArray | CXType_VariableArray => return ("ptr", 8),
        CXType_Float | CXType_Double | CXType_LongDouble => "float",
        CXType_Record => "agg",
        CXType_Bool | CXType_Char_U | CXType_UChar | CXType_Char_S | CXType_SChar | CXType_UShort
        | CXType_Short | CXType_UInt | CXType_Int | CXType_ULong | CXType_Long | CXType_ULongLong
        | CXType_LongLong | CXType_Enum => "int",
        _ => "unknown",
    };
    (cls, size)
}

fn ty(t: CXType) -> Value {
    let (c, s) = class_of(t);
    json!({"c": c, "s": s, "t": type_spelling(t)})
}

fn is_ptr(t: CXType) -> bool {
    unsafe { clang_getCanonicalType(t) }.kind == CXType_Pointer
}

fn skip_wrappers(mut c: CXCursor) -> CXCursor {
    loop {
        let k = cursor_kind(c);
        if k == CXCursor_ParenExpr || k == CXCursor_UnexposedExpr || k == CXCursor_CStyleCastExpr {
            match cursor_children(c).pop() {
                Some(n) => c = n,
                None => return c,
            }
        } else {
            return c;
        }
    }
}

/// How control leaves a function without a value: every `return;` and the end of the body, each with the
/// statement that runs last before it (descending into the branches of a trailing if).
fn exits(body: CXCursor) -> Vec<Value> {
    fn last(stmt: Option<CXCursor>, ret: Value, out: &mut Vec<Value>) {
        let Some(s) = stmt else { return out.push(json!({"ret": ret, "k": "empty"})) };
        let kids = cursor_children(s);
        match cursor_kind(s) {
            CXCursor_CompoundStmt => last(kids.last().copied(), ret, out),
            CXCursor_ReturnStmt | CXCursor_BreakStmt | CXCursor_GotoStmt => {}
            CXCursor_IfStmt => {
                last(kids.get(1).copied(), ret.clone(), out);
                if kids.len() > 2 {
                    last(kids.get(2).copied(), ret, out);
                } else {
                    out.push(json!({"ret": ret, "k": "if-not-taken", "a": cursor_file_range(s).0}));
                }
            }
            k => {
                let (a, b) = cursor_file_range(s);
                let v = if k == CXCursor_CallExpr { "call" } else { "stmt" };
                out.push(json!({"ret": ret, "k": v, "a": a, "b": b}));
            }
        }
    }
    fn returns(c: CXCursor, out: &mut Vec<Value>) {
        let kids = cursor_children(c);
        for (i, k) in kids.iter().enumerate() {
            if cursor_kind(*k) == CXCursor_ReturnStmt {
                if cursor_children(*k).is_empty() {
                    let (a, b) = cursor_file_range(*k);
                    let prev = if cursor_kind(c) == CXCursor_CompoundStmt && i > 0 { Some(kids[i - 1]) } else { None };
                    last(prev, json!([a, b]), out);
                }
            } else {
                returns(*k, out);
            }
        }
    }
    let mut out = Vec::new();
    returns(body, &mut out);
    if cursor_children(body).last().is_none_or(|l| cursor_kind(*l) != CXCursor_ReturnStmt) {
        last(Some(body), Value::Null, &mut out);
    }
    out
}

/// Every `return expr;`: its span, the expression's span and whether it is a plain call.
fn value_returns(c: CXCursor) -> Vec<Value> {
    let mut out = Vec::new();
    for k in cursor_children(c) {
        if cursor_kind(k) == CXCursor_ReturnStmt {
            if let Some(&e) = cursor_children(k).first() {
                let ((a, b), (ea, eb)) = (cursor_file_range(k), cursor_file_range(e));
                let call = cursor_kind(skip_wrappers(e)) == CXCursor_CallExpr;
                out.push(json!({"a": a, "b": b, "ea": ea, "eb": eb, "call": call}));
            }
        } else {
            out.extend(value_returns(k));
        }
    }
    out
}

struct Ctx {
    file: CXFile,
    src: Vec<u8>,
    root: PathBuf,
    stack: Vec<CXCursor>,
    /// parameter, reads, writes (assignment, ++, address taken)
    params: Vec<(CXCursor, u32, u32)>,
    defs: Vec<Value>,
    decls: BTreeMap<String, Value>,
    calls: Vec<Value>,
    ptrs: Vec<Value>,
}

impl Ctx {
    fn text(&self, a: u32, b: u32) -> String {
        let (a, b) = (a as usize, (b as usize).min(self.src.len()));
        String::from_utf8_lossy(self.src.get(a..b).unwrap_or(&[])).into_owned()
    }

    fn rel(&self, f: CXFile) -> String {
        let p = file_name(f).unwrap_or_default();
        p.strip_prefix(&self.root).map(|x| x.display().to_string()).unwrap_or(p.display().to_string())
    }

    fn fn_type(&self, t: CXType) -> Value {
        let t = unsafe { clang_getCanonicalType(t) };
        let proto = t.kind == CXType_FunctionProto;
        let n = if proto { unsafe { clang_getNumArgTypes(t) } } else { 0 };
        let ps: Vec<Value> = (0..n).map(|i| ty(unsafe { clang_getArgType(t, i as u32) })).collect();
        json!({"r": ty(unsafe { clang_getResultType(t) }), "p": if proto { Value::from(ps) } else { Value::Null },
               "v": proto && unsafe { clang_isFunctionTypeVariadic(t) } != 0})
    }

    fn on_def(&mut self, c: CXCursor) {
        let mut params = Vec::new();
        self.params.clear();
        let mut body = (0, 0);
        for ch in cursor_children(c) {
            if cursor_kind(ch) == CXCursor_ParmDecl {
                let mut v = ty(unsafe { clang_getCursorType(ch) });
                let (a, b) = cursor_file_range(ch);
                v["n"] = cursor_spelling(ch).into();
                v["a"] = a.into();
                v["b"] = b.into();
                params.push(v);
                self.params.push((ch, 0, 0));
            } else if cursor_kind(ch) == CXCursor_CompoundStmt {
                body = cursor_file_range(ch);
            }
        }
        for ch in cursor_children(c) {
            self.walk(ch);
        }
        for (i, (_, uses, writes)) in self.params.iter().enumerate() {
            params[i]["u"] = (*uses).into();
            params[i]["w"] = (*writes).into();
        }
        let ft = unsafe { clang_getCursorType(c) };
        let mut v = self.fn_type(ft);
        v["n"] = cursor_spelling(c).into();
        v["p"] = params.into();
        v["a"] = cursor_file_range(c).0.into();
        v["na"] = cursor_loc(c).offset.into();
        v["ba"] = body.0.into();
        v["bb"] = body.1.into();
        let proto = unsafe { clang_getCanonicalCursor(c) }; // first declaration in the TU
        if unsafe { clang_equalCursors(proto, c) } == 0 {
            let (a, b) = cursor_file_range(proto);
            v["proto"] = json!({"file": self.rel(cursor_loc(proto).file), "a": a, "b": b, "na": cursor_loc(proto).offset});
        }
        v["rets"] = value_returns(c).into();
        v["exits"] = cursor_children(c).into_iter().filter(|b| cursor_kind(*b) == CXCursor_CompoundStmt)
            .flat_map(|b| exits(b)).collect::<Vec<_>>().into();
        v["static"] = (unsafe { clang_getCursorLinkage(c) } == CXLinkage_Internal).into();
        self.defs.push(v);
    }

    /// Is the value of the expression on top of the stack consumed?
    fn value_used(&self) -> bool {
        let Some(&p) = self.stack.last() else { return true };
        let k = cursor_kind(p);
        if k == CXCursor_CompoundStmt || k == CXCursor_LabelStmt || k == CXCursor_CaseStmt || k == CXCursor_DefaultStmt {
            return false;
        }
        if k == CXCursor_CStyleCastExpr {
            return unsafe { clang_getCursorType(p) }.kind != CXType_Void;
        }
        true
    }

    fn arg(&self, a: CXCursor) -> Value {
        let mut v = ty(unsafe { clang_getCursorType(a) });
        let (s, e) = cursor_file_range(a);
        v["a"] = s.into();
        v["b"] = e.into();
        let core = skip_wrappers(a);
        if cursor_kind(core) == CXCursor_DeclRefExpr {
            let d = unsafe { clang_getCursorReferenced(core) };
            if let Some(i) = self.params.iter().position(|(p, _, _)| unsafe { clang_equalCursors(*p, d) } != 0) {
                v["param"] = i.into();
            }
        }
        // Type before the implicit conversion to the parameter type.
        let mut inner = a;
        while cursor_kind(inner) == CXCursor_UnexposedExpr {
            match cursor_children(inner).pop() {
                Some(n) => inner = n,
                None => break,
            }
        }
        if class_of(unsafe { clang_getCursorType(a) }).0 == "int" {
            let r = unsafe { clang_Cursor_Evaluate(a) };
            if !r.is_null() {
                if unsafe { clang_EvalResult_getKind(r) } == CXEval_Int {
                    v["const"] = unsafe { clang_EvalResult_getAsLongLong(r) }.into();
                }
                unsafe { clang_EvalResult_dispose(r) };
            }
        }
        v["from"] = ty(unsafe { clang_getCursorType(inner) });
        v
    }

    fn on_call(&mut self, c: CXCursor) {
        let n = unsafe { clang_Cursor_getNumArguments(c) };
        let callee = unsafe { clang_getCursorReferenced(c) };
        let direct = cursor_kind(callee) == CXCursor_FunctionDecl;
        if direct && unsafe { clang_getCursorLinkage(callee) } == CXLinkage_Internal {
            return; // static inline helpers: same TU, checked by the compiler
        }
        let name = cursor_spelling(callee);
        if direct && name.starts_with("__builtin") {
            return;
        }
        let args: Vec<Value> = (0..n).map(|i| self.arg(unsafe { clang_Cursor_getArgument(c, i as u32) })).collect();
        let (a, b) = cursor_file_range(c);
        let mut v = json!({"a": a, "b": b, "args": args, "used": self.value_used(),
                           "line": cursor_loc(c).line});
        // Class the result is implicitly converted to, or used as.
        let mut top = c;
        for p in self.stack.iter().rev() {
            if cursor_kind(*p) != CXCursor_UnexposedExpr {
                break;
            }
            top = *p;
        }
        v["conv"] = class_of(unsafe { clang_getCursorType(top) }).0.into();
        // `x = call(...)` / `T x = call(...)`: the local that holds the result
        if let Some(p) = self.stack.iter().rev().find(|p| {
            let k = cursor_kind(**p);
            k != CXCursor_UnexposedExpr && k != CXCursor_ParenExpr && k != CXCursor_CStyleCastExpr
        }) {
            let lhs = match cursor_kind(*p) {
                CXCursor_VarDecl => Some(*p),
                CXCursor_BinaryOperator if unsafe { clang_getCursorBinaryOperatorKind(*p) } == CXBinaryOperator_Assign => {
                    cursor_children(*p).first().copied().filter(|l| cursor_kind(*l) == CXCursor_DeclRefExpr)
                }
                _ => None,
            };
            if let Some(l) = lhs {
                v["to"] = cursor_spelling(l).into();
            }
        }
        let head = cursor_children(c).first().copied().unwrap_or(c);
        if direct {
            v["n"] = name.clone().into();
            if !self.decls.contains_key(&name) {
                let mut d = self.fn_type(unsafe { clang_getCursorType(callee) });
                let l = cursor_loc(callee);
                let (da, db) = cursor_file_range(callee);
                d["file"] = self.rel(l.file).into();
                d["line"] = l.line.into();
                d["a"] = da.into();
                d["b"] = db.into();
                d["na"] = l.offset.into();
                self.decls.insert(name, d);
            }
        } else {
            let mut t = unsafe { clang_getCanonicalType(clang_getCursorType(head)) };
            if t.kind == CXType_Pointer {
                t = unsafe { clang_getPointeeType(t) };
            }
            v["fn"] = self.fn_type(t);
            let (ha, hb) = cursor_file_range(head);
            v["head"] = self.text(ha, hb).into();
        }
        self.calls.push(v);
    }

    fn ptr_site(&mut self, kind: &str, c: CXCursor, detail: String) {
        let (a, b) = cursor_file_range(c);
        let t = type_spelling(unsafe { clang_getCursorType(c) });
        let parent = self.stack.last().map(|p| cursor_file_range(*p)).unwrap_or((a, b));
        self.ptrs.push(json!({"k": kind, "a": a, "b": b, "t": t, "line": cursor_loc(c).line,
                              "x": self.text(a, b), "ctx": self.text(parent.0, parent.1), "d": detail}));
    }

    /// Native pointer storage is legitimate only in a local variable (or an element of a local array).
    /// `base` is the pointer expression an lvalue goes through.
    fn is_local_storage(&self, base: CXCursor) -> bool {
        let c = skip_wrappers(base);
        match cursor_kind(c) {
            CXCursor_DeclRefExpr => {
                let d = unsafe { clang_getCursorReferenced(c) };
                let arr = unsafe { clang_getCanonicalType(clang_getCursorType(d)) }.kind;
                cursor_kind(d) == CXCursor_VarDecl
                    && unsafe { clang_getCursorLinkage(d) } == CXLinkage_NoLinkage
                    && (arr == CXType_ConstantArray || arr == CXType_VariableArray)
            }
            CXCursor_ArraySubscriptExpr => {
                let is_arr = unsafe { clang_getCanonicalType(clang_getCursorType(c)) }.kind == CXType_ConstantArray;
                is_arr && cursor_children(c).first().is_some_and(|b| self.is_local_storage(*b))
            }
            CXCursor_UnaryOperator => {
                (unsafe { clang_getCursorUnaryOperatorKind(c) }) == CXUnaryOperator_AddrOf
                    && cursor_children(c).first().is_some_and(|x| cursor_kind(skip_wrappers(*x)) == CXCursor_DeclRefExpr)
            }
            _ => false,
        }
    }

    /// Counts a write when the first operand of `c` is a parameter.
    fn note_write(&mut self, c: CXCursor) {
        let Some(x) = cursor_children(c).first().map(|x| skip_wrappers(*x)) else { return };
        if cursor_kind(x) == CXCursor_DeclRefExpr {
            let d = unsafe { clang_getCursorReferenced(x) };
            if let Some(p) = self.params.iter_mut().find(|(p, _, _)| unsafe { clang_equalCursors(*p, d) } != 0) {
                p.2 += 1;
            }
        }
    }

    fn on_expr(&mut self, c: CXCursor) {
        let k = cursor_kind(c);
        match k {
            CXCursor_CallExpr => self.on_call(c),
            CXCursor_DeclRefExpr => {
                let d = unsafe { clang_getCursorReferenced(c) };
                // `(void) p;` is not a use
                let voided = self.stack.iter().rev().take_while(|p| {
                    let k = cursor_kind(**p);
                    k == CXCursor_UnexposedExpr || k == CXCursor_ParenExpr || k == CXCursor_CStyleCastExpr
                }).any(|p| unsafe { clang_getCursorType(*p) }.kind == CXType_Void);
                if !voided {
                    if let Some(p) = self.params.iter_mut().find(|(p, _, _)| unsafe { clang_equalCursors(*p, d) } != 0) {
                        p.1 += 1;
                    }
                }
                if cursor_kind(d) == CXCursor_VarDecl && unsafe { clang_getCursorLinkage(d) } != CXLinkage_NoLinkage {
                    let mut t = unsafe { clang_getCanonicalType(clang_getCursorType(d)) };
                    while t.kind == CXType_ConstantArray || t.kind == CXType_IncompleteArray {
                        t = unsafe { clang_getCanonicalType(clang_getArrayElementType(t)) };
                    }
                    if t.kind == CXType_Pointer {
                        self.ptr_site("global", c, String::new());
                    }
                }
            }
            CXCursor_BinaryOperator | CXCursor_CompoundAssignOperator => {
                let assigns = k == CXCursor_CompoundAssignOperator
                    || unsafe { clang_getCursorBinaryOperatorKind(c) } == CXBinaryOperator_Assign;
                if assigns {
                    self.note_write(c);
                }
            }
            CXCursor_MemberRefExpr if is_ptr(unsafe { clang_getCursorType(c) }) => {
                self.ptr_site("member", c, String::new())
            }
            CXCursor_ArraySubscriptExpr if is_ptr(unsafe { clang_getCursorType(c) }) => {
                if !cursor_children(c).first().is_some_and(|b| self.is_local_storage(*b)) {
                    self.ptr_site("index", c, String::new());
                }
            }
            CXCursor_UnaryOperator => {
                let op = unsafe { clang_getCursorUnaryOperatorKind(c) };
                if (CXUnaryOperator_PostInc..=CXUnaryOperator_AddrOf).contains(&op) {
                    self.note_write(c);
                }
                let Some(&x) = cursor_children(c).first() else { return };
                if op == CXUnaryOperator_Deref && is_ptr(unsafe { clang_getCursorType(c) }) {
                    if !self.is_local_storage(x) {
                        self.ptr_site("deref", c, String::new());
                    }
                } else if op == CXUnaryOperator_AddrOf && is_ptr(unsafe { clang_getCursorType(x) }) {
                    // Address of a native pointer: a callee that treats it as a guest slot uses 4 bytes.
                    let core = skip_wrappers(x);
                    if cursor_kind(core) == CXCursor_DeclRefExpr {
                        self.ptr_site("addr-of-local", c, self.enclosing_call(c));
                    }
                }
            }
            CXCursor_UnaryExpr => {
                // sizeof: 8 on x86-64 and pointer-typed operand
                let (a, b) = cursor_file_range(c);
                let t = self.text(a, b);
                if t.starts_with("sizeof") && t.contains('*') {
                    self.ptr_site("sizeof", c, String::new());
                }
            }
            _ => {}
        }
        // A local array of native pointers decaying to a call argument.
        if k == CXCursor_DeclRefExpr {
            let t = unsafe { clang_getCanonicalType(clang_getCursorType(c)) };
            if t.kind == CXType_ConstantArray && is_ptr(unsafe { clang_getArrayElementType(t) }) {
                let call = self.enclosing_call(c);
                if !call.is_empty() {
                    self.ptr_site("array-escape", c, call);
                }
            }
        }
    }

    /// Name of the call the expression is an argument of (through casts and parentheses), or "".
    fn enclosing_call(&self, _c: CXCursor) -> String {
        for p in self.stack.iter().rev() {
            let k = cursor_kind(*p);
            if k == CXCursor_CallExpr {
                let s = cursor_spelling(*p);
                return if s.is_empty() { "(indirect)".into() } else { s };
            }
            if k != CXCursor_ParenExpr && k != CXCursor_UnexposedExpr && k != CXCursor_CStyleCastExpr {
                break;
            }
        }
        String::new()
    }

    fn walk(&mut self, c: CXCursor) {
        self.on_expr(c);
        self.stack.push(c);
        for ch in cursor_children(c) {
            self.walk(ch);
        }
        self.stack.pop();
    }
}

fn collect(root: &Path, rel: &str) -> Value {
    let file = root.join(rel);
    let folder = file.parent().unwrap().to_path_buf();
    let parsed = match clang::parse_tu(&file, &root.join("rewrite/include"), &folder, false, Arch::Host) {
        Ok(t) => t,
        Err(e) => return json!({"file": rel, "error": e}),
    };
    let errs = diagnostics_errors(parsed.tu);
    let cpath = std::ffi::CString::new(file.to_str().unwrap()).unwrap();
    let mut x = Ctx {
        file: unsafe { clang_getFile(parsed.tu, cpath.as_ptr()) },
        src: std::fs::read(&file).unwrap_or_default(),
        root: root.to_path_buf(),
        stack: Vec::new(),
        params: Vec::new(),
        defs: Vec::new(),
        decls: BTreeMap::new(),
        calls: Vec::new(),
        ptrs: Vec::new(),
    };
    for c in cursor_children(unsafe { clang_getTranslationUnitCursor(parsed.tu) }) {
        if cursor_kind(c) == CXCursor_FunctionDecl
            && unsafe { clang_isCursorDefinition(c) } != 0
            && cursor_loc(c).file == x.file
        {
            x.on_def(c);
        }
    }
    json!({"file": rel, "errors": errs, "defs": x.defs, "decls": x.decls, "calls": x.calls, "ptrs": x.ptrs})
}

/// Writes one JSON line per file, in input order.
pub fn run_facts(root: &Path, files: &[String], out: &Path, jobs: usize, lib: &Lib) -> Result<(), String> {
    let next = AtomicUsize::new(0);
    let rows: Mutex<Vec<Option<String>>> = Mutex::new(vec![None; files.len()]);
    std::thread::scope(|s| {
        for _ in 0..jobs {
            s.spawn(|| {
                clang::attach(lib);
                loop {
                    let i = next.fetch_add(1, Ordering::Relaxed);
                    let Some(f) = files.get(i) else { break };
                    let line = collect(root, f).to_string();
                    rows.lock().unwrap()[i] = Some(line);
                }
            });
        }
    });
    let f = std::fs::File::create(out).map_err(|e| format!("{}: {}", out.display(), e))?;
    let mut w = std::io::BufWriter::new(f);
    for r in rows.into_inner().unwrap() {
        writeln!(w, "{}", r.unwrap_or_default()).map_err(|e| e.to_string())?;
    }
    w.flush().map_err(|e| e.to_string())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn reports_calls_and_native_pointer_storage() {
        let repo = crate::find_root();
        let lib = clang::init(&repo).unwrap();
        clang::attach(&lib);
        let tmp = crate::temp_dir("facts");
        std::fs::create_dir_all(tmp.path().join("rewrite/include")).unwrap();
        std::fs::create_dir_all(tmp.path().join("rewrite/x")).unwrap();
        std::fs::copy(repo.join("rewrite/include/gt_types.h"), tmp.path().join("rewrite/include/gt_types.h")).unwrap();
        std::fs::write(
            tmp.path().join("rewrite/x/a.c"),
            "#include \"gt_types.h\"\nextern u32 callee(float f, void *p);\nextern void out(void **slot);\n\
             float fn(void *a, u32 unused, float g)\n{\n  void *local[2];\n  void *q;\n  (void) unused;\n\
             local[0] = a;\n  callee(g, ((void **) a)[3]);\n  q = *((void **) a);\n  out(&q);\n\
             return callee(1.0f, local[0]) ? g : 0.0f;\n}\n",
        )
        .unwrap();
        let v = collect(tmp.path(), "rewrite/x/a.c");
        assert_eq!(v["errors"].as_array().unwrap().len(), 0, "{v}");
        let d = &v["defs"][0];
        assert_eq!(d["r"]["c"], "float");
        let uses: Vec<u64> = d["p"].as_array().unwrap().iter().map(|p| p["u"].as_u64().unwrap()).collect();
        assert_eq!(uses, [3, 0, 2]);
        let used: Vec<bool> = v["calls"].as_array().unwrap().iter().map(|c| c["used"].as_bool().unwrap()).collect();
        assert_eq!(used, [false, false, true]);
        assert_eq!(v["calls"][0]["args"][0]["param"], 2);
        let kinds: Vec<&str> = v["ptrs"].as_array().unwrap().iter().map(|p| p["k"].as_str().unwrap()).collect();
        assert_eq!(kinds, ["index", "deref", "addr-of-local"]);
        assert_eq!(v["ptrs"][2]["d"], "out");
        std::fs::write(
            tmp.path().join("rewrite/x/b.c"),
            "extern void f(int a);\nextern int g(void);\nvoid h(int a)\n{\n  int r;\n  r = g();\n  if (r)\n  {\n    f(1);\n    return;\n  }\n\
             if (a) f(2); else a = 3;\n}\n",
        )
        .unwrap();
        let v = collect(tmp.path(), "rewrite/x/b.c");
        let kinds: Vec<&str> = v["defs"][0]["exits"].as_array().unwrap().iter().map(|p| p["k"].as_str().unwrap()).collect();
        assert_eq!(kinds, ["call", "call", "stmt"]);
        assert_eq!(v["calls"][0]["to"], "r");
        assert_eq!(v["defs"][0]["rets"].as_array().unwrap().len(), 0);
        assert_eq!(v["calls"][1]["args"][0]["const"], 1);
        assert_eq!(v["defs"][0]["p"][0]["w"], 1);
    }
}
