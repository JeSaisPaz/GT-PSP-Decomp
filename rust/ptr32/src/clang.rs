//! Minimal safe-ish wrappers around clang-sys (libclang 18.1.1, runtime-loaded).
use clang_sys::*;
use std::ffi::{CStr, CString};
use std::path::{Component, Path, PathBuf};
use std::ptr::null_mut;
use std::sync::{Arc, LazyLock};

pub type Lib = Arc<SharedLibrary>;

fn libclang_candidates(root: &Path) -> Vec<PathBuf> {
    let mut out = Vec::new();
    let mut roots = Vec::new();
    roots.push(root.to_path_buf());
    if let Some(exe) = std::env::current_exe().ok().and_then(|p| p.parent().map(|p| p.to_path_buf())) {
        for anc in exe.ancestors() {
            roots.push(anc.to_path_buf());
        }
    }
    for r in roots {
        let lib = r.join(".venv/lib");
        if let Ok(rd) = std::fs::read_dir(&lib) {
            for e in rd.flatten() {
                let native = e.path().join("site-packages/clang/native");
                if native.join("libclang.so").exists() {
                    out.push(native);
                }
            }
        }
    }
    out
}

/// Load libclang and register it for the current thread. Returns the shared handle to
/// install into worker threads with `attach`.
pub fn init(root: &Path) -> Result<Lib, String> {
    unsafe {
        if std::env::var_os("LIBCLANG_PATH").is_none() {
            for c in libclang_candidates(root) {
                std::env::set_var("LIBCLANG_PATH", &c);
                break;
            }
        }
        let lib = Arc::new(clang_sys::load_manually()?);
        clang_sys::set_library(Some(lib.clone()));
        Ok(lib)
    }
}

pub fn attach(lib: &Lib) {
    clang_sys::set_library(Some(lib.clone()));
}

static GCC_INCLUDE: LazyLock<String> = LazyLock::new(|| {
    std::process::Command::new("gcc")
        .args(["-print-file-name=include"])
        .output()
        .map(|o| String::from_utf8_lossy(&o.stdout).trim().to_string())
        .unwrap_or_default()
});

pub fn gcc_include() -> &'static str {
    &GCC_INCLUDE
}

/// psp-gcc's `#include <...>` search list (gcc builtins, then newlib), for Guest32 parses: the host
/// glibc headers behind `<math.h>`/`<string.h>` do not parse under a mips triple.
static PSP_INCLUDES: LazyLock<Vec<String>> = LazyLock::new(|| {
    let out = std::process::Command::new(crate::layout::pspgcc())
        .args(["-xc", "-E", "-v", "/dev/null", "-o", "/dev/null"])
        .output()
        .map(|o| String::from_utf8_lossy(&o.stderr).into_owned())
        .unwrap_or_default();
    out.lines()
        .skip_while(|l| !l.starts_with("#include <...>"))
        .skip(1)
        .take_while(|l| l.starts_with(' '))
        .map(|l| clean_path(Path::new(l.trim())).display().to_string())
        .collect()
});

/// Lexically clean `/a/b/../c` -> `/a/c` (no symlink resolution).
pub fn clean_path(path: &Path) -> PathBuf {
    let mut out = PathBuf::new();
    for comp in path.components() {
        match comp {
            Component::CurDir => {}
            Component::ParentDir => {
                if !out.pop() {
                    out.push("..");
                }
            }
            other => out.push(other.as_os_str()),
        }
    }
    out
}

pub fn cxstring(s: CXString) -> String {
    unsafe {
        let p = clang_getCString(s);
        let out = if p.is_null() {
            String::new()
        } else {
            CStr::from_ptr(p).to_string_lossy().into_owned()
        };
        clang_disposeString(s);
        out
    }
}

pub fn cursor_spelling(c: CXCursor) -> String {
    unsafe { cxstring(clang_getCursorSpelling(c)) }
}

pub fn cursor_usr(c: CXCursor) -> String {
    unsafe { cxstring(clang_getCursorUSR(c)) }
}

pub fn type_spelling(t: CXType) -> String {
    unsafe { cxstring(clang_getTypeSpelling(t)) }
}

pub fn file_name(f: CXFile) -> Option<PathBuf> {
    if f.is_null() {
        return None;
    }
    unsafe {
        let s = cxstring(clang_getFileName(f));
        if s.is_empty() {
            None
        } else {
            Some(clean_path(Path::new(&s)))
        }
    }
}

#[derive(Copy, Clone, Debug)]
pub struct Loc {
    pub file: CXFile,
    pub line: u32,
    pub col: u32,
    pub offset: u32,
}

pub fn expansion_loc(loc: CXSourceLocation) -> Loc {
    let mut f: CXFile = null_mut();
    let mut line: u32 = 0;
    let mut col: u32 = 0;
    let mut offset: u32 = 0;
    unsafe {
        clang_getExpansionLocation(loc, &mut f, &mut line, &mut col, &mut offset);
    }
    Loc { file: f, line, col, offset }
}

/// clang_getFileLocation: macro-argument expressions map to where they are spelled.
pub fn file_loc(loc: CXSourceLocation) -> Loc {
    let mut f: CXFile = null_mut();
    let mut line: u32 = 0;
    let mut col: u32 = 0;
    let mut offset: u32 = 0;
    unsafe {
        clang_getFileLocation(loc, &mut f, &mut line, &mut col, &mut offset);
    }
    Loc { file: f, line, col, offset }
}

pub fn spelling_loc(loc: CXSourceLocation) -> Loc {
    let mut f: CXFile = null_mut();
    let mut line: u32 = 0;
    let mut col: u32 = 0;
    let mut offset: u32 = 0;
    unsafe {
        clang_getSpellingLocation(loc, &mut f, &mut line, &mut col, &mut offset);
    }
    Loc { file: f, line, col, offset }
}

pub fn cursor_loc(c: CXCursor) -> Loc {
    unsafe { expansion_loc(clang_getCursorLocation(c)) }
}

pub fn cursor_extent(c: CXCursor) -> (Loc, Loc) {
    unsafe {
        let r = clang_getCursorExtent(c);
        (
            expansion_loc(clang_getRangeStart(r)),
            expansion_loc(clang_getRangeEnd(r)),
        )
    }
}

pub fn cursor_extent_offsets(c: CXCursor) -> (u32, u32) {
    let (a, b) = cursor_extent(c);
    (a.offset, b.offset)
}

/// [start, end) offsets of the text a cursor is spelled with (clang_getFileLocation).
pub fn cursor_file_range(c: CXCursor) -> (u32, u32) {
    unsafe {
        let r = clang_getCursorExtent(c);
        (
            file_loc(clang_getRangeStart(r)).offset,
            file_loc(clang_getRangeEnd(r)).offset,
        )
    }
}

#[derive(Clone, Debug)]
pub struct Token {
    pub spelling: String,
    pub start: u32,
    pub end: u32,
}

pub fn tokens_in_range(tu: CXTranslationUnit, range: CXSourceRange) -> Vec<Token> {
    let mut ptr: *mut CXToken = null_mut();
    let mut n: u32 = 0;
    unsafe {
        clang_tokenize(tu, range, &mut ptr, &mut n);
    }
    let mut out = Vec::with_capacity(n as usize);
    if !ptr.is_null() {
        let slice = unsafe { std::slice::from_raw_parts(ptr, n as usize) };
        for tok in slice {
            unsafe {
                let spelling = cxstring(clang_getTokenSpelling(tu, *tok));
                let r = clang_getTokenExtent(tu, *tok);
                let s = expansion_loc(clang_getRangeStart(r));
                let e = expansion_loc(clang_getRangeEnd(r));
                out.push(Token { spelling, start: s.offset, end: e.offset });
            }
        }
        unsafe {
            clang_disposeTokens(tu, ptr, n);
        }
    }
    out
}

pub fn cursor_tokens(tu: CXTranslationUnit, cur: CXCursor) -> Vec<Token> {
    unsafe { tokens_in_range(tu, clang_getCursorExtent(cur)) }
}

pub fn cursor_kind(c: CXCursor) -> CXCursorKind {
    unsafe { clang_getCursorKind(c) }
}

pub fn cursor_children(c: CXCursor) -> Vec<CXCursor> {
    let mut out: Vec<CXCursor> = Vec::new();
    extern "C" fn collect(child: CXCursor, _parent: CXCursor, data: CXClientData) -> CXChildVisitResult {
        let v = unsafe { &mut *(data as *mut Vec<CXCursor>) };
        v.push(child);
        CXChildVisit_Continue
    }
    unsafe {
        clang_visitChildren(c, collect, &mut out as *mut _ as CXClientData);
    }
    out
}

#[derive(Clone, Debug)]
pub struct ParsedTu {
    pub tu: CXTranslationUnit,
    pub path: PathBuf,
}

impl Drop for ParsedTu {
    fn drop(&mut self) {
        unsafe { clang_disposeTranslationUnit(self.tu) };
    }
}

struct ThreadIndex(CXIndex);

impl Drop for ThreadIndex {
    fn drop(&mut self) {
        unsafe { clang_disposeIndex(self.0) };
    }
}

thread_local! {
    static TU_INDEX: std::cell::RefCell<Option<ThreadIndex>> = const { std::cell::RefCell::new(None) };
}

fn thread_index() -> Result<CXIndex, String> {
    TU_INDEX.with(|cell| {
        let mut slot = cell.borrow_mut();
        if slot.is_none() {
            let idx = unsafe { clang_createIndex(0, 0) };
            if idx.is_null() {
                return Err("clang_createIndex failed".into());
            }
            *slot = Some(ThreadIndex(idx));
        }
        Ok(slot.as_ref().unwrap().0)
    })
}

/// Target of a parse. `Guest32` (mipsel, freestanding: gt_types.h has MIPS register asm on that
/// path) makes gt_types.h pick GT_GUEST_LAYOUT, so a
/// converted `GT_PTR32(T)` member is still `T *` to clang and `h->data->camera` stays a valid
/// expression; in a 64-bit parse it is `u32` and clang's error recovery drops the outer access.
#[derive(Clone, Copy, PartialEq, Eq)]
pub enum Arch {
    Host,
    Guest32,
}

pub fn parse_tu(
    file: &Path,
    inc: &Path,
    parent: &Path,
    detailed: bool,
    arch: Arch,
) -> Result<ParsedTu, String> {
    let file_s = file.to_str().ok_or("non-UTF8 source path")?;
    let args = build_parse_args(file_s, inc, parent, detailed, arch);
    let index = thread_index()?;
    unsafe {
        let cfile = CString::new(file_s).map_err(|_| "nul in path")?;
        let cargs: Vec<CString> = args.iter().map(|a| CString::new(a.as_bytes()).unwrap()).collect();
        let mut ptrs: Vec<*const i8> = cargs.iter().map(|a| a.as_ptr()).collect();
        let flags: i32 = if detailed {
            CXTranslationUnit_DetailedPreprocessingRecord
        } else {
            0
        };
        let tu = clang_parseTranslationUnit(
            index,
            cfile.as_ptr(),
            ptrs.as_mut_ptr(),
            ptrs.len() as i32,
            null_mut(),
            0,
            flags,
        );
        if tu.is_null() {
            return Err(format!("libclang could not parse {}", file_s));
        }
        let _ = index;
        Ok(ParsedTu { tu, path: file.to_path_buf() })
    }
}

fn build_parse_args(file_s: &str, inc: &Path, parent: &Path, _detailed: bool, arch: Arch) -> Vec<String> {
    let mut args = vec![
        "-x".to_string(),
        "c".to_string(),
        "-std=gnu89".to_string(),
    ];
    match arch {
        Arch::Host => {}
        Arch::Guest32 => {
            args.push("-target".to_string());
            args.push("mipsel-unknown-elf".to_string());
            args.push("-ffreestanding".to_string());
            args.push("-nostdinc".to_string());
            for d in PSP_INCLUDES.iter() {
                args.push(format!("-isystem{}", d));
            }
        }
    }
    if arch == Arch::Host {
        args.push(format!("-isystem{}", gcc_include()));
    }
    args.push(format!("-I{}", inc.display()));
    args.push(format!("-I{}", parent.display()));
    args.push("-w".to_string());
    let _ = file_s;
    args
}

/// First diagnostic with severity >= Error, as spelling strings.
pub fn diagnostics_errors(tu: CXTranslationUnit) -> Vec<String> {
    let mut out = Vec::new();
    unsafe {
        let n = clang_getNumDiagnostics(tu);
        for i in 0..n {
            let d = clang_getDiagnostic(tu, i);
            if d.is_null() {
                continue;
            }
            if clang_getDiagnosticSeverity(d) >= CXDiagnostic_Error {
                out.push(cxstring(clang_getDiagnosticSpelling(d)));
            }
            clang_disposeDiagnostic(d);
        }
    }
    out
}

#[derive(Clone, Debug, PartialEq, Eq)]
pub enum PtrKind {
    Data(String),
    FnTypedef(String),
    FnInline(String),
    /// Pointer whose pointee is itself a function pointer, e.g. `void (**h)(u32)`.
    /// The pointee spelling cannot appear directly inside `GT_PTR32(T)`, so a typedef is generated.
    FnPtrPointee(String),
    /// Pointer to an array, e.g. `char (*list)[20]`. The array type spelling cannot appear
    /// directly inside `GT_PTR32(T)`, so a typedef for the pointee is generated.
    ArrayPointee(String),
}

#[allow(non_upper_case_globals)]
fn is_array_kind(k: CXTypeKind) -> bool {
    matches!(
        k,
        CXType_ConstantArray | CXType_IncompleteArray | CXType_VariableArray | CXType_DependentSizedArray
    )
}

fn is_fn_type(kind: CXTypeKind) -> bool {
    kind == CXType_FunctionProto || kind == CXType_FunctionNoProto
}

pub fn strip_ptr_kind(t: CXType) -> Option<PtrKind> {
    let mut t = t;
    if t.kind == CXType_Elaborated {
        t = unsafe { clang_Type_getNamedType(t) };
    }
    if t.kind == CXType_Typedef {
        let canon = unsafe { clang_getCanonicalType(t) };
        if canon.kind == CXType_Pointer {
            let pc = unsafe { clang_getPointeeType(canon) };
            if is_fn_type(pc.kind) {
                return Some(PtrKind::FnTypedef(type_spelling(t)));
            }
            if pc.kind == CXType_Pointer {
                let ppc = unsafe { clang_getPointeeType(pc) };
                if is_fn_type(ppc.kind) {
                    return Some(PtrKind::FnTypedef(type_spelling(t)));
                }
            }
            if is_array_kind(pc.kind) {
                return Some(PtrKind::ArrayPointee(type_spelling(pc)));
            }
            return Some(PtrKind::Data(type_spelling(pc)));
        }
        return None;
    }
    if t.kind == CXType_Pointer {
        let p = unsafe { clang_getPointeeType(t) };
        if is_fn_type(p.kind) {
            return Some(PtrKind::FnInline(type_spelling(t)));
        }
        if p.kind == CXType_Pointer {
            let pp = unsafe { clang_getPointeeType(p) };
            if is_fn_type(pp.kind) {
                return Some(PtrKind::FnPtrPointee(type_spelling(p)));
            }
        }
        if is_array_kind(p.kind) {
            return Some(PtrKind::ArrayPointee(type_spelling(p)));
        }
        return Some(PtrKind::Data(type_spelling(p)));
    }
    None
}

#[derive(Clone, Debug, PartialEq, Eq)]
pub enum Dim {
    Const(i64),
    Empty,
}

impl Dim {
    pub fn text(&self) -> String {
        match self {
            Dim::Const(n) => format!("[{}]", n),
            Dim::Empty => "[]".to_string(),
        }
    }
}

/// Constant/incomplete-array dims of a type (outermost first), like member_info's loop.
pub fn array_dims(t: CXType, allow_incomplete: bool) -> (Vec<Dim>, CXType) {
    let mut dims = Vec::new();
    let mut t = t;
    loop {
        if t.kind == CXType_Elaborated {
            t = unsafe { clang_Type_getNamedType(t) };
        }
        if t.kind == CXType_ConstantArray {
            let n = unsafe { clang_getArraySize(t) };
            dims.push(Dim::Const(n));
            t = unsafe { clang_getArrayElementType(t) };
        } else if allow_incomplete && t.kind == CXType_IncompleteArray {
            dims.push(Dim::Empty);
            t = unsafe { clang_getArrayElementType(t) };
        } else {
            break;
        }
    }
    (dims, t)
}

/// `allow_incomplete`: a flexible array member (`T *f[];`) is guest storage too.
pub fn pointer_info(t: CXType, allow_incomplete: bool) -> Option<(PtrKind, Vec<Dim>)> {
    let (dims, t2) = array_dims(t, allow_incomplete);
    let k = strip_ptr_kind(t2)?;
    Some((k, dims))
}

/// Converted macro spelling on a declaration slice, e.g. `GT_PTR32(T) field` or
/// `extern GT_FNPTR32(FnT) x[]`.
pub fn macro_ptr_kind(slice: &[u8]) -> Option<PtrKind> {
    fn skip_ws(s: &[u8]) -> &[u8] {
        let mut i = 0;
        while i < s.len() && (s[i] as char).is_ascii_whitespace() {
            i += 1;
        }
        &s[i..]
    }
    fn ident_char(c: u8) -> bool {
        c.is_ascii_alphanumeric() || c == b'_'
    }
    let mut s = skip_ws(slice);
    if s.starts_with(b"extern") && (s.len() == 6 || !ident_char(s[6])) {
        s = skip_ws(&s[6..]);
    }
    for (name, is_fn) in [(b"GT_PTR32".as_slice(), false), (b"GT_FNPTR32".as_slice(), true)] {
        if s.len() >= name.len() && &s[..name.len()] == name {
            let after = &s[name.len()..];
            if !after.first().map_or(false, |&c| ident_char(c)) {
                let after = skip_ws(after);
                if after.first() == Some(&b'(') {
                    let mut depth = 0usize;
                    let mut end = None;
                    for (i, &b) in after.iter().enumerate() {
                        if b == b'(' {
                            depth += 1;
                        } else if b == b')' {
                            depth -= 1;
                            if depth == 0 {
                                end = Some(i);
                                break;
                            }
                        }
                    }
                    if let Some(i) = end {
                        let arg = &after[1..i];
                        let arg = skip_ws(arg);
                        let mut j = arg.len();
                        while j > 0 && (arg[j - 1] as char).is_ascii_whitespace() {
                            j -= 1;
                        }
                        let arg = &arg[..j];
                        let sp = String::from_utf8_lossy(arg).into_owned();
                        return Some(if is_fn { PtrKind::FnTypedef(sp) } else { PtrKind::Data(sp) });
                    }
                }
            }
        }
    }
    None
}
