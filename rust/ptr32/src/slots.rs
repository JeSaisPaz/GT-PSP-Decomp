//! `gt-ptr32 slots`: pointers stored in guest memory outside struct members. The PSP stores 4 bytes where
//! x86-64 C reads and writes 8 through a `T **`, so every pointer to a pointer becomes a pointer to a
//! 32-bit slot, `GT_PTR32(T) *`, and every lvalue of such storage goes through GT_LOAD_P / GT_STORE_P.
//!
//! Locals, parameters and results stay native pointers. A callee that fills `&local` writes only the low
//! four bytes, so such a local starts at zero natively (GT_SLOT_INIT; empty on the PSP). Local arrays whose
//! address leaves the function become arrays of slots. psp-gcc output does not change: all macros are the
//! identity there (tools/ptr32/gate.sh). A second run changes nothing.
#![allow(non_upper_case_globals)] // libclang cursor kinds as match patterns
use crate::clang::{self, *};
use clang_sys::*;
use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet};
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::Mutex;

/// Replacement of [a, b) by text. Order at one offset: closing brackets (inner first), opening brackets
/// (outer first), then the text that is replaced.
#[derive(Clone, Debug, PartialEq, Eq, PartialOrd, Ord)]
struct Edit {
    a: u32,
    class: u8,
    depth: i32,
    b: u32,
    text: String,
}

fn close(a: u32, depth: usize, text: &str) -> Edit {
    Edit { a, class: 0, depth: -(depth as i32), b: a, text: text.into() }
}

fn open(a: u32, depth: usize, text: String) -> Edit {
    Edit { a, class: 1, depth: depth as i32, b: a, text }
}

fn replace(a: u32, b: u32, text: String) -> Edit {
    Edit { a, class: 2, depth: 0, b, text }
}

fn canon(t: CXType) -> CXType {
    unsafe { clang_getCanonicalType(t) }
}

/// The pointed-to type as it is spelled, through pointer typedefs.
fn pointee(t: CXType) -> CXType {
    let mut t = t;
    loop {
        match t.kind {
            CXType_Elaborated => t = unsafe { clang_Type_getNamedType(t) },
            CXType_Typedef => t = unsafe { clang_getTypedefDeclUnderlyingType(clang_getTypeDeclaration(t)) },
            CXType_Pointer => return unsafe { clang_getPointeeType(t) },
            _ => return unsafe { clang_getPointeeType(canon(t)) },
        }
    }
}

fn is_ptr(t: CXType) -> bool {
    canon(t).kind == CXType_Pointer
}

fn is_fn(t: CXType) -> bool {
    matches!(canon(t).kind, CXType_FunctionProto | CXType_FunctionNoProto)
}

fn is_array(t: CXType) -> bool {
    matches!(canon(t).kind, CXType_ConstantArray | CXType_IncompleteArray | CXType_VariableArray)
}

fn array_elem(t: CXType) -> CXType {
    let mut t = t;
    while is_array(t) {
        t = unsafe { clang_getArrayElementType(canon(t)) };
    }
    t
}

/// How a slot holding a value of pointer type t is spelled: (slot type, GT_LOAD_ macro, its first argument).
fn slot_of(t: CXType) -> Option<(String, &'static str, String)> {
    let p = pointee(t);
    if is_fn(p) {
        let n = type_spelling(t);
        let n = n.trim_start_matches("const ").to_string();
        return (!n.contains('(')).then(|| (format!("GT_FNPTR32({n})"), "GT_LOAD_FN", n));
    }
    let e = if is_ptr(p) { slot_of(p)?.0 } else { type_spelling(p) };
    (!e.contains("unnamed") && !e.contains("anonymous") && !e.contains('[')).then(|| (format!("GT_PTR32({e})"), "GT_LOAD_P", e))
}

struct Names {
    /// every type name visible in the TU
    types: HashSet<String>,
    /// typedef names of data pointers -> slot spelling; of function pointers -> slot spelling
    ptrs: HashMap<String, String>,
}

struct Tok {
    a: usize,
    b: usize,
    ident: bool,
}

/// Identifiers and punctuation outside comments, strings and character constants.
fn lex(s: &[u8]) -> Vec<Tok> {
    let mut out = Vec::new();
    let mut i = 0;
    while i < s.len() {
        let c = s[i];
        if c.is_ascii_whitespace() {
            i += 1;
        } else if s[i..].starts_with(b"/*") {
            i = s[i + 2..].windows(2).position(|w| w == b"*/").map_or(s.len(), |k| i + k + 4);
        } else if s[i..].starts_with(b"//") {
            i = s[i..].iter().position(|c| *c == b'\n').map_or(s.len(), |k| i + k);
        } else if c == b'"' || c == b'\'' {
            i += 1;
            while i < s.len() && s[i] != c {
                i += 1 + (s[i] == b'\\') as usize;
            }
            i += 1;
            out.push(Tok { a: i - 1, b: i, ident: false });
        } else if c.is_ascii_alphanumeric() || c == b'_' {
            let a = i;
            while i < s.len() && (s[i].is_ascii_alphanumeric() || s[i] == b'_') {
                i += 1;
            }
            out.push(Tok { a, b: i, ident: !c.is_ascii_digit() });
        } else {
            out.push(Tok { a: i, b: i + 1, ident: false });
            i += 1;
        }
    }
    out
}

const QUALS: [&[u8]; 3] = [b"const", b"volatile", b"restrict"];
const BASE: [&[u8]; 12] = [
    b"void", b"char", b"short", b"int", b"long", b"float", b"double", b"signed", b"unsigned", b"struct", b"union", b"enum",
];

/// Edits for the types spelled in `src`: `T **` -> `GT_PTR32(T) *`, a pointer typedef followed by `*`, and
/// pointer types as the argument of sizeof / GT_PTR32 / GT_LOAD_P.
fn type_edits(src: &[u8], names: &Names, skip: &[(u32, u32)], out: &mut BTreeSet<Edit>) {
    let toks = lex(src);
    let text = |i: usize| toks.get(i).map_or(&b""[..], |t| &src[t.a..t.b]);
    let is_type = |i: usize| {
        toks.get(i).is_some_and(|t| t.ident)
            && (BASE.contains(&text(i)) || std::str::from_utf8(text(i)).is_ok_and(|n| names.types.contains(n)))
    };
    let mut i = 0;
    while i < toks.len() {
        // [i, j): a type name with its qualifiers
        let mut j = i;
        let mut name = None;
        while toks.get(j).is_some_and(|t| t.ident) {
            if QUALS.contains(&text(j)) {
            } else if is_type(j) && (name.is_none() || BASE.contains(&text(name.unwrap()))) {
                name = Some(j);
            } else if name.is_some_and(|n| [&b"struct"[..], b"union", b"enum"].contains(&text(n))) {
                name = Some(j); // a tag
            } else {
                break;
            }
            j += 1;
        }
        let Some(n) = name else {
            i = i.max(j.min(i + 1)) + 1;
            continue;
        };
        let start = toks[i].a;
        let mut inner = String::from_utf8_lossy(&src[start..toks[j - 1].b]).into_owned();
        let mut end = toks[j - 1].b;
        let mut k = j; // next token
        let mut slots = 0;
        let in_macro = i >= 2 && text(i - 1) == b"(" && [&b"sizeof"[..], b"GT_PTR32", b"GT_LOAD_P"].contains(&text(i - 2));
        if let Some(slot) = names.ptrs.get(std::str::from_utf8(text(n)).unwrap_or("")) {
            if text(k) == b"*" || in_macro && [&b","[..], b")"].contains(&text(k)) {
                let konst = (i..j).any(|q| text(q) == b"const");
                inner = format!("{slot}{}", if konst { " const" } else { "" });
                slots = 1;
            }
        }
        loop {
            if text(k) != b"*" {
                break;
            }
            let mut q = k + 1;
            while QUALS.contains(&text(q)) {
                q += 1;
            }
            let more = text(q) == b"*" || in_macro && [&b","[..], b")"].contains(&text(q));
            if !more {
                break;
            }
            // qualifiers between this star and the next one belong to the slot
            let held: String = (k + 1..q).map(|x| format!(" {}", String::from_utf8_lossy(text(x)))).collect();
            inner = format!("GT_PTR32({inner}){held}");
            slots += 1;
            end = toks[q - 1].b;
            k = q;
        }
        if src.get(end) == Some(&b'*') {
            inner.push(' ');
        }
        if slots > 0 && !skip.iter().any(|(a, b)| *a as usize <= start && end <= *b as usize) {
            out.insert(replace(start as u32, end as u32, inner));
        }
        i = k.max(i + 1);
    }
}

struct Walker<'a> {
    file: CXFile,
    src: &'a [u8],
    names: &'a Names,
    stack: Vec<CXCursor>,
    /// local arrays of pointers whose address leaves the function (declaration offsets)
    escaping: HashSet<u32>,
    edits: BTreeSet<Edit>,
    /// declaration ranges rewritten as a whole
    decls: Vec<(u32, u32)>,
    /// expressions already wrapped: a macro may use its argument more than once
    done: HashSet<(u32, u32)>,
    failed: Vec<String>,
}

fn offset(c: CXCursor) -> u32 {
    cursor_loc(c).offset
}

fn peel(mut c: CXCursor) -> CXCursor {
    while matches!(cursor_kind(c), CXCursor_ParenExpr | CXCursor_UnexposedExpr | CXCursor_CStyleCastExpr) {
        match cursor_children(c).pop() {
            Some(n) => c = n,
            None => break,
        }
    }
    c
}

fn local_or_static(d: CXCursor) -> bool {
    cursor_kind(d) == CXCursor_VarDecl
        && matches!(unsafe { clang_getCursorLinkage(d) }, CXLinkage_NoLinkage | CXLinkage_Internal)
}

impl Walker<'_> {
    fn fail(&mut self, c: CXCursor, why: &str) {
        self.failed.push(format!("{}: {why}", cursor_loc(c).line));
    }

    fn here(&self, c: CXCursor) -> bool {
        cursor_loc(c).file == self.file
    }

    /// Declarator text up to the name -> slot type. `T *name`, `T *name[n]`, with one more level when the
    /// variable itself is guest storage.
    fn decl_edit(&mut self, d: CXCursor, elem: CXType) {
        let (a, _) = cursor_file_range(d);
        let na = offset(d);
        if a >= na || na as usize > self.src.len() {
            return;
        }
        let head = &self.src[a as usize..na as usize];
        if head.windows(8).any(|w| w == b"GT_PTR32") || head.windows(10).any(|w| w == b"GT_FNPTR32") {
            return; // already a slot
        }
        let Some((slot, _, _)) = slot_of(elem) else { return self.fail(d, "unspelled pointer type") };
        let toks = lex(head);
        let mut i = 0;
        let mut storage = String::new();
        while i < toks.len() && [&b"extern"[..], b"static"].contains(&&head[toks[i].a..toks[i].b]) {
            storage += &format!("{} ", String::from_utf8_lossy(&head[toks[i].a..toks[i].b]));
            i += 1;
        }
        if head.contains(&b',') || head.contains(&b'(') {
            return self.fail(d, "declarator list");
        }
        // qualifiers after the last star belong to the slot
        let quals: String = toks.iter().rev().take_while(|t| t.ident).map(|t| String::from_utf8_lossy(&head[t.a..t.b]).into_owned())
            .filter(|q| QUALS.contains(&q.as_bytes())).map(|q| format!("{q} ")).collect();
        let quals = if head.contains(&b'*') { quals } else { String::new() };
        self.decls.push((a, na));
        self.edits.insert(replace(a, na, format!("{storage}{slot} {quals}")));
    }

    /// The array variable an element or decay refers to, when it is this function's own storage.
    fn own_array(&self, base: CXCursor) -> Option<CXCursor> {
        let c = peel(base);
        if cursor_kind(c) == CXCursor_ArraySubscriptExpr {
            return is_array(unsafe { clang_getCursorType(c) }).then(|| cursor_children(c).first().and_then(|b| self.own_array(*b)))?;
        }
        if cursor_kind(c) != CXCursor_DeclRefExpr {
            return None;
        }
        let d = unsafe { clang_getCursorReferenced(c) };
        (local_or_static(d) && is_array(unsafe { clang_getCursorType(d) })).then_some(d)
    }

    fn find_escaping(&mut self, c: CXCursor) {
        if cursor_kind(c) == CXCursor_DeclRefExpr {
            let d = unsafe { clang_getCursorReferenced(c) };
            let t = unsafe { clang_getCursorType(d) };
            if local_or_static(d) && is_array(t) && is_ptr(array_elem(t)) {
                // Fully indexed and read or assigned in place: private storage. Anything else decays.
                let mut p = self.stack.iter().rev().filter(|p| !matches!(cursor_kind(**p), CXCursor_ParenExpr | CXCursor_UnexposedExpr));
                let mut own = false;
                let mut top = p.next().copied();
                while let Some(x) = top.filter(|x| cursor_kind(*x) == CXCursor_ArraySubscriptExpr) {
                    own = !is_array(unsafe { clang_getCursorType(x) });
                    top = p.next().copied();
                }
                if let Some(x) = top {
                    own &= !(cursor_kind(x) == CXCursor_UnaryOperator && unsafe { clang_getCursorUnaryOperatorKind(x) } == CXUnaryOperator_AddrOf);
                    own |= cursor_kind(x) == CXCursor_UnaryExpr; // sizeof
                }
                if !own {
                    self.escaping.insert(offset(d));
                }
            }
        }
        self.stack.push(c);
        for ch in cursor_children(c) {
            self.find_escaping(ch);
        }
        self.stack.pop();
    }

    /// An lvalue holding a pointer in 32 bits.
    fn site(&mut self, c: CXCursor) {
        let depth = self.stack.len();
        let (a, b) = cursor_file_range(c);
        if !self.done.insert((a, b)) {
            return;
        }
        let s = self.src.get(a as usize..b as usize).unwrap_or(&[]);
        let spelled = match cursor_kind(c) {
            CXCursor_UnaryOperator => s.first() == Some(&b'*'),
            CXCursor_ArraySubscriptExpr => s.last() == Some(&b']'),
            _ => s == cursor_spelling(c).as_bytes(),
        };
        if !spelled {
            return self.fail(c, "a slot inside a macro body");
        }
        let t = unsafe { clang_getCursorType(c) };
        let Some((_, load, arg)) = slot_of(t) else { return self.fail(c, "unspelled pointer type") };
        // outermost parenthesis of the lvalue, and what is done with it
        let mut top = c;
        let mut up = self.stack.len();
        while up > 0 && cursor_kind(self.stack[up - 1]) == CXCursor_ParenExpr {
            up -= 1;
            top = self.stack[up];
        }
        let parent = up.checked_sub(1).map(|u| self.stack[u]);
        let pk = parent.map_or(0, cursor_kind);
        if pk == CXCursor_UnaryExpr {
            return; // sizeof
        }
        if pk == CXCursor_UnaryOperator {
            let op = unsafe { clang_getCursorUnaryOperatorKind(parent.unwrap()) };
            if op == CXUnaryOperator_AddrOf {
                return;
            }
            if (CXUnaryOperator_PostInc..=CXUnaryOperator_PreDec).contains(&op) {
                return self.fail(c, "++/-- of a slot");
            }
        }
        if pk == CXCursor_CompoundAssignOperator && offset_eq(cursor_children(parent.unwrap()).first(), top) {
            return self.fail(c, "compound assignment to a slot");
        }
        let assign = pk == CXCursor_BinaryOperator
            && unsafe { clang_getCursorBinaryOperatorKind(parent.unwrap()) } == CXBinaryOperator_Assign
            && offset_eq(cursor_children(parent.unwrap()).first(), top);
        if !assign {
            self.edits.insert(open(a, depth, format!("{load}({arg}, ")));
            self.edits.insert(close(b, depth, ")"));
            return;
        }
        let ch = cursor_children(parent.unwrap());
        let (la, lb) = cursor_file_range(ch[0]);
        let (ra, rb) = cursor_file_range(ch[1]);
        let gap = &self.src[lb as usize..ra as usize];
        let Some(eq) = gap.iter().position(|c| *c == b'=') else { return self.fail(c, "no = in the assignment") };
        let used = self.value_used(up - 1);
        self.edits.insert(open(la, up, if used { format!("{load}({arg}, GT_STORE_P(") } else { "GT_STORE_P(".into() }));
        self.edits.insert(replace(lb, lb + eq as u32 + 1, ",".into()));
        self.edits.insert(close(rb, up, if used { "))" } else { ")" }));
    }

    /// Is the value of the expression at stack[i] consumed?
    fn value_used(&self, i: usize) -> bool {
        let mut i = i;
        while i > 0 {
            let p = self.stack[i - 1];
            match cursor_kind(p) {
                CXCursor_ParenExpr => i -= 1,
                CXCursor_CompoundStmt | CXCursor_LabelStmt | CXCursor_CaseStmt | CXCursor_DefaultStmt => return false,
                CXCursor_IfStmt | CXCursor_WhileStmt | CXCursor_ForStmt | CXCursor_DoStmt | CXCursor_SwitchStmt => {
                    // a branch or a loop header clause: only the condition is read
                    return cursor_kind(p) != CXCursor_ForStmt && offset_eq(cursor_children(p).first(), self.stack[i]);
                }
                CXCursor_BinaryOperator if unsafe { clang_getCursorBinaryOperatorKind(p) } == CXBinaryOperator_Comma => {
                    if offset_eq(cursor_children(p).first(), self.stack[i]) {
                        return false;
                    }
                    i -= 1;
                }
                _ => return true,
            }
        }
        true
    }

    /// `&x` of a native pointer variable: the slot view of its low four bytes.
    fn address_of_native(&mut self, c: CXCursor, d: CXCursor) {
        let t = unsafe { clang_getCursorType(d) };
        let mut to = None;
        for p in self.stack.iter().rev() {
            match cursor_kind(*p) {
                CXCursor_ParenExpr => {}
                CXCursor_UnexposedExpr => to = Some(unsafe { clang_getCursorType(*p) }),
                CXCursor_CStyleCastExpr => {
                    to = Some(unsafe { clang_getCursorType(*p) });
                    if is_ptr(to.unwrap()) {
                        break;
                    }
                }
                CXCursor_UnaryOperator if unsafe { clang_getCursorUnaryOperatorKind(*p) } == CXUnaryOperator_Deref => return, // *&x
                _ => break,
            }
        }
        if to.is_none_or(|t| is_ptr(t) && is_ptr(pointee(t)))
            && !self.stack.iter().rev().take_while(|p| matches!(cursor_kind(**p), CXCursor_ParenExpr | CXCursor_UnexposedExpr | CXCursor_CStyleCastExpr))
                .any(|p| cursor_kind(*p) == CXCursor_CStyleCastExpr)
        {
            let Some((slot, _, _)) = slot_of(t) else { return self.fail(c, "unspelled pointer type") };
            let (a, b) = cursor_file_range(c);
            if self.src.get(a as usize) != Some(&b'&') {
                return self.fail(c, "an address inside a macro body");
            }
            if self.done.insert((a, b)) {
                self.edits.insert(open(a, self.stack.len(), format!("({slot} *) ")));
            }
        }
        if cursor_kind(d) == CXCursor_VarDecl && self.here(d) {
            let end = offset(d) + cursor_spelling(d).len() as u32;
            let rest = self.src.get(end as usize..).unwrap_or(&[]);
            let next = rest.iter().find(|c| !c.is_ascii_whitespace());
            if matches!(next, Some(b';' | b',')) {
                self.edits.insert(open(end, 0, " GT_SLOT_INIT".into()));
            }
        }
    }

    fn walk(&mut self, c: CXCursor) {
        let t = unsafe { clang_getCursorType(c) };
        match cursor_kind(c) {
            CXCursor_VarDecl => self.variable(c),
            CXCursor_ParmDecl => self.parameter(c),
            CXCursor_DeclRefExpr if is_ptr(t) => {
                let d = unsafe { clang_getCursorReferenced(c) };
                if cursor_kind(d) == CXCursor_VarDecl && !local_or_static(d) {
                    self.site(c);
                }
            }
            CXCursor_ArraySubscriptExpr if is_ptr(t) => {
                let own = cursor_children(c).first().and_then(|b| self.own_array(*b));
                if own.is_none_or(|d| self.escaping.contains(&offset(d))) {
                    self.site(c);
                }
            }
            CXCursor_UnaryOperator => {
                let op = unsafe { clang_getCursorUnaryOperatorKind(c) };
                let x = cursor_children(c).first().copied();
                if op == CXUnaryOperator_Deref && is_ptr(t) {
                    let own = x.and_then(|b| self.own_array(b));
                    let native = x.is_some_and(|x| cursor_kind(peel(x)) == CXCursor_UnaryOperator && peel_is_address_of_var(peel(x)));
                    if !native && own.is_none_or(|d| self.escaping.contains(&offset(d))) {
                        self.site(c);
                    }
                } else if op == CXUnaryOperator_AddrOf {
                    let v = x.map(peel).filter(|v| cursor_kind(*v) == CXCursor_DeclRefExpr && is_ptr(unsafe { clang_getCursorType(*v) }));
                    if let Some(d) = v.map(|v| unsafe { clang_getCursorReferenced(v) }) {
                        if cursor_kind(d) == CXCursor_ParmDecl || local_or_static(d) {
                            self.address_of_native(c, d);
                        }
                    }
                }
            }
            _ => {}
        }
        self.stack.push(c);
        for ch in cursor_children(c) {
            self.walk(ch);
        }
        self.stack.pop();
    }

    fn variable(&mut self, d: CXCursor) {
        let t = unsafe { clang_getCursorType(d) };
        let e = array_elem(t);
        if !self.here(d) || !is_ptr(e) {
            return;
        }
        let guest = !local_or_static(d);
        if guest || is_array(t) && self.escaping.contains(&offset(d)) {
            if is_fn(pointee(e)) && slot_of(e).is_none() {
                return self.fail(d, "unspelled function pointer");
            }
            let list = cursor_children(d).into_iter().find(|c| cursor_kind(*c) == CXCursor_InitListExpr);
            if let Some(l) = list {
                let zero = cursor_children(l).iter().all(|x| cursor_kind(peel(*x)) == CXCursor_IntegerLiteral);
                if !zero {
                    return self.fail(d, "initialized array of slots");
                }
            }
            self.decl_edit(d, e);
        }
    }

    /// `T *names[]` as a parameter
    fn parameter(&mut self, d: CXCursor) {
        let t = unsafe { clang_getCursorType(d) };
        if !self.here(d) || !(is_ptr(t) && is_ptr(pointee(t)) || is_array(t) && is_ptr(array_elem(t))) {
            return;
        }
        let (_, b) = cursor_file_range(d);
        let na = offset(d);
        if na < b && self.src.get(na as usize..b as usize).is_some_and(|s| s.contains(&b'[')) {
            let e = if is_array(t) { array_elem(t) } else { pointee(t) };
            self.decl_edit(d, e);
        }
    }
}

fn peel_is_address_of_var(c: CXCursor) -> bool {
    (unsafe { clang_getCursorUnaryOperatorKind(c) }) == CXUnaryOperator_AddrOf
        && cursor_children(c).first().is_some_and(|x| {
            let x = peel(*x);
            cursor_kind(x) == CXCursor_DeclRefExpr && {
                let d = unsafe { clang_getCursorReferenced(x) };
                cursor_kind(d) == CXCursor_ParmDecl || local_or_static(d)
            }
        })
}

fn offset_eq(a: Option<&CXCursor>, b: CXCursor) -> bool {
    a.is_some_and(|a| cursor_file_range(*a) == cursor_file_range(b))
}

fn collect_names(top: &[CXCursor]) -> Names {
    let mut n = Names { types: HashSet::new(), ptrs: HashMap::new() };
    for c in top {
        if cursor_kind(*c) == CXCursor_TypedefDecl {
            let name = cursor_spelling(*c);
            let t = unsafe { clang_getTypedefDeclUnderlyingType(*c) };
            if is_ptr(t) {
                let slot = if is_fn(pointee(t)) { Some(format!("GT_FNPTR32({name})")) } else { slot_of(t).map(|s| s.0) };
                if let Some(s) = slot {
                    n.ptrs.insert(name.clone(), s);
                }
            }
            n.types.insert(name);
        }
    }
    n
}

type FileEdits = BTreeMap<PathBuf, BTreeSet<Edit>>;

/// Edits for one translation unit and for the folder headers no other unit has claimed yet.
fn collect(root: &Path, rel: &str, seen: &Mutex<HashSet<PathBuf>>) -> Result<(FileEdits, Vec<String>), String> {
    let file = root.join(rel);
    let inc = root.join("rewrite/include");
    let parsed = clang::parse_tu(&file, &inc, file.parent().unwrap(), false, Arch::Host)?;
    let errs = diagnostics_errors(parsed.tu);
    if !errs.is_empty() {
        return Err(format!("does not parse: {}", errs[0]));
    }
    let top = cursor_children(unsafe { clang_getTranslationUnitCursor(parsed.tu) });
    let names = collect_names(&top);
    let mut by_file: Vec<(CXFile, Vec<CXCursor>)> = Vec::new();
    for c in top {
        let f = cursor_loc(c).file;
        match by_file.iter_mut().find(|(g, _)| *g == f) {
            Some((_, v)) => v.push(c),
            None => by_file.push((f, vec![c])),
        }
    }
    let mut out = FileEdits::new();
    let mut failed = Vec::new();
    for (f, cursors) in by_file {
        let Some(path) = file_name(f).map(|p| clean_path(&p)) else { continue };
        if !path.starts_with(root.join("rewrite")) || path.starts_with(&inc) {
            continue;
        }
        if path != file && !seen.lock().unwrap().insert(path.clone()) {
            continue;
        }
        let src = std::fs::read(&path).map_err(|e| format!("{}: {e}", path.display()))?;
        let mut w = Walker {
            file: f, src: &src, names: &names, stack: Vec::new(), escaping: HashSet::new(), edits: BTreeSet::new(),
            decls: Vec::new(), done: HashSet::new(), failed: Vec::new(),
        };
        for c in &cursors {
            w.find_escaping(*c);
        }
        for c in &cursors {
            w.walk(*c);
        }
        let mut edits = std::mem::take(&mut w.edits);
        type_edits(&src, w.names, &w.decls, &mut edits);
        failed.extend(w.failed.iter().map(|m| format!("{}:{m}", path.strip_prefix(root).unwrap().display())));
        if !edits.is_empty() {
            out.insert(path, edits);
        }
    }
    Ok((out, failed))
}

fn apply(src: &[u8], edits: &BTreeSet<Edit>) -> Vec<u8> {
    let mut out = Vec::with_capacity(src.len() + 64 * edits.len());
    let mut at = 0;
    for e in edits {
        if (e.a as usize) < at {
            continue; // the same declaration reached twice
        }
        out.extend_from_slice(&src[at..e.a as usize]);
        out.extend_from_slice(e.text.as_bytes());
        at = e.b as usize;
    }
    out.extend_from_slice(&src[at..]);
    out
}

/// Rewrites the files and the headers they include. Returns the number of files changed.
pub fn run_slots(root: &Path, files: &[String], jobs: usize, lib: &Lib) -> Result<usize, String> {
    let next = AtomicUsize::new(0);
    let seen = Mutex::new(HashSet::new());
    let all: Mutex<FileEdits> = Mutex::new(FileEdits::new());
    let notes: Mutex<Vec<String>> = Mutex::new(Vec::new());
    std::thread::scope(|s| {
        for _ in 0..jobs {
            s.spawn(|| {
                clang::attach(lib);
                loop {
                    let i = next.fetch_add(1, Ordering::Relaxed);
                    let Some(f) = files.get(i) else { break };
                    match collect(root, f, &seen) {
                        Ok((edits, failed)) => {
                            let mut m = all.lock().unwrap();
                            for (p, e) in edits {
                                m.entry(p).or_default().extend(e);
                            }
                            notes.lock().unwrap().extend(failed);
                        }
                        Err(e) => notes.lock().unwrap().push(format!("{f}: {e}")),
                    }
                }
            });
        }
    });
    let mut notes = notes.into_inner().unwrap();
    notes.sort();
    for n in &notes {
        eprintln!("{n}");
    }
    let all = all.into_inner().unwrap();
    for (p, e) in &all {
        let src = std::fs::read(p).map_err(|e| format!("{}: {e}", p.display()))?;
        std::fs::write(p, apply(&src, e)).map_err(|e| format!("{}: {e}", p.display()))?;
    }
    Ok(all.len())
}

#[cfg(test)]
mod tests {
    use super::*;

    const BEFORE: &str = "#include \"gt_types.h\"
typedef struct Obj { int x; } Obj;
typedef Obj *Holder;
typedef void (*Fn)(void *);
extern void *gen_ptr;
extern const char *names[4];
extern void out(void **slot, Holder *h);
extern void take(void *any, void *const *argv);
void *fn(void *a, Holder *holder, Obj ***deep)
{
  void *local[2];
  void *kept[2];
  Holder tmp;
  Obj *o = 0, *q;
  out(&gen_ptr, &tmp);
  kept[0] = a;
  local[1] = kept[0];
  take(&q, local);
  *((void **) (a)) = ((void **) a)[3];
  a = *holder = o;
  if ((o = *holder, o != 0))
    gen_ptr = (void *) names[1];
  **deep = *holder;
  ((Fn *) a)[1](a);
  return (*holder)->x * *(int *) a ? *((void **) (a + sizeof(void *))) : gen_ptr;
}
";
    const AFTER: &str = "#include \"gt_types.h\"
typedef struct Obj { int x; } Obj;
typedef Obj *Holder;
typedef void (*Fn)(void *);
extern GT_PTR32(void) gen_ptr;
extern GT_PTR32(const char) names[4];
extern void out(GT_PTR32(void) *slot, GT_PTR32(Obj) *h);
extern void take(void *any, GT_PTR32(void) const *argv);
void *fn(void *a, GT_PTR32(Obj) *holder, GT_PTR32(GT_PTR32(Obj)) *deep)
{
  GT_PTR32(void) local[2];
  void *kept[2];
  Holder tmp GT_SLOT_INIT;
  Obj *o = 0, *q GT_SLOT_INIT;
  out(&gen_ptr, (GT_PTR32(Obj) *) &tmp);
  kept[0] = a;
  GT_STORE_P(local[1], kept[0]);
  take(&q, local);
  GT_STORE_P(*((GT_PTR32(void) *) (a)), GT_LOAD_P(void, ((GT_PTR32(void) *) a)[3]));
  a = GT_LOAD_P(Obj, GT_STORE_P(*holder, o));
  if ((o = GT_LOAD_P(Obj, *holder), o != 0))
    GT_STORE_P(gen_ptr, (void *) GT_LOAD_P(const char, names[1]));
  GT_STORE_P(*GT_LOAD_P(GT_PTR32(Obj), *deep), GT_LOAD_P(Obj, *holder));
  GT_LOAD_FN(Fn, ((GT_FNPTR32(Fn) *) a)[1])(a);
  return (GT_LOAD_P(Obj, *holder))->x * *(int *) a ? GT_LOAD_P(void, *((GT_PTR32(void) *) (a + sizeof(GT_PTR32(void))))) : GT_LOAD_P(void, gen_ptr);
}
";

    #[test]
    fn pointer_slots_become_32_bit() {
        let repo = crate::find_root();
        let lib = clang::init(&repo).unwrap();
        let tmp = crate::temp_dir("slots");
        let root = tmp.path().canonicalize().unwrap();
        for d in ["rewrite/include", "rewrite/x"] {
            std::fs::create_dir_all(root.join(d)).unwrap();
        }
        std::fs::copy(repo.join("rewrite/include/gt_types.h"), root.join("rewrite/include/gt_types.h")).unwrap();
        std::fs::write(root.join("rewrite/x/a.c"), BEFORE).unwrap();
        let files = ["rewrite/x/a.c".to_string()];
        assert_eq!(run_slots(&root, &files, 1, &lib).unwrap(), 1);
        let got = std::fs::read_to_string(root.join("rewrite/x/a.c")).unwrap();
        for (g, w) in got.lines().zip(AFTER.lines()) {
            assert_eq!(g, w);
        }
        assert_eq!(run_slots(&root, &files, 1, &lib).unwrap(), 0, "a second run changes nothing");
    }
}
