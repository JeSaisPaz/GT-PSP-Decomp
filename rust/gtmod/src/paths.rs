//! Repository paths, API manifest and GTTS compiler invocation.

use std::fs;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};

use serde::Deserialize;

use crate::json::{
    Diagnostic, E_API_MANIFEST, E_COMPILE, E_COMPILER, E_MISSING_PERMISSION, E_UNKNOWN_EXPORT,
    E_UNKNOWN_MODULE,
};

#[derive(Debug, Clone, Deserialize)]
pub struct ApiManifest {
    #[serde(rename = "apiVersion")]
    pub api_version: String,
    #[serde(rename = "apiRange")]
    pub api_range: String,
    pub modules: Vec<ApiModule>,
}

#[derive(Debug, Clone, Deserialize)]
pub struct ApiModule {
    pub id: String,
    pub path: String,
    #[serde(rename = "unsafe")]
    pub is_unsafe: bool,
    #[serde(default)]
    pub permissions: Vec<String>,
    #[serde(default)]
    pub types: Vec<ApiType>,
    #[serde(default)]
    pub functions: Vec<ApiFunction>,
}

#[derive(Debug, Clone, Deserialize)]
pub struct ApiType {
    pub name: String,
}

#[derive(Debug, Clone, Deserialize)]
pub struct ApiFunction {
    pub name: String,
}

impl ApiManifest {
    pub fn module(&self, id: &str) -> Option<&ApiModule> {
        self.modules.iter().find(|m| m.id == id)
    }

    /// Every type/function name exported by a module (including generated result types).
    pub fn is_export(&self, module: &ApiModule, name: &str) -> bool {
        if module.types.iter().any(|t| t.name == name) || module.functions.iter().any(|f| f.name == name) {
            return true;
        }
        // Generated envelope names like EventsResult / EventsErrorCode are always exported.
        name.ends_with("Result") || name.ends_with("ErrorCode") || name.ends_with("Ok") || name.ends_with("Error")
    }
}

pub fn repo_root() -> PathBuf {
    if let Ok(root) = std::env::var("GT_REPO_ROOT") {
        if !root.is_empty() {
            return PathBuf::from(root);
        }
    }
    // A released program must not hold its builder's folders: it looks above itself instead.
    #[cfg(debug_assertions)]
    let start = Some(PathBuf::from(env!("CARGO_MANIFEST_DIR")));
    #[cfg(not(debug_assertions))]
    let start = std::env::current_exe().ok();
    start
        .iter()
        .flat_map(|path| path.ancestors())
        .find(|dir| dir.join("api/gtts-manifest.json").is_file())
        .unwrap_or(Path::new("."))
        .to_path_buf()
}

pub fn api_manifest_path() -> PathBuf {
    repo_root().join("api").join("gtts-manifest.json")
}

pub fn compiler_script() -> PathBuf {
    repo_root().join("tools").join("gtts").join("gtts.mjs")
}

pub fn load_api_manifest() -> Result<ApiManifest, Diagnostic> {
    let path = api_manifest_path();
    let text = fs::read_to_string(&path).map_err(|e| {
        Diagnostic::simple(E_API_MANIFEST, format!("cannot read api manifest {}: {e}", path.display()))
    })?;
    serde_json::from_str(&text).map_err(|e| {
        Diagnostic::simple(E_API_MANIFEST, format!("cannot parse api manifest {}: {e}", path.display()))
    })
}

pub fn node_binary() -> String {
    std::env::var("GT_NODE").unwrap_or_else(|_| "node".to_string())
}

#[derive(Debug, Deserialize)]
struct CompilerResult {
    ok: bool,
    #[serde(default)]
    diagnostics: Vec<CompilerDiag>,
    #[serde(default)]
    warnings: Vec<CompilerDiag>,
    /// The files of the mod that the script imports, joined into it.
    #[serde(default)]
    parts: Vec<String>,
}

#[derive(Debug, Deserialize)]
struct CompilerDiag {
    #[serde(default)]
    file: Option<String>,
    #[serde(default)]
    line: Option<u32>,
    #[serde(default)]
    col: Option<u32>,
    #[serde(default)]
    code: String,
    #[serde(default)]
    message: String,
}

fn map_compiler_code(code: &str) -> &'static str {
    match code {
        "MISSING_PERMISSION" => E_MISSING_PERMISSION,
        "UNKNOWN_GTTS_MODULE" => E_UNKNOWN_MODULE,
        "UNKNOWN_GTTS_EXPORT" => E_UNKNOWN_EXPORT,
        _ => E_COMPILE,
    }
}

fn display_rel(file: &str, mod_root: &Path) -> String {
    let path = Path::new(file);
    if let Ok(rel) = path.strip_prefix(mod_root) {
        return rel.to_string_lossy().replace('\\', "/");
    }
    let abs_str = file.replace('\\', "/");
    let root_str = mod_root.to_string_lossy().replace('\\', "/");
    if let Some(rel) = abs_str.strip_prefix(&(root_str + "/")) {
        return rel.to_string();
    }
    if let Some(idx) = abs_str.rfind("/scripts/") {
        return abs_str[idx + 1..].to_string();
    }
    file.to_string()
}

/// Heap and data limits of the compiler when it reads a stranger's script.
const CONFINED_HEAP_MIB: u64 = 512;
const CONFINED_DATA_BYTES: u64 = 1024 * 1024 * 1024;

/// The node binary itself, so that the child needs neither `PATH` nor whatever a launcher script
/// reads: `GT_NODE` as given, else where `node` says it lives (asked with no stranger's input).
fn node_path() -> PathBuf {
    if let Ok(node) = std::env::var("GT_NODE") {
        return node.into();
    }
    Command::new("node")
        .args(["-p", "process.execPath"])
        .output()
        .ok()
        .filter(|out| out.status.success())
        .and_then(|out| String::from_utf8(out.stdout).ok())
        .map_or_else(|| "node".into(), |path| path.trim_end().into())
}

/// Node with an empty environment (the caller's holds the reviewer token and the model key) and
/// bounded memory. `NODE_PATH` alone passes, being where a checkout may keep its TypeScript.
fn confined_node() -> Command {
    let mut cmd = Command::new(node_path());
    cmd.env_clear();
    if let Some(path) = std::env::var_os("NODE_PATH") {
        cmd.env("NODE_PATH", path);
    }
    cmd.arg(format!("--max-old-space-size={CONFINED_HEAP_MIB}"));
    #[cfg(unix)]
    {
        use std::os::unix::process::CommandExt;
        let limit = libc::rlimit { rlim_cur: CONFINED_DATA_BYTES as _, rlim_max: CONFINED_DATA_BYTES as _ };
        // SAFETY: setrlimit is async-signal-safe and touches only the child about to exec.
        unsafe {
            cmd.pre_exec(move || match libc::setrlimit(libc::RLIMIT_DATA, &limit) {
                0 => Ok(()),
                _ => Err(std::io::Error::last_os_error()),
            });
        }
    }
    cmd
}

/// `cmd.output()`, but the child is killed when it takes longer than `limit`.
fn output_within(cmd: &mut Command, limit: std::time::Duration) -> std::io::Result<std::process::Output> {
    use std::io::Read;
    fn drain(pipe: Option<impl Read + Send + 'static>) -> std::thread::JoinHandle<Vec<u8>> {
        std::thread::spawn(move || {
            let mut bytes = Vec::new();
            if let Some(pipe) = pipe {
                let _ = pipe.take(1024 * 1024).read_to_end(&mut bytes);
            }
            bytes
        })
    }
    let mut child = cmd.stdin(Stdio::null()).stdout(Stdio::piped()).stderr(Stdio::piped()).spawn()?;
    let stdout = drain(child.stdout.take());
    let stderr = drain(child.stderr.take());
    let deadline = std::time::Instant::now() + limit;
    let status = loop {
        if let Some(status) = child.try_wait()? {
            break status;
        }
        if std::time::Instant::now() >= deadline {
            child.kill()?;
            child.wait()?;
            return Err(std::io::Error::new(std::io::ErrorKind::TimedOut, "the compiler took too long"));
        }
        std::thread::sleep(std::time::Duration::from_millis(20));
    };
    Ok(std::process::Output { status, stdout: stdout.join().unwrap_or_default(), stderr: stderr.join().unwrap_or_default() })
}

/// Compile one TypeScript script with `gtts build` (`--mode mod`). On success returns the
/// emitted .adc bytes and writes `output`.
#[allow(clippy::too_many_arguments)]
pub fn compile_script(
    mod_root: &Path,
    mod_id: &str,
    script_rel: &str,
    output: &Path,
    permissions: &[String],
    unsafe_mod: bool,
    api: Option<&ApiManifest>,
    confine: Option<std::time::Duration>,
) -> Result<Vec<u8>, Vec<Diagnostic>> {
    compile_with_parts(mod_root, mod_id, script_rel, output, permissions, unsafe_mod, api, confine).map(|(bytes, _)| bytes)
}

/// As compile_script, with the other files of the mod that are in the script.
#[allow(clippy::too_many_arguments)]
pub fn compile_with_parts(
    mod_root: &Path,
    mod_id: &str,
    script_rel: &str,
    output: &Path,
    permissions: &[String],
    unsafe_mod: bool,
    api: Option<&ApiManifest>,
    confine: Option<std::time::Duration>,
) -> Result<(Vec<u8>, Vec<String>), Vec<Diagnostic>> {
    let script = mod_root.join(script_rel);
    if !script.is_file() {
        return Err(vec![
            Diagnostic::simple(
                crate::json::E_COMPILE,
                format!("script not found: {script_rel}"),
            )
            .with_mod(mod_id)
            .with_file(script_rel, None, None),
        ]);
    }
    if let Some(parent) = output.parent() {
        if let Err(e) = fs::create_dir_all(parent) {
            return Err(vec![Diagnostic::simple(
                E_COMPILER,
                format!("cannot create output directory {}: {e}", parent.display()),
            )
            .with_mod(mod_id)]);
        }
    }
    let mut cmd = match confine {
        Some(_) => confined_node(),
        None => Command::new(node_binary()),
    };
    cmd.arg(compiler_script())
        .arg("build")
        .arg(&script)
        .arg("-o")
        .arg(output)
        .arg("--mode")
        .arg("mod")
        .arg("--root")
        .arg(mod_root.join("scripts"))
        .arg("--json");
    if !permissions.is_empty() {
        cmd.arg("--permissions").arg(permissions.join(","));
    }
    // An unsafe mod the player allows is not held to the loader's member rule.
    if unsafe_mod {
        cmd.arg("--unsafe");
    }
    let run = match confine {
        Some(limit) => output_within(&mut cmd, limit),
        None => cmd.output(),
    };
    let out = match run {
        Ok(o) => o,
        Err(e) => {
            return Err(vec![Diagnostic::simple(
                E_COMPILER,
                format!("failed to run GTTS compiler with {:?}: {e}", node_binary()),
            )
            .with_mod(mod_id)])
        }
    };
    let stdout = String::from_utf8_lossy(&out.stdout);
    let parsed: Result<CompilerResult, _> = serde_json::from_str(stdout.trim());
    let result = match parsed {
        Ok(r) => r,
        Err(e) => {
            let stderr = String::from_utf8_lossy(&out.stderr);
            return Err(vec![Diagnostic::simple(
                E_COMPILER,
                format!(
                    "GTTS compiler produced unreadable JSON (exit {}): {e}; stdout={} stderr={}",
                    out.status.code().unwrap_or(-1),
                    stdout.trim(),
                    stderr.trim()
                ),
            )
            .with_mod(mod_id)]);
        }
    };
    // On stderr: stdout is the command's answer.
    for w in &result.warnings {
        let at = match (&w.file, w.line, w.col) {
            (Some(file), Some(line), Some(col)) => format!("{}:{line}:{col}: ", display_rel(file, mod_root)),
            _ => String::new(),
        };
        eprintln!("{at}warning: {}", w.message);
    }
    if !result.ok || out.status.code() != Some(0) {
        let mut diags: Vec<Diagnostic> = result
            .diagnostics
            .iter()
            .map(|d| {
                let mut diag = Diagnostic::simple(map_compiler_code(&d.code), d.message.clone())
                    .with_mod(mod_id);
                if let Some(file) = &d.file {
                    diag = diag.with_file(display_rel(file, mod_root), d.line, d.col);
                }
                diag
            })
            .collect();
        if diags.is_empty() {
            let msg = result
                .diagnostics
                .iter()
                .map(|d| d.message.clone())
                .collect::<Vec<_>>()
                .join("; ");
            diags.push(
                Diagnostic::simple(
                    E_COMPILE,
                    if msg.is_empty() { "GTTS compilation failed".to_string() } else { msg },
                )
                .with_mod(mod_id),
            );
        }
        return Err(diags);
    }
    // Validate that the emitted bytecode decodes and only imports known API modules.
    let bytes = fs::read(output).map_err(|e| {
        vec![Diagnostic::simple(
            E_COMPILER,
            format!("compiler reported success but output is missing: {e}"),
        )
        .with_mod(mod_id)]
    })?;
    if let Some(api) = api {
        let mut diags = Vec::new();
        match module_imports(&bytes) {
            Ok(imports) => {
                for (module, name) in imports {
                    if module.is_empty() || module == "nil" {
                        continue;
                    }
                    match api.module(&module) {
                        None => diags.push(
                            Diagnostic::simple(
                                E_UNKNOWN_MODULE,
                                format!("unknown GTTS module '{module}'"),
                            )
                            .with_mod(mod_id)
                            .with_file(script_rel, None, None),
                        ),
                        Some(m) => {
                            if name != "nil" && !api.is_export(m, &name) {
                                diags.push(
                                    Diagnostic::simple(
                                        E_UNKNOWN_EXPORT,
                                        format!("'{name}' is not exported by {module}"),
                                    )
                                    .with_mod(mod_id)
                                    .with_file(script_rel, None, None),
                                );
                            }
                        }
                    }
                }
            }
            Err(e) => diags.push(
                Diagnostic::simple(E_COMPILE, format!("emitted bytecode does not decode: {e}"))
                    .with_mod(mod_id)
                    .with_file(script_rel, None, None),
            ),
        }
        if !diags.is_empty() {
            return Err(diags);
        }
    }
    Ok((bytes, result.parts.iter().map(|p| display_rel(p, mod_root)).collect()))
}

/// Used `(module, export)` pairs in a compiled module, including nested frames.
pub fn module_imports(bytes: &[u8]) -> Result<Vec<(String, String)>, String> {
    let module = gtts_vm::decode_module(bytes).map_err(|e| format!("{}: {}", e.code(), e.message()))?;
    let mut out = Vec::new();
    walk_frame(&module.root, &mut out);
    Ok(out)
}

fn walk_frame(frame: &gtts_vm::FrameDef, out: &mut Vec<(String, String)>) {
    for ins in &frame.instructions {
        if ins.op == gtts_vm::Opcode::Import {
            if let gtts_vm::Operands::Import { mods, name, .. } = &ins.operands {
                let module = mods.last().cloned().unwrap_or_default();
                out.push((module, name.clone()));
            }
        }
        // Mod-mode gtts:* imports are not IMPORT opcodes: the compiler binds them to the
        // runtime native table and references them as VARIABLE_EVAL ["gtts:mod", "export", ...].
        // Static sandbox/permission checks and the budget model need those references too.
        if ins.op == gtts_vm::Opcode::VariableEval {
            if let gtts_vm::Operands::SymsIdx { syms, .. } = &ins.operands {
                // gtts:std is the compiler's own, for TypeScript's lists, texts and maps: no mod imports it.
                if syms.len() >= 2 && syms[0].starts_with("gtts:") && syms[0] != "gtts:std" {
                    out.push((syms[0].clone(), syms[1].clone()));
                }
            }
        }
        if let Some(child) = &ins.child {
            walk_frame(child, out);
        }
    }
}

/// The functions the game provides to mods.
const PROVIDED: &str = include_str!("../../../api/gtts-provided.inc");
/// Members through which a script gets at the game's own: `kReserved` of `runtime/mod/script_mods.cpp`.
const RESERVED: [&str; 11] = [
    "load", "loadProject", "require", "eval", "clearStatic", "open", "getClass", "getParent", "getModule", "findMember",
    "getAttribute",
];

/// Everything a compiled module names that is neither its own nor in the library, sorted: the game's modules, classes
/// and globals. The loader refuses each of them unless the mod is unsafe.
pub fn game_names(bytes: &[u8]) -> Result<Vec<String>, String> {
    use gtts_vm::{Opcode, Operands};
    fn each<'a>(frame: &'a gtts_vm::FrameDef, see: &mut impl FnMut(Opcode, &'a Operands)) {
        for ins in &frame.instructions {
            see(ins.op, &ins.operands);
            if let Some(child) = &ins.child {
                each(child, see);
            }
        }
    }
    let module = gtts_vm::decode_module(bytes).map_err(|e| format!("{}: {}", e.code(), e.message()))?;
    let mut own = std::collections::BTreeSet::new();
    each(&module.root, &mut |op, operands| match (op, operands) {
        (Opcode::FunctionDefine | Opcode::StaticDefine, Operands::Named(name) | Operands::Symbol(name)) => {
            own.insert(name.as_str());
        }
        (Opcode::ClassDefine | Opcode::ModuleDefine, Operands::NameBases { name, .. }) => {
            own.insert(name.as_str());
        }
        _ => {}
    });
    let mut found = std::collections::BTreeSet::new();
    each(&module.root, &mut |op, operands| {
        let path: Vec<&str> = match operands {
            Operands::SymsIdx { syms, .. } | Operands::SymList(syms) => syms.iter().map(String::as_str).collect(),
            Operands::Symbol(name) => vec![name],
            Operands::Import { mods, name, .. } => mods.iter().chain([name]).map(String::as_str).collect(),
            _ => Vec::new(),
        };
        let theirs = match (op, &path[..]) {
            (Opcode::Import | Opcode::Require, _) => true,
            (Opcode::AttributePush | Opcode::AttributeEval, [.., name]) => path.len() > 1 || RESERVED.contains(name),
            (Opcode::VariablePush | Opcode::VariableEval, [_, .., full]) => {
                if full.starts_with("gtts:") {
                    !full.starts_with("gtts:std::") && !full.starts_with("gtts:data::") && !PROVIDED.contains(&format!("\"{full}\""))
                } else if path.len() == 3 && matches!(path[0], "__super__" | "Math") {
                    RESERVED.contains(&path[1])
                } else {
                    path.len() != 2 || path[0] != path[1] || !own.contains(full)
                }
            }
            _ => false,
        };
        if theirs {
            let name = match operands {
                Operands::SymsIdx { .. } => path.last().map(|full| full.to_string()),
                _ => Some(path.join("::")),
            };
            found.extend(name);
        }
    });
    Ok(found.into_iter().collect())
}

pub fn normalize_rel(path: &Path) -> String {
    path.to_string_lossy().replace('\\', "/")
}
