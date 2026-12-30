//! `deploy/install.sh` says that the server runs only when it answers.

#![cfg(unix)]

use std::process::Command;

/// The script's wait, run with stand-ins: the server answers at the `answers`th question, its service is `alive`.
fn waits(answers: u32, alive: bool) -> (bool, u32) {
    let script = include_str!("../deploy/install.sh");
    let from = script.find("wait_for_health() {").expect("the script waits for /health");
    let body = &script[from..from + script[from..].find("\n}\n").unwrap() + 3];
    let alive = if alive { "true" } else { "false" };
    let run = format!(
        "set -eu\n{body}\ncalls=0\ncurl() {{ for last; do :; done; [ \"$last\" = http://127.0.0.1:9/health ] || exit 2; calls=$((calls + 1)); [ $calls -ge {answers} ]; }}\n\
         systemctl() {{ {alive}; }}\nsleep() {{ :; }}\nif wait_for_health 127.0.0.1:9; then echo \"yes $calls\"; else echo \"no $calls\"; fi\n"
    );
    let out = Command::new("sh").arg("-c").arg(run).output().unwrap();
    assert!(out.status.success(), "{}", String::from_utf8_lossy(&out.stderr));
    let text = String::from_utf8(out.stdout).unwrap();
    let (said, asked) = text.trim().split_once(' ').unwrap();
    (said == "yes", asked.parse().unwrap())
}

#[test]
fn the_installer_waits_until_the_server_answers_but_not_for_ever() {
    // A first start reads every stored package before it answers.
    assert_eq!(waits(200, true), (true, 200));
    assert_eq!(waits(1_000_000, true), (false, 600));
    assert_eq!(waits(1_000_000, false), (false, 1));
}
