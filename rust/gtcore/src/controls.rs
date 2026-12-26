//! `controls.ini`: which keys and pad buttons press each PSP button. The format and the
//! accepted names are those of the game's reader (`runtime/platform/input.cpp`): one name it
//! does not know and it ignores the whole file, so nothing else is read or written here.
//!
//! The right trigger accelerates and the left one brakes unless a button here has it.
//!
//! The keys that drive the menus are always on their buttons, whatever the file says, so no
//! binding can lock a player out.

use std::fs;
use std::path::Path;

use crate::settings::write_atomic;
use crate::{CoreError, Result};

pub const E_CONTROLS_IO: &str = "E_CONTROLS_IO";
pub const E_CONTROLS_PARSE: &str = "E_CONTROLS_PARSE";
pub const E_CONTROLS_FIELD: &str = "E_CONTROLS_FIELD";

/// The PSP buttons, in the order the file lists them.
pub const BUTTONS: [&str; 15] = [
    "cross", "circle", "square", "triangle", "up", "down", "left", "right", "l", "r", "start", "select", "home",
    "note", "hold",
];

/// What a button has when there is no file; the order of `BUTTONS`.
const DEFAULTS: [&[&str]; 15] = [
    &["Return", "Z", "PadA"],
    &["Escape", "X", "PadB"],
    &["A", "PadX"],
    &["S", "PadY"],
    &["Up", "PadDpadUp"],
    &["Down", "PadDpadDown"],
    &["Left", "PadDpadLeft"],
    &["Right", "PadDpadRight"],
    &["Q", "PadLeftShoulder"],
    &["E", "PadRightShoulder"],
    &["P", "PadStart"],
    &["Backspace", "PadBack"],
    &["Home", "PadGuide"],
    &["N", "PadRightStick"],
    &[],
];

/// `l` and `r` in the files of the first release: both untouched, their triggers are pedals now.
const OLD_TRIGGERS: [(&str, [&str; 3]); 2] =
    [("l", ["Q", "PadLeftShoulder", "PadLeftTrigger"]), ("r", ["E", "PadRightShoulder", "PadRightTrigger"])];

/// The menu keys: (button, sources it always has).
const FIXED: [(&str, [&str; 2]); 6] = [
    ("cross", ["Return", "PadA"]),
    ("circle", ["Escape", "PadB"]),
    ("up", ["Up", "PadDpadUp"]),
    ("down", ["Down", "PadDpadDown"]),
    ("left", ["Left", "PadDpadLeft"]),
    ("right", ["Right", "PadDpadRight"]),
];

const PAD_NAMES: [&str; 17] = [
    "PadA", "PadB", "PadX", "PadY", "PadBack", "PadGuide", "PadStart", "PadLeftStick", "PadRightStick",
    "PadLeftShoulder", "PadRightShoulder", "PadDpadUp", "PadDpadDown", "PadDpadLeft", "PadDpadRight",
    "PadLeftTrigger", "PadRightTrigger",
];

/// SDL 3.4.22's key names that the file format can carry, `;` between them.
const KEY_NAMES: &str = "\
    A;B;C;D;E;F;G;H;I;J;K;L;M;N;O;P;Q;R;S;T;U;V;W;X;Y;Z;1;2;3;4;5;6;7;8;9;0;Return;Escape;Backspace;Tab;\
    Space;=;[;];\\;';`;.;/;CapsLock;F1;F2;F3;F4;F5;F6;F7;F8;F9;F10;F11;F12;PrintScreen;ScrollLock;Pause;\
    Insert;Home;PageUp;Delete;End;PageDown;Right;Left;Down;Up;Numlock;Keypad /;Keypad *;Keypad -;\
    Keypad +;Keypad Enter;Keypad 1;Keypad 2;Keypad 3;Keypad 4;Keypad 5;Keypad 6;Keypad 7;Keypad 8;\
    Keypad 9;Keypad 0;Keypad .;NonUSBackslash;Power;Keypad =;F13;F14;F15;F16;F17;F18;F19;F20;F21;F22;\
    F23;F24;Execute;Help;Menu;Select;Stop;Again;Undo;Cut;Copy;Paste;Find;Mute;VolumeUp;VolumeDown;\
    Keypad = (AS400);International 1;International 2;International 3;International 4;International 5;\
    International 6;International 7;International 8;International 9;Language 1;Language 2;Language 3;\
    Language 4;Language 5;Language 6;Language 7;Language 8;Language 9;AltErase;SysReq;Cancel;Clear;\
    Prior;Separator;Out;Oper;Clear / Again;CrSel;ExSel;Front;Keypad 00;Keypad 000;ThousandsSeparator;\
    DecimalSeparator;CurrencyUnit;CurrencySubUnit;Keypad (;Keypad );Keypad {;Keypad };Keypad Tab;\
    Keypad Backspace;Keypad A;Keypad B;Keypad C;Keypad D;Keypad E;Keypad F;Keypad XOR;Keypad ^;Keypad %;\
    Keypad <;Keypad >;Keypad &;Keypad &&;Keypad |;Keypad ||;Keypad :;Keypad Space;Keypad @;Keypad !;\
    Keypad MemStore;Keypad MemRecall;Keypad MemClear;Keypad MemAdd;Keypad MemSubtract;\
    Keypad MemMultiply;Keypad MemDivide;Keypad +/-;Keypad Clear;Keypad ClearEntry;Keypad Binary;\
    Keypad Octal;Keypad Decimal;Keypad Hexadecimal;Left Ctrl;Left Shift;Left Alt;Right Ctrl;Right Shift;\
    Right Alt;ModeSwitch;Sleep;Wake;ChannelUp;ChannelDown;MediaPlay;MediaPause;MediaRecord;\
    MediaFastForward;MediaRewind;MediaTrackNext;MediaTrackPrevious;MediaStop;Eject;MediaPlayPause;\
    MediaSelect;AC New;AC Open;AC Close;AC Exit;AC Save;AC Print;AC Properties;AC Search;AC Home;\
    AC Back;AC Forward;AC Stop;AC Refresh;AC Bookmarks;SoftLeft;SoftRight;Call;EndCall";

/// The two keys SDL names differently on each system.
const SYSTEM_KEYS: [&str; 2] =
    if cfg!(windows) { ["Left Windows", "Right Windows"] } else { ["Left GUI", "Right GUI"] };

/// Other spellings the game reads, as (normalised spelling, name).
const ALIASES: [(&str, &str); 20] = [
    ("enter", "Return"),
    ("esc", "Escape"),
    ("arrowup", "Up"),
    ("arrowdown", "Down"),
    ("arrowleft", "Left"),
    ("arrowright", "Right"),
    ("lshift", "Left Shift"),
    ("rshift", "Right Shift"),
    ("lctrl", "Left Ctrl"),
    ("rctrl", "Right Ctrl"),
    ("lalt", "Left Alt"),
    ("ralt", "Right Alt"),
    ("padsouth", "PadA"),
    ("padeast", "PadB"),
    ("padwest", "PadX"),
    ("padnorth", "PadY"),
    ("padl1", "PadLeftShoulder"),
    ("padr1", "PadRightShoulder"),
    ("padl2", "PadLeftTrigger"),
    ("padr2", "PadRightTrigger"),
];

const BUTTON_ALIASES: [(&str, &str); 4] = [("l1", "l"), ("r1", "r"), ("ltrigger", "l"), ("rtrigger", "r")];

/// How the game compares names: without case, spaces, `_` or `-`.
fn normalise(name: &str) -> String {
    name.chars().filter(|c| !matches!(c, ' ' | '_' | '-' | '\t')).map(|c| c.to_ascii_lowercase()).collect()
}

/// The name of the key or pad button `source`, if the game knows it.
fn source_name(source: &str) -> Option<&'static str> {
    let wanted = normalise(source);
    if wanted.is_empty() {
        return None;
    }
    let found = if wanted.starts_with("pad") {
        PAD_NAMES.into_iter().find(|name| normalise(name) == wanted)
    } else {
        KEY_NAMES.split(';').chain(SYSTEM_KEYS).find(|name| normalise(name) == wanted)
    };
    found.or_else(|| ALIASES.iter().find(|(alias, _)| *alias == wanted).map(|(_, name)| *name))
}

/// Whether `source` is one of the menu keys, which stay on their buttons.
pub fn is_fixed(source: &str) -> bool {
    source_name(source).is_some_and(|name| FIXED.iter().any(|(_, sources)| sources.contains(&name)))
}

fn button_index(button: &str) -> Option<usize> {
    let wanted = normalise(button);
    let wanted = BUTTON_ALIASES.iter().find(|(alias, _)| *alias == wanted).map_or(&*wanted, |(_, name)| name);
    BUTTONS.iter().position(|name| *name == wanted)
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Bindings {
    /// The sources of each of `BUTTONS`, spelled as the game prints them.
    sources: [Vec<String>; 15],
}

impl Default for Bindings {
    fn default() -> Self {
        Self { sources: DEFAULTS.map(|names| names.iter().map(|name| name.to_string()).collect()) }
    }
}

impl Bindings {
    pub fn get(&self, button: &str) -> &[String] {
        button_index(button).map_or(&[], |index| &self.sources[index])
    }

    /// Set `source` on `button`: it replaces the button's other key, or its other pad button,
    /// and whoever else had it loses it. Returns the buttons that did. Menu keys stay put.
    pub fn bind(&mut self, button: &str, source: &str) -> Result<Vec<&'static str>> {
        let refuse = |what: String| Err(CoreError::new(E_CONTROLS_FIELD, what));
        let Some(index) = button_index(button) else { return refuse(format!("unknown button '{button}'")) };
        let Some(source) = source_name(source) else { return refuse(format!("unknown source '{source}'")) };
        let fixed = |name: &str| FIXED.iter().any(|(_, sources)| sources.contains(&name));
        if fixed(source) {
            return refuse(format!("'{source}' drives the menus"));
        }
        let pad = |name: &str| name.starts_with("Pad");
        self.sources[index].retain(|held| fixed(held) || pad(held) != pad(source));
        let mut lost = Vec::new();
        for (other, sources) in self.sources.iter_mut().enumerate() {
            let before = sources.len();
            sources.retain(|held| held != source);
            if sources.len() != before {
                lost.push(BUTTONS[other]);
            }
        }
        self.sources[index].push(source.to_string());
        Ok(lost)
    }

    /// Put the menu keys back where they belong.
    fn fix_menu_keys(&mut self) {
        for (button, fixed) in FIXED {
            for (index, sources) in self.sources.iter_mut().enumerate() {
                if BUTTONS[index] != button {
                    sources.retain(|held| !fixed.contains(&held.as_str()));
                    continue;
                }
                for (at, name) in fixed.iter().enumerate() {
                    if !sources.iter().any(|held| held == name) {
                        sources.insert(at.min(sources.len()), name.to_string());
                    }
                }
            }
        }
    }
}

/// The bindings of the file at `path`; the defaults when there is none. A button the file does
/// not list has no source, as in the game.
pub fn read_controls(path: &Path) -> Result<Bindings> {
    let text = match fs::read_to_string(path) {
        Ok(text) => text,
        Err(error) if error.kind() == std::io::ErrorKind::NotFound => return Ok(Bindings::default()),
        Err(error) => return Err(CoreError::new(E_CONTROLS_IO, format!("{}: {error}", path.display()))),
    };
    let mut bindings = Bindings { sources: Default::default() };
    for (number, line) in text.lines().enumerate() {
        let line = line.split(['#', ';']).next().unwrap_or_default().trim();
        if line.is_empty() || line.starts_with('[') {
            continue;
        }
        let bad = |what: String| CoreError::new(E_CONTROLS_PARSE, format!("line {}: {what}", number + 1));
        let (button, value) = line.split_once('=').ok_or_else(|| bad("expected button = sources".into()))?;
        let index = button_index(button).ok_or_else(|| bad(format!("unknown button '{}'", button.trim())))?;
        let sources = &mut bindings.sources[index];
        sources.clear();
        if normalise(value.trim()) == "none" {
            continue;
        }
        for source in value.split(',').map(str::trim).filter(|source| !source.is_empty()) {
            let name = source_name(source).ok_or_else(|| bad(format!("unknown source '{source}'")))?;
            sources.push(name.to_string());
        }
    }
    bindings.fix_menu_keys();
    if OLD_TRIGGERS.iter().all(|(button, sources)| bindings.get(button) == sources) {
        for (button, sources) in OLD_TRIGGERS {
            bindings.sources[button_index(button).unwrap()].truncate(sources.len() - 1);
        }
    }
    Ok(bindings)
}

/// Write `bindings` to `path`, atomically.
pub fn write_controls(path: &Path, bindings: &Bindings) -> Result<()> {
    let mut text = "# Written by GT Beyond. PSP button = keys and pad buttons; 'None' clears a button.\n[controls]\n".to_string();
    for (button, sources) in BUTTONS.iter().zip(&bindings.sources) {
        let sources = if sources.is_empty() { "None".to_string() } else { sources.join(", ") };
        text.push_str(&format!("{button} = {sources}\n"));
    }
    write_atomic(path, text.as_bytes())
        .map_err(|error| CoreError::new(E_CONTROLS_IO, format!("{}: {error}", path.display())))
}
