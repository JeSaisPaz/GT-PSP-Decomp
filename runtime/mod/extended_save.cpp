// Extended-save sidecar codec (C6). MIT licensed.
#include "mod/extended_save.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cerrno>
#include <cmath>
#include <charconv>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <set>
#include <system_error>
#include <utility>

#ifdef _WIN32
#include <io.h>
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

#include "mod/tables/json.hpp"

namespace gt::save {
namespace fs = std::filesystem;
using gt::mod::tables::Json;

namespace {

// Small SHA-256 implementation (public-domain style; MIT project code).
struct Sha256 {
  uint32_t h[8] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
                   0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
  uint8_t buf[64]{};
  size_t fill = 0;
  uint64_t len = 0;

  static uint32_t rotr(uint32_t x, uint32_t n) { return (x >> n) | (x << (32 - n)); }

  void transform(const uint8_t* p) {
    static const uint32_t k[64] = {
        0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
        0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
        0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
        0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
        0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
        0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
        0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
        0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u};
    uint32_t w[64];
    for (int i = 0; i < 16; ++i) {
      w[i] = (static_cast<uint32_t>(p[i * 4]) << 24) | (static_cast<uint32_t>(p[i * 4 + 1]) << 16) |
             (static_cast<uint32_t>(p[i * 4 + 2]) << 8) | static_cast<uint32_t>(p[i * 4 + 3]);
    }
    for (int i = 16; i < 64; ++i) {
      uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
      uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
      w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
    for (int i = 0; i < 64; ++i) {
      uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
      uint32_t ch = (e & f) ^ (~e & g);
      uint32_t t1 = hh + S1 + ch + k[i] + w[i];
      uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
      uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
      uint32_t t2 = S0 + maj;
      hh = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
  }

  void update(const uint8_t* data, size_t n) {
    len += n;
    while (n > 0) {
      size_t take = std::min(n, sizeof(buf) - fill);
      std::memcpy(buf + fill, data, take);
      fill += take;
      data += take;
      n -= take;
      if (fill == sizeof(buf)) {
        transform(buf);
        fill = 0;
      }
    }
  }

  std::string hex() {
    uint64_t bits = len * 8;
    uint8_t pad = 0x80;
    update(&pad, 1);
    uint8_t zero = 0;
    while (fill != 56) update(&zero, 1);
    uint8_t lenbuf[8];
    for (int i = 0; i < 8; ++i) lenbuf[i] = static_cast<uint8_t>(bits >> (56 - 8 * i));
    update(lenbuf, 8);
    static const char* hx = "0123456789abcdef";
    std::string out;
    out.reserve(64);
    for (int i = 0; i < 8; ++i)
      for (int j = 7; j >= 0; --j)
        out.push_back(hx[(h[i] >> (4 * j)) & 0xf]);
    return out;
  }
};

void set_error(std::string* code, std::string* msg, const char* c, const std::string& m) {
  if (code) *code = c;
  if (msg) *msg = m;
}

bool valid_key(const std::string& s) {
  if (s.empty() || s.size() > kSidecarMaxKeyLen) return false;
  for (unsigned char c : s) {
    if (c < 0x20 || c == 0x7f) return false;
  }
  return true;
}

void write_json_string(const std::string& s, std::string& out) {
  out.push_back('"');
  for (unsigned char c : s) {
    switch (c) {
      case '"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (c < 0x20) {
          char b[8];
          std::snprintf(b, sizeof(b), "\\u%04x", c);
          out += b;
        } else {
          out.push_back(static_cast<char>(c));
        }
    }
  }
  out.push_back('"');
}

bool write_json_value(const Json& v, int depth, std::string& out) {
  if (depth > kSidecarMaxValueDepth) return false;
  switch (v.type) {
    case Json::Type::Null: out += "null"; return true;
    case Json::Type::Bool: out += v.boolean ? "true" : "false"; return true;
    case Json::Type::Number: {
      if (v.number_is_uint) {
        out += std::to_string(v.uint_value);
        return true;
      }
      if (!std::isfinite(v.number)) return false;
      char buf[64];
      auto res = std::to_chars(buf, buf + sizeof(buf), v.number);
      if (res.ec != std::errc()) return false;
      out.append(buf, res.ptr);
      return true;
    }
    case Json::Type::String: write_json_string(v.string, out); return true;
    case Json::Type::Array: {
      out.push_back('[');
      for (size_t i = 0; i < v.array.size(); ++i) {
        if (i) out.push_back(',');
        if (!write_json_value(v.array[i], depth + 1, out)) return false;
      }
      out.push_back(']');
      return true;
    }
    case Json::Type::Object: {
      // Canonical object key order so checksum is independent of input order.
      std::vector<const std::pair<std::string, Json>*> items;
      items.reserve(v.object.size());
      for (const auto& kv : v.object) items.push_back(&kv);
      std::sort(items.begin(), items.end(), [](const auto* a, const auto* b) { return a->first < b->first; });
      out.push_back('{');
      for (size_t i = 0; i < items.size(); ++i) {
        if (i) out.push_back(',');
        write_json_string(items[i]->first, out);
        out.push_back(':');
        if (!write_json_value(items[i]->second, depth + 1, out)) return false;
      }
      out.push_back('}');
      return true;
    }
  }
  return false;
}

bool canonical_value(const std::string& input, std::string* canonical, std::string* err) {
  if (input.size() > kSidecarMaxValueBytes) {
    if (err) *err = "value exceeds " + std::to_string(kSidecarMaxValueBytes) + " bytes";
    return false;
  }
  Json parsed;
  std::string perr;
  if (!gt::mod::tables::parse_json(input, &parsed, &perr)) {
    if (err) *err = "invalid JSON value: " + perr;
    return false;
  }
  std::string out;
  if (!write_json_value(parsed, 0, out)) {
    if (err) *err = "unsupported JSON value (depth/size)";
    return false;
  }
  if (out.size() > kSidecarMaxValueBytes) {
    if (err) *err = "canonical value exceeds byte limit";
    return false;
  }
  *canonical = std::move(out);
  return true;
}

void sort_records(std::vector<SaveRecord>* recs) {
  std::sort(recs->begin(), recs->end(), [](const SaveRecord& a, const SaveRecord& b) {
    if (a.ns != b.ns) return a.ns < b.ns;
    return a.key < b.key;
  });
}

bool build_payload(const std::string& save_uuid,
                   std::vector<SaveRecord> recs,
                   std::string* payload,
                   std::string* err) {
  sort_records(&recs);
  size_t total_value = 0;
  std::set<std::pair<std::string, std::string>> seen;
  std::string out;
  out.reserve(256);
  out += "{\"format\":\"";
  out += kSidecarFormat;
  out += "\",\"version\":";
  out += std::to_string(kSidecarVersion);
  out += ",\"save_uuid\":";
  write_json_string(save_uuid, out);
  out += ",\"records\":[";
  for (size_t i = 0; i < recs.size(); ++i) {
    const auto& r = recs[i];
    if (!valid_key(r.ns) || !valid_key(r.key)) {
      if (err) *err = "invalid record namespace/key";
      return false;
    }
    if (!seen.insert({r.ns, r.key}).second) {
      if (err) *err = "duplicate record " + r.ns + "/" + r.key;
      return false;
    }
    std::string canon;
    if (!canonical_value(r.value_json, &canon, err)) return false;
    total_value += canon.size();
    if (total_value > kSidecarMaxTotalValueBytes) {
      if (err) *err = "total record value bytes exceed limit";
      return false;
    }
    if (i) out.push_back(',');
    out += "{\"namespace\":";
    write_json_string(r.ns, out);
    out += ",\"key\":";
    write_json_string(r.key, out);
    out += ",\"value\":";
    out += canon;
    out.push_back('}');
  }
  out += "]}";
  if (recs.size() > kSidecarMaxRecords) {
    if (err) *err = "record count exceeds limit";
    return false;
  }
  if (out.size() > kSidecarMaxBytes) {
    if (err) *err = "sidecar payload exceeds byte limit";
    return false;
  }
  *payload = std::move(out);
  return true;
}

bool write_atomic(const fs::path& path, const std::string& bytes, std::string* err) {
  std::error_code ec;
  fs::path parent = path.parent_path();
  if (!parent.empty()) {
    fs::create_directories(parent, ec);
    if (ec) {
      if (err) *err = "cannot create sidecar directory: " + ec.message();
      return false;
    }
  }
  static std::atomic<unsigned long long> counter{0};
  unsigned long long n = counter.fetch_add(1, std::memory_order_relaxed) + 1;
  fs::path tmp = path;
  tmp += ".tmp." + std::to_string(static_cast<long long>(
#ifdef _WIN32
                       _getpid()
#else
                       ::getpid()
#endif
                       )) + "." + std::to_string(n);
#ifdef _WIN32
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out) {
      if (err) *err = "cannot open sidecar temp file";
      return false;
    }
    out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    out.flush();
    if (!out) {
      if (err) *err = "cannot write sidecar temp file";
      fs::remove(tmp);
      return false;
    }
  }
  if (!MoveFileExW(tmp.wstring().c_str(), path.wstring().c_str(),
                   MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
    if (err) *err = "cannot replace sidecar file";
    fs::remove(tmp);
    return false;
  }
  return true;
#else
  int fd = ::open(tmp.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd < 0) {
    if (err) *err = "cannot open sidecar temp file: " + std::string(std::strerror(errno));
    return false;
  }
  size_t off = 0;
  while (off < bytes.size()) {
    ssize_t w = ::write(fd, bytes.data() + off, bytes.size() - off);
    if (w < 0) {
      if (errno == EINTR) continue;
      if (err) *err = "cannot write sidecar temp file: " + std::string(std::strerror(errno));
      ::close(fd);
      ::unlink(tmp.c_str());
      return false;
    }
    off += static_cast<size_t>(w);
  }
  if (::fsync(fd) != 0) {
    if (err) *err = "cannot fsync sidecar temp file: " + std::string(std::strerror(errno));
    ::close(fd);
    ::unlink(tmp.c_str());
    return false;
  }
  ::close(fd);
  if (::rename(tmp.c_str(), path.c_str()) != 0) {
    if (err) *err = "cannot rename sidecar into place: " + std::string(std::strerror(errno));
    ::unlink(tmp.c_str());
    return false;
  }
  return true;
#endif
}

bool precheck_json_depth(std::string_view text, int max_depth) {
  int depth = 0;
  bool in_string = false;
  bool escape = false;
  for (unsigned char c : text) {
    if (in_string) {
      if (escape) escape = false;
      else if (c == '\\') escape = true;
      else if (c == '"') in_string = false;
      continue;
    }
    if (c == '"') in_string = true;
    else if (c == '{' || c == '[') {
      if (++depth > max_depth) return false;
    } else if (c == '}' || c == ']') {
      if (--depth < 0) return false;
    }
  }
  return true;
}

bool read_whole_file(const fs::path& path, size_t max_bytes, std::string* out, std::string* err, const char* too_large_code, std::string* code) {
  std::error_code ec;
  auto sz = fs::file_size(path, ec);
  if (ec) {
    if (err) *err = "cannot stat sidecar: " + ec.message();
    if (code) *code = "extended_save_io";
    return false;
  }
  if (sz > max_bytes) {
    if (err) *err = "sidecar exceeds " + std::to_string(max_bytes) + " bytes";
    if (code) *code = too_large_code;
    return false;
  }
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    if (err) *err = "cannot open sidecar";
    if (code) *code = "extended_save_io";
    return false;
  }
  out->resize(static_cast<size_t>(sz));
  if (sz > 0) in.read(out->data(), static_cast<std::streamsize>(sz));
  if (!in && !in.eof()) {
    if (err) *err = "cannot read sidecar";
    if (code) *code = "extended_save_io";
    return false;
  }
  if (static_cast<size_t>(in.gcount()) != static_cast<size_t>(sz)) {
    if (err) *err = "truncated sidecar";
    if (code) *code = "extended_save_corrupt";
    return false;
  }
  return true;
}

}  // namespace

std::string ExtendedSave::sha256_hex(std::string_view bytes) {
  Sha256 h;
  h.update(reinterpret_cast<const uint8_t*>(bytes.data()), bytes.size());
  return h.hex();
}

ExtendedSave::ExtendedSave(fs::path sidecar_path, fs::path vanilla_save_path)
    : sidecar_path_(std::move(sidecar_path)), vanilla_save_path_(std::move(vanilla_save_path)) {}

void ExtendedSave::set_paths(fs::path sidecar_path, fs::path vanilla_save_path) {
  sidecar_path_ = std::move(sidecar_path);
  vanilla_save_path_ = std::move(vanilla_save_path);
}

bool ExtendedSave::bind_to_vanilla_save(std::string* error_code, std::string* error_message) {
  return bind_to_vanilla_save(vanilla_save_path_, error_code, error_message);
}

bool ExtendedSave::bind_to_vanilla_save(const fs::path& vanilla_save_path,
                                        std::string* error_code,
                                        std::string* error_message) {
  if (vanilla_save_path.empty()) {
    set_error(error_code, error_message, "extended_save_io", "no vanilla save path configured");
    return false;
  }
  std::ifstream in(vanilla_save_path, std::ios::binary);
  if (!in) {
    set_error(error_code, error_message, "extended_save_io",
              "cannot read vanilla save: " + vanilla_save_path.string());
    return false;
  }
  Sha256 h;
  char buf[16384];
  while (in) {
    in.read(buf, sizeof(buf));
    std::streamsize n = in.gcount();
    if (n > 0) h.update(reinterpret_cast<const uint8_t*>(buf), static_cast<size_t>(n));
  }
  if (!in.eof()) {
    set_error(error_code, error_message, "extended_save_io",
              "error reading vanilla save: " + vanilla_save_path.string());
    return false;
  }
  vanilla_save_path_ = vanilla_save_path;
  save_uuid_ = "sha256:" + h.hex();
  return true;
}

void ExtendedSave::set_save_uuid(std::string uuid) { save_uuid_ = std::move(uuid); }

void ExtendedSave::clear() {
  records_.clear();
  present_ = false;
}

bool ExtendedSave::put(const std::string& ns,
                       const std::string& key,
                       std::string value_json,
                       std::string* error_code,
                       std::string* error_message) {
  if (!valid_key(ns) || !valid_key(key)) {
    set_error(error_code, error_message, "extended_save_invalid", "invalid namespace/key");
    return false;
  }
  std::string canon;
  std::string err;
  if (!canonical_value(value_json, &canon, &err)) {
    const char* code = err.find("exceeds") != std::string::npos || err.find("byte limit") != std::string::npos
                           ? "extended_save_limit"
                           : "extended_save_invalid";
    set_error(error_code, error_message, code, err);
    return false;
  }
  auto pos = std::lower_bound(records_.begin(), records_.end(), std::pair<std::string, std::string>{ns, key},
                              [](const SaveRecord& r, const std::pair<std::string, std::string>& k) {
                                if (r.ns != k.first) return r.ns < k.first;
                                return r.key < k.second;
                              });
  const bool exists = pos != records_.end() && pos->ns == ns && pos->key == key;
  size_t total = canon.size();
  for (const auto& r : records_) {
    if (!(exists && r.ns == ns && r.key == key)) total += r.value_json.size();
  }
  if (total > kSidecarMaxTotalValueBytes) {
    set_error(error_code, error_message, "extended_save_limit", "total record value bytes exceed limit");
    return false;
  }
  if (exists) {
    pos->value_json = std::move(canon);
  } else {
    if (records_.size() >= kSidecarMaxRecords) {
      set_error(error_code, error_message, "extended_save_limit", "record count limit reached");
      return false;
    }
    records_.insert(pos, SaveRecord{ns, key, std::move(canon)});
  }
  return true;
}

bool ExtendedSave::get(const std::string& ns, const std::string& key, std::string* value_json) const {
  for (const auto& r : records_) {
    if (r.ns == ns && r.key == key) {
      if (value_json) *value_json = r.value_json;
      return true;
    }
  }
  return false;
}

bool ExtendedSave::erase(const std::string& ns, const std::string& key) {
  for (auto it = records_.begin(); it != records_.end(); ++it) {
    if (it->ns == ns && it->key == key) {
      records_.erase(it);
      return true;
    }
  }
  return false;
}

std::vector<SaveRecord> ExtendedSave::records() const {
  std::vector<SaveRecord> out = records_;
  sort_records(&out);
  return out;
}

std::vector<std::string> ExtendedSave::keys(const std::string& ns) const {
  std::vector<std::string> out;
  for (const auto& r : records_) {
    if (r.ns == ns) out.push_back(r.key);
  }
  std::sort(out.begin(), out.end());
  return out;
}

bool ExtendedSave::load(bool mods_enabled, std::string* error_code, std::string* error_message) {
  std::vector<SaveRecord> recs;
  bool present = false;
  if (!load_file(sidecar_path_, save_uuid_, mods_enabled, &recs, &present, error_code, error_message)) {
    return false;
  }
  records_ = std::move(recs);
  present_ = present;
  return true;
}

bool ExtendedSave::load_file(const fs::path& sidecar_path,
                             const std::string& expected_save_uuid,
                             bool mods_enabled,
                             std::vector<SaveRecord>* out_records,
                             bool* out_present,
                             std::string* error_code,
                             std::string* error_message) {
  auto fail = [&](const char* code, const std::string& msg) {
    set_error(error_code, error_message, code, msg);
    return false;
  };
  if (!out_records || !out_present) return fail("extended_save_invalid", "null output");
  out_records->clear();
  *out_present = false;
  if (!mods_enabled) {
    // Sidecar is ignored unless mods are enabled; vanilla load continues.
    return true;
  }
  std::error_code ec;
  if (!fs::exists(sidecar_path, ec)) {
    if (ec) return fail("extended_save_io", "cannot check sidecar: " + ec.message());
    return true;
  }
  std::string bytes;
  std::string err;
  std::string code;
  if (!read_whole_file(sidecar_path, kSidecarMaxBytes, &bytes, &err, "extended_save_too_large", &code)) {
    return fail(code.empty() ? "extended_save_io" : code.c_str(), err);
  }
  if (!precheck_json_depth(bytes, 64)) {
    return fail("extended_save_corrupt", "sidecar JSON nesting too deep");
  }
  Json root;
  std::string perr;
  if (!gt::mod::tables::parse_json(bytes, &root, &perr)) {
    return fail("extended_save_corrupt", "invalid sidecar JSON: " + perr);
  }
  if (!root.is_object()) return fail("extended_save_corrupt", "sidecar root must be an object");
  // Reject unknown properties for a strict persisted format.
  for (const auto& kv : root.object) {
    const auto& k = kv.first;
    if (k != "format" && k != "version" && k != "save_uuid" && k != "records" && k != "checksum") {
      return fail("extended_save_corrupt", "unknown sidecar field: " + k);
    }
  }
  const Json* format = root.get("format");
  if (!format || !format->is_string()) return fail("extended_save_corrupt", "missing format");
  if (format->string != kSidecarFormat) {
    return fail(format->string.rfind("gt.extsave", 0) == 0 ? "extended_save_version" : "extended_save_corrupt",
                "unsupported sidecar format: " + format->string);
  }
  const Json* version = root.get("version");
  bool vok = false;
  uint64_t ver = version ? gt::mod::tables::json_uint(*version, &vok) : 0;
  if (!version || !vok) return fail("extended_save_corrupt", "missing/invalid version");
  if (ver != kSidecarVersion) return fail("extended_save_version", "unsupported sidecar version");
  const Json* uuid = root.get("save_uuid");
  if (!uuid || !uuid->is_string()) return fail("extended_save_corrupt", "missing save_uuid");
  const Json* checksum = root.get("checksum");
  if (!checksum || !checksum->is_string()) return fail("extended_save_corrupt", "missing checksum");
  const Json* records = root.get("records");
  if (!records || !records->is_array()) return fail("extended_save_corrupt", "missing records array");
  if (records->array.size() > kSidecarMaxRecords) {
    return fail("extended_save_limit", "sidecar record count exceeds limit");
  }
  std::vector<SaveRecord> recs;
  recs.reserve(records->array.size());
  std::set<std::pair<std::string, std::string>> seen;
  size_t total_value = 0;
  for (const auto& item : records->array) {
    if (!item.is_object()) return fail("extended_save_corrupt", "record must be an object");
    for (const auto& kv : item.object) {
      if (kv.first != "namespace" && kv.first != "key" && kv.first != "value") {
        return fail("extended_save_corrupt", "unknown record field: " + kv.first);
      }
    }
    const Json* ns = item.get("namespace");
    const Json* key = item.get("key");
    const Json* value = item.get("value");
    if (!ns || !ns->is_string() || !key || !key->is_string() || !value) {
      return fail("extended_save_corrupt", "record missing namespace/key/value");
    }
    if (!valid_key(ns->string) || !valid_key(key->string)) {
      return fail("extended_save_corrupt", "invalid record namespace/key");
    }
    std::string canon;
    if (!write_json_value(*value, 0, canon) || canon.size() > kSidecarMaxValueBytes) {
      return fail("extended_save_corrupt", "invalid/oversized record value");
    }
    total_value += canon.size();
    if (total_value > kSidecarMaxTotalValueBytes) {
      return fail("extended_save_limit", "sidecar total record bytes exceed limit");
    }
    if (!seen.insert({ns->string, key->string}).second) {
      return fail("extended_save_corrupt", "duplicate sidecar record");
    }
    recs.push_back(SaveRecord{ns->string, key->string, canon});
  }
  std::string payload;
  std::string build_err;
  if (!build_payload(uuid->string, recs, &payload, &build_err)) {
    return fail("extended_save_corrupt", build_err);
  }
  std::string expected_checksum = "sha256:" + sha256_hex(payload);
  if (checksum->string != expected_checksum) {
    return fail("extended_save_checksum", "sidecar checksum mismatch");
  }
  if (!expected_save_uuid.empty() && uuid->string != expected_save_uuid) {
    return fail("extended_save_uuid_mismatch", "sidecar save_uuid does not match the bound save");
  }
  sort_records(&recs);
  *out_records = std::move(recs);
  *out_present = true;
  return true;
}

bool ExtendedSave::save(bool mods_enabled, std::string* error_code, std::string* error_message) {
  auto fail = [&](const char* code, const std::string& msg) {
    set_error(error_code, error_message, code, msg);
    return false;
  };
  if (!mods_enabled) {
    // No mods => never create a sidecar; vanilla save bytes are untouched.
    return true;
  }
  if (save_uuid_.empty()) {
    return fail("extended_save_unbound", "sidecar is not bound to a save_uuid/vanilla save");
  }
  std::string payload;
  std::string err;
  if (!build_payload(save_uuid_, records_, &payload, &err)) {
    const char* code = err.find("exceeds") != std::string::npos || err.find("limit") != std::string::npos
                           ? "extended_save_limit"
                           : "extended_save_invalid";
    return fail(code, err);
  }
  std::string checksum = "sha256:" + sha256_hex(payload);
  // payload ends with '}'; append checksum as the final field.
  std::string full = payload.substr(0, payload.size() - 1);
  full += ",\"checksum\":\"";
  full += checksum;
  full += "\"}";
  if (full.size() > kSidecarMaxBytes) {
    return fail("extended_save_too_large", "sidecar file exceeds byte limit");
  }
  if (!write_atomic(sidecar_path_, full, &err)) {
    return fail("extended_save_io", err);
  }
  present_ = true;
  return true;
}

}  // namespace gt::save
