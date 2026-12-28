//! The owner's signatures on Workshop versions (`rust/repo-server/deploy/README.md`, "Signed approvals"). The private
//! key stays on the owner's computer; the public keys are built into the launcher, `gtmod` and the server from
//! `owner_keys.txt`. Each signature is over one short text that the checker puts together itself.

use std::collections::HashSet;

use ring::signature::{ED25519, Ed25519KeyPair, KeyPair, UnparsedPublicKey};
use serde::{Deserialize, Serialize};

use crate::sha256_hex;

/// The contents of one version that the owner approved (`ScanReport::needs_approval`), signed: an update that holds
/// nothing else of that kind counts as signed, although the server approved it by itself.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct Known {
    pub signature: String,
    pub files: Vec<String>,
}

/// What says that version `version` of mod `id` is the package with this SHA-256.
pub fn approval_text(id: &str, version: &str, sha256: &str, is_unsafe: bool) -> String {
    format!("gt.approval.v1 {id} {version} {sha256} {}", u8::from(is_unsafe))
}

/// What says that the owner approved these contents in mod `id`.
pub fn known_text(id: &str, files: &[String]) -> String {
    let mut sorted: Vec<&str> = files.iter().map(String::as_str).collect();
    sorted.sort_unstable();
    // No file name holds a zero byte, so no two lists read the same.
    format!("gt.known.v1 {id} {}", sha256_hex(sorted.join("\0").as_bytes()))
}

fn hex(bytes: &[u8]) -> String {
    bytes.iter().map(|b| format!("{b:02x}")).collect()
}

fn unhex<const N: usize>(text: &str) -> Option<[u8; N]> {
    if text.len() != 2 * N || !text.bytes().all(|b| b.is_ascii_hexdigit()) {
        return None;
    }
    let mut out = [0; N];
    for (at, byte) in out.iter_mut().enumerate() {
        *byte = u8::from_str_radix(&text[2 * at..2 * at + 2], 16).ok()?;
    }
    Some(out)
}

/// The public keys an approval may be signed with: the owner's key in use and a spare. None: nothing is checked.
#[derive(Debug, Clone, Default)]
pub struct Keys(Vec<[u8; 32]>);

impl Keys {
    /// One key of 64 hex digits a line; empty lines and lines that start with `#` say nothing.
    pub fn parse(text: &str) -> Result<Keys, String> {
        text.lines()
            .map(str::trim)
            .filter(|line| !line.is_empty() && !line.starts_with('#'))
            .map(|line| unhex(line).ok_or_else(|| format!("not a public key: '{line}'")))
            .collect::<Result<_, _>>()
            .map(Keys)
    }

    /// The keys of `owner_keys.txt`.
    pub fn built_in() -> Keys {
        Keys::parse(include_str!("../owner_keys.txt")).expect("owner_keys.txt holds public keys")
    }

    pub fn is_empty(&self) -> bool {
        self.0.is_empty()
    }

    pub fn holds(&self, public_key: &str) -> bool {
        unhex(public_key).is_some_and(|key| self.0.contains(&key))
    }

    /// Whether one of the keys signed `text`.
    pub fn verify(&self, text: &str, signature: &str) -> bool {
        let Some(signature) = unhex::<64>(signature) else { return false };
        self.0.iter().any(|key| UnparsedPublicKey::new(&ED25519, key).verify(text.as_bytes(), &signature).is_ok())
    }

    /// Whether every one of `files` is in a list of mod `id` that the owner signed.
    pub fn cover(&self, id: &str, files: &[String], known: &[Known]) -> bool {
        let approved: HashSet<&str> = known
            .iter()
            .filter(|list| self.verify(&known_text(id, &list.files), &list.signature))
            .flat_map(|list| list.files.iter().map(String::as_str))
            .collect();
        !approved.is_empty() && files.iter().all(|file| approved.contains(file.as_str()))
    }
}

/// The owner's private key. It is never printed.
pub struct SigningKey(Ed25519KeyPair);

impl SigningKey {
    /// From the 32 secret bytes as 64 hex digits, as the key file holds them.
    pub fn from_hex(secret: &str) -> Result<SigningKey, String> {
        let wrong = || "this is not a signing key".to_string();
        let seed = unhex::<32>(secret.trim()).ok_or_else(wrong)?;
        Ed25519KeyPair::from_seed_unchecked(&seed).map(SigningKey).map_err(|_| wrong())
    }

    pub fn public_hex(&self) -> String {
        hex(self.0.public_key().as_ref())
    }

    pub fn sign(&self, text: &str) -> String {
        hex(self.0.sign(text.as_bytes()).as_ref())
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn only_what_the_owner_signed_counts() {
        // A typo in the file would switch the check off for everybody.
        Keys::built_in();
        let owner = SigningKey::from_hex(&"07".repeat(32)).unwrap();
        let keys = Keys::parse(&format!("# in use\n{}\n", owner.public_hex())).unwrap();
        let text = approval_text("m", "1.0.0", &"a".repeat(64), false);
        let signature = owner.sign(&text);
        assert!(keys.verify(&text, &signature));
        assert!(!keys.verify(&approval_text("m", "1.0.1", &"a".repeat(64), false), &signature));
        assert!(!keys.verify(&approval_text("m", "1.0.0", &"a".repeat(64), true), &signature));
        let stranger = SigningKey::from_hex(&"08".repeat(32)).unwrap();
        assert!(!keys.verify(&text, &stranger.sign(&text)));
        assert!(!keys.verify(&text, "zz"));

        let files = |names: &[&str]| names.iter().map(|n| n.to_string()).collect::<Vec<_>>();
        let list = |key: &SigningKey, id: &str, names: &[&str]| Known {
            signature: key.sign(&known_text(id, &files(names))),
            files: files(names),
        };
        let known = [list(&owner, "m", &["1  a", "2  b"]), list(&owner, "m", &["3  c"]), list(&stranger, "m", &["4  d"])];
        assert!(keys.cover("m", &files(&["3  c", "1  a"]), &known));
        assert!(!keys.cover("m", &files(&["1  a", "4  d"]), &known));
        // Signed for another mod.
        assert!(!keys.cover("other", &files(&["1  a"]), &known));
        // A list with more in it than was signed.
        let mut more = list(&owner, "m", &["1  a"]);
        more.files.push("4  d".into());
        assert!(!keys.cover("m", &files(&["4  d"]), &[more]));
    }
}
