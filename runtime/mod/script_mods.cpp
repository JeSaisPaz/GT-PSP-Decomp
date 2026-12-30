#include "mod/script_mods.hpp"

#include "mod/menu_pages.hpp"

#include "mod/api/gtts_host.hpp"
#include "mod/mod_texts.hpp"
#include "mod/pictures.hpp"
#include "mod/tables/safe_path.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <map>
#include <set>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string_view>

namespace gt::mod {
namespace {

#include "mod/gtts/prelude_data.inc"

// What the prelude defines. Any other gtts name would be looked up, not found, and fault the VM.
constexpr std::string_view kSupported[] = {
#include "../../api/gtts-provided.inc"
};

// The members a script may use besides those its own classes declare: what gtts results and event payloads hold, and
// a list's own.
constexpr std::string_view kMembers[] = {
    "kind", "ok", "value", "code", "message", "size", "push", "pop", "toInt", "toFloat",
#include "../../api/gtts-members.inc"
};
// Members game objects have that load or run code, or reach other objects. A script must not use
// them even under a class of its own.
constexpr std::string_view kReserved[] = {"load",        "loadProject", "require",     "eval",
                                          "clearStatic", "open",        "getClass",    "getParent",
                                          "getModule",   "findMember",  "getAttribute"};
constexpr std::string_view kOperators[] = {
    "__add__", "__sub__",       "__mul__",       "__div__",      "__mod__",      "__pow__",
    "__and__", "__or__",        "__xor__",       "__lshift__",   "__rshift__",   "__eq__",
    "__ne__",  "__lt__",        "__le__",        "__gt__",       "__ge__",       "__not__",
    "__invert__", "__uminus__", "__pre_incr__",  "__pre_decr__", "__post_incr__", "__post_decr__"};

template <std::size_t N>
bool one_of(const std::string_view (&set)[N], std::string_view name) {
  return std::find(std::begin(set), std::end(set), name) != std::end(set);
}

// The game's Math functions a mod may call: what the compiler makes of TypeScript's Math.
constexpr std::string_view kMath[] = {"floor", "ceil", "sqrt", "sin", "cos", "tan", "asin", "acos", "atan", "log", "log10"};

constexpr const char* kBuildOnly = "is build-time data (gtts:data)";
// What an older compiler could write, too.
constexpr const char* kBuildAgain = "; build it again with this version (`gtmod build`)";
// The most places a function may take for its names and values: a thousand calls inside each other stay in the game's memory.
constexpr std::uint32_t kMostPlaces = 4096;

struct Bad : std::runtime_error {
  using std::runtime_error::runtime_error;
};

// The ADCH v12 layout, as tools/adhoc/lib/adc.mjs reads it.
struct Script {
  std::span<const std::uint8_t> bytes;
  std::size_t pos = 0;
  std::vector<std::string> symbols;
  std::size_t symbols_begin = 0, symbols_end = 0;  // the count and table
  std::size_t module_operand = 0, module_operand_size = 0;
  int modules = 0;
  bool has_main = false;
  bool trusted = false;  // an unsafe mod the player allowed: not held to the allow list
  // Names the script defines, and what it refers to; compared once all are known.
  std::set<std::string> names, classes, members, used_names, used_members, used_bases;
  bool in_class = false;

  // A symbol operand that names one of the script's variables, functions or classes.
  struct Use {
    std::size_t pos, size;
    std::string name;
  };
  std::vector<Use> uses;
  std::vector<Use> sources;  // where the script's source file is named

  struct Frame {
    int depth = 0;
    bool method = false;
    std::uint32_t captured = 0, locals = 0, statics = 0, size = 0, stack = 0;
    bool holds(std::uint32_t slot) const {  // captured values count down from -1; slot 0 is there without a local, too
      return slot >= 0x80000000u ? 0xffffffffu - slot < captured : slot < std::max(locals, 1u);
    }
  };
  // An instruction as flow() needs it: `n` is its count, its target or its mode.
  struct Step {
    std::uint8_t op = 0;
    std::uint32_t n = 0;
  };

  std::uint8_t u8() {
    if (pos >= bytes.size()) throw Bad("is cut short");
    return bytes[pos++];
  }
  std::uint32_t u32() {
    std::uint32_t v = 0;
    for (int shift = 0; shift < 32; shift += 8) v |= std::uint32_t{u8()} << shift;
    return v;
  }
  void skip(std::size_t n) {
    if (n > bytes.size() - pos) throw Bad("is cut short");
    pos += n;
  }
  std::uint32_t varint() {
    std::uint32_t value = u8(), mask = 0x80;
    for (int extra = 0; value & mask; mask <<= 7) {
      if (++extra > 3) throw Bad("bad number");
      value = ((value - mask) << 8) | u8();
    }
    return value;
  }
  const std::string& symbol() {
    const std::uint32_t index = varint();
    if (index >= symbols.size()) throw Bad("symbol out of range");
    return symbols[index];
  }
  void source() {
    const std::size_t start = pos;
    const std::string& name = symbol();
    sources.push_back({start, pos - start, name});
  }
  // symbol(), noting where it was read.
  std::string named() {
    const std::size_t start = pos;
    const std::string& name = symbol();
    uses.push_back({start, pos - start, name});
    return name;
  }
  std::vector<std::string> symbol_list(bool note = false) {
    std::vector<std::string> out;
    for (std::uint32_t n = u32(); n > 0; --n) out.push_back(note ? named() : symbol());
    return out;
  }

  // A variable read or written: a slot of the frame, or a path looked up by name.
  void variable(const std::vector<std::string>& path, std::uint32_t slot, const Frame& f) {
    if (path.empty()) throw Bad("has an empty name");
    if (path.size() == 1) {
      // Slot 0 is `self`, a module outside a method.
      if (!f.holds(slot) || (slot == 0 && !f.method && !trusted)) throw Bad("reads a slot that is not its own (" + path[0] + ")");
      return;
    }
    if (slot >= f.statics) throw Bad("has a name outside its frame");
    const std::string& full = path.back();
    if (full.starts_with("gtts:data::")) throw Bad(kBuildOnly);
    if (trusted) return;
    if (full.starts_with("gtts:std::")) {
      if (!one_of(kStd, full)) throw Bad("uses " + full + ", which this version of GT Beyond does not provide");
      return;
    }
    if (full.starts_with("gtts:")) {
      if (!one_of(kSupported, full)) throw Bad("uses " + full + ", which this version of GT Beyond does not provide");
      return;
    }
    // super.name(): the base class's method, which the script declares. Its name stays as written.
    if (path.size() == 3 && path[0] == "__super__" && full == "__super__::" + path[1]) {
      if (!f.method) throw Bad("calls super outside a method");
      if (one_of(kReserved, path[1])) throw Bad("uses the member " + path[1] + ", which mods may not");
      used_members.insert(path[1]);
      uses.resize(uses.size() - path.size());
      return;
    }
    // The game's Math module. Its names stay as written.
    if (path.size() == 3 && path[0] == "Math" && full == "Math::" + path[1] && one_of(kMath, path[1])) {
      uses.resize(uses.size() - path.size());
      return;
    }
    if (path.size() != 2 || path[0] != path[1] || full == "main")
      throw Bad("reaches into the game (" + full + ")");
    used_names.insert(full);
  }

  void member(const std::vector<std::string>& path) {
    if (trusted) return;
    if (path.size() != 1) throw Bad("reaches into the game through a member path");
    if (one_of(kReserved, path[0])) throw Bad("uses the member " + path[0] + ", which mods may not");
    used_members.insert(path[0]);
  }

  void operation(const std::string& name) {
    if (!trusted && !one_of(kOperators, name)) throw Bad("has an unknown operator " + name);
  }

  // Answers how many values its definition takes from the stack around it.
  std::uint32_t frame(Frame f) {
    if (f.depth > 64) throw Bad("functions nested too deeply");
    const bool debug = u8() != 0;
    if (u8() != 12) throw Bad("not a version 12 frame");
    if (debug)
      source();
    else if (!trusted)
      throw Bad("has no line numbers; run `gtmod build` again");
    u8();                 // rest parameter
    std::vector<std::uint32_t> slots;  // the game writes to these at every call
    for (std::uint32_t n = u32(); n > 0; --n) {  // parameters
      symbol();
      slots.push_back(u32());
    }
    f.captured = u32();
    for (std::uint32_t n = f.captured; n > 0; --n) {
      symbol();
      slots.push_back(u32());
    }
    const auto taken = static_cast<std::uint32_t>(slots.size());  // off the stack of the function around this one
    slots.push_back(u32());                                       // `self`
    f.stack = u32();
    f.locals = u32();
    f.statics = u32();
    f.size = u32();
    if (std::uint64_t{f.captured} + f.stack + f.locals + f.statics > kMostPlaces) throw Bad("has a function that takes too much memory");
    for (const std::uint32_t slot : slots)
      if (!f.holds(slot)) throw Bad("has a value outside its frame");
    std::vector<Step> code;
    for (std::uint32_t n = f.size; n > 0; --n) {
      if (debug) u32();  // line
      Step step{u8(), 0};
      instruction(step, f);
      code.push_back(step);
    }
    flow(f, code);
    return taken;
  }

  // Follows the values on the stack through the code once, as the game's machine looks at neither its ends nor, where
  // it adds to a list, at what it finds there.
  static void flow(const Frame& f, const std::vector<Step>& code) {
    struct State {
      std::uint32_t scopes = 0;  // modules and classes entered
      std::vector<bool> stack;   // for each value whether it is a list made here
    };
    std::vector<bool> met(code.size());  // where a jump leads
    for (const Step& step : code)
      if (is_jump(step.op)) met[step.n] = true;
    std::map<std::size_t, State> known;
    std::vector<std::pair<std::size_t, State>> open(1);
    std::size_t left = 64 * code.size();
    while (!open.empty()) {
      auto [i, s] = std::move(open.back());
      open.pop_back();
      for (;; ++i) {
        if (i == code.size()) throw Bad(std::string("has a function without an end") + kBuildAgain);
        if (met[i]) {
          const auto [at, fresh] = known.try_emplace(i, s);
          State& before = at->second;
          if (before.scopes != s.scopes || before.stack.size() != s.stack.size())
            throw Bad("comes to one place with different numbers of values");
          bool less = fresh;
          for (std::size_t v = 0; v < s.stack.size(); ++v)
            if (before.stack[v] && !s.stack[v]) before.stack[v] = false, less = true;
          if (!less) break;
          s = before;
        }
        if (left-- == 0) throw Bad("is too tangled");
        const auto [op, n] = code[i];
        std::size_t needs = 0, takes = 0;  // it reads one more than it takes where the last one stays
        int gives = 0;
        bool list = false;
        switch (op) {
          case 0x11: case 0x17: case 0x1c: case 0x27: case 0x0d: break;
          case 0x07: case 0x15: ++s.scopes; break;
          case 0x09: case 0x0c: case 0x16: case 0x1d: case 0x24: case 0x26: case 0x2b: case 0x30: case 0x34: case 0x38:
          case 0x3a: case 0x3b: case 0x3c: case 0x41: gives = 1; break;
          case 0x32: gives = 1, list = true; break;                                             // ARRAY_CONST
          case 0x02: case 0x0e: case 0x0f: case 0x36: case 0x3f: case 0x40: takes = 1; break;
          case 0x39: takes = 2; break;                                                          // ASSIGN_POP
          case 0x0a: case 0x14: takes = n; break;                                               // definitions: the defaults
          case 0x00: case 0x03: case 0x21: case 0x22: case 0x25: takes = 1, gives = 1; break;
          case 0x04: case 0x05: case 0x3d: case 0x3e: takes = 2, gives = 1; break;
          case 0x06: case 0x2d: takes = std::size_t{n} + 1, gives = 1; break;                   // CALL, LIST_ASSIGN
          case 0x1e: case 0x28: takes = n, gives = 1; break;                                    // STRING_PUSH, FUNCTION_CONST
          case 0x2c: case 0x33: takes = 1, needs = 2; break;                                    // ASSIGN, ARRAY_PUSH
          case 0x35: takes = 2, needs = 3; break;                                               // MAP_INSERT
          case 0x31:                                                                            // LEAVE
            if (n > s.scopes || !s.stack.empty()) throw Bad("leaves what it has not entered");
            s.scopes = n;
            break;
          case 0x37: takes = n; break;                                                          // SET_STATE
          default: throw Bad("has an instruction mods may not use");
        }
        if (s.stack.size() < std::max(needs, takes)) throw Bad("takes more values than it has");
        s.stack.resize(s.stack.size() - takes);
        if (op == 0x33 && !s.stack.back()) throw Bad("adds to a list that is none");
        if (gives != 0) s.stack.push_back(list);
        if (s.stack.size() > f.stack) throw Bad(std::string("has a function that needs more room than it asks for") + kBuildAgain);
        if (op == 0x37) {  // 1 ends the function, 0 what was entered last or the script
          if (n == 1 || s.scopes == 0) break;
          --s.scopes;
        }
        if (is_jump(op)) {
          open.emplace_back(n, s);
          if (op == 0x3f || op == 0x40) {  // LOGICAL_AND, LOGICAL_OR: the answer, on the way of the jump
            open.back().second.stack.push_back(false);
            if (open.back().second.stack.size() > f.stack) throw Bad(std::string("has a function that needs more room than it asks for") + kBuildAgain);
          }
          if (op == 0x0d) break;
        }
      }
    }
  }

  static bool is_jump(std::uint8_t op) { return op == 0x0d || op == 0x0e || op == 0x0f || op == 0x3f || op == 0x40; }

  Frame inner(const Frame& f, bool method) const { return {.depth = f.depth + 1, .method = method}; }

  // Every instruction of the compiler's mod builds; the rest (require, import, eval, object
  // selectors, throw and the old forms) rejects the script.
  void instruction(Step& step, const Frame& f) {
    const std::uint8_t op = step.op;
    switch (op) {
      case 0x16: case 0x17: case 0x2c: case 0x33: case 0x34: case 0x35: case 0x36: case 0x38:
      case 0x39: case 0x3d: case 0x3e:
        return;
      case 0x09: case 0x0c: case 0x3a:
        u32();
        return;
      case 0x06: case 0x1e:  // CALL, STRING_PUSH
        step.n = u32();
        return;
      case 0x32:  // ARRAY_CONST: room for so many, each of which it then adds
        if (u32() > f.size) throw Bad("has a function that takes too much memory");
        return;
      case 0x0d: case 0x0e: case 0x0f: case 0x3f: case 0x40:  // jumps
        step.n = u32();
        if (step.n == f.size) throw Bad(std::string("has a function without an end") + kBuildAgain);
        if (step.n > f.size) throw Bad("jumps out of its code");
        return;
      case 0x00:  // ARRAY_CONST_OLD, the compiler's form of a list of one constant
        if (u32() != 1) throw Bad("has an instruction mods may not use");
        return;
      case 0x11: case 0x30:  // local, symbol
        symbol();
        return;
      case 0x1d:  // string: it may be the key of an object literal, whose members are read by name
        members.insert(symbol());
        return;
      case 0x27:
        source();
        return;
      case 0x37:  // SET_STATE
        step.n = u8();
        if (step.n > 1 || (step.n == 0 && f.depth != 0)) throw Bad("ends a function in a way mods may not");
        return;
      case 0x41:
        u8();
        return;
      case 0x2b: case 0x3b: case 0x3c:
        skip(8);
        return;
      case 0x31:  // LEAVE: the scopes and the locals that stay
        if (f.depth == 0) in_class = false;
        step.n = u32();
        if (u32() > std::max(f.locals, 1u)) throw Bad("has a value outside its frame");
        return;
      case 0x2d:  // LIST_ASSIGN
        step.n = u32();
        u8();
        return;
      case 0x04: case 0x05: case 0x21: case 0x22:  // operators
        operation(symbol());
        return;
      case 0x02: {  // ATTRIBUTE_DEFINE
        const std::string& name = symbol();
        members.insert(name);
        return;
      }
      case 0x1c: {  // STATIC_DEFINE
        if (f.depth != 0) throw Bad("defines a static inside a function");
        names.insert(named());
        return;
      }
      case 0x03: case 0x25:  // ATTRIBUTE_PUSH, ATTRIBUTE_EVAL
        member(symbol_list());
        return;
      case 0x24: case 0x26: {  // VARIABLE_PUSH, VARIABLE_EVAL
        const std::vector<std::string> path = symbol_list(true);
        variable(path, u32(), f);
        return;
      }
      case 0x07: {  // CLASS_DEFINE
        if (f.depth != 0) throw Bad("defines a class inside a function");
        const std::string name = named();
        const std::size_t first_base = uses.size();
        const std::vector<std::string> bases = symbol_list(true);
        if (bases != std::vector<std::string>{"System", "Object", "System::Object"})
          used_bases.insert(bases.begin(), bases.end());
        else
          uses.resize(first_base);  // the game's root object
        classes.insert(name);
        names.insert(name);
        in_class = true;
        return;
      }
      case 0x0a: {  // FUNCTION_DEFINE
        if (f.depth != 0) throw Bad("defines a function inside a function");
        const std::string name = named();
        if (name == "main") has_main = true;
        names.insert(name);
        step.n = frame(inner(f, false));
        return;
      }
      case 0x14: {  // METHOD_DEFINE
        members.insert(symbol());
        if (f.depth != 0 || !in_class) throw Bad("defines a method outside a class");
        step.n = frame(inner(f, true));
        return;
      }
      case 0x28:  // FUNCTION_CONST
        step.n = frame(inner(f, false));
        return;
      case 0x0b:
        throw Bad("was built by an older compiler; run `gtmod build` again");
      case 0x15: {  // MODULE_DEFINE
        if (f.depth != 0 || u32() != 1) throw Bad("defines a module of its own");
        module_operand = pos;
        symbol();
        module_operand_size = pos - module_operand;
        ++modules;
        return;
      }
      default:
        throw Bad("has an instruction mods may not use");
    }
  }

  void check() {
    if (modules != 1) throw Bad("is not a mod build");
    if (!has_main) throw Bad("exports no main()");
    for (const std::string& name : used_names)
      if (!names.contains(name)) throw Bad("reaches into the game (" + name + ")");
    for (const std::string& name : used_bases)
      if (!classes.contains(name)) throw Bad("extends a class that is not its own (" + name + ")");
    for (const std::string& name : used_members)
      if (!members.contains(name) && !one_of(kMembers, name))
        throw Bad("uses the member " + name + ", which mods may not");
  }

  void read_symbols() {
    if (bytes.size() < 8 || std::memcmp(bytes.data(), "ADCH012", 7) != 0) throw Bad("is not a compiled script");
    pos = 8;
    symbols_begin = pos;
    for (std::uint32_t n = varint(); n > 0; --n) {
      const std::uint32_t length = varint();
      const std::size_t start = pos;
      skip(length);
      symbols.emplace_back(reinterpret_cast<const char*>(bytes.data() + start), length);
    }
    symbols_end = pos;
  }

  void parse() {
    read_symbols();
    frame({});
    if (pos != bytes.size()) throw Bad("has bytes after its end");
    check();
  }
};

void put_varint(std::vector<std::uint8_t>& out, std::uint32_t v) {
  if (v < 0x80) {
    out.push_back(static_cast<std::uint8_t>(v));
  } else if (v < 0x4000) {
    out.insert(out.end(), {static_cast<std::uint8_t>(0x80 | (v >> 8)), static_cast<std::uint8_t>(v)});
  } else {
    out.insert(out.end(), {static_cast<std::uint8_t>(0xc0 | (v >> 16)), static_cast<std::uint8_t>(v >> 8),
                           static_cast<std::uint8_t>(v)});
  }
}

void put_symbols(std::vector<std::uint8_t>& out, const std::vector<std::string>& symbols) {
  put_varint(out, static_cast<std::uint32_t>(symbols.size()));
  for (const std::string& symbol : symbols) {
    put_varint(out, static_cast<std::uint32_t>(symbol.size()));
    out.insert(out.end(), symbol.begin(), symbol.end());
  }
}

// `adc` with other texts for some of its symbols.
std::vector<std::uint8_t> with_symbols(const std::vector<std::uint8_t>& adc,
                                       const std::map<std::string, std::string>& texts) {
  Script script;
  script.bytes = adc;
  script.read_symbols();
  for (std::string& symbol : script.symbols)
    if (const auto it = texts.find(symbol); it != texts.end()) symbol = it->second;
  std::vector<std::uint8_t> out(adc.begin(), adc.begin() + static_cast<std::ptrdiff_t>(script.symbols_begin));
  put_symbols(out, script.symbols);
  out.insert(out.end(), adc.begin() + static_cast<std::ptrdiff_t>(script.symbols_end), adc.end());
  return out;
}

// `script` as slot `name` takes it: its module renamed, its source file called `source` (code that the build took
// from another file of the mod keeps that file's name behind the mod's own), and every name it declares made its own
// by `prefix`, so that none is found in the game before the declaration has run.
std::vector<std::uint8_t> renamed(Script& script, const std::string& name, const std::string& prefix,
                                  const std::string& source) {
  const auto at = [&](std::size_t pos) { return script.bytes.begin() + static_cast<std::ptrdiff_t>(pos); };
  std::vector<std::string> symbols = script.symbols;
  std::map<std::string, std::uint32_t> added;
  const auto index_of = [&](const std::string& symbol) {
    const auto [it, fresh] = added.try_emplace(symbol, static_cast<std::uint32_t>(symbols.size()));
    if (fresh) symbols.push_back(symbol);
    return it->second;
  };
  // Operands to repoint, by position.
  std::map<std::size_t, std::pair<std::size_t, std::uint32_t>> patches;
  patches[script.module_operand] = {script.module_operand_size, index_of(name)};
  for (const Script::Use& use : script.sources) {
    const bool part = use.name != script.sources.front().name && safe_relative_path(use.name);
    patches[use.pos] = {use.size, index_of(part ? source.substr(0, source.rfind(": ") + 2) + use.name : source)};
  }
  if (!script.trusted)
    for (const Script::Use& use : script.uses)
      if (use.name != "main" && script.names.contains(use.name))
        patches[use.pos] = {use.size, index_of(prefix + "_" + use.name)};

  std::vector<std::uint8_t> out(at(0), at(script.symbols_begin));
  put_symbols(out, symbols);
  std::size_t copied = script.symbols_end;
  for (const auto& [pos, patch] : patches) {
    out.insert(out.end(), at(copied), at(pos));
    put_varint(out, patch.second);
    copied = pos + patch.first;
  }
  out.insert(out.end(), at(copied), script.bytes.end());
  return out;
}

bool read_file(const std::filesystem::path& path, std::vector<std::uint8_t>& out) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return false;
  out.assign(std::istreambuf_iterator<char>(in), {});
  return !in.bad();
}

std::vector<std::uint8_t> embedded(std::span<const unsigned char> bytes) {
  return {bytes.begin(), bytes.end()};
}

// The game's own parts, as tools/gtts/prelude.mjs has them: loaded like unsafe mods, before every mod.
void add_parts(std::vector<gt::vfs::Vfs::ModOverride>& out, const std::function<void(const std::string&)>& log) {
  static_assert(std::size(kPartScripts) <= static_cast<std::size_t>(kParts));
  for (const Part& part : kPartScripts) {
    const std::size_t number = host_mods().size();
    const std::string id = std::string("@") + part.name;
    std::string error;
    out.push_back({"scripts/gtmod/slot" + std::to_string(number) + ".adc",
                   prepare_mod_script(part.script, number, true,
                                      std::string("\1") + static_cast<char>(kFirstMark + number) + "GT Beyond\2" + id, error)});
    HostMod known{.id = id, .name = "GT Beyond", .version = "", .is_unsafe = true, .pictures = {}, .part = true};
    for (const PartFile& picture : part.pictures) {
      if (add_picture(std::to_string(number) + "_" + picture.name, picture.bytes, out, error)) known.pictures.push_back(picture.name);
    }
    if (std::string_view(part.name) == "mods") {  // its page shows the mods with their icons
      const std::vector<std::filesystem::path> folders = mods_list_folders();
      for (std::size_t i = 0; i < folders.size(); ++i) {
        const std::filesystem::path icon = folders[i] / "icon.png";
        std::vector<std::uint8_t> bytes;
        std::error_code size_error;
        if (std::filesystem::file_size(icon, size_error) > kPictureBytes || size_error || !read_file(icon, bytes)) continue;
        std::string bad;  // the launcher shows those it can, too
        if (add_picture(std::to_string(number) + "_" + mod_icon(i), bytes, out, bad)) known.pictures.push_back(mod_icon(i));
      }
    }
    for (const PartFile& texts : part.texts)
      add_mod_texts(static_cast<int>(number), texts.name, {reinterpret_cast<const char*>(texts.bytes.data()), texts.bytes.size()});
    if (!error.empty()) log("[mods] " + id + ": " + error);
    host_mods().push_back(std::move(known));
    script_slots().push_back(static_cast<int>(number));
  }
}

// The PNG files in pictures/ of `mod`, its own and then what was converted from the disc for it, the `number`th with a script: their files go to `out` and their names to `known`.
void add_pictures(const ProfileMod& mod, std::size_t number, std::vector<gt::vfs::Vfs::ModOverride>& out,
                  std::vector<std::string>& known, const std::function<void(const std::string&)>& log) {
  std::vector<std::filesystem::path> files;
  std::error_code ec;
  for (const std::string& root : {mod.path, mod.converted}) {
    if (root.empty()) continue;
    const auto own = files.size();
    for (std::filesystem::directory_iterator it(std::filesystem::path(root) / "pictures", ec), end; !ec && it != end; it.increment(ec))
      if (it->path().extension() == ".png" &&
          std::none_of(files.begin(), files.begin() + static_cast<std::ptrdiff_t>(own), [&](const auto& f) { return f.filename() == it->path().filename(); }))
        files.push_back(it->path());
    std::sort(files.begin() + static_cast<std::ptrdiff_t>(own), files.end());
  }
  for (const std::filesystem::path& file : files) {
    const std::u8string stem = file.stem().u8string();
    const std::string name(stem.begin(), stem.end());
    std::string error;
    if (!picture_name(name)) {
      error = "has a name other than [a-z0-9][a-z0-9_.-]{0,31}";
    } else if (known.size() == kModPictures) {
      error = "is one picture more than the " + std::to_string(kModPictures) + " a mod may have";
    } else if (add_picture_file(std::to_string(number) + "_" + name, file, out, error)) {
      known.push_back(name);
      continue;
    }
    log("[mods] " + mod.id + ": pictures/" + name + ".png skipped: it " + error);
  }
}

// One script that `mod`, the `number`th with one, lists, as `slot` takes it. Empty with `error` set: kBuildOnly for
// the data entry.
std::vector<std::uint8_t> read_script(const ProfileMod& mod, const std::string& listed, std::size_t number,
                                      std::size_t slot, unsigned generation, std::string& error) {
  // A profile may name the source; the build put its script under build/adc.
  std::filesystem::path relative = listed;
  if (relative.extension() == ".ts") relative = "build/adc" / relative.replace_extension(".adc");
  // What the game's script_guard.inc knows a mod's code by, and pc_natives.cpp reads for the log.
  const std::string source =
      std::string("\1") + static_cast<char>(kFirstMark + number) + mod.name + "\2" + mod.id + ": " + listed;
  std::vector<std::uint8_t> bytes;
  if (!read_file(std::filesystem::path(mod.path) / relative, bytes)) {
    error = "has no " + relative.string() + "; run `gtmod build`";
    return {};
  }
  return prepare_mod_script(bytes, slot, mod.is_unsafe, source, error, generation);
}

std::string slot_file(std::size_t slot) { return "scripts/gtmod/slot" + std::to_string(slot) + ".adc"; }

// ---- Reading a mod again (reload_mod).

// What a reload does not read again, in two kinds; a change to one needs a new start of the game. The hash after them
// is of the pictures and sounds that replace the game's, which are read again when it differs.
constexpr const char* kKept[] = {"mod.toml", "the tables, cars or prices"};
using Stamp = std::array<std::uint64_t, std::size(kKept) + 1>;

Stamp stamp(const ProfileMod& mod) {
  Stamp out{};
  const std::filesystem::path root(mod.path);
  const auto add = [&](std::size_t kind, const std::string& relative) {
    std::ifstream in(root / relative, std::ios::binary);
    if (!in) return;
    std::uint64_t& hash = out[kind];
    const auto mix = [&hash](const char* at, std::streamsize n) {  // FNV-1a
      for (std::streamsize i = 0; i < n; ++i) hash = (hash ^ static_cast<unsigned char>(at[i])) * 0x100000001b3ull;
    };
    mix(relative.data(), static_cast<std::streamsize>(relative.size()));
    for (char buf[1 << 16]; in.read(buf, sizeof buf) || in.gcount() > 0;) mix(buf, in.gcount());
  };
  add(0, "mod.toml");
  std::set<std::string> tables(mod.patches.begin(), mod.patches.end()), replaced;
  const auto list = [&](const char* folder, std::set<std::string>& into) {
    std::error_code ec;
    for (std::filesystem::recursive_directory_iterator it(root / folder, ec), end; !ec && it != end; it.increment(ec))
      if (std::error_code gone; it->is_regular_file(gone))
        into.insert(it->path().lexically_relative(root).generic_string());
  };
  for (const char* folder : {"patches", "build/patches", "GT.VOL", "psp_game", "cars"}) list(folder, tables);
  for (const char* folder : {"pictures/replace", "sounds/replace"}) list(folder, replaced);
  for (const std::string& file : tables) add(1, file);
  for (const std::string& file : replaced) add(2, file);
  return out;
}

struct Reload {
  int mod = -1;
  std::vector<int> slots;
  std::string id, note;
  bool taken = false;
  std::optional<std::string> answer;
};
std::optional<Reload> g_reload;
std::vector<ProfileMod> g_profile_mods;
std::map<std::string, Stamp> g_stamps;
bool g_library = false;  // the game loads the library, which can run a mod again

}  // namespace

std::vector<std::uint8_t> texture_of(const std::string& name, const std::vector<gt::vfs::Vfs::ModOverride>& files) {
  for (const auto& file : files)
    if (file.path == "piece_gt5m/gtmod/" + name + ".img") return file.bytes;
  return {};
}

const char* library_script(std::size_t i) {
  return i < std::size(kLibrary) && kLibrary[i].at_start ? kLibrary[i].name : nullptr;
}

std::vector<std::uint8_t> prepare_mod_script(std::span<const std::uint8_t> adc, std::size_t slot,
                                             bool trusted, const std::string& source, std::string& error,
                                             unsigned generation) {
  Script script;
  script.bytes = adc;
  script.trusted = trusted;
  try {
    script.parse();
  } catch (const Bad& bad) {
    error = bad.what();
    return {};
  }
  const std::string module = "gtmod" + std::to_string(slot);
  return renamed(script, module, generation == 0 ? module : module + "r" + std::to_string(generation), source);
}

std::vector<gt::vfs::Vfs::ModOverride> script_overrides(const std::vector<ProfileMod>& mods,
                                                        const std::function<void(const std::string&)>& log,
                                                        const ReadVolume& read, bool parts) {
  std::vector<gt::vfs::Vfs::ModOverride> out;
  std::vector<HostMod>& loaded = host_mods();
  std::vector<int>& slots = script_slots();
  loaded.clear();
  clear_mod_texts();
  slots.clear();
  g_profile_mods = mods;
  g_reload.reset();
  g_stamps.clear();
  if (g_mods_may_reload)
    for (const ProfileMod& mod : mods) g_stamps[mod.id] = stamp(mod);
  if (parts) add_parts(out, log);
  const std::size_t most = slots.size() + kScriptSlots;
  for (const ProfileMod& mod : mods) {
    const std::size_t before = slots.size();
    for (const std::string& listed : mod.scripts) {
      const std::string what = "[mods] " + mod.id + ": " + listed;
      std::string error;
      std::vector<std::uint8_t> bytes = read_script(mod, listed, loaded.size(), slots.size(), 0, error);
      if (error.empty() && slots.size() == most)
        error = "is one script more than the " + std::to_string(kScriptSlots) + " this version loads";
      if (error == kBuildOnly) continue;  // the data entry: the build turned it into patches
      if (!error.empty()) {
        log(what + " skipped: it " + error);
        continue;
      }
      log(what + (mod.is_unsafe ? " loaded unchecked (unsafe mod)" : " loaded"));
      out.push_back({slot_file(slots.size()), std::move(bytes)});
      slots.push_back(static_cast<int>(loaded.size()));
    }
    if (slots.size() == before) continue;
    HostMod known{mod.id, mod.name, mod.version, mod.is_unsafe, {}, false};
    add_pictures(mod, loaded.size(), out, known.pictures, log);
    load_mod_texts(static_cast<int>(loaded.size()), std::filesystem::path(mod.path) / "texts",
                   [&](const std::string& line) { log("[mods] " + mod.id + ": " + line); });
    loaded.push_back(std::move(known));
  }
  g_library = !slots.empty();
  if (slots.empty()) return out;
  std::string error;
  add_picture("gtts_prev", kPrev, out, error);
  add_picture("gtts_prev_lit", kPrevLit, out, error);
  add_picture("gtts_next", kNext, out, error);
  add_picture("gtts_next_lit", kNextLit, out, error);
  add_picture("gtts_dot", kDot, out, error);
  add_picture("gtts_dot_lit", kDotLit, out, error);
  add_picture("gtts_tile", kTile, out, error);  // of a tile without a picture (tiles.ts)
  // Byte 2 marks run.ts: a call that may end early like a mod's, but is none.
  for (const LibraryScript& script : kLibrary)
    out.push_back({std::string("scripts/gtmod/") + script.name + ".adc",
                   with_symbols(embedded(script.script), {{"runtime/mod/gtts/run.ts", "\2"}})});
  // Without mods nothing of ours is in the game until the player turns the page (wake.ts, menu_pages.hpp).
  const bool asleep = parts && !scripts_awake();
  if (asleep) menu_pages().set_picture(texture_of("gtts_next_c", out));
  out.push_back({asleep ? "scripts/gtmod/loader.adc" : "projects/gt5m/config/gt5m.adc", embedded(k_loader)});
  out.push_back({"projects/gt5m/gtmod/gtmod.adc", embedded(k_page)});
  out.push_back({"projects/gt5m/gtmod/gtmod.mproject", std::vector<std::uint8_t>(std::begin(kPageProject), std::end(kPageProject))});
  if (!add_page_files(read, out)) log("[mods] the game's pictures for the pages of mods are missing; none opens");
  // The native game finds these beside the volume's own table, which stays as it is: a longer one costs its lookups time.
  for (auto& file : out) file.aside = parts || file.make != nullptr;
  return out;
}

ReloadAnswer reload_mod(const std::string& id, const std::function<void(const std::string&)>& log,
                        const std::function<bool(const std::string&, const std::vector<std::uint8_t>&)>& put,
                        const std::function<void(const std::vector<ProfileMod>&)>& replaced) {
  const auto say = [](std::string text) -> ReloadAnswer {
    return [text = std::move(text)] { return std::optional<std::string>(text); };
  };
  if (g_reload && !g_reload->answer) return say("error: a reload is still waiting for the game");
  g_reload.reset();
  const auto mod = std::find_if(g_profile_mods.begin(), g_profile_mods.end(), [&](const ProfileMod& m) { return m.id == id; });
  if (mod == g_profile_mods.end()) return say("error: no mod " + id + " is on in this game");
  std::string note;  // what only a new start shows
  if (const auto before = g_stamps.find(id); before != g_stamps.end()) {
    const Stamp now = stamp(*mod);
    for (std::size_t kind = 0; kind < std::size(kKept); ++kind)
      if (now[kind] != before->second[kind])
        note += (note.empty() ? "; restart the game to see the changes to " : " and ") + std::string(kKept[kind]);
    // Of every mod, not this one's alone: of two the later one still wins.
    if (now.back() != before->second.back() && replaced) {
      before->second.back() = now.back();
      replaced(g_profile_mods);
    }
  }
  if (mod->scripts.empty()) return say("ok reloaded " + id + note);
  if (!g_library) return say("error: the game started without any script; restart it");

  std::vector<HostMod>& loaded = host_mods();
  std::vector<int>& slots = script_slots();
  int number = -1;
  for (std::size_t i = 0; i < loaded.size(); ++i)
    if (loaded[i].id == id && !loaded[i].part) number = static_cast<int>(i);
  // Its slots, then free ones: a script that could not run at the start has none yet.
  std::vector<int> mine;
  for (std::size_t k = 0; k < slots.size(); ++k)
    if (slots[k] == number) mine.push_back(static_cast<int>(k));
  const std::size_t parts = static_cast<std::size_t>(std::count_if(slots.begin(), slots.end(), [&](int m) {
    return loaded[static_cast<std::size_t>(m)].part;
  }));
  const std::size_t as = number >= 0 ? static_cast<std::size_t>(number) : loaded.size();

  // Everything is read and checked before the old mod is touched.
  static unsigned generation = 0;
  ++generation;
  std::vector<std::pair<std::size_t, std::vector<std::uint8_t>>> scripts;  // by slot
  std::size_t next = slots.size();
  for (const std::string& listed : mod->scripts) {
    const std::size_t slot = scripts.size() < mine.size() ? static_cast<std::size_t>(mine[scripts.size()]) : next;
    std::string error;
    std::vector<std::uint8_t> bytes;
    if (as >= kMaxMods || slot >= parts + kScriptSlots)
      error = "is one script more than this version loads";
    else
      bytes = read_script(*mod, listed, as, slot, generation, error);
    if (error == kBuildOnly) continue;
    if (!error.empty()) {
      const std::string why = listed + ": it " + error;
      if (number < 0 || mod_stopped(number)) log("[mods] " + id + ": " + why);
      else stop_mod(number, why);
      return say("error: " + id + ": " + why + "; the mod is off");
    }
    if (slot == next) ++next;
    scripts.emplace_back(slot, std::move(bytes));
  }
  if (scripts.empty()) return say("error: " + id + " has no script to run");

  if (number < 0) {
    number = static_cast<int>(loaded.size());
    loaded.push_back({mod->id, mod->name, mod->version, mod->is_unsafe, {}, false});
  }
  std::vector<gt::vfs::Vfs::ModOverride> files;
  Reload reload{number, {}, id, std::move(note), false, {}};
  for (auto& [slot, bytes] : scripts) {
    if (slot >= slots.size()) slots.push_back(number);
    reload.slots.push_back(static_cast<int>(slot));
    files.push_back({slot_file(slot), std::move(bytes)});
  }
  std::vector<std::string>& pictures = loaded[static_cast<std::size_t>(number)].pictures;
  pictures.clear();
  add_pictures(*mod, static_cast<std::size_t>(number), files, pictures, log);
  // shortcut: each reload adds the files anew and keeps the old ones in memory until the game ends.
  for (const gt::vfs::Vfs::ModOverride& file : files)
    if (!put(file.path, file.make ? file.make() : file.bytes)) return say("error: this game cannot take new files; restart it");
  clear_mod_texts(number);
  load_mod_texts(number, std::filesystem::path(mod->path) / "texts",
                 [&](const std::string& line) { log("[mods] " + id + ": " + line); });
  unload_mod(number);
  g_reload = std::move(reload);
  return [] { return g_reload ? g_reload->answer : std::nullopt; };
}

std::vector<int> take_reload() {
  if (!g_reload || g_reload->taken) return {};
  g_reload->taken = true;
  mod_back(g_reload->mod);
  std::vector<int> out{g_reload->mod};
  out.insert(out.end(), g_reload->slots.begin(), g_reload->slots.end());
  return out;
}

void reload_done(int mod) {
  if (!g_reload || g_reload->mod != mod) return;
  g_reload->answer = mod_stopped(mod) ? "error: " + mod_fault(mod) + "; the mod is off" + g_reload->note
                                      : "ok reloaded " + g_reload->id + g_reload->note;
}

}  // namespace gt::mod
