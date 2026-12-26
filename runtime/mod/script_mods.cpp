#include "mod/script_mods.hpp"

#include <algorithm>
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

// The members a script may use besides those its own classes declare: what gtts results and event
// payloads hold, and the array's own.
constexpr std::string_view kMembers[] = {
    "kind",       "menuId",           "language",         "courseId",       "prize",
    "finished",   "position",         "time",             "ok",             "value",
    "code",       "message",          "size",             "push",           "pop",
    "lapLimit",   "timeLimitSeconds", "aiDifficulty",     "abs",            "tcs",
    "asm",        "steeringAssist",   "carId",            "aiSkill",        "startDelayMs",
    "powerPercent", "reverse",        "laps",             "startType",      "playerStartDelayMs",
    "assists",    "opponents"};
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

constexpr const char* kBuildOnly = "is build-time data (gtts:data)";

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

  struct Frame {
    int depth = 0;
    bool method = false;
    std::uint32_t captured = 0, locals = 0, statics = 0, size = 0;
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
      // Captured values count down from -1; slot 0 is `self`, a module outside a method.
      const bool ok = slot >= 0x80000000u ? 0xffffffffu - slot < f.captured
                                          : slot < f.locals && (slot != 0 || f.method);
      if (!ok && !trusted) throw Bad("reads a slot that is not its own (" + path[0] + ")");
      return;
    }
    if (slot >= f.statics) throw Bad("has a name outside its frame");
    const std::string& full = path.back();
    if (full.starts_with("gtts:data::")) throw Bad(kBuildOnly);
    if (trusted) return;
    if (full.starts_with("gtts:")) {
      if (!one_of(kSupported, full)) throw Bad("uses " + full + ", which this version of GT Beyond does not provide");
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

  void frame(Frame f) {
    if (f.depth > 64) throw Bad("functions nested too deeply");
    const bool debug = u8() != 0;
    if (u8() != 12) throw Bad("not a version 12 frame");
    if (debug) symbol();  // source file
    u8();                 // rest parameter
    for (std::uint32_t n = u32(); n > 0; --n) {  // parameters
      symbol();
      u32();
    }
    f.captured = u32();
    for (std::uint32_t n = f.captured; n > 0; --n) {
      symbol();
      u32();
    }
    u32();  // unknown
    u32();  // stack
    f.locals = u32();
    f.statics = u32();
    f.size = u32();
    for (std::uint32_t n = f.size; n > 0; --n) {
      if (debug) u32();  // line
      instruction(u8(), f);
    }
  }

  void jump(const Frame& f) {
    if (u32() > f.size) throw Bad("jumps out of its code");
  }

  Frame inner(const Frame& f, bool method) const { return {.depth = f.depth + 1, .method = method}; }

  // Every instruction of the compiler's mod builds; the rest (require, import, eval, object
  // selectors, throw and the old forms) rejects the script.
  void instruction(std::uint8_t op, const Frame& f) {
    switch (op) {
      case 0x16: case 0x17: case 0x2c: case 0x33: case 0x34: case 0x35: case 0x36: case 0x38:
      case 0x39: case 0x3d: case 0x3e:
        return;
      case 0x09: case 0x0c: case 0x1e: case 0x32: case 0x3a:
        u32();
        return;
      case 0x0d: case 0x0e: case 0x0f: case 0x3f: case 0x40:  // jumps
        jump(f);
        return;
      case 0x11: case 0x1d: case 0x27: case 0x30:  // local, string, source file, symbol
        symbol();
        return;
      case 0x37: case 0x41:
        u8();
        return;
      case 0x2b: case 0x3b: case 0x3c: case 0x31:
        if (op == 0x31 && f.depth == 0) in_class = false;
        skip(8);
        return;
      case 0x2d:  // LIST_ASSIGN
        skip(5);
        return;
      case 0x04: case 0x05: case 0x21: case 0x22:  // operators
        operation(symbol());
        return;
      case 0x06:  // CALL
        u32();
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
        frame(inner(f, false));
        return;
      }
      case 0x14: {  // METHOD_DEFINE
        members.insert(symbol());
        if (f.depth != 0 || !in_class) throw Bad("defines a method outside a class");
        frame(inner(f, true));
        return;
      }
      case 0x28:  // FUNCTION_CONST
        frame(inner(f, false));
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

  void parse() {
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

// `script` as slot `name` takes it: its module renamed, and every name it declares made its own,
// so that none is found in the game before the declaration has run.
std::vector<std::uint8_t> renamed(Script& script, const std::string& name) {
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
  if (!script.trusted)
    for (const Script::Use& use : script.uses)
      if (use.name != "main" && script.names.contains(use.name))
        patches[use.pos] = {use.size, index_of(name + "_" + use.name)};

  std::vector<std::uint8_t> out(at(0), at(script.symbols_begin));
  put_varint(out, static_cast<std::uint32_t>(symbols.size()));
  for (const std::string& symbol : symbols) {
    put_varint(out, static_cast<std::uint32_t>(symbol.size()));
    out.insert(out.end(), symbol.begin(), symbol.end());
  }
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

}  // namespace

std::vector<std::uint8_t> prepare_mod_script(std::span<const std::uint8_t> adc, std::size_t slot,
                                             bool trusted, std::string& error) {
  Script script;
  script.bytes = adc;
  script.trusted = trusted;
  try {
    script.parse();
  } catch (const Bad& bad) {
    error = bad.what();
    return {};
  }
  return renamed(script, "gtmod" + std::to_string(slot));
}

std::vector<gt::vfs::Vfs::ModOverride> script_overrides(const std::vector<ProfileMod>& mods,
                                                        const std::function<void(const std::string&)>& log) {
  std::vector<gt::vfs::Vfs::ModOverride> out;
  std::size_t slots = 0;
  for (const ProfileMod& mod : mods) {
    for (const std::string& listed : mod.scripts) {
      // A profile may name the source; the build put its script under build/adc.
      std::filesystem::path relative = listed;
      if (relative.extension() == ".ts") relative = "build/adc" / relative.replace_extension(".adc");
      const std::string what = "[mods] " + mod.id + ": " + listed;
      std::vector<std::uint8_t> bytes;
      std::string error;
      if (!read_file(std::filesystem::path(mod.path) / relative, bytes)) {
        error = "has no " + relative.string() + "; run `gtmod build`";
      } else if (slots == kScriptSlots) {
        error = "is one script more than the " + std::to_string(kScriptSlots) + " this version loads";
      } else {
        bytes = prepare_mod_script(bytes, slots, mod.is_unsafe, error);
      }
      if (error == kBuildOnly) continue;  // the data entry: the build turned it into patches
      if (!error.empty()) {
        log(what + " skipped: it " + error);
        continue;
      }
      log(what + (mod.is_unsafe ? " loaded unchecked (unsafe mod)" : " loaded"));
      out.push_back({"scripts/gtmod/slot" + std::to_string(slots++) + ".adc", std::move(bytes)});
    }
  }
  if (slots == 0) return out;
  const std::vector<std::uint8_t> empty = embedded(kEmptySlot);
  for (std::string error; slots < kScriptSlots; ++slots)
    out.push_back({"scripts/gtmod/slot" + std::to_string(slots) + ".adc", prepare_mod_script(empty, slots, false, error)});
  out.push_back({"scripts/gtmod/events.adc", embedded(kEvents)});
  out.push_back({"scripts/gtmod/ui.adc", embedded(kUi)});
  out.push_back({"scripts/gtmod/career.adc", embedded(kCareer)});
  out.push_back({"scripts/gtmod/gameplay_state.adc", embedded(kGameplayState)});
  out.push_back({"scripts/gtmod/gameplay.adc", embedded(kGameplay)});
  out.push_back({"projects/gt5m/config/gt5m.adc", embedded(kLoader)});
  return out;
}

}  // namespace gt::mod
