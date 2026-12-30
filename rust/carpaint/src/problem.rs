//! What can be wrong with a car, its file or its paint.

use serde::{Deserialize, Serialize};

pub const E_IO: &str = "E_IO";
pub const E_TOML: &str = "E_TOML";
pub const E_VALUE: &str = "E_VALUE";

pub type Result<T> = std::result::Result<T, Problem>;

/// Something wrong, in one sentence for people, and where. The Studio's other crates have structs of the same shape.
#[derive(Debug, Clone, Default, PartialEq, Eq, Serialize, Deserialize)]
pub struct Problem {
    /// Stable; the window looks for a text `problem.<code>` in the user's language.
    pub code: String,
    pub message: String,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub file: Option<String>,
    /// From 1, as `column`.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub line: Option<u32>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub column: Option<u32>,
    /// The value it is about, dotted: `wheels.fl.radius`.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub key: Option<String>,
    /// `error` or `warning`; absent = error.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub severity: Option<String>,
}

impl Problem {
    pub fn new(code: &str, message: impl Into<String>) -> Self {
        Problem { code: code.into(), message: message.into(), ..Default::default() }
    }

    pub fn io(what: impl std::fmt::Display, error: impl std::fmt::Display) -> Self {
        Self::new(E_IO, format!("{what}: {error}"))
    }

    pub fn at(mut self, file: impl Into<String>) -> Self {
        self.file = Some(file.into());
        self
    }

    pub fn key(mut self, key: impl Into<String>) -> Self {
        self.key = Some(key.into());
        self
    }

    pub fn warning(mut self) -> Self {
        self.severity = Some("warning".into());
        self
    }

    pub fn is_warning(&self) -> bool {
        self.severity.as_deref() == Some("warning")
    }

    /// What makes a mod wrong; warnings and notes (`good`) do not.
    pub fn is_error(&self) -> bool {
        matches!(self.severity.as_deref(), None | Some("error"))
    }
}

impl std::fmt::Display for Problem {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(&self.message)
    }
}

impl std::error::Error for Problem {}

/// `?` in a function that may find several.
impl From<Problem> for Vec<Problem> {
    fn from(one: Problem) -> Self {
        vec![one]
    }
}

impl From<gtcore::CoreError> for Problem {
    fn from(e: gtcore::CoreError) -> Self {
        Problem::new(&e.code, e.message)
    }
}

/// A problem with the line and column of `span`.
pub fn toml_problem(file: &str, text: &str, message: &str, span: Option<std::ops::Range<usize>>) -> Problem {
    let mut problem = Problem::new(E_TOML, message.trim().replace('\n', " ")).at(file);
    if let Some(before) = span.and_then(|s| text.get(..s.start)) {
        problem.line = Some(before.matches('\n').count() as u32 + 1);
        problem.column = Some(before.rsplit('\n').next().unwrap_or("").chars().count() as u32 + 1);
    }
    problem
}
