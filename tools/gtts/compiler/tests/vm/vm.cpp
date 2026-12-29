// Runs compiled scripts on the script machine of gt_game.bin alone: no kernel, no window, no game loop.
//   vm GT_GAME.BIN EBOOT.dec.BIN SCRIPT.adc...     each script is loaded and run in turn, in one machine
//   vm --check IN.adc OUT.adc                      what the game's loader makes of a mod's script (script_mods.cpp)
// The first script's module gets the native `call(name, args)`: `log` prints a line, the rest is runtime/mod/api/host_text.cpp.
// A script that writes past its value stack or a block of the heap ends the run with a line that says so.
#include "mod/api/gtts_host.hpp"
#include "mod/pc_natives.hpp"
#include "mod/script_mods.hpp"
#include "mod/script_values.hpp"
#include "gt_game_image.h"

#include <algorithm>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#include <unordered_map>
#include <vector>

using u32 = std::uint32_t;
using u64 = std::uint64_t;
using u8 = std::uint8_t;

namespace {

constexpr u32 kImage = 0x08804000u, kRam = 0x08000000u, kRamSize = 64u << 20;
constexpr u32 kStack = 0x0a000000u, kStackSize = 0x20000u, kHeap = 0x0a100000u;
constexpr u32 kThunk = 0x70000000u;

// Functions of the game, by their address in EBOOT.
constexpr u32 kFirstOfVm = 0x24d000u;  // the static constructors before it are the game's
constexpr u32 kConstructors = 0x477d34u, kConstructorBytes = 0x538u;
constexpr u32 kAllocate = 0x331840u, kFree = 0x331254u, kPush = 0x26e8a0u, kAssign = 0x257ad8u;
constexpr u32 kNewSystem = 0x299d14u, kLoad = 0x298998u, kRun = 0x2981c0u, kSymbol = 0x265b3cu, kMember = 0x277fd0u;

template <class T>
T* at(u32 address) { return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address)); }
u32 address_of(const void* p) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(p)); }

std::unordered_map<u32, const void*> functions;  // by guest address

u32 native(u32 elf) {
  const auto it = functions.find(kImage + elf);
  if (it == functions.end()) {
    std::fprintf(stderr, "gt_game.bin has no function %#x\n", elf);
    std::exit(2);
  }
  return address_of(it->second);
}

u64 call(u32 elf, u64 a = 0, u64 b = 0, u64 c = 0, u64 d = 0, u64 e = 0, u64 f = 0, u64 g = 0) {
  return at<u64(u64, u64, u64, u64, u64, u64, u64)>(native(elf))(a, b, c, d, e, f, g);
}

[[noreturn]] void end(const char* why) {
  std::printf("%s\n", why);
  std::fflush(stdout);
  std::_Exit(9);
}

// ---- memory: a block has its size before it and marked bytes behind it

constexpr u32 kEdge = 16;
u32 top = kHeap;
std::map<u32, std::vector<u32>> freed;

u64 allocate(u32 align, u32 size) {
  align = std::max(align, 16u);
  const u32 room = ((size + 15u) & ~15u) + kEdge;
  u32 block;
  auto& ready = freed[room];
  if (align == 16 && !ready.empty()) {
    block = ready.back();
    ready.pop_back();
  } else {
    block = (top + 16 + align - 1) & ~(align - 1);
    top = block + room;
    if (top > kRam + kRamSize) end("OUT OF MEMORY");
  }
  at<u32>(block)[-4] = room;
  at<u32>(block)[-3] = size;
  std::memset(at<u8>(block + size), 0xcb, room - size);
  std::memset(at<u8>(block), 0xab, size);  // what is read before it is written shows
  return block;
}

void release(u32 block) {
  if (block < kHeap || block > top) return;
  const u32 room = at<u32>(block)[-4], size = at<u32>(block)[-3];
  for (u32 i = size; i < room; ++i)
    if (*at<u8>(block + i) != 0xcb) end("WROTE PAST A BLOCK");
  freed[room].push_back(block);
}

// The machine's push on a frame's values, with the bound it does not check: slots, size, .., base of the stack at 5, top at 7.
void push(u32* stack, const u32* value) {
  const u32 slot = stack[7];
  if (slot >= stack[1]) end("WROTE PAST THE VALUE STACK");
  const u32 holder = stack[0] + 4 * slot;
  if (holder != address_of(value)) call(kAssign, holder, *value);
  if (static_cast<int>(stack[6]) < static_cast<int>(slot)) stack[6] = slot;
  stack[7] = slot + 1;
}

// ---- the native of the library's scripts

u32 scratch_end = kStack - 0x100000;

struct Guest final : gt::pc::Engine {
  u32 saved = scratch_end;
  ~Guest() override { scratch_end = saved; }
  void read(u32 a, void* out, std::size_t n) override { std::memcpy(out, at<void>(a), n); }
  void write(u32 a, const void* in, std::size_t n) override { std::memcpy(at<void>(a), in, n); }
  u32 scratch(std::size_t n) override { return scratch_end -= static_cast<u32>((n + 15) & ~std::size_t{15}); }
  u32 call(u32 code, u32 a, u32 b, u32 c, u32 d, u32 e) override {
    const auto it = functions.find(code);
    const u32 fn = it == functions.end() ? code : address_of(it->second);
    return static_cast<u32>(at<u64(u64, u64, u64, u64, u64)>(fn)(a, b, c, d, e));
  }
};

std::map<std::string, gt::mod::HostFunction, std::less<>> host;

void host_call(u32 out, u32 argc, u32 argv) {
  if (argc < 2) return;
  Guest guest;
  const auto name = gt::pc::string_arg(guest, *at<u32>(argv), 200);
  if (!name) return;
  const auto args = gt::pc::read_args(guest, *at<u32>(argv + 4));
  if (*name == "log") {
    const std::string* text = args.empty() ? nullptr : args[0].text();
    std::printf("%s\n", text ? text->c_str() : "<not a text>");
    std::fflush(stdout);
    return;
  }
  const auto it = host.find(*name);
  if (it == host.end()) end(("NO HOST FUNCTION " + *name).c_str());
  gt::pc::give_value(guest, out, it->second(*static_cast<gt::mod::HostContext*>(nullptr), args));
}

// ---- what gt_game.bin asks of its host

u64 import_call(u32 slot, const u32*, u32) {
  if (slot == 174 || slot == 178) return 48u << 20;  // free memory
  return slot == 157 || slot == 198 ? 1 : 0;         // interrupts were on; the thread's id
}

void fault(const char* source, u32 line, const char* words, const char* name) {
  char text[300];
  std::snprintf(text, sizeof text, words, name);
  std::printf("ENDED line %u: %s\n", line, text);
  std::fflush(stdout);
}

void number_text(char* text, u32 size, double value, u32 single) {  // as runtime/native/pc_natives_native.cpp
  const double m = std::fabs(value);
  if (!std::isfinite(value) || value == 0) {
    std::snprintf(text, size, "%s", std::isnan(value) ? "NaN" : value == 0 ? "0" : value > 0 ? "Infinity" : "-Infinity");
    return;
  }
  const bool power = m >= 1e21 || m < 1e-7;
  for (int digits = power; digits < 24; ++digits) {
    std::snprintf(text, size, power ? "%.*g" : "%.*f", digits, value);
    const double back = std::strtod(text, nullptr);
    if (single ? static_cast<float>(back) == static_cast<float>(value) : back == value) return;
  }
}

// ---- loading

std::vector<u8> bytes_of(const char* path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    std::fprintf(stderr, "cannot read %s\n", path);
    std::exit(2);
  }
  return {std::istreambuf_iterator<char>(in), {}};
}

template <class T>
T field(const std::vector<u8>& bytes, std::size_t offset) {
  T value;
  std::memcpy(&value, &bytes.at(offset), sizeof value);
  return value;
}

void* map(u64 address, u64 size, int access) {
  void* p = mmap(reinterpret_cast<void*>(address), size, access, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0);
  if (reinterpret_cast<u64>(p) != address) {
    std::perror("mmap");
    std::exit(2);
  }
  return p;
}

void jump_to(void* from, const void* to) {
  u8 code[12] = {0x48, 0xb8, 0, 0, 0, 0, 0, 0, 0, 0, 0xff, 0xe0};  // mov rax, to; jmp rax
  std::memcpy(code + 2, &to, 8);
  std::memcpy(from, code, sizeof code);
}

GtGameImage* load_game(const char* path) {
  const auto b = bytes_of(path);
  const u64 headers = field<u64>(b, 32);
  for (int i = 0, n = field<std::uint16_t>(b, 56); i < n; ++i) {
    const std::size_t h = headers + 56 * i;
    if (field<u32>(b, h) != 1) continue;
    const u64 from = field<u64>(b, h + 8), address = field<u64>(b, h + 16), size = field<u64>(b, h + 32), room = field<u64>(b, h + 40);
    const u64 low = address & ~0xffffull, high = (address + room + 0xffff) & ~0xffffull;
    map(low, high - low, PROT_READ | PROT_WRITE | PROT_EXEC);
    std::memcpy(reinterpret_cast<void*>(address), &b.at(from), size);
  }
  auto* image = reinterpret_cast<GtGameImage*>(field<u64>(b, 24));
  if (image->magic != GT_GAME_IMAGE_MAGIC) {
    std::fprintf(stderr, "%s is no gt_game.bin\n", path);
    std::exit(2);
  }
  return image;
}

// The game's data, with its pointers to code as the native functions.
void load_data(const char* path) {
  const auto b = bytes_of(path);
  const u32 programs = field<u32>(b, 28), sections = field<u32>(b, 32);
  std::vector<u32> bases;
  for (int i = 0, n = field<std::uint16_t>(b, 44); i < n; ++i) {
    const std::size_t h = programs + 32 * i;
    bases.push_back(field<u32>(b, h + 8));
    if (field<u32>(b, h) == 1) std::memcpy(at<void>(kImage + bases.back()), &b.at(field<u32>(b, h + 4)), field<u32>(b, h + 16));
  }
  struct Range { u32 begin, end; bool code; };
  std::vector<Range> ranges;
  const int count = field<std::uint16_t>(b, 48);
  const auto section = [&](int i, int word) { return field<u32>(b, sections + 40 * i + 4 * word); };
  for (int i = 0; i < count; ++i)
    if ((section(i, 2) & 2) && section(i, 5)) ranges.push_back({section(i, 3), section(i, 3) + section(i, 5), (section(i, 2) & 4) != 0});
  const auto code = [&](u32 a) {
    for (const Range& r : ranges)
      if (a >= r.begin && a < r.end) return r.code;
    return false;
  };
  for (int i = 0; i < count; ++i) {
    if (section(i, 1) != 0x700000a0u) continue;  // relocations of the PSP
    for (u32 k = 0; k < section(i, 5); k += 8) {
      const u32 offset = field<u32>(b, section(i, 4) + k), info = field<u32>(b, section(i, 4) + k + 4);
      const u32 word = offset + bases.at(info >> 8 & 0xff);
      if ((info & 0xff) != 2 || code(word)) continue;  // only whole words of data
      const u32 target = *at<u32>(kImage + word) + bases.at(info >> 16 & 0xff);
      const auto fn = code(target) ? functions.find(kImage + target) : functions.end();
      *at<u32>(kImage + word) = fn == functions.end() ? kImage + target : address_of(fn->second);
    }
  }
}

u32 cell(u32 value = 0) {
  const u32 c = static_cast<u32>(allocate(16, 4));
  *at<u32>(c) = value;
  return c;
}

u32 text(const std::string& s) { return address_of(std::strcpy(at<char>(static_cast<u32>(allocate(16, static_cast<u32>(s.size()) + 1))), s.c_str())); }

// The game's string: length, room and owners before the characters.
u32 string_of(const std::vector<u8>& bytes) {
  const u32 size = static_cast<u32>(bytes.size()), block = static_cast<u32>(allocate(16, size + 13));
  const u32 head[3] = {size, size, 0};
  std::memcpy(at<void>(block), head, sizeof head);
  std::memcpy(at<void>(block + 12), bytes.data(), size);
  *at<u8>(block + 12 + size) = 0;
  return block + 12;
}

std::vector<std::string> scripts;
ucontext_t caller, machine;

void run() {
  std::unordered_map<u32, u32> elf_of;
  for (const auto& [guest, fn] : functions) elf_of.emplace(address_of(fn), guest - kImage);
  for (int i = kConstructorBytes / 4 - 1; i >= 0; --i) {
    const u32 fn = at<u32>(kImage + kConstructors)[i];
    if (fn != 0 && fn != 0xffffffffu && elf_of[fn] >= kFirstOfVm) at<void()>(fn)();
  }
  const u32 holder = cell();
  call(kNewSystem, holder);
  const u32 system = *at<u32>(holder), root = *at<u32>(system + 0x38);
  for (const std::string& path : scripts) {
    const u32 code = cell(), module = cell(root);
    ++*at<u32>(root + 4);
    call(kLoad, 0, code, cell(string_of(bytes_of(path.c_str()))));
    if (*at<u32>(code) == 0) end(("DOES NOT LOAD: " + path).c_str());
    call(kRun, cell(), system, code, module, cell(), 0, 0);
    if (&path != &scripts.front()) continue;
    const u32 symbol = cell(), found = cell();
    call(kSymbol, symbol, text("gtts:host"));
    call(kMember, root, found, symbol);
    call(gt::pc::kDefineStatic, *at<u32>(found), text("call"), kThunk);
  }
}

void crashed(int signal) {
  end(signal == SIGFPE ? "CRASHED (arithmetic)" : "CRASHED");
}

int check(const char* in, const char* out) {
  const auto script = bytes_of(in);
  std::string error;
  const auto ready = gt::mod::prepare_mod_script(script, 0, false, "\1" "0Test\2test: main.ts", error);
  if (ready.empty()) {
    std::printf("NOT LOADED: %s\n", error.c_str());
    return 1;
  }
  std::ofstream(out, std::ios::binary).write(reinterpret_cast<const char*>(ready.data()), static_cast<std::streamsize>(ready.size()));
  return 0;
}

}  // namespace

namespace gt::mod {  // what host_text.cpp uses of api/host_core.cpp

void register_text_host();
void host_register(std::string_view name, HostFunction f) { host[std::string(name)] = f; }
const Value& arg(std::span<const Value> args, std::size_t i) {
  static const Value none;
  return i < args.size() ? args[i] : none;
}
Value success(Value value) { return Value::Map{{"ok", true}, {"value", std::move(value)}}; }
Value failure(std::string_view code, std::string_view message) { return Value::Map{{"ok", false}, {"code", code}, {"message", message}}; }
std::optional<float> Value::number() const {
  if (const auto* i = integer()) return static_cast<float>(*i);
  if (const auto* f = std::get_if<float>(&v); f && std::isfinite(*f)) return *f;
  return {};
}

}  // namespace gt::mod

int main(int argc, char** argv) {
  if (argc == 4 && std::string_view(argv[1]) == "--check") return check(argv[2], argv[3]);
  if (argc < 4) return 2;
  scripts.assign(argv + 3, argv + argc);

  map(kRam, kRamSize, PROT_READ | PROT_WRITE);
  jump_to(map(kThunk, 4096, PROT_READ | PROT_WRITE | PROT_EXEC), reinterpret_cast<const void*>(&host_call));
  GtGameImage* image = load_game(argv[1]);
  for (std::size_t i = 0; i < *image->function_count; ++i) functions.emplace(image->functions[i].guest_va, image->functions[i].native_fn);
  GtGameHost game{};
  game.import_call = import_call;
  game.poll = [] {};
  game.trap = [](const char* what) { end(what); };
  game.k0 = [] { return at<u32>(0x09f00000u); };
  game.sp = [] { return 0x09e00000u; };
  game.code_to_guest = [](u32 code) { return code; };
  game.pc_module_created = [](u32) {};
  game.pc_fog_scale = [] { return 1.0f; };
  game.script_fault = fault;
  game.script_number = number_text;
  game.script_memory = [] { return 0u; };  // nothing is free above the PSP's memory
  *image->host = game;
  load_data(argv[2]);
  jump_to(at<void>(native(kAllocate)), reinterpret_cast<const void*>(&allocate));
  jump_to(at<void>(native(kFree)), reinterpret_cast<const void*>(&release));
  jump_to(at<void>(native(kPush)), reinterpret_cast<const void*>(&push));
  gt::mod::register_text_host();

  stack_t own{};
  own.ss_size = 65536;
  own.ss_sp = std::malloc(own.ss_size);
  sigaltstack(&own, nullptr);
  struct sigaction action {};
  action.sa_handler = crashed;
  action.sa_flags = SA_ONSTACK;
  for (int signal : {SIGSEGV, SIGFPE, SIGBUS, SIGILL}) sigaction(signal, &action, nullptr);

  // The game's code finds what is left of its stack by the address: 128 KiB, aligned to that.
  getcontext(&machine);
  machine.uc_stack.ss_sp = at<void>(kStack);
  machine.uc_stack.ss_size = kStackSize;
  machine.uc_link = &caller;
  makecontext(&machine, run, 0);
  swapcontext(&caller, &machine);
  return 0;
}
