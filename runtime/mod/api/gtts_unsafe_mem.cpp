// gtts:unsafe/mem live implementation: typed reads/writes inside declared
// ranges only; public values are ints and lowercase hex text. MIT licensed.
#include "mod/api/gtts_unsafe.hpp"

namespace gtts {

bool mem_valid_range_name(std::string_view name) {
  if (name.empty() || name.size() > 32) return false;
  char first = name[0];
  if (!((first >= 'a' && first <= 'z') || (first >= '0' && first <= '9'))) return false;
  for (size_t i = 1; i < name.size(); ++i) {
    char c = name[i];
    bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '.' || c == '-';
    if (!ok) return false;
  }
  return true;
}

namespace {

bool valid_range_name(std::string_view name) { return mem_valid_range_name(name); }

std::string hex_bytes(const uint8_t* data, size_t length) {
  static const char kHex[] = "0123456789abcdef";
  std::string out;
  out.reserve(length * 2);
  for (size_t i = 0; i < length; ++i) {
    out.push_back(kHex[(data[i] >> 4) & 0xf]);
    out.push_back(kHex[data[i] & 0xf]);
  }
  return out;
}

}  // namespace

Result call_mem_read_int(IUnsafeMem& mem, std::string_view range, int offset, int* out) {
  if (!valid_range_name(range)) {
    return Result::fail("invalid_range", "range must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  return mem.read_int(range, offset, out);
}

Result call_mem_write_int(IUnsafeMem& mem, std::string_view range, int offset, int value) {
  if (!valid_range_name(range)) {
    return Result::fail("invalid_range", "range must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  return mem.write_int(range, offset, value);
}

Result call_mem_read_bytes(IUnsafeMem& mem, std::string_view range, int offset, int length,
                           std::string* out) {
  if (!valid_range_name(range)) {
    return Result::fail("invalid_range", "range must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  return mem.read_bytes(range, offset, length, out);
}

bool MemCore::add_range(MemRange range) {
  if (!mem_valid_range_name(range.name)) return false;
  if (range.data == nullptr || range.size == 0 || range.size > kMemMaxRangeBytes) return false;
  if (find_range(range.name)) return false;
  ranges_.push_back(std::move(range));
  return true;
}

MemRange* MemCore::find_range(std::string_view name) {
  for (auto& range : ranges_) {
    if (range.name == name) return &range;
  }
  return nullptr;
}

Result MemCore::read_int(std::string_view range_name, int offset, int* out) {
  if (!permission_granted_) return Result::fail("denied", "the mod does not have the mem permission");
  MemRange* range = find_range(range_name);
  if (!range) return Result::fail("unknown_range", "unknown memory range: " + std::string(range_name));
  if (!range->readable) return Result::fail("denied", "memory range is not readable: " + range->name);
  if (offset % 4 != 0) {
    return Result::fail("misaligned", "offset must be 4-byte aligned: " + std::to_string(offset));
  }
  if (offset < 0 || static_cast<size_t>(offset) + 4 > range->size) {
    return Result::fail("out_of_range", "read outside range: " + std::to_string(offset));
  }
  const uint8_t* p = range->data + offset;
  const uint32_t bits = static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
                        (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
  if (out) *out = static_cast<int32_t>(bits);
  return Result::success();
}

Result MemCore::write_int(std::string_view range_name, int offset, int value) {
  if (!permission_granted_) return Result::fail("denied", "the mod does not have the mem permission");
  MemRange* range = find_range(range_name);
  if (!range) return Result::fail("unknown_range", "unknown memory range: " + std::string(range_name));
  if (!range->writable) return Result::fail("denied", "memory range is not writable: " + range->name);
  if (offset % 4 != 0) {
    return Result::fail("misaligned", "offset must be 4-byte aligned: " + std::to_string(offset));
  }
  if (offset < 0 || static_cast<size_t>(offset) + 4 > range->size) {
    return Result::fail("out_of_range", "write outside range: " + std::to_string(offset));
  }
  const uint32_t bits = static_cast<uint32_t>(value);
  uint8_t* p = range->data + offset;
  p[0] = static_cast<uint8_t>(bits & 0xff);
  p[1] = static_cast<uint8_t>((bits >> 8) & 0xff);
  p[2] = static_cast<uint8_t>((bits >> 16) & 0xff);
  p[3] = static_cast<uint8_t>((bits >> 24) & 0xff);
  return Result::success();
}

Result MemCore::read_bytes(std::string_view range_name, int offset, int length, std::string* out) {
  if (!permission_granted_) return Result::fail("denied", "the mod does not have the mem permission");
  MemRange* range = find_range(range_name);
  if (!range) return Result::fail("unknown_range", "unknown memory range: " + std::string(range_name));
  if (!range->readable) return Result::fail("denied", "memory range is not readable: " + range->name);
  if (length < 1 || static_cast<size_t>(length) > kMemMaxBytesPerRead) {
    return Result::fail("out_of_range", "length must be 1 to 256");
  }
  if (offset < 0 || static_cast<size_t>(offset) + static_cast<size_t>(length) > range->size) {
    return Result::fail("out_of_range", "byte read outside range");
  }
  if (out) *out = hex_bytes(range->data + offset, static_cast<size_t>(length));
  return Result::success();
}

}  // namespace gtts
