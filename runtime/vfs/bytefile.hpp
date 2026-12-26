// GT native runtime: random-access byte file abstraction (M2 contract).
// MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include <cstdint>

namespace gt::vfs {

// Random-access byte source. Offsets are absolute from the start of the file.
// read() returns the number of bytes actually copied (short only at EOF).
// Read-only implementations ignore write()/flush().
class ByteFile {
 public:
  virtual ~ByteFile() = default;
  virtual uint64_t size() const = 0;
  virtual uint64_t read(uint64_t off, void* dst, uint64_t len) = 0;
  virtual uint64_t write(uint64_t off, const void* src, uint64_t len) {
    (void)off;
    (void)src;
    (void)len;
    return 0;
  }
  virtual void flush() {}
};

}  // namespace gt::vfs
