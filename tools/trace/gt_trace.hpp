// tools/trace/gt_trace.hpp -- header-only HLE call trace writer (MIT).
// Emits the JSONL format of tools/trace.
// Runtime includes this header and calls Writer::call / Writer::state;
// tools/trace/trace_ppsspp.py emits the same format from PPSSPP.
#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "fnv1a.hpp"

namespace gt::trace {

inline constexpr uint32_t kRamHashBase = 0x08800000u;
inline constexpr uint32_t kRamHashSize = 0x01800000u;
inline constexpr uint32_t kDataHashBase = 0x08cdc500u;
inline constexpr uint32_t kDataHashSize = 0x0009afacu;
inline constexpr uint32_t kStubMaskLo = 0x08c7a7f8u;
inline constexpr uint32_t kStubMaskHi = 0x08c7b240u;

// Keep in sync with tools/trace/string_args.json.
struct StringArgRule {
  const char* name;
  uint8_t arg[4];
  uint8_t count;
};
inline constexpr StringArgRule kStringArgRules[] = {
    {"sceIoOpen", {0, 0, 0, 0}, 1},
    {"sceIoOpenAsync", {0, 0, 0, 0}, 1},
    {"sceIoRemove", {0, 0, 0, 0}, 1},
    {"sceIoMkdir", {0, 0, 0, 0}, 1},
    {"sceIoRmdir", {0, 0, 0, 0}, 1},
    {"sceIoChdir", {0, 0, 0, 0}, 1},
    {"sceIoDopen", {0, 0, 0, 0}, 1},
    {"sceIoGetstat", {0, 0, 0, 0}, 1},
    {"sceIoRename", {0, 1, 0, 0}, 2},
    {"sceKernelCreateThread", {0, 0, 0, 0}, 1},
    {"sceKernelCreateSema", {0, 0, 0, 0}, 1},
    {"sceKernelCreateMutex", {0, 0, 0, 0}, 1},
    {"sceKernelCreateMsgPipe", {0, 0, 0, 0}, 1},
    {"sceKernelCreateEventFlag", {0, 0, 0, 0}, 1},
    {"sceKernelCreateCallback", {0, 0, 0, 0}, 1},
    {"sceKernelLoadModule", {0, 0, 0, 0}, 1},
    {"sceKernelLoadModuleMs", {0, 0, 0, 0}, 1},
    {"sceKernelLoadExec", {0, 0, 0, 0}, 1},
    {"sceKernelFindModuleByName", {0, 0, 0, 0}, 1},
};

inline void append_json_string(std::string& out, std::string_view s) {
  out += '"';
  for (unsigned char c : s) {
    if (c == '"') out += "\\\"";
    else if (c == '\\') out += "\\\\";
    else if (c == '\n') out += "\\n";
    else if (c == '\r') out += "\\r";
    else if (c == '\t') out += "\\t";
    else if (c < 0x20 || c >= 0x7f) {
      char b[8];
      std::snprintf(b, sizeof b, "\\u%04x", (unsigned)c);
      out += b;
    } else {
      out += static_cast<char>(c);
    }
  }
  out += '"';
}

class Writer {
 public:
  Writer(std::string path, std::string producer, std::string producer_version,
         std::string segment, std::string game = "UCES01245",
         std::string game_version = "2.00", uint32_t clock_hz = 333000000u) {
    std::error_code ec;
    const auto parent = std::filesystem::path(path).parent_path();
    if (!parent.empty()) std::filesystem::create_directories(parent, ec);
    f_ = std::fopen(path.c_str(), "wb");
    if (!f_) return;
    std::time_t now = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    gmtime_s(&tm, &now);
#else
    gmtime_r(&now, &tm);
#endif
    char ts[32];
    std::strftime(ts, sizeof ts, "%Y-%m-%dT%H:%M:%SZ", &tm);
    std::string line = "{\"type\":\"header\",\"format\":\"gt-hle-trace\",\"version\":1";
    line += ",\"producer\":";
    append_json_string(line, producer);
    line += ",\"producer_version\":";
    append_json_string(line, producer_version);
    line += ",\"game\":";
    append_json_string(line, game);
    line += ",\"game_version\":";
    append_json_string(line, game_version);
    line += ",\"segment\":";
    append_json_string(line, segment);
    line += ",\"clock_hz\":" + std::to_string(clock_hz);
    line += ",\"started_utc\":\"";
    line += ts;
    line += "\"}";
    emit(line);
  }

  ~Writer() { if (f_) std::fclose(f_); }
  Writer(const Writer&) = delete;
  Writer& operator=(const Writer&) = delete;
  void set_guest_memory(const uint8_t* ram, uint32_t ram_base, size_t ram_size) {
    ram_ = ram; ram_base_ = ram_base; ram_size_ = ram_size;
  }

  uint64_t calls() const { return next_seq_; }
  // Guest ranges zeroed in ram_hash_nostack (thread stacks: MIPS frames in the recompiled build,
  // host fibers natively). Both builds install the same provider (gt::core::g_thread_stack_ranges).
  void set_stack_mask_provider(std::function<std::vector<std::pair<uint32_t, uint32_t>>()> provider) {
    stack_masks_ = std::move(provider);
  }
  // Applied to every aligned RAM word (guest address, value) before hashing: the native build maps
  // the code-pointer words its loader relocated back to guest addresses, so its hashes describe the
  // same guest view as the recompiled build's.
  void set_word_normalizer(std::function<uint32_t(uint32_t, uint32_t)> normalize) {
    normalize_word_ = std::move(normalize);
  }
  bool ok() const { return ok_; }
  void flush() { if (f_) std::fflush(f_); }

 private:
  bool read_cstr(uint32_t addr, std::string& out, size_t cap = 256) const {
    if (!ram_ || addr < ram_base_) return false;
    const size_t off = addr - ram_base_;
    if (off >= ram_size_) return false;
    const size_t maxn = std::min(cap, ram_size_ - off);
    size_t n = 0;
    while (n < maxn && ram_[off + n] != 0) ++n;
    out.assign(reinterpret_cast<const char*>(ram_ + off), n);
    return true;
  }

  std::string hash_range(uint32_t addr, uint32_t size, bool mask_stubs,
                         const std::vector<std::pair<uint32_t, uint32_t>>& masks = {}) const {
    if (!ram_ || addr < ram_base_) return {};
    const uint64_t off = addr - ram_base_;
    if (off + size > ram_size_) return {};
    std::vector<uint8_t> buf(ram_ + off, ram_ + off + size);
    auto zero = [&](uint32_t mlo, uint32_t mhi) {
      const uint32_t lo = std::max<uint32_t>(mlo, addr);
      const uint32_t hi = std::min<uint32_t>(mhi, addr + size);
      if (lo < hi) std::memset(buf.data() + (lo - addr), 0, hi - lo);
    };
    if (mask_stubs) zero(kStubMaskLo, kStubMaskHi);
    for (const auto& [lo, hi] : masks) zero(lo, hi);
    if (normalize_word_ && (addr & 3u) == 0u) {
      for (size_t i = 0; i + 4 <= buf.size(); i += 4) {
        uint32_t w;
        std::memcpy(&w, buf.data() + i, 4);
        const uint32_t n = normalize_word_(addr + static_cast<uint32_t>(i), w);
        if (n != w) std::memcpy(buf.data() + i, &n, 4);
      }
    }
    return detail::fnv1a64(buf.data(), buf.size());
  }

  void emit(const std::string& line) {
    if (!f_) { ok_ = false; return; }
    std::fwrite(line.data(), 1, line.size(), f_);
    std::fputc('\n', f_);
    if (std::ferror(f_)) ok_ = false;
  }

 public:
  void call(std::string_view lib, uint32_t nid, std::string_view name,
            const uint32_t args[4], std::optional<uint32_t> ret = std::nullopt,
            int64_t thread_id = -1, std::string_view thread_name = {},
            uint64_t t_us = 0) {
    std::string line = "{\"type\":\"call\",\"seq\":" + std::to_string(next_seq_++);
    line += ",\"t_us\":" + std::to_string(t_us);
    line += ",\"thread\":" + std::to_string(thread_id);
    line += ",\"thread_name\":";
    if (thread_name.empty()) line += "null"; else append_json_string(line, thread_name);
    line += ",\"lib\":";
    append_json_string(line, lib);
    char nidbuf[16];
    std::snprintf(nidbuf, sizeof nidbuf, "0x%08x", nid);
    line += ",\"nid\":\"" + std::string(nidbuf) + "\",\"name\":";
    append_json_string(line, name);
    line += ",\"args\":[" + std::to_string(args[0]) + "," + std::to_string(args[1]);
    line += "," + std::to_string(args[2]) + "," + std::to_string(args[3]) + "]";
    line += ",\"strs\":{";
    bool first = true;
    for (const auto& rule : kStringArgRules) {
      if (name != std::string_view(rule.name)) continue;
      for (uint8_t i = 0; i < rule.count; ++i) {
        const uint8_t idx = rule.arg[i];
        std::string s;
        if (!read_cstr(args[idx], s)) continue;
        if (!first) line += ',';
        first = false;
        char key[16];
        std::snprintf(key, sizeof key, "\"%u\":", (unsigned)idx);
        line += key;
        append_json_string(line, s);
      }
    }
    line += "},\"ret\":";
    if (ret) line += std::to_string(*ret); else line += "null";
    line += "}";
    emit(line);
  }

  void state(std::string_view name, uint32_t pc, uint64_t t_us = 0,
             int64_t thread_id = -1, std::string_view thread_name = {}) {
    std::string line = "{\"type\":\"state\",\"seq\":" + std::to_string(next_seq_);
    line += ",\"name\":";
    append_json_string(line, name);
    line += ",\"t_us\":" + std::to_string(t_us);
    line += ",\"thread\":" + std::to_string(thread_id);
    line += ",\"thread_name\":";
    if (thread_name.empty()) line += "null"; else append_json_string(line, thread_name);
    line += ",\"pc\":" + std::to_string(pc);
    line += ",\"hashes\":{";
    bool first = true;
    auto add_hash = [&](std::string_view key, const std::string& val) {
      if (val.empty()) return;
      if (!first) line += ',';
      first = false;
      line += '\"';
      line += key;
      line += "\":\"";
      line += val;
      line += '\"';
    };
    add_hash("ram_hash", hash_range(kRamHashBase, kRamHashSize, true));
    add_hash("data_hash", hash_range(kDataHashBase, kDataHashSize, true));
    if (stack_masks_) add_hash("ram_hash_nostack", hash_range(kRamHashBase, kRamHashSize, true, stack_masks_()));
    line += "}}";
    emit(line);
  }

 private:
  FILE* f_ = nullptr;
  bool ok_ = true;
  std::function<std::vector<std::pair<uint32_t, uint32_t>>()> stack_masks_;
  std::function<uint32_t(uint32_t, uint32_t)> normalize_word_;
  uint64_t next_seq_ = 0;
  const uint8_t* ram_ = nullptr;
  uint32_t ram_base_ = 0;
  size_t ram_size_ = 0;
};

}  // namespace gt::trace
