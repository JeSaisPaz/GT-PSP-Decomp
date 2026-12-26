//! G1 transform: store struct pointer members in 32 bits (GT_PTR32) so x64 keeps the
//! guest layout. Rust port of the original Python transform, idempotent and parallel per TU.
use crate::clang::{self, *};
use clang_sys::*;
use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet};
use std::fs;
use std::path::{Path, PathBuf};
use std::rc::Rc;
use std::sync::{Arc, Mutex};
use std::thread;

const CXX_UNARY_EXPR: CXCursorKind = 136;

#[derive(Clone, Debug)]
pub struct Manual {
    pub file: String,
    pub line: Option<u32>,
    pub why: String,
}

#[derive(Clone, Debug, Default)]
pub struct FolderReport {
    pub folder: String,
    pub fields: u64,
    pub globals: u64,
    pub loads: u64,
    pub stores: u64,
    pub manual: Vec<Manual>,
    pub files: u64,
}

#[derive(Clone, Debug)]
struct FieldDeclEvent {
    usr: String,
    file: PathBuf,
    start: u32,
    end: u32,
    line: u32,
    field_name: String,
    kind: PtrKind,
    dims: Vec<Dim>,
    converted: bool,
    bitfield: bool,
    parent_spelling: String,
    parent_start: u32,
    local: bool,
}

#[derive(Clone, Debug)]
struct VarDeclEvent {
    usr: String,
    file: PathBuf,
    start: u32,
    end: u32,
    line: u32,
    spelling: String,
    kind: PtrKind,
    dims: Vec<Dim>,
    converted: bool,
}

#[derive(Clone, Debug)]
struct OutsideVar {
    usr: String,
    file: PathBuf,
    line: u32,
    spelling: String,
}

#[derive(Clone, Debug)]
struct MacroRange {
    start: u32,
    end: u32,
    name: String,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
enum RefKind {
    Member,
    Global,
}

#[derive(Clone, Debug)]
struct WrapEntry {
    kind: CXCursorKind,
    s: u32,
    e: u32,
}

#[derive(Clone, Debug)]
struct BinaryRanges {
    kid0_s: u32,
    kid0_e: u32,
    kid1_s: u32,
    kid1_e: u32,
}

#[derive(Clone, Debug)]
struct ParentDesc {
    kind: CXCursorKind,
    ps: u32,
    pe: u32,
    binary: Option<BinaryRanges>,
}

#[derive(Clone, Debug)]
struct UseEvent {
    usr: String,
    ref_kind: RefKind,
    file: Option<PathBuf>,
    line: u32,
    s: u32, // spelling offsets (clang_getFileLocation)
    e: u32,
    depth: usize,
    wrappers: Vec<WrapEntry>,
    parent: Option<ParentDesc>,
}

#[derive(Clone, Debug, Default)]
struct TaskResult {
    file: PathBuf,
    parse_error: Option<String>,
    fields: Vec<FieldDeclEvent>,
    folder_globals: Vec<VarDeclEvent>,
    shared_globals: Vec<VarDeclEvent>,
    outside_vars: Vec<OutsideVar>,
    uses: Vec<UseEvent>,
    macros: Vec<MacroRange>,
}

#[derive(Clone, Copy, Debug)]
struct StackEntry {
    cur: CXCursor,
    kind: CXCursorKind,
}

struct Collector<'a> {
    tu: CXTranslationUnit,
    target_file: CXFile,
    target_path: PathBuf,
    allow_shared: bool,
    folder: &'a Path,
    rewrite_root: &'a Path,
    sources: HashMap<PathBuf, Rc<Vec<u8>>>,
    file_path_cache: HashMap<usize, Option<PathBuf>>,
    field_cache: HashMap<(usize, u32), bool>,
    var_cache: HashMap<(usize, u32), bool>,
    stack: Vec<StackEntry>,
    res: TaskResult,
}

fn expand_ws_trim(s: &[u8]) -> &[u8] {
    let mut a = 0;
    let mut b = s.len();
    while a < b && (s[a] as char).is_ascii_whitespace() {
        a += 1;
    }
    while b > a && (s[b - 1] as char).is_ascii_whitespace() {
        b -= 1;
    }
    &s[a..b]
}

/// Qualifiers of the pointer itself (`T *const p`): the `const`/`volatile` tokens between the last
/// `*` and the declared name. They go after GT_PTR32(T), so psp-gcc still sees `T *const` (dropping
/// them changed its output for `const char *const tbl[]`) and x64 sees `u32 const`.
fn pointer_quals(decl: &[u8], name: &str) -> String {
    let text = String::from_utf8_lossy(decl);
    let word = |c: char| c.is_ascii_alphanumeric() || c == '_';
    let mut np = None;
    let mut from = 0;
    while let Some(i) = text[from..].find(name) {
        let s = from + i;
        let e = s + name.len();
        let before_ok = text[..s].chars().next_back().map_or(true, |c| !word(c));
        let after_ok = text[e..].chars().next().map_or(true, |c| !word(c));
        if before_ok && after_ok {
            np = Some(s);
            break;
        }
        from = e;
    }
    let Some(np) = np else { return String::new() };
    let Some(star) = text[..np].rfind('*') else { return String::new() };
    let mut q = String::new();
    for tok in text[star + 1..np].split(|c: char| !word(c)) {
        if tok == "const" || tok == "volatile" {
            q.push(' ');
            q.push_str(tok);
        }
    }
    q
}

/// Declarator body for a typedef of an array type, e.g. clang's `char[20]` with name
/// `GtArr_S_name` becomes `char GtArr_S_name[20]`.
fn array_typedef_body(spelling: &str, name: &str) -> Option<String> {
    let idx = spelling.find('[')?;
    let base = spelling[..idx].trim_end();
    if base.is_empty() {
        return None;
    }
    Some(format!("{} {}{}", base, name, &spelling[idx..]))
}

fn array_global_typedef_name(spelling: &str) -> String {
    format!("GtArr_global_{}", spelling)
}

/// Source text in [a, b) without blanks and comments (the operator tokens around a site).
fn text_between(src: &[u8], a: usize, b: usize) -> Vec<u8> {
    if a >= b || b > src.len() {
        return Vec::new();
    }
    let s = &src[a..b];
    let mut out = Vec::with_capacity(s.len());
    let mut i = 0usize;
    while i < s.len() {
        let c = s[i];
        if c == b' ' || c == b'\t' || c == b'\n' || c == b'\r' || c == 0x0b || c == 0x0c {
            i += 1;
            continue;
        }
        if c == b'/' && i + 1 < s.len() && s[i + 1] == b'*' {
            if let Some(pos) = s[i + 2..].windows(2).position(|w| w == b"*/") {
                i = i + 2 + pos + 2;
                continue;
            }
        }
        if c == b'/' && i + 1 < s.len() && s[i + 1] == b'/' {
            while i < s.len() && s[i] != b'\n' {
                i += 1;
            }
            continue;
        }
        out.push(c);
        i += 1;
    }
    out
}

fn spelled(macros: &[(u32, u32, String)], s: u32, e: u32) -> bool {
    if s >= e {
        return false;
    }
    for (ms, me, _) in macros {
        let (ms, me) = (*ms, *me);
        if !(e <= ms || me <= s || (s <= ms && me <= e) || (ms < s && e < me)) {
            return false;
        }
    }
    true
}

fn trim_ws_range(src: &[u8], mut a: usize, mut b: usize) -> (usize, usize) {
    let n = src.len();
    if a > n {
        a = n;
    }
    if b > n {
        b = n;
    }
    while a < b && (src[a] as char).is_ascii_whitespace() {
        a += 1;
    }
    while b > a && (src[b - 1] as char).is_ascii_whitespace() {
        b -= 1;
    }
    (a, b)
}

fn strip_outer_parens(src: &[u8], mut a: usize, mut b: usize) -> (usize, usize) {
    loop {
        let (na, nb) = trim_ws_range(src, a, b);
        a = na;
        b = nb;
        if a >= b || src[a] != b'(' || src[b - 1] != b')' {
            break;
        }
        let mut depth = 0i32;
        let mut close = None;
        for i in a..b {
            if src[i] == b'(' {
                depth += 1;
            } else if src[i] == b')' {
                depth -= 1;
                if depth == 0 {
                    close = Some(i);
                    break;
                }
            }
        }
        if close == Some(b - 1) {
            a += 1;
            b -= 1;
        } else {
            break;
        }
    }
    (a, b)
}

/// The storage operand range of a builtin accessor invocation: argument 2 of
/// GT_LOAD_P/GT_LOAD_FN, argument 1 of GT_STORE_P.
fn builtin_storage_arg(src: &[u8], ms: usize, me: usize, name: &str) -> Option<(usize, usize)> {
    if ms >= me || me > src.len() {
        return None;
    }
    let inv = &src[ms..me];
    let open = inv.iter().position(|&b| b == b'(')?;
    let mut depth = 0i32;
    let mut bracket = 0i32;
    let mut close = None;
    let mut commas = Vec::new();
    let mut i = open;
    while i < inv.len() {
        match inv[i] {
            b'(' => depth += 1,
            b')' => {
                depth -= 1;
                if depth == 0 {
                    close = Some(i);
                    break;
                }
            }
            b'[' => bracket += 1,
            b']' => bracket -= 1,
            b',' if depth == 1 && bracket == 0 => commas.push(i),
            _ => {}
        }
        i += 1;
    }
    let close = close?;
    let want = if name == "GT_STORE_P" { 0 } else { 1 };
    let mut seg_start = open + 1;
    let mut segs = Vec::new();
    for c in commas {
        segs.push((seg_start, c));
        seg_start = c + 1;
    }
    segs.push((seg_start, close));
    let (a, b) = *segs.get(want)?;
    let (a, b) = strip_outer_parens(src, ms + a, ms + b);
    Some((a, b))
}

fn inside_builtin_macro(
    src: &[u8],
    macros: &[(u32, u32, String)],
    s: u32,
    e: u32,
) -> bool {
    let (ss, se) = strip_outer_parens(src, s as usize, e as usize);
    for (ms, me, name) in macros {
        if name != "GT_LOAD_P" && name != "GT_LOAD_FN" && name != "GT_STORE_P" {
            continue;
        }
        if !(*ms <= s && e <= *me && !(s <= *ms && *me <= e)) {
            continue;
        }
        if let Some((as_, ae_)) = builtin_storage_arg(src, *ms as usize, *me as usize, name) {
            let (as2, ae2) = strip_outer_parens(src, as_, ae_);
            if (as2, ae2) == (ss, se) {
                return true;
            }
        }
    }
    false
}

impl<'a> Collector<'a> {
    fn source(&mut self, path: &Path) -> Option<Rc<Vec<u8>>> {
        if let Some(v) = self.sources.get(path) {
            return Some(v.clone());
        }
        let v = Rc::new(fs::read(path).ok()?);
        self.sources.insert(path.to_path_buf(), v.clone());
        Some(v)
    }

    fn path_of_file(&mut self, file: CXFile) -> Option<PathBuf> {
        if file.is_null() {
            return None;
        }
        let key = file as usize;
        if let Some(v) = self.file_path_cache.get(&key) {
            return v.clone();
        }
        let p = clang::file_name(file);
        self.file_path_cache.insert(key, p.clone());
        p
    }

    fn decl_path(&mut self, file: CXFile) -> Option<PathBuf> {
        if !file.is_null() && file == self.target_file {
            return Some(self.target_path.clone());
        }
        self.path_of_file(file)
    }

    fn find_source_slice(&mut self, file: CXFile, s: u32, e: u32) -> Option<(PathBuf, Rc<Vec<u8>>, usize, usize)> {
        let path = self.decl_path(file)?;
        if e < s {
            return None;
        }
        let src = self.source(&path)?;
        if (e as usize) > src.len() {
            return None;
        }
        Some((path, src, s as usize, e as usize))
    }

    fn field_candidate(&mut self, decl: CXCursor) -> bool {
        let t = unsafe { clang_getCursorType(decl) };
        if pointer_info(t, true).is_some() {
            return true;
        }
        let loc = cursor_loc(decl);
        let (s, e) = cursor_extent_offsets(decl);
        let key = (loc.file as usize, s);
        if let Some(v) = self.field_cache.get(&key) {
            return *v;
        }
        let ok = if loc.file.is_null() || e <= s {
            false
        } else {
            match self.find_source_slice(loc.file, s, e) {
                Some((_, src, a, b)) => macro_ptr_kind(&src[a..b]).is_some(),
                None => false,
            }
        };
        self.field_cache.insert(key, ok);
        ok
    }

    fn var_candidate(&mut self, decl: CXCursor) -> bool {
        let t = unsafe { clang_getCursorType(decl) };
        let (_, t2) = array_dims(t, true);
        if strip_ptr_kind(t2).is_some() {
            return true;
        }
        let loc = cursor_loc(decl);
        let (s, e) = cursor_extent_offsets(decl);
        let key = (loc.file as usize, s);
        if let Some(v) = self.var_cache.get(&key) {
            return *v;
        }
        let ok = if loc.file.is_null() || e <= s {
            false
        } else {
            match self.find_source_slice(loc.file, s, e) {
                Some((_, src, a, b)) => macro_ptr_kind(&src[a..b]).is_some(),
                None => false,
            }
        };
        self.var_cache.insert(key, ok);
        ok
    }

    fn under_rewrite(&self, p: &Path) -> bool {
        p.starts_with(self.rewrite_root)
    }

    fn is_in_sizeof_or_cxx_unary(&self) -> bool {
        for e in self.stack.iter().rev() {
            if e.kind == CXX_UNARY_EXPR {
                return true;
            }
            if e.kind == CXCursor_UnexposedExpr {
                let sp = cursor_spelling(e.cur);
                if sp == "sizeof" || sp == "alignof" {
                    return true;
                }
            }
        }
        false
    }

    fn root_visit(&mut self, cur: CXCursor) {
        let kind = cursor_kind(cur);
        if kind == CXCursor_MacroDefinition || kind == CXCursor_InclusionDirective {
            return;
        }
        let loc = cursor_loc(cur);
        let file = loc.file;
        if kind == CXCursor_MacroExpansion {
            // Only top-level macro instantiations in the file being processed.
            let (a, _b) = cursor_extent(cur);
            if !a.file.is_null() && a.file == self.target_file {
                let (s, e) = cursor_extent_offsets(cur);
                let name = cursor_spelling(cur);
                self.res.macros.push(MacroRange { start: s, end: e, name });
            }
            return;
        }
        if !file.is_null() && file == self.target_file {
            self.walk_cur(cur, true);
        } else if self.allow_shared && !file.is_null() {
            if let Some(p) = self.path_of_file(file) {
                if self.under_rewrite(&p) {
                    self.walk_cur(cur, false);
                }
            }
        }
    }

    #[allow(non_upper_case_globals)]
    fn walk_cur(&mut self, cur: CXCursor, allow_uses: bool) {
        let kind = cursor_kind(cur);
        match kind {
            CXCursor_FieldDecl => self.on_field_decl(cur),
            CXCursor_VarDecl => {
                if self.stack.is_empty() {
                    self.on_var_decl(cur);
                }
            }
            CXCursor_MemberRefExpr if allow_uses => self.on_member_ref(cur),
            CXCursor_DeclRefExpr if allow_uses => self.on_decl_ref(cur),
            _ => {}
        }
        if kind == CXCursor_MacroExpansion {
            let (a, _b) = cursor_extent(cur);
            if !a.file.is_null() && a.file == self.target_file {
                let (s, e) = cursor_extent_offsets(cur);
                let name = cursor_spelling(cur);
                self.res.macros.push(MacroRange { start: s, end: e, name });
            }
            return;
        }
        self.stack.push(StackEntry { cur, kind });
        let allowed = allow_uses;
        unsafe {
            clang_visitChildren(
                cur,
                if allowed { child_cb_uses } else { child_cb_decls },
                self as *mut Collector as CXClientData,
            );
        }
        self.stack.pop();
    }

    fn on_field_decl(&mut self, cur: CXCursor) {
        let loc = cursor_loc(cur);
        let Some(path) = self.decl_path(loc.file) else { return };
        let in_folder = path.parent() == Some(self.folder);
        let in_rewrite = self.under_rewrite(&path);
        if !in_folder && !(in_rewrite && path.extension().and_then(|x| x.to_str()) == Some("h")) {
            return;
        }
        let t = unsafe { clang_getCursorType(cur) };
        let (s, e) = cursor_extent_offsets(cur);
        let src = match self.source(&path) {
            Some(s) => s,
            None => return,
        };
        let converted_kind = if (s as usize) <= src.len() && (e as usize) <= src.len() && e > s {
            macro_ptr_kind(&src[s as usize..e as usize])
        } else {
            None
        };
        let (kind, dims, converted) = if let Some(k) = converted_kind {
            let (dims, _) = array_dims(t, true);
            (k, dims, true)
        } else if in_folder {
            match pointer_info(t, true) {
                Some((k, dims)) => (k, dims, false),
                None => return,
            }
        } else {
            return;
        };
        let field_name = cursor_spelling(cur);
        let bitfield = unsafe { clang_Cursor_isBitField(cur) != 0 };
        let local = self.stack.iter().any(|e| e.kind == CXCursor_FunctionDecl);
        let parent = unsafe { clang_getCursorSemanticParent(cur) };
        let raw_parent_spelling = cursor_spelling(parent);
        // clang 18 spells anonymous records as `union (unnamed at /path:line:col)` or
        // `struct (anonymous at ...)`; use the existing empty-spelling fallback instead.
        let parent_spelling = if raw_parent_spelling.contains("(unnamed")
            || raw_parent_spelling.contains("(anonymous")
        {
            String::new()
        } else {
            raw_parent_spelling
        };
        // A rewrite-local struct in a .c file whose static const table is initialized with
        // compile-time pointers cannot store GT_PTR32 u32 slots on x64. Leave its fields raw;
        // the table is native-only data and is not part of the guest struct layout.
        if path.extension().and_then(|x| x.to_str()) == Some("c") && !parent_spelling.is_empty() {
            if let Ok(text) = std::str::from_utf8(&src) {
                if text.lines().any(|line| {
                    line.contains("static const") && line.contains(&parent_spelling)
                }) {
                    return;
                }
            }
        }
        let (parent_start, _) = cursor_extent_offsets(parent);
        let usr = cursor_usr(cur);
        self.res.fields.push(FieldDeclEvent {
            usr,
            file: path,
            start: s,
            end: e,
            line: loc.line,
            field_name,
            kind,
            dims,
            converted,
            bitfield,
            parent_spelling,
            parent_start,
            local,
        });
    }

    fn on_var_decl(&mut self, cur: CXCursor) {
        let loc = cursor_loc(cur);
        let Some(path) = self.decl_path(loc.file) else { return };
        if !self.under_rewrite(&path) {
            return;
        }
        let storage = unsafe { clang_Cursor_getStorageClass(cur) };
        let is_header = path.extension().and_then(|x| x.to_str()) == Some("h");
        let in_folder_header = is_header && path.parent() == Some(self.folder);
        let t = unsafe { clang_getCursorType(cur) };
        let (s, e) = cursor_extent_offsets(cur);
        let src = match self.source(&path) {
            Some(s) => s,
            None => return,
        };
        let converted_kind = if (s as usize) <= src.len() && (e as usize) <= src.len() && e > s {
            macro_ptr_kind(&src[s as usize..e as usize])
        } else {
            None
        };
        let get_info = |converted: bool| -> Option<(PtrKind, Vec<Dim>, bool)> {
            if converted {
                let k = converted_kind.clone()?;
                let (dims, _) = array_dims(t, true);
                Some((k, dims, true))
            } else {
                let (dims, t2) = array_dims(t, true);
                let k = strip_ptr_kind(t2)?;
                Some((k, dims, false))
            }
        };

        if in_folder_header && storage == CX_SC_Extern {
            if let Some((kind, dims, converted)) = get_info(converted_kind.is_some()) {
                self.res.folder_globals.push(VarDeclEvent {
                    usr: cursor_usr(cur),
                    file: path,
                    start: s,
                    end: e,
                    line: loc.line,
                    spelling: cursor_spelling(cur),
                    kind,
                    dims,
                    converted,
                });
            }
            return;
        }
        if is_header && storage == CX_SC_Extern && !in_folder_header {
            if let Some((kind, dims, _)) = get_info(converted_kind.is_some()) {
                if converted_kind.is_some() {
                    self.res.shared_globals.push(VarDeclEvent {
                        usr: cursor_usr(cur),
                        file: path,
                        start: s,
                        end: e,
                        line: loc.line,
                        spelling: cursor_spelling(cur),
                        kind,
                        dims,
                        converted: true,
                    });
                    return;
                }
            }
        }
        // Any other TU-scope VAR_DECL is a declaration outside the folder's headers.
        self.res.outside_vars.push(OutsideVar {
            usr: cursor_usr(cur),
            file: path,
            line: loc.line,
            spelling: cursor_spelling(cur),
        });
    }

    fn on_member_ref(&mut self, cur: CXCursor) {
        let referenced = unsafe { clang_getCursorReferenced(cur) };
        if cursor_kind(referenced) != CXCursor_FieldDecl {
            return;
        }
        if !self.field_candidate(referenced) {
            return;
        }
        let usr = cursor_usr(referenced);
        self.make_use(cur, usr, RefKind::Member);
    }

    fn on_decl_ref(&mut self, cur: CXCursor) {
        let referenced = unsafe { clang_getCursorReferenced(cur) };
        if cursor_kind(referenced) != CXCursor_VarDecl {
            return;
        }
        let parent = unsafe { clang_getCursorSemanticParent(referenced) };
        if cursor_kind(parent) != CXCursor_TranslationUnit {
            return;
        }
        if !self.var_candidate(referenced) {
            return;
        }
        let usr = cursor_usr(referenced);
        self.make_use(cur, usr, RefKind::Global);
    }

    fn make_use(&mut self, cur: CXCursor, usr: String, ref_kind: RefKind) {
        if self.is_in_sizeof_or_cxx_unary() {
            return;
        }
        let loc = cursor_loc(cur);
        let (start_loc, _end_loc) = cursor_extent(cur);
        let path = if start_loc.file.is_null() {
            None
        } else if start_loc.file == self.target_file {
            Some(self.target_path.clone())
        } else {
            self.path_of_file(start_loc.file)
        };
        let (s, e) = clang::cursor_file_range(cur);

        let mut wrappers = Vec::new();
        let mut idx = self.stack.len();
        while idx > 0 {
            let entry = &self.stack[idx - 1];
            if entry.kind == CXCursor_UnexposedExpr
                || entry.kind == CXCursor_ParenExpr
                || entry.kind == CXCursor_ArraySubscriptExpr
            {
                let (ws, we) = clang::cursor_file_range(entry.cur);
                wrappers.push(WrapEntry { kind: entry.kind, s: ws, e: we });
                idx -= 1;
            } else {
                break;
            }
        }
        let parent = if idx > 0 {
            let entry = &self.stack[idx - 1];
            let kind = entry.kind;
            let (ps, pe) = clang::cursor_file_range(entry.cur);
            let mut binary = None;
            if kind == CXCursor_BinaryOperator {
                let kids = cursor_children(entry.cur);
                if kids.len() == 2 {
                    let (k0s, k0e) = clang::cursor_file_range(kids[0]);
                    let (k1s, k1e) = clang::cursor_file_range(kids[1]);
                    binary = Some(BinaryRanges { kid0_s: k0s, kid0_e: k0e, kid1_s: k1s, kid1_e: k1e });
                }
            }
            Some(ParentDesc { kind, ps, pe, binary })
        } else {
            None
        };

        self.res.uses.push(UseEvent {
            usr,
            ref_kind,
            file: path,
            line: loc.line,
            s,
            e,
            depth: self.stack.len(),
            wrappers,
            parent,
        });
    }
}

extern "C" fn child_cb_uses(child: CXCursor, _parent: CXCursor, data: CXClientData) -> CXChildVisitResult {
    let st = unsafe { &mut *(data as *mut Collector) };
    st.walk_cur(child, true);
    CXChildVisit_Continue
}

extern "C" fn child_cb_decls(child: CXCursor, _parent: CXCursor, data: CXClientData) -> CXChildVisitResult {
    let st = unsafe { &mut *(data as *mut Collector) };
    st.walk_cur(child, false);
    CXChildVisit_Continue
}

extern "C" fn root_cb(cur: CXCursor, _parent: CXCursor, data: CXClientData) -> CXChildVisitResult {
    let st = unsafe { &mut *(data as *mut Collector) };
    // Top-level traversal is not part of any ancestor stack.
    st.stack.clear();
    st.root_visit(cur);
    st.stack.clear();
    CXChildVisit_Continue
}

fn collect_task(
    root: &Path,
    folder: &Path,
    file: &Path,
    is_header: bool,
) -> TaskResult {
    let mut res = TaskResult {
        file: file.to_path_buf(),
        ..Default::default()
    };
    let rewrite_root = root.join("rewrite");
    let inc = rewrite_root.join("include");
    let parsed = match clang::parse_tu(file, &inc, folder, true, clang::Arch::Guest32) {
        Ok(t) => t,
        Err(e) => {
            if !is_header {
                res.parse_error = Some(e);
            }
            return res;
        }
    };
    let errs = clang::diagnostics_errors(parsed.tu);
    if !errs.is_empty() {
        if is_header {
            // Standalone header parse error: skip this task (unused headers like extra.h;
            // included headers are processed through their .c TUs in the original transform).
            return res;
        }
        // Keep processing the AST even with type diagnostics (e.g. raw uses of already
        // converted GT_PTR32 fields produce integer-to-pointer diagnostics on x64);
        // report the first error like the original tool's parse-error category.
        res.parse_error = Some(format!("parse error: {}", errs[0]));
    }
    let file_s = file.to_str().unwrap_or("").to_string();
    let cpath = std::ffi::CString::new(file_s).unwrap();
    let target_file = unsafe { clang_getFile(parsed.tu, cpath.as_ptr()) };
    let mut sources = HashMap::new();
    if let Ok(bytes) = fs::read(file) {
        sources.insert(file.to_path_buf(), Rc::new(bytes));
    }
    let mut col = Collector {
        tu: parsed.tu,
        target_file,
        target_path: file.to_path_buf(),
        allow_shared: is_header,
        folder,
        rewrite_root: &rewrite_root,
        sources,
        file_path_cache: HashMap::new(),
        field_cache: HashMap::new(),
        var_cache: HashMap::new(),
        stack: Vec::new(),
        res,
    };
    let root_cursor = unsafe { clang_getTranslationUnitCursor(col.tu) };
    unsafe {
        clang_visitChildren(root_cursor, root_cb, &mut col as *mut Collector as CXClientData);
    }
    col.res
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
enum WrapResult {
    Added,
    Already,
    Conflict,
}

struct Edits {
    ins: BTreeMap<usize, Vec<(i32, Vec<u8>)>>,
    rep: BTreeMap<(usize, usize), Vec<u8>>,
    seen: HashSet<(usize, usize, Vec<u8>)>,
    prefix_of: HashMap<(usize, usize), Vec<u8>>,
}

impl Edits {
    fn new() -> Self {
        Edits {
            ins: BTreeMap::new(),
            rep: BTreeMap::new(),
            seen: HashSet::new(),
            prefix_of: HashMap::new(),
        }
    }
    fn wrap(&mut self, start: usize, end: usize, prefix: &[u8], suffix: &[u8], depth: i32) -> WrapResult {
        let key = (start, end, prefix.to_vec());
        if self.seen.contains(&key) {
            return WrapResult::Already;
        }
        if start < end {
            match self.prefix_of.get(&(start, end)) {
                Some(existing) if existing.as_slice() != prefix => return WrapResult::Conflict,
                Some(_) => {}
                None => {
                    self.prefix_of.insert((start, end), prefix.to_vec());
                }
            }
        }
        self.seen.insert(key);
        self.ins.entry(start).or_default().push((depth, prefix.to_vec()));
        self.ins.entry(end).or_default().push((-depth, suffix.to_vec()));
        WrapResult::Added
    }
    fn replace(&mut self, start: usize, end: usize, text: &[u8]) {
        self.rep.insert((start, end), text.to_vec());
    }
    fn apply(&self, src: &[u8]) -> Vec<u8> {
        let mut points: BTreeSet<usize> = BTreeSet::new();
        for k in self.ins.keys() {
            points.insert(*k);
        }
        for (s, _) in self.rep.keys() {
            points.insert(*s);
        }
        let mut out = Vec::with_capacity(src.len() + 64);
        let mut pos: usize = 0;
        for p in points {
            if p >= pos {
                out.extend_from_slice(&src[pos..p]);
                pos = p;
            }
            if let Some(v) = self.ins.get(&p) {
                let mut v2: Vec<(i32, &Vec<u8>)> = v.iter().map(|(d, t)| (*d, t)).collect();
                v2.sort_by_key(|(d, _)| *d);
                for (_, txt) in v2 {
                    out.extend_from_slice(txt);
                }
            }
            for ((s, e), txt) in self.rep.range((p, 0)..) {
                if *s != p {
                    break;
                }
                out.extend_from_slice(txt);
                pos = *e;
            }
        }
        if pos < src.len() {
            out.extend_from_slice(&src[pos..]);
        }
        out
    }
}

#[derive(Default)]
struct FileEdits {
    ed: BTreeMap<PathBuf, Edits>,
}

impl FileEdits {
    fn get(&mut self, p: &Path) -> &mut Edits {
        self.ed.entry(p.to_path_buf()).or_insert_with(Edits::new)
    }
}

#[derive(Clone, Debug)]
struct UseFieldInfo {
    kind: PtrKind,
    dims: Vec<Dim>,
    fn_name: Option<String>,
    is_global: bool,
}

/// Resolve and apply one folder. `results` are in deterministic task order.
fn finalize_folder(
    folder: &Path,
    results: Vec<TaskResult>,
    dry_run: bool,
    root: &Path,
) -> Result<FolderReport, String> {
    let mut report = FolderReport {
        folder: folder.file_name().and_then(|s| s.to_str()).unwrap_or("").to_string(),
        ..Default::default()
    };
    let mut file_sources: HashMap<PathBuf, Rc<Vec<u8>>> = HashMap::new();
    let mut folder_files: HashSet<PathBuf> = HashSet::new();
    for r in &results {
        if r.file.parent() == Some(folder) {
            folder_files.insert(r.file.clone());
        }
    }
    let get_src = |path: &Path, cache: &mut HashMap<PathBuf, Rc<Vec<u8>>>| -> Option<Rc<Vec<u8>>> {
        if let Some(v) = cache.get(path) {
            return Some(v.clone());
        }
        let v = Rc::new(fs::read(path).ok()?);
        cache.insert(path.to_path_buf(), v.clone());
        Some(v)
    };

    // Parse errors first (sorted per input c tasks).
    for r in &results {
        if let Some(e) = &r.parse_error {
            report.manual.push(Manual {
                file: r.file.to_string_lossy().into_owned(),
                line: None,
                why: e.clone(),
            });
        }
    }

    // Merge declarations deterministically.
    let mut all_fields: Vec<FieldDeclEvent> = Vec::new();
    let mut all_folder_globals: Vec<VarDeclEvent> = Vec::new();
    let mut all_shared_globals: Vec<VarDeclEvent> = Vec::new();
    let mut all_outside: Vec<OutsideVar> = Vec::new();
    for r in &results {
        all_fields.extend(r.fields.iter().cloned());
        all_folder_globals.extend(r.folder_globals.iter().cloned());
        all_shared_globals.extend(r.shared_globals.iter().cloned());
        all_outside.extend(r.outside_vars.iter().cloned());
    }
    all_fields.sort_by(|a, b| (a.file.clone(), a.start, a.usr.clone()).cmp(&(b.file.clone(), b.start, b.usr.clone())));
    let mut fields: BTreeMap<String, FieldDeclEvent> = BTreeMap::new();
    for f in &all_fields {
        fields.entry(f.usr.clone()).or_insert_with(|| f.clone());
    }
    // Convert every distinct declaration site: separate .c files may define local structs with
    // the same tag and therefore the same field USR. Dedupe only the same site.
    let mut field_vec: Vec<FieldDeclEvent> = all_fields;
    field_vec.sort_by(|a, b| (a.file.clone(), a.start, a.usr.clone()).cmp(&(b.file.clone(), b.start, b.usr.clone())));
    field_vec.dedup_by(|a, b| a.file == b.file && a.start == b.start && a.usr == b.usr);

    let mut edits = FileEdits::default();

    for f in &field_vec {
        if f.converted {
            continue;
        }
        if f.file.parent() != Some(folder) {
            continue;
        }
        let src = match get_src(&f.file, &mut file_sources) {
            Some(s) => s,
            None => continue,
        };
        let fs_ = f.start as usize;
        let fe = f.end as usize;
        if fs_ > src.len() || fe > src.len() || fe < fs_ {
            continue;
        }
        let before = expand_ws_trim(&src[..fs_]);
        let before_last = before.last().copied();
        let after = expand_ws_trim(&src[fe..]);
        let after_first = after.first().copied();
        if before_last == Some(b',') || after_first == Some(b',') || f.bitfield {
            report.manual.push(Manual {
                file: f.file.to_string_lossy().into_owned(),
                line: Some(f.line),
                why: "multi-declarator/bitfield".into(),
            });
            continue;
        }
        let dims: String = f.dims.iter().map(|d| d.text()).collect();
        let mut info_for_use = UseFieldInfo {
            kind: f.kind.clone(),
            dims: f.dims.clone(),
            fn_name: None,
            is_global: false,
        };
        let mut generated_kind: Option<PtrKind> = None;
        let store = match &f.kind {
            PtrKind::Data(sp) => format!("GT_PTR32({})", sp),
            PtrKind::FnTypedef(sp) => format!("GT_FNPTR32({})", sp),
            PtrKind::FnInline(sp) | PtrKind::FnPtrPointee(sp) => {
                let is_inline_fn = matches!(f.kind, PtrKind::FnInline(_));
                let pname = if f.parent_spelling.is_empty() { "anon".to_string() } else { f.parent_spelling.clone() };
                let name = format!("GtFn_{}_{}", pname, f.field_name);
                let typedef_body = sp.replacen("(*)", &format!("(*{})", name), 1);
                if typedef_body == *sp {
                    report.manual.push(Manual {
                        file: f.file.to_string_lossy().into_owned(),
                        line: Some(f.line),
                        why: "unsupported fn-pointer declarator".into(),
                    });
                    continue;
                }
                let mut typedef_text = String::new();
                if !f.parent_spelling.is_empty()
                    && typedef_body.contains(&format!("struct {} ", f.parent_spelling))
                {
                    typedef_text.push_str(&format!("struct {};\n", f.parent_spelling));
                }
                let unused = if f.local { " __attribute__((unused))" } else { "" };
                typedef_text.push_str(&format!("typedef {}{};\n", typedef_body, unused));
                let typedef_line = typedef_text.into_bytes();
                let ps = f.parent_start as usize;
                let at = if ps <= src.len() {
                    src[..ps].iter().rposition(|&b| b == b'\n').map(|i| i + 1).unwrap_or(0)
                } else {
                    0
                };
                let prefix_slice = if ps <= src.len() && at <= ps { &src[at..ps] } else { &[][..] };
                let stripped = expand_ws_trim(prefix_slice);
                if stripped.is_empty() || stripped == b"typedef" {
                    let _ = edits.get(&f.file).wrap(at, at, &typedef_line, b"", -1);
                } else {
                    report.manual.push(Manual {
                        file: f.file.to_string_lossy().into_owned(),
                        line: Some(f.line),
                        why: "inline fn-ptr in nested struct".into(),
                    });
                    // Python leaves info in fields without fn_name.
                    continue;
                }
                if is_inline_fn {
                    info_for_use.fn_name = Some(name.clone());
                    format!("GT_FNPTR32({})", name)
                } else {
                    format!("GT_PTR32({})", name)
                }
            }
            PtrKind::ArrayPointee(sp) => {
                let pname = if f.parent_spelling.is_empty() { "anon".to_string() } else { f.parent_spelling.clone() };
                let name = format!("GtArr_{}_{}", pname, f.field_name);
                let Some(typedef_body) = array_typedef_body(sp, &name) else {
                    report.manual.push(Manual {
                        file: f.file.to_string_lossy().into_owned(),
                        line: Some(f.line),
                        why: "unsupported pointer-to-array declarator".into(),
                    });
                    continue;
                };
                let mut typedef_text = String::new();
                if !f.parent_spelling.is_empty()
                    && typedef_body.contains(&format!("struct {} ", f.parent_spelling))
                {
                    typedef_text.push_str(&format!("struct {};\n", f.parent_spelling));
                }
                let unused = if f.local { " __attribute__((unused))" } else { "" };
                typedef_text.push_str(&format!("typedef {}{};\n", typedef_body, unused));
                let typedef_line = typedef_text.into_bytes();
                let ps = f.parent_start as usize;
                let at = if ps <= src.len() {
                    src[..ps].iter().rposition(|&b| b == b'\n').map(|i| i + 1).unwrap_or(0)
                } else {
                    0
                };
                let prefix_slice = if ps <= src.len() && at <= ps { &src[at..ps] } else { &[][..] };
                let stripped = expand_ws_trim(prefix_slice);
                if stripped.is_empty() || stripped == b"typedef" {
                    let _ = edits.get(&f.file).wrap(at, at, &typedef_line, b"", -1);
                } else {
                    report.manual.push(Manual {
                        file: f.file.to_string_lossy().into_owned(),
                        line: Some(f.line),
                        why: "pointer-to-array in nested struct".into(),
                    });
                    continue;
                }
                generated_kind = Some(PtrKind::Data(name.clone()));
                format!("GT_PTR32({})", name)
            }
        };
        let repl = format!("{}{} {}{}", store, pointer_quals(&src[fs_..fe], &f.field_name), f.field_name, dims);
        edits.get(&f.file).replace(fs_, fe, repl.as_bytes());
        report.fields += 1;
        // Store generated fn name on the merged field so uses use it.
        if let Some(slot) = fields.get_mut(&f.usr) {
            if let Some(n) = info_for_use.fn_name.clone() {
                if let PtrKind::FnInline(_) = slot.kind {
                    // Encode generated name by turning the kind into FnTypedef with the generated
                    // typedef name; use prefix then uses GT_LOAD_FN(name, ...).
                    slot.kind = PtrKind::FnTypedef(n);
                    slot.converted = true; // prevent reprocessing if visited again (not used)
                }
            } else if let PtrKind::FnPtrPointee(_) = &f.kind {
                if let PtrKind::FnPtrPointee(_) = &slot.kind {
                    let pname = if slot.parent_spelling.is_empty() { "anon".to_string() } else { slot.parent_spelling.clone() };
                    let name = format!("GtFn_{}_{}", pname, slot.field_name);
                    slot.kind = PtrKind::Data(name);
                }
            }
        }
        if let Some(kind) = generated_kind {
            if let Some(slot) = fields.get_mut(&f.usr) {
                slot.kind = kind;
            }
        }
    }

    // Field use map: Python's fields include converted (no edit), inline skipped manual still
    // with original spelling, and generated typedefs with fn_name.
    let mut fields_use: HashMap<String, UseFieldInfo> = HashMap::new();
    for (usr, f) in &fields {
        // An unconverted pointer-to-array field (nested/manual) has no usable GT_PTR32 spelling.
        if matches!(f.kind, PtrKind::ArrayPointee(_)) {
            continue;
        }
        let (kind, fn_name) = match &f.kind {
            PtrKind::FnInline(sp) => (PtrKind::FnInline(sp.clone()), None),
            other => (other.clone(), None),
        };
        fields_use.insert(
            usr.clone(),
            UseFieldInfo { kind, dims: f.dims.clone(), fn_name, is_global: false },
        );
    }
    // Apply generated inline typedef names computed above: map by usr via a second lookup.
    for (usr, f) in fields.iter() {
        let _ = (usr, f);
    }
    // Recompute generated fn names for FnInline/FnPtrPointee fields (deterministic) so uses get them.
    for (usr, f) in fields.iter() {
        let is_inline = matches!(f.kind, PtrKind::FnInline(_));
        let is_pointee = matches!(f.kind, PtrKind::FnPtrPointee(_));
        if !is_inline && !is_pointee {
            continue;
        }
        let pname = if f.parent_spelling.is_empty() { "anon".to_string() } else { f.parent_spelling.clone() };
        let name = format!("GtFn_{}_{}", pname, f.field_name);
        // only if its declaration edit was accepted (not nested manual)
        let nested_bad = f.file.parent() == Some(folder)
            && !f.converted
            && {
                // Determine if typedef insertion was accepted: parent line prefix check.
                let ps = f.parent_start as usize;
                if let Some(src) = get_src(&f.file, &mut file_sources) {
                    if ps <= src.len() {
                        let at = src[..ps].iter().rposition(|&b| b == b'\n').map(|i| i + 1).unwrap_or(0);
                        let stripped = expand_ws_trim(&src[at..ps]);
                        !(stripped.is_empty() || stripped == b"typedef")
                    } else {
                        true
                    }
                } else {
                    false
                }
            };
        if nested_bad {
            if is_pointee {
                fields_use.remove(usr);
            }
            continue;
        }
        if let Some(info) = fields_use.get_mut(usr) {
            if is_inline {
                info.fn_name = Some(name.clone());
                // Encoding the name into kind lets the load prefix use GT_LOAD_FN(name).
                info.kind = PtrKind::FnTypedef(name);
            } else {
                info.kind = PtrKind::Data(name);
            }
        }
    }

    // Globals.
    all_folder_globals.sort_by(|a, b| (a.file.clone(), a.start, a.usr.clone()).cmp(&(b.file.clone(), b.start, b.usr.clone())));
    let mut folder_globals: BTreeMap<String, (VarDeclEvent, Vec<VarDeclEvent>)> = BTreeMap::new();
    for g in all_folder_globals {
        let e = folder_globals.entry(g.usr.clone()).or_insert_with(|| (g.clone(), Vec::new()));
        if !e.1.iter().any(|x| x.file == g.file && x.start == g.start) {
            e.1.push(g);
        }
    }
    let mut declared_outside: BTreeMap<String, OutsideVar> = BTreeMap::new();
    all_outside.sort_by(|a, b| (a.file.clone(), a.line, a.usr.clone()).cmp(&(b.file.clone(), b.line, b.usr.clone())));
    for o in all_outside {
        declared_outside.entry(o.usr.clone()).or_insert(o);
    }
    // Remove folder globals that are also declared outside the folder headers.
    let mut removed_globals: Vec<String> = Vec::new();
    for (usr, _) in folder_globals.iter() {
        if let Some(o) = declared_outside.get(usr) {
            report.manual.push(Manual {
                file: o.file.to_string_lossy().into_owned(),
                line: Some(o.line),
                why: format!("global {} also declared outside the folder headers", o.spelling),
            });
            removed_globals.push(usr.clone());
        }
    }
    for usr in &removed_globals {
        folder_globals.remove(usr);
    }

    let mut globals_use: HashMap<String, UseFieldInfo> = HashMap::new();
    // Shared converted globals are usable everywhere and never edited.
    let mut shared_globals: BTreeMap<String, VarDeclEvent> = BTreeMap::new();
    all_shared_globals.sort_by(|a, b| (a.file.clone(), a.start).cmp(&(b.file.clone(), b.start)));
    for g in all_shared_globals {
        shared_globals.entry(g.usr.clone()).or_insert(g);
    }
    for (usr, g) in &shared_globals {
        globals_use.insert(
            usr.clone(),
            UseFieldInfo { kind: g.kind.clone(), dims: g.dims.clone(), fn_name: None, is_global: true },
        );
    }

    let mut global_manual_bad = Vec::new();
    let mut global_removed_bad: Vec<String> = Vec::new();
    let mut global_edits: Vec<(String, VarDeclEvent, bool)> = Vec::new();
    for (usr, (first, decls)) in folder_globals.iter() {
        let mut bad: Option<(VarDeclEvent, String)> = None;
        for d in decls {
            let src = match get_src(&d.file, &mut file_sources) {
                Some(s) => s,
                None => continue,
            };
            let fs_ = d.start as usize;
            let fe = d.end as usize;
            if fs_ > src.len() || fe > src.len() || fe < fs_ {
                continue;
            }
            if !d.converted {
                let before = expand_ws_trim(&src[..fs_]);
                let after = expand_ws_trim(&src[fe..]);
                let slice = &src[fs_..fe];
                if before.last() == Some(&b',')
                    || after.first() == Some(&b',')
                    || slice.contains(&b'=')
                {
                    bad = Some((d.clone(), "multi-declarator/initialiser global".into()));
                    break;
                }
                if let PtrKind::FnInline(_) = d.kind {
                    bad = Some((d.clone(), "inline fn-ptr global".into()));
                    break;
                }
                if let PtrKind::FnPtrPointee(_) = d.kind {
                    bad = Some((d.clone(), "pointer to function pointer global".into()));
                    break;
                }
            }
        }
        if let Some((d, why)) = bad {
            global_manual_bad.push((d.file.clone(), d.line, d.spelling.clone(), why));
            global_removed_bad.push(usr.clone());
            let _ = first;
            continue;
        }
        let dims: String = first.dims.iter().map(|x| x.text()).collect();
        let mut generated_global_kind: Option<PtrKind> = None;
        for d in decls {
            if d.converted {
                continue;
            }
            let src = match get_src(&d.file, &mut file_sources) {
                Some(s) => s,
                None => continue,
            };
            let fs_ = d.start as usize;
            let fe = d.end as usize;
            if fs_ > src.len() || fe > src.len() || fe < fs_ {
                continue;
            }
            let store = match &d.kind {
                PtrKind::Data(sp) => format!("GT_PTR32({})", sp),
                PtrKind::FnTypedef(sp) => format!("GT_FNPTR32({})", sp),
                PtrKind::FnInline(_) | PtrKind::FnPtrPointee(_) => continue,
                PtrKind::ArrayPointee(sp) => {
                    let name = array_global_typedef_name(&d.spelling);
                    let Some(typedef_body) = array_typedef_body(sp, &name) else {
                        report.manual.push(Manual {
                            file: d.file.to_string_lossy().into_owned(),
                            line: Some(d.line),
                            why: "unsupported pointer-to-array global".into(),
                        });
                        continue;
                    };
                    let typedef_line = format!("typedef {};\n", typedef_body).into_bytes();
                    let at = src[..fs_].iter().rposition(|&b| b == b'\n').map(|i| i + 1).unwrap_or(0);
                    let _ = edits.get(&d.file).wrap(at, at, &typedef_line, b"", -1);
                    generated_global_kind = Some(PtrKind::Data(name.clone()));
                    format!("GT_PTR32({})", name)
                }
            };
            let slice = &src[fs_..fe];
            let trimmed = expand_ws_trim(slice);
            let prefix = if trimmed.starts_with(b"extern") { "extern " } else { "" };
            let repl = format!("{}{}{} {}{}", prefix, store, pointer_quals(slice, &d.spelling), d.spelling, dims);
            edits.get(&d.file).replace(fs_, fe, repl.as_bytes());
            report.globals += 1;
            global_edits.push((usr.clone(), d.clone(), true));
        }
        // Register info for uses even if all declarations were already converted.
        let use_kind = match &first.kind {
            PtrKind::ArrayPointee(_) => generated_global_kind
                .unwrap_or_else(|| PtrKind::Data(array_global_typedef_name(&first.spelling))),
            other => other.clone(),
        };
        globals_use.insert(
            usr.clone(),
            UseFieldInfo { kind: use_kind, dims: first.dims.clone(), fn_name: None, is_global: true },
        );
    }
    global_manual_bad.sort();
    for (file, line, _sp, why) in global_manual_bad {
        report.manual.push(Manual {
            file: file.to_string_lossy().into_owned(),
            line: Some(line),
            why,
        });
    }
    for usr in global_removed_bad {
        globals_use.remove(&usr);
    }
    let _ = global_edits;

    // Macro invocation ranges per file, merged across all tasks.
    let mut macro_map: HashMap<PathBuf, Vec<(u32, u32, String)>> = HashMap::new();
    for r in &results {
        let v = macro_map.entry(r.file.clone()).or_default();
        for m in &r.macros {
            v.push((m.start, m.end, m.name.clone()));
        }
    }

    // Resolve uses per file in deterministic task order.
    let mut task_order: Vec<usize> = (0..results.len()).collect();
    task_order.sort_by(|&a, &b| results[a].file.cmp(&results[b].file));
    for ti in task_order {
        let r = &results[ti];
        for ev in &r.uses {
            let info = match ev.ref_kind {
                RefKind::Member => fields_use.get(&ev.usr),
                RefKind::Global => globals_use.get(&ev.usr),
            };
            let Some(info) = info else { continue };
            let Some(path) = &ev.file else {
                report.manual.push(Manual {
                    file: "None".into(),
                    line: Some(ev.line),
                    why: "macro expansion".into(),
                });
                continue;
            };
            let ev_file_str = path.to_string_lossy().into_owned();
            let src = match get_src(path, &mut file_sources) {
                Some(s) => s,
                None => continue,
            };
            let empty_macros: Vec<(u32, u32, String)> = Vec::new();
            let macros = macro_map.get(path).unwrap_or(&empty_macros);
            // A member reference inside a macro body maps to the whole invocation extent.
            // Object-like aliases (a bare identifier with no invocation arguments) are ordinary
            // expressions and can still be wrapped; function-like macro invocations are not.
            if macros.iter().any(|(ms, me, _)| {
                *ms == ev.s
                    && *me == ev.e
                    && (*ms as usize) <= src.len()
                    && (*me as usize) <= src.len()
                    && src[*ms as usize..*me as usize].contains(&b'(')
            }) {
                report.manual.push(Manual {
                    file: ev_file_str.clone(),
                    line: Some(ev.line),
                    why: "macro expansion".into(),
                });
                continue;
            }
            let mut idx = 0usize;
            let mut node_s = ev.s;
            let mut node_e = ev.e;
            let dim_count = info.dims.len();
            let mut array_whole = false;
            for _ in 0..dim_count {
                while idx < ev.wrappers.len()
                    && (ev.wrappers[idx].kind == CXCursor_UnexposedExpr
                        || ev.wrappers[idx].kind == CXCursor_ParenExpr)
                {
                    idx += 1;
                }
                let ok = idx < ev.wrappers.len()
                    && ev.wrappers[idx].kind == CXCursor_ArraySubscriptExpr;
                if !ok {
                    array_whole = true;
                    break;
                }
                node_s = ev.wrappers[idx].s;
                node_e = ev.wrappers[idx].e;
                idx += 1;
            }
            if array_whole {
                let what = if info.is_global { "global" } else { "member" };
                report.manual.push(Manual {
                    file: ev_file_str.clone(),
                    line: Some(ev.line),
                    why: format!("array {} used whole", what),
                });
                continue;
            }
            while idx < ev.wrappers.len()
                && (ev.wrappers[idx].kind == CXCursor_UnexposedExpr
                    || ev.wrappers[idx].kind == CXCursor_ParenExpr)
            {
                idx += 1;
            }
            let s = node_s;
            let e = node_e;
            if !spelled(macros, s, e) {
                report.manual.push(Manual {
                    file: ev_file_str.clone(),
                    line: Some(ev.line),
                    why: "macro expansion".into(),
                });
                continue;
            }
            // Idempotency: only the storage operand of an existing accessor is left alone.
            if inside_builtin_macro(&src, macros, s, e) {
                continue;
            }
            let parent_desc: Option<&ParentDesc> =
                if idx < ev.wrappers.len() { None } else { ev.parent.as_ref() };
            if let Some(pdesc) = parent_desc {
                let pkind = pdesc.kind;
                if pkind == CXCursor_UnaryOperator
                    || pkind == CXCursor_CompoundAssignOperator
                    || pkind == CXCursor_BinaryOperator
                {
                    if !spelled(macros, pdesc.ps, pdesc.pe) {
                        report.manual.push(Manual {
                            file: ev_file_str.clone(),
                            line: Some(ev.line),
                            why: "operator spelled in a macro body".into(),
                        });
                        continue;
                    }
                    if pkind == CXCursor_CompoundAssignOperator {
                        report.manual.push(Manual {
                            file: ev_file_str.clone(),
                            line: Some(ev.line),
                            why: "compound assignment".into(),
                        });
                        continue;
                    }
                    if pkind == CXCursor_UnaryOperator {
                        let ps = pdesc.ps as usize;
                        let pe = pdesc.pe as usize;
                        let pre = text_between(&src, ps, s as usize);
                        let post = text_between(&src, e as usize, pe);
                        let starts_amp = pre.starts_with(b"&");
                        let starts_inc = pre.starts_with(b"++");
                        let starts_dec = pre.starts_with(b"--");
                        let ends_inc = post.ends_with(b"++");
                        let ends_dec = post.ends_with(b"--");
                        if starts_amp || starts_inc || starts_dec || ends_inc || ends_dec {
                            let mut combined = pre.clone();
                            combined.extend_from_slice(&post);
                            let why = if starts_amp {
                                "&"
                            } else if combined.windows(2).any(|w| w == b"++") {
                                "++"
                            } else {
                                "--"
                            };
                            report.manual.push(Manual {
                                file: ev_file_str.clone(),
                                line: Some(ev.line),
                                why: format!("unary {}", why),
                            });
                            continue;
                        }
                    } else if pkind == CXCursor_BinaryOperator {
                        if let Some(br) = &pdesc.binary {
                            if br.kid0_s == s && br.kid0_e >= e {
                                if text_between(&src, br.kid0_e as usize, br.kid1_s as usize) == b"=" {
                                    let ed = edits.get(path);
                                    let done = ed.wrap(
                                        s as usize,
                                        br.kid1_e as usize,
                                        b"GT_STORE_P(",
                                        b")",
                                        ev.depth as i32,
                                    );
                                    match done {
                                        WrapResult::Added => {
                                            let le = br.kid0_e as usize;
                                            let rs = br.kid1_s as usize;
                                            if le <= rs && rs <= src.len() {
                                                if let Some(pos) = src[le..rs].iter().position(|&b| b == b'=') {
                                                    let eq = le + pos;
                                                    ed.replace(eq, eq + 1, b",");
                                                    report.stores += 1;
                                                }
                                            }
                                        }
                                        WrapResult::Conflict => {
                                            report.manual.push(Manual {
                                                file: ev_file_str.clone(),
                                                line: Some(ev.line),
                                                why: "macro argument used as an lvalue and an rvalue".into(),
                                            });
                                        }
                                        WrapResult::Already => {}
                                    }
                                    continue;
                                }
                            }
                        }
                    }
                }
            }
            let pre: String = match &info.kind {
                PtrKind::Data(sp) => format!("GT_LOAD_P({}, ", sp),
                PtrKind::FnPtrPointee(sp) => format!("GT_LOAD_P({}, ", sp),
                PtrKind::ArrayPointee(sp) => format!("GT_LOAD_P({}, ", sp),
                other => {
                    let sp = match other {
                        PtrKind::FnTypedef(s) | PtrKind::FnInline(s) => s.clone(),
                        PtrKind::Data(s) => s.clone(),
                        PtrKind::FnPtrPointee(s) | PtrKind::ArrayPointee(s) => s.clone(),
                    };
                    let nm = info.fn_name.clone().unwrap_or(sp);
                    format!("GT_LOAD_FN({}, ", nm)
                }
            };
            match edits.get(path).wrap(
                s as usize,
                e as usize,
                pre.as_bytes(),
                b")",
                ev.depth as i32,
            ) {
                WrapResult::Added => report.loads += 1,
                WrapResult::Conflict => {
                    report.manual.push(Manual {
                        file: ev_file_str.clone(),
                        line: Some(ev.line),
                        why: "macro argument used as an lvalue and an rvalue".into(),
                    });
                }
                WrapResult::Already => {}
            }
        }
    }
    let _ = folder_files;

    // Apply edits per file deterministically.
    let ed_paths: Vec<PathBuf> = edits.ed.keys().cloned().collect();
    for path in ed_paths {
        let ed = edits.ed.get(&path).unwrap();
        let src = match get_src(&path, &mut file_sources) {
            Some(s) => s,
            None => continue,
        };
        let new = ed.apply(&src);
        if new != *src {
            report.files += 1;
            if !dry_run {
                fs::write(&path, &new)
                    .map_err(|e| format!("write {}: {}", path.display(), e))?;
            }
        }
    }
    let _ = root;
    Ok(report)
}

#[derive(Clone, Copy)]
enum TaskKind {
    Header,
    C,
}

struct TaskSlot {
    folder_idx: usize,
    folder: PathBuf,
    file: PathBuf,
    kind: TaskKind,
    root: PathBuf,
    slot: usize,
}

struct FolderBuild {
    folder: PathBuf,
    root: PathBuf,
    tasks: Vec<(PathBuf, TaskKind)>,
    results: Vec<Option<TaskResult>>,
    remaining: usize,
    done: bool,
}

/// Nested sites (`GT_LOAD_P(T, a->b)->c`, a vtable slot read through a converted pointer) get one
/// wrapping level per pass, so folders a pass changed run again until a pass edits nothing. Counts
/// are summed over passes; the manual report is the last pass's. A dry run is a single pass.
pub fn run_transform_fixpoint(
    folder_specs: &[(PathBuf, PathBuf)],
    dry_run: bool,
    jobs: usize,
    lib: &Lib,
) -> Result<Vec<FolderReport>, String> {
    let mut total = run_transform(folder_specs, dry_run, jobs, lib)?;
    if dry_run {
        return Ok(total);
    }
    let mut pending: Vec<usize> = (0..total.len()).filter(|&i| total[i].files > 0).collect();
    for _ in 0..8 {
        if pending.is_empty() {
            return Ok(total);
        }
        let sub: Vec<(PathBuf, PathBuf)> = pending.iter().map(|&i| folder_specs[i].clone()).collect();
        let reps = run_transform(&sub, false, jobs, lib)?;
        let mut next = Vec::new();
        for (k, r) in reps.into_iter().enumerate() {
            let i = pending[k];
            let t = &mut total[i];
            t.fields += r.fields;
            t.globals += r.globals;
            t.loads += r.loads;
            t.stores += r.stores;
            t.files += r.files;
            t.manual = r.manual;
            if r.files > 0 {
                next.push(i);
            }
        }
        pending = next;
    }
    if pending.is_empty() {
        Ok(total)
    } else {
        Err(format!(
            "no fixpoint after 9 passes: {}",
            pending.iter().map(|&i| total[i].folder.clone()).collect::<Vec<_>>().join(", ")
        ))
    }
}

/// Transform folders in parallel per translation unit, applying edits per folder deterministically.
pub fn run_transform(
    folder_specs: &[(PathBuf, PathBuf)], // (tree_root, folder_path)
    dry_run: bool,
    jobs: usize,
    lib: &Lib,
) -> Result<Vec<FolderReport>, String> {
    let jobs = jobs.max(1);
    let mut folders: Vec<FolderBuild> = Vec::with_capacity(folder_specs.len());
    for (root, folder) in folder_specs {
        let mut c_files: Vec<PathBuf> = Vec::new();
        let mut h_files: Vec<PathBuf> = Vec::new();
        let rd = fs::read_dir(folder).map_err(|e| format!("read_dir {}: {}", folder.display(), e))?;
        for ent in rd.flatten() {
            let p = ent.path();
            if let Some(ext) = p.extension().and_then(|x| x.to_str()) {
                if ext == "c" {
                    c_files.push(p);
                } else if ext == "h" {
                    h_files.push(p);
                }
            }
        }
        c_files.sort();
        h_files.sort();
        let mut tasks: Vec<(PathBuf, TaskKind)> = Vec::new();
        for h in h_files {
            tasks.push((h, TaskKind::Header));
        }
        for c in c_files {
            tasks.push((c, TaskKind::C));
        }
        let n = tasks.len();
        folders.push(FolderBuild {
            folder: folder.clone(),
            root: root.clone(),
            tasks,
            results: (0..n).map(|_| None).collect(),
            remaining: n,
            done: false,
        });
    }

    // Emit all TU tasks grouped by folder, largest folders first for makespan.
    let mut order: Vec<usize> = (0..folders.len()).collect();
    order.sort_by_key(|&i| std::cmp::Reverse(folders[i].tasks.len()));
    let mut all_tasks: Vec<TaskSlot> = Vec::new();
    for fi in order {
        let f = &folders[fi];
        for (slot, (path, kind)) in f.tasks.iter().enumerate() {
            all_tasks.push(TaskSlot {
                folder_idx: fi,
                folder: f.folder.clone(),
                file: path.clone(),
                kind: *kind,
                root: f.root.clone(),
                slot,
            });
        }
    }

    let total = all_tasks.len();
    let next = Arc::new(Mutex::new(0usize));
    let shared_folders = Arc::new(Mutex::new(folders));
    let reports: Arc<Mutex<Vec<Option<FolderReport>>>> = Arc::new(Mutex::new(
        (0..folder_specs.len()).map(|_| None).collect(),
    ));
    let error: Arc<Mutex<Option<String>>> = Arc::new(Mutex::new(None));
    let all_tasks = Arc::new(all_tasks);
    let workers = jobs.min(total.max(1));
    let mut handles = Vec::new();
    for _ in 0..workers {
        let lib = lib.clone();
        let next = next.clone();
        let shared_folders = shared_folders.clone();
        let reports = reports.clone();
        let error = error.clone();
        let all_tasks = all_tasks.clone();
        handles.push(thread::spawn(move || {
            clang::attach(&lib);
            loop {
                let idx = {
                    let mut n = next.lock().unwrap();
                    if *n >= total {
                        break;
                    }
                    let i = *n;
                    *n += 1;
                    i
                };
                let t = &all_tasks[idx];
                let res = collect_task(&t.root, &t.folder, &t.file, matches!(t.kind, TaskKind::Header));
                // Deliver result and possibly finalize the folder.
                let to_finalize: Option<(usize, PathBuf, PathBuf, Vec<TaskResult>)> = {
                    let mut fmap = shared_folders.lock().unwrap();
                    let fb = &mut fmap[t.folder_idx];
                    if fb.remaining == 0 || fb.done {
                        None
                    } else {
                        if fb.results[t.slot].is_none() {
                            fb.results[t.slot] = Some(res);
                            fb.remaining -= 1;
                        }
                        if fb.remaining == 0 && !fb.done {
                            fb.done = true;
                            let results: Vec<TaskResult> = fb
                                .results
                                .iter_mut()
                                .map(|r| r.take().expect("task result"))
                                .collect();
                            Some((t.folder_idx, fb.root.clone(), fb.folder.clone(), results))
                        } else {
                            None
                        }
                    }
                };
                if let Some((fi, root, folder, results)) = to_finalize {
                    match finalize_folder(&folder, results, dry_run, &root) {
                        Ok(rep) => {
                            reports.lock().unwrap()[fi] = Some(rep);
                        }
                        Err(e) => {
                            let mut er = error.lock().unwrap();
                            if er.is_none() {
                                *er = Some(e);
                            }
                        }
                    }
                }
            }
        }));
    }
    for h in handles {
        h.join().map_err(|_| "worker panicked".to_string())?;
    }
    if let Some(e) = error.lock().unwrap().clone() {
        return Err(e);
    }
    let mut r = reports.lock().unwrap();
    let mut out = Vec::with_capacity(folder_specs.len());
    for i in 0..folder_specs.len() {
        let rep = r[i].take().ok_or_else(|| format!("folder {} not processed", folder_specs[i].1.display()))?;
        out.push(rep);
    }
    Ok(out)
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::sync::LazyLock;

    fn repo_root() -> PathBuf {
        let m = Path::new(env!("CARGO_MANIFEST_DIR"));
        for anc in m.ancestors() {
            if anc.join("rewrite/include/gt_types.h").exists() {
                return anc.to_path_buf();
            }
        }
        panic!("repo root not found");
    }

    fn lib_once() -> &'static Lib {
        static L: LazyLock<Lib> = LazyLock::new(|| clang::init(&repo_root()).expect("libclang init"));
        &L
    }

    struct Fixture {
        root: PathBuf,
        folder: PathBuf,
    }

    impl Fixture {
        fn new() -> Self {
            static SEQ: std::sync::atomic::AtomicUsize = std::sync::atomic::AtomicUsize::new(0);
            let n = SEQ.fetch_add(1, std::sync::atomic::Ordering::SeqCst);
            let root = std::env::temp_dir().join(format!(
                "gt-ptr32-test-{}-{}",
                std::process::id(),
                n
            ));
            let _ = fs::remove_dir_all(&root);
            let inc = root.join("rewrite/include");
            fs::create_dir_all(&inc).unwrap();
            fs::copy(repo_root().join("rewrite/include/gt_types.h"), inc.join("gt_types.h")).unwrap();
            let folder = root.join("rewrite/fix");
            fs::create_dir_all(&folder).unwrap();
            Fixture { root, folder }
        }
        fn write(&self, name: &str, text: &str) {
            fs::write(self.folder.join(name), text).unwrap();
        }
        fn read(&self, name: &str) -> String {
            fs::read_to_string(self.folder.join(name)).unwrap()
        }
        fn run(&self, lib: &Lib) -> FolderReport {
            let specs = vec![(self.root.clone(), self.folder.clone())];
            let mut reps = run_transform(&specs, false, 1, lib).expect("transform");
            reps.remove(0)
        }
        fn run_fixpoint(&self, lib: &Lib) -> FolderReport {
            let specs = vec![(self.root.clone(), self.folder.clone())];
            let mut reps = run_transform_fixpoint(&specs, false, 1, lib).expect("transform");
            reps.remove(0)
        }
    }

    impl Drop for Fixture {
        fn drop(&mut self) {
            let _ = fs::remove_dir_all(&self.root);
        }
    }

    const CONVERTED_HEADER: &str = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
typedef void (*FnT)(void);
struct Node {
    GT_PTR32(int) p;
    GT_FNPTR32(FnT) cb;
    int scalar;
};
extern GT_PTR32(u8) g[];
#endif
"#;

    #[test]
    fn converted_header_unconverted_use_wraps_then_zero_edits() {
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write("fix.h", CONVERTED_HEADER);
        fx.write(
            "fix.c",
            r#"#include "fix.h"
int *getp(struct Node *n) { return n->p; }
void setp(struct Node *n, int *v) { n->p = v; }
FnT getcb(struct Node *n) { return n->cb; }
u8 *getg(void) { return g[2]; }
"#,
        );
        let hdr_before = fx.read("fix.h");
        let r = fx.run(lib);
        assert_eq!(r.fields, 0);
        assert_eq!(r.globals, 0);
        assert_eq!(r.files, 1);
        assert_eq!(r.loads, 3, "manual={:?}", r.manual);
        assert_eq!(r.stores, 1);
        assert_eq!(fx.read("fix.h"), hdr_before);
        let c = fx.read("fix.c");
        assert!(c.contains("GT_LOAD_P(int, n->p)"), "{}", c);
        assert!(c.contains("GT_STORE_P(n->p , v)"), "{}", c);
        assert!(c.contains("GT_LOAD_FN(FnT, n->cb)"), "{}", c);
        assert!(c.contains("GT_LOAD_P(u8, g[2])"), "{}", c);
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0);
        assert_eq!(r2.fields, 0);
        assert_eq!(r2.globals, 0);
        assert_eq!(r2.loads, 0);
        assert_eq!(r2.stores, 0);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn already_wrapped_uses_are_not_wrapped_again() {
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write("fix.h", CONVERTED_HEADER);
        let c_src = r#"#include "fix.h"
int *getp(struct Node *n) { return GT_LOAD_P(int, n->p); }
void setp(struct Node *n, int *v) { GT_STORE_P(n->p, v); }
FnT getcb(struct Node *n) { return GT_LOAD_FN(FnT, n->cb); }
u8 *getg(void) { return GT_LOAD_P(u8, g[2]); }
"#;
        fx.write("fix.c", c_src);
        let hdr_before = fx.read("fix.h");
        let r = fx.run(lib);
        assert_eq!(r.files, 0, "manual={:?}", r.manual);
        assert_eq!(r.fields, 0);
        assert_eq!(r.globals, 0);
        assert_eq!(r.loads, 0);
        assert_eq!(r.stores, 0);
        assert_eq!(fx.read("fix.h"), hdr_before);
        assert_eq!(fx.read("fix.c"), c_src);
    }

    #[test]
    fn converted_header_store_rhs_use_is_wrapped_but_storage_operand_is_not() {
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write(
            "fix.h",
            r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
struct Pair {
    GT_PTR32(int) a;
    GT_PTR32(int) b;
};
#endif
"#,
        );
        fx.write(
            "fix.c",
            r#"#include "fix.h"
void copy(struct Pair *o, int *v) { GT_STORE_P(o->a , o->b); GT_STORE_P(o->a , v); }
int *load(struct Pair *o) { return GT_LOAD_P(int, o->a); }
"#,
        );
        let r = fx.run(lib);
        assert_eq!(r.fields, 0, "manual={:?}", r.manual);
        assert_eq!(r.loads, 1, "manual={:?}", r.manual);
        assert_eq!(r.files, 1, "manual={:?}", r.manual);
        let c = fx.read("fix.c");
        assert!(c.contains("GT_STORE_P(o->a , GT_LOAD_P(int, o->b))"), "{}", c);
        assert!(c.contains("GT_STORE_P(o->a , v)"), "{}", c);
        assert!(c.contains("GT_LOAD_P(int, o->a)"), "{}", c);
        assert!(!c.contains("GT_LOAD_P(int, GT_LOAD_P"), "{}", c);
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.stores, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("fix.c"), c);
    }

    #[test]
    fn converted_member_as_base_under_address_of_is_wrapped() {
        // race/organizer_set_window_max: `&h->data->camera` with `data` already GT_PTR32 in a shared header
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write("fix.h", "#ifndef FIX_H\n#define FIX_H\n#include \"../include/gt_types.h\"\nstruct Cam { int w; };\nstruct D { struct Cam camera; };\nstruct H { GT_PTR32(struct D) data; };\n#endif\n");
        fx.write("fix.c", "#include \"fix.h\"\nstruct Cam *cam(struct H *h) { return &h->data->camera; }\n");
        let r = fx.run_fixpoint(lib);
        assert_eq!(r.loads, 1, "manual={:?}", r.manual);
        assert!(fx.read("fix.c").contains("&GT_LOAD_P(struct D, h->data)->camera"), "{}", fx.read("fix.c"));
        assert_eq!(fx.run(lib).files, 0);
    }

    #[test]
    fn nested_sites_reach_a_fixpoint_in_one_invocation() {
        // car_parameter: `GT_LOAD_P(Data, h->data)->spec` took a second invocation to wrap `->spec`
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write("fix.h", "#ifndef FIX_H\n#define FIX_H\n#include \"../include/gt_types.h\"\nstruct S { int w; };\nstruct D { struct S *spec; };\nstruct H { struct D *data; };\n#endif\n");
        fx.write("fix.c", "#include \"fix.h\"\nint w(struct H *h) { return h->data->spec->w; }\n");
        fx.run_fixpoint(lib);
        let c = fx.read("fix.c");
        assert!(c.contains("GT_LOAD_P(struct S, GT_LOAD_P(struct D, h->data)->spec)->w"), "{}", c);
        assert_eq!(fx.run(lib).files, 0, "{}", fx.read("fix.c"));
    }

    #[test]
    fn flexible_pointer_array_member_is_converted() {
        // r5u_b3: `T *f_14[];` padded the struct to 24 bytes on x64 (20 on psp)
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write("fix.h", "#ifndef FIX_H\n#define FIX_H\n#include \"../include/gt_types.h\"\nstruct F { u8 pad[0x14]; int *f_14[]; };\n#endif\n");
        fx.write("fix.c", "#include \"fix.h\"\nint *at(struct F *f, int i) { return f->f_14[i]; }\n");
        let r = fx.run(lib);
        assert_eq!(r.fields, 1, "manual={:?}", r.manual);
        assert!(fx.read("fix.h").contains("GT_PTR32(int) f_14[];"));
        assert!(fx.read("fix.c").contains("GT_LOAD_P(int, f->f_14[i])"));
        assert_eq!(fx.run(lib).files, 0);
    }

    #[test]
    fn pointer_level_const_is_kept_after_the_macro() {
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write("fix.h", r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
struct K { const char *const name; char *plain; };
extern const char *const kw[];
#endif
"#);
        fx.write("fix.c", "#include \"fix.h\"\nconst char *get(int i) { return kw[i]; }\nconst char *nm(struct K *k) { return k->name; }\n");
        let r = fx.run(lib);
        assert_eq!((r.fields, r.globals), (2, 1), "manual={:?}", r.manual);
        let h = fx.read("fix.h");
        assert!(h.contains("GT_PTR32(const char) const name;"), "{}", h);
        assert!(h.contains("GT_PTR32(char) plain;"), "{}", h);
        assert!(h.contains("extern GT_PTR32(const char) const kw[];"), "{}", h);
        let again = fx.run(lib);
        assert_eq!((again.fields, again.globals, again.files), (0, 0, 0), "manual={:?}", again.manual);
    }

    #[test]
    fn mixed_header_converts_only_raw_members_and_second_run_is_zero() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
typedef void (*FnT)(void);
typedef struct Mixed Mixed;
struct Mixed {
    GT_PTR32(int) p;
    int *q;
    GT_FNPTR32(FnT) cb;
    void (*cb2)(void);
};
extern GT_PTR32(u8) tbl[];
extern u8 *rawtbl[];
#endif
"#;
        let c_src = r#"#include "fix.h"
int *read_p(struct Mixed *m) { return m->p; }
int *read_p_wrapped(struct Mixed *m) { return GT_LOAD_P(int, m->p); }
void write_p(struct Mixed *m, int *v) { m->p = v; }
int *read_q(struct Mixed *m) { return m->q; }
void write_q(struct Mixed *m, int *v) { m->q = v; }
FnT read_cb(struct Mixed *m) { return GT_LOAD_FN(FnT, m->cb); }
FnT read_cb2(struct Mixed *m) { return m->cb2; }
u8 *read_tbl(void) { return GT_LOAD_P(u8, tbl[1]); }
u8 *read_rawtbl(void) { return rawtbl[1]; }
"#;
        fx.write("fix.h", hdr);
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 2, "manual={:?}", r.manual);
        assert_eq!(r.globals, 1, "manual={:?}", r.manual);
        assert_eq!(r.loads, 4, "manual={:?}", r.manual);
        assert_eq!(r.stores, 2, "manual={:?}", r.manual);
        assert_eq!(r.files, 2);
        let h = fx.read("fix.h");
        assert!(h.contains("GT_PTR32(int) p;"), "{}", h);
        assert!(h.contains("GT_PTR32(int) q;"), "{}", h);
        assert!(h.contains("GT_FNPTR32(FnT) cb;"), "{}", h);
        assert!(h.contains("typedef void (*GtFn_Mixed_cb2)(void);\nstruct Mixed {"), "{}", h);
        assert!(h.contains("GT_FNPTR32(GtFn_Mixed_cb2) cb2;"), "{}", h);
        assert!(h.contains("extern GT_PTR32(u8) tbl[];"), "{}", h);
        assert!(h.contains("extern GT_PTR32(u8) rawtbl[];"), "{}", h);
        assert!(!h.contains("int *q;"), "{}", h);
        assert!(!h.contains("void (*cb2)(void);"), "{}", h);
        assert!(!h.contains("extern u8 *rawtbl[];"), "{}", h);
        let c = fx.read("fix.c");
        assert_eq!(c.matches("GT_LOAD_P(int, m->p)").count(), 2, "{}", c);
        assert!(c.contains("GT_STORE_P(m->p , v)"), "{}", c);
        assert!(c.contains("GT_LOAD_P(int, m->q)"), "{}", c);
        assert!(c.contains("GT_STORE_P(m->q , v)"), "{}", c);
        assert!(c.contains("GT_LOAD_FN(GtFn_Mixed_cb2, m->cb2)"), "{}", c);
        assert!(c.contains("GT_LOAD_FN(FnT, m->cb)"), "{}", c);
        assert!(c.contains("GT_LOAD_P(u8, tbl[1])"), "{}", c);
        assert!(c.contains("GT_LOAD_P(u8, rawtbl[1])"), "{}", c);
        assert!(!c.contains("GT_LOAD_P(int, GT_LOAD_P"), "{}", c);
        assert!(!c.contains("GT_STORE_P(GT_LOAD_P"), "{}", c);
        let h1 = h;
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.fields, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.globals, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.stores, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("fix.h"), h1);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn macro_argument_site_is_wrapped_then_zero_edits() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
struct Node {
    int *p;
};
#endif
"#;
        let c_src = r#"#include "fix.h"
#define A(x) ((u32)(x))
u32 read_spelled(struct Node *o) { return A(o->p); }
"#;
        fx.write("fix.h", hdr);
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 1, "manual={:?}", r.manual);
        assert_eq!(r.loads, 1, "manual={:?}", r.manual);
        assert_eq!(r.files, 2, "manual={:?}", r.manual);
        let h = fx.read("fix.h");
        assert!(h.contains("GT_PTR32(int) p;"), "{}", h);
        let c = fx.read("fix.c");
        assert!(c.contains("A(GT_LOAD_P(int, o->p))"), "{}", c);
        let h1 = h;
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.fields, 0);
        assert_eq!(r2.globals, 0);
        assert_eq!(r2.loads, 0);
        assert_eq!(r2.stores, 0);
        assert_eq!(fx.read("fix.h"), h1);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn pointer_to_fnptr_and_self_struct_fnptr_convert_then_zero_edits() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
struct Handlers {
    void (**handlers)(u32, u32);
};
typedef struct SelfCb {
    void (*fn)(u32, struct SelfCb *);
} SelfCb;
#endif
"#;
        let c_src = r#"#include "fix.h"
void (*get_handler(struct Handlers *h, int i))(u32, u32) { return h->handlers[i]; }
void set_handler(struct Handlers *h, void (**v)(u32, u32)) { h->handlers = v; }
void (*get_self(SelfCb *c))(u32, struct SelfCb *) { return c->fn; }
"#;
        fx.write("fix.h", hdr);
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 2, "manual={:?}", r.manual);
        assert_eq!(r.loads, 2, "manual={:?}", r.manual);
        assert_eq!(r.stores, 1, "manual={:?}", r.manual);
        assert_eq!(r.files, 2, "manual={:?}", r.manual);
        let h = fx.read("fix.h");
        assert!(h.contains("typedef void (*GtFn_Handlers_handlers)(u32, u32);"), "{}", h);
        assert!(h.contains("GT_PTR32(GtFn_Handlers_handlers) handlers;"), "{}", h);
        assert!(
            h.contains("struct SelfCb;\ntypedef void (*GtFn_SelfCb_fn)(u32, struct SelfCb *);\ntypedef struct SelfCb {"),
            "{}",
            h
        );
        assert!(h.contains("GT_FNPTR32(GtFn_SelfCb_fn) fn;"), "{}", h);
        let c = fx.read("fix.c");
        assert!(c.contains("GT_LOAD_P(GtFn_Handlers_handlers, h->handlers)[i]"), "{}", c);
        assert!(c.contains("GT_STORE_P(h->handlers , v)"), "{}", c);
        assert!(c.contains("GT_LOAD_FN(GtFn_SelfCb_fn, c->fn)"), "{}", c);
        let h1 = h;
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.fields, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.globals, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.stores, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("fix.h"), h1);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn unconverted_declarations_then_second_run_is_zero() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
typedef void (*FnT)(void);
struct Fields {
    int *p;
    void (*cb)(void);
    int *arr[4];
};
extern u8 *tbl[];
#endif
"#;
        let c_src = r#"#include "fix.h"
int *getp(struct Fields *n) { return n->p; }
void setp(struct Fields *n, int *v) { n->p = v; }
void (*getcb(struct Fields *n))(void) { return n->cb; }
int *getarr(struct Fields *n, int i) { return n->arr[i]; }
u8 *gettbl(int i) { return tbl[i]; }
"#;
        fx.write("fix.h", hdr);
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 3, "manual={:?}", r.manual);
        assert_eq!(r.globals, 1, "manual={:?}", r.manual);
        assert_eq!(r.files, 2);
        let h = fx.read("fix.h");
        assert!(h.contains("typedef void (*GtFn_Fields_cb)(void);\nstruct Fields {"), "{}", h);
        assert!(h.contains("GT_PTR32(int) p;"), "{}", h);
        assert!(h.contains("GT_FNPTR32(GtFn_Fields_cb) cb;"), "{}", h);
        assert!(h.contains("GT_PTR32(int) arr[4];"), "{}", h);
        assert!(h.contains("extern GT_PTR32(u8) tbl[];"), "{}", h);
        let c = fx.read("fix.c");
        assert!(c.contains("GT_LOAD_P(int, n->p)"), "{}", c);
        assert!(c.contains("GT_STORE_P(n->p , v)"), "{}", c);
        assert!(c.contains("GT_LOAD_FN(GtFn_Fields_cb, n->cb)"), "{}", c);
        assert!(c.contains("GT_LOAD_P(int, n->arr[i])"), "{}", c);
        assert!(c.contains("GT_LOAD_P(u8, tbl[i])"), "{}", c);
        let h1 = h;
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.fields, 0);
        assert_eq!(r2.globals, 0);
        assert_eq!(r2.loads, 0);
        assert_eq!(r2.stores, 0);
        assert_eq!(fx.read("fix.h"), h1);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn pointer_to_array_member_and_global_get_pointee_typedef() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
struct Save {
    char (*names)[20];
};
extern char (*global_names)[20];
#endif
"#;
        let c_src = r#"#include "fix.h"
char *row(struct Save *s, int i) { return s->names[i]; }
char *grow(int i) { return global_names[i]; }
"#;
        fx.write("fix.h", hdr);
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 1, "manual={:?}", r.manual);
        assert_eq!(r.globals, 1, "manual={:?}", r.manual);
        assert_eq!(r.loads, 2, "manual={:?}", r.manual);
        assert_eq!(r.files, 2, "manual={:?}", r.manual);
        let h = fx.read("fix.h");
        assert!(h.contains("typedef char GtArr_Save_names[20];"), "{}", h);
        assert!(h.contains("GT_PTR32(GtArr_Save_names) names;"), "{}", h);
        assert!(h.contains("typedef char GtArr_global_global_names[20];"), "{}", h);
        assert!(h.contains("GT_PTR32(GtArr_global_global_names) global_names;"), "{}", h);
        let c = fx.read("fix.c");
        assert!(c.contains("GT_LOAD_P(GtArr_Save_names, s->names)[i]"), "{}", c);
        assert!(c.contains("GT_LOAD_P(GtArr_global_global_names, global_names)[i]"), "{}", c);
        let h1 = h;
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.fields, 0);
        assert_eq!(r2.globals, 0);
        assert_eq!(r2.loads, 0);
        assert_eq!(r2.stores, 0);
        assert_eq!(fx.read("fix.h"), h1);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn statement_macro_body_use_skips_wrapping_the_invocation() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
struct GtHObject { int x; };
struct GtHValue { GT_PTR32(struct GtHObject) object; };
struct Box { GT_PTR32(struct GtHValue) end; GT_PTR32(struct GtHValue) cap; };
void fail(void);
#define GT_ARRAY_CHECK(obj) do { if ((obj) == 0) fail(); } while (0)
#define GT_ARRAY_APPEND(slot_obj, elem) do { \
    struct Box *box = (slot_obj); \
    GT_ARRAY_CHECK(box); \
    box->end = box->end + 1; \
    box->cap = box->cap; \
} while (0)
#endif
"#;
        let c_src = r#"#include "fix.h"
void append(struct GtHValue *out, int elem)
{
    GT_ARRAY_APPEND(out->object, elem);
}
"#;
        fx.write("fix.h", hdr);
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 0, "manual={:?}", r.manual);
        assert_eq!(r.files, 1, "manual={:?}", r.manual);
        assert_eq!(r.loads, 1, "manual={:?}", r.manual);
        let c = fx.read("fix.c");
        assert!(
            c.contains("GT_ARRAY_APPEND(GT_LOAD_P(struct GtHObject, out->object), elem)"),
            "{}",
            c
        );
        assert!(!c.contains("GT_LOAD_P(struct GtHValue, GT_ARRAY_APPEND"), "{}", c);
        assert!(!c.contains("GT_STORE_P(GT_ARRAY_APPEND"), "{}", c);
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.stores, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn macro_invocation_at_function_start_is_not_wrapped() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
struct Owner { u8 *name; };
extern void copy_name(u8 **out, u8 **src);
#define PROLOG(owner_type, owner) \
    u8 *mine = 0; \
    (void)(owner_type)(owner); \
    copy_name(&mine, &(owner)->name);
static __inline__ __attribute__((unused)) void keyword(struct Owner *owner)
{
    PROLOG(struct Owner *, owner)
    (void)mine;
}
#endif
"#;
        fx.write("fix.h", hdr);
        let r = fx.run(lib);
        assert_eq!(r.fields, 1, "manual={:?}", r.manual);
        assert_eq!(r.files, 1, "manual={:?}", r.manual);
        let h = fx.read("fix.h");
        assert!(h.contains("GT_PTR32(u8) name;"), "{}", h);
        assert!(h.contains("PROLOG(struct Owner *, owner)"), "{}", h);
        assert!(!h.contains("GT_LOAD_P(u8, PROLOG"), "{}", h);
        let h1 = h;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.fields, 0);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("fix.h"), h1);
    }

    #[test]
    fn local_struct_in_static_const_pointer_table_is_left_untouched() {
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write(
            "fix.h",
            "#ifndef FIX_H\n#define FIX_H\n#include \"../include/gt_types.h\"\n#endif\n",
        );
        let c_src = r#"#include "fix.h"
extern const char method_names[];
typedef struct MethodReg {
    const char *name;
    void *fn;
} MethodReg;
void call(u32 i, const char **name, void **fn) { *name = table[i].name; *fn = table[i].fn; }
static const MethodReg table[] = {
    { method_names, 0 },
};
"#;
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 0, "manual={:?}", r.manual);
        assert_eq!(r.files, 0, "manual={:?}", r.manual);
        assert_eq!(fx.read("fix.c"), c_src);
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
    }

    #[test]
    fn duplicate_local_struct_in_two_c_files_converts_both() {
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write(
            "fix.h",
            "#ifndef FIX_H\n#define FIX_H\n#include \"../include/gt_types.h\"\n#endif\n",
        );
        let src = r#"#include "fix.h"
typedef struct Pair {
    int *p;
} Pair;
int *%FN%(Pair *x) { return x->p; }
"#;
        fx.write("a.c", &src.replace("%FN%", "first"));
        fx.write("b.c", &src.replace("%FN%", "second"));
        let r = fx.run(lib);
        assert_eq!(r.fields, 2, "manual={:?}", r.manual);
        assert_eq!(r.loads, 2, "manual={:?}", r.manual);
        assert_eq!(r.files, 2, "manual={:?}", r.manual);
        for f in ["a.c", "b.c"] {
            let c = fx.read(f);
            assert!(c.contains("GT_PTR32(int) p;"), "{}: {}", f, c);
            assert!(c.contains("GT_LOAD_P(int, x->p)"), "{}: {}", f, c);
        }
        let a = fx.read("a.c");
        let b = fx.read("b.c");
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.fields, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("a.c"), a);
        assert_eq!(fx.read("b.c"), b);
    }

    #[test]
    fn object_like_macro_alias_of_converted_global_is_wrapped() {
        let lib = lib_once();
        let fx = Fixture::new();
        let hdr = r#"#ifndef FIX_H
#define FIX_H
#include "../include/gt_types.h"
extern u8 *g;
#define ALIAS g
#endif
"#;
        let c_src = r#"#include "fix.h"
u8 *read_alias(void) { return ALIAS; }
void write_alias(u8 *p) { ALIAS = p; }
"#;
        fx.write("fix.h", hdr);
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.globals, 1, "manual={:?}", r.manual);
        assert_eq!(r.loads, 1, "manual={:?}", r.manual);
        assert_eq!(r.stores, 1, "manual={:?}", r.manual);
        assert_eq!(r.files, 2, "manual={:?}", r.manual);
        let h = fx.read("fix.h");
        assert!(h.contains("extern GT_PTR32(u8) g;"), "{}", h);
        let c = fx.read("fix.c");
        assert!(c.contains("GT_LOAD_P(u8, ALIAS)"), "{}", c);
        assert!(c.contains("GT_STORE_P(ALIAS , p)"), "{}", c);
        let h1 = h;
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.globals, 0);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.stores, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("fix.h"), h1);
        assert_eq!(fx.read("fix.c"), c1);
    }

    #[test]
    fn anonymous_record_typedef_uses_anon_tag() {
        let lib = lib_once();
        let fx = Fixture::new();
        fx.write(
            "fix.h",
            "#ifndef FIX_H\n#define FIX_H\n#include \"../include/gt_types.h\"\n#endif\n",
        );
        let c_src = r#"#include "fix.h"
void f(void)
{
    union { void *(*zero)(void); void *(*three)(void *, void *, s32); } alloc_fn;
    alloc_fn.zero = 0;
}
"#;
        fx.write("fix.c", c_src);
        let r = fx.run(lib);
        assert_eq!(r.fields, 2, "manual={:?}", r.manual);
        assert_eq!(r.files, 1, "manual={:?}", r.manual);
        let c = fx.read("fix.c");
        assert!(c.contains("typedef void *(*GtFn_anon_zero)(void) __attribute__((unused));"), "{}", c);
        assert!(c.contains("typedef void *(*GtFn_anon_three)(void *, void *, s32) __attribute__((unused));"), "{}", c);
        assert!(!c.contains("unnamed"), "{}", c);
        assert!(!c.contains("anonymous"), "{}", c);
        assert!(c.contains("GT_FNPTR32(GtFn_anon_zero) zero;"), "{}", c);
        assert!(c.contains("GT_STORE_P(alloc_fn.zero , 0)"), "{}", c);
        let c1 = c;
        let r2 = fx.run(lib);
        assert_eq!(r2.files, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.fields, 0);
        assert_eq!(r2.loads, 0, "manual={:?}", r2.manual);
        assert_eq!(r2.stores, 0, "manual={:?}", r2.manual);
        assert_eq!(fx.read("fix.c"), c1);
    }
}
