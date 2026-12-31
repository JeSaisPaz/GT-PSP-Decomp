//! Recipe lines: `<key>\t<kind>\t<times>\t<source>\t<options>`.

use std::collections::BTreeMap;

use gtcore::{CoreError, Result};

pub const E_RECIPE: &str = "E_RECIPE";

fn bad(message: impl Into<String>) -> CoreError {
    CoreError::new(E_RECIPE, message)
}

#[derive(Debug, Clone, PartialEq)]
pub struct Recipe {
    pub key: String,
    pub kind: String,
    pub times: u32,
    pub source: String,
    pub options: BTreeMap<String, String>,
    /// The line as it was read, newline removed (hashed into the store's file name).
    pub line: String,
}

impl Recipe {
    pub fn parse(line: &str) -> Result<Self> {
        let line = line.trim_end_matches(['\r', '\n']);
        let fields: Vec<&str> = line.split('\t').collect();
        if fields.len() < 3 {
            return Err(bad(format!("a recipe needs at least key, kind and times: {line:?}")));
        }
        let key = fields[0].trim();
        if key.is_empty() {
            return Err(bad("a recipe has no key"));
        }
        let kind = fields[1].trim().to_string();
        if !matches!(kind.as_str(), "draw" | "surface" | "cutout" | "smooth" | "model" | "keep") {
            return Err(bad(format!("{key}: no kind {kind:?}")));
        }
        let times: u32 = fields[2].trim().parse().map_err(|_| bad(format!("{key}: bad times {:?}", fields[2])))?;
        if times == 0 {
            return Err(bad(format!("{key}: times must be at least 1")));
        }
        let source = fields.get(3).map_or("-", |s| s.trim()).to_string();
        let options = fields
            .get(4)
            .copied()
            .unwrap_or("")
            .split(',')
            .filter(|s| !s.is_empty())
            .map(|o| {
                let (k, v) = o.split_once('=').ok_or_else(|| bad(format!("{key}: option {o:?} is not name=value")))?;
                Ok((k.trim().to_string(), v.trim().to_string()))
            })
            .collect::<Result<BTreeMap<_, _>>>()?;
        Ok(Self { key: key.to_string(), kind, times, source, options, line: line.to_string() })
    }

    pub fn read(text: &str) -> Result<Vec<Self>> {
        text.lines()
            .filter(|l| !l.trim().is_empty() && !l.starts_with('#'))
            .map(Self::parse)
            .collect()
    }

    pub fn option(&self, name: &str) -> Option<&str> {
        self.options.get(name).map(String::as_str)
    }

    pub fn number(&self, name: &str, default: f32) -> f32 {
        self.options.get(name).and_then(|v| v.parse().ok()).unwrap_or(default)
    }

    /// Material names a recipe uses, in source order (surface bands included).
    pub fn materials(&self) -> Vec<String> {
        let mut out = Vec::new();
        match self.kind.as_str() {
            "surface" => {
                for part in self.source.split('+') {
                    let name = part.split(':').next().unwrap_or(part);
                    if name != "-" && !name.is_empty() {
                        out.push(name.to_string());
                    }
                }
            }
            "cutout" | "model" => {
                if self.source != "-" {
                    out.push(self.source.clone());
                }
            }
            "draw" => {
                if let Some(over) = self.option("over") {
                    if over != "-" {
                        out.push(over.to_string());
                    }
                }
            }
            _ => {}
        }
        out
    }

    pub fn drawing(&self) -> Option<&str> {
        (self.kind == "draw" && self.source != "-").then_some(self.source.as_str())
    }
}
