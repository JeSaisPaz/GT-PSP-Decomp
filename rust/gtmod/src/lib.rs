//! `gtmod` — GT Beyond mod CLI (B8, parts that do not need the running game).

pub mod admin;
pub mod budget;
pub mod build;
pub mod check;
pub mod data;
pub mod dev;
mod disc_run;
pub mod json;
mod liveries;
pub mod new;
pub mod pack;
pub mod paths;
pub mod pictures;
pub mod texts;
pub mod sounds;

/// Execute a CLI invocation. Returns `(stdout_json_with_trailing_newline, exit_code)`.
/// Exit codes: 0 ok, 1 check/build failure, 2 usage/internal.
pub fn execute(argv: &[String]) -> (String, i32) {
    if argv.is_empty() {
        let response = json::NewResponse {
            ok: false,
            command: "gtmod".to_string(),
            mod_info: None,
            files: Vec::new(),
            diagnostics: vec![json::Diagnostic::simple(
                json::E_USAGE,
                "usage: gtmod <new|build|check|pack|unpack|dev|pictures|disc-run|admin> ... --json",
            )],
        };
        return (json::to_json(&response), 2);
    }
    let command = argv[0].as_str();
    let rest = &argv[1..];
    match command {
        "new" => new::run_new(rest),
        "build" => build::run_build(rest),
        "check" => check::run_check(rest),
        "pack" => pack::run_pack(rest),
        "unpack" => pack::run_unpack(rest),
        "dev" => dev::run_dev(rest),
        "admin" => admin::run_admin(rest),
        "pictures" => pictures::run(rest),
        "disc-run" => disc_run::run(rest),
        // Not for people: the locked-in helper `disc-run` runs a converter in.
        discbox::HELPER_MODE => (String::new(), discbox::helper_main(rest)),
        "-h" | "--help" | "help" => {
            let help = "usage: gtmod <new|build|check|pack|unpack|dev|pictures|disc-run|admin> [args] [--json]\n";
            (help.to_string(), 0)
        }
        other => {
            let response = json::NewResponse {
                ok: false,
                command: other.to_string(),
                mod_info: None,
                files: Vec::new(),
                diagnostics: vec![json::Diagnostic::simple(
                    json::E_USAGE,
                    format!("unknown command: {other}"),
                )],
            };
            (json::to_json(&response), 2)
        }
    }
}
