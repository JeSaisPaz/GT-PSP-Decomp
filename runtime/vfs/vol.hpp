// GT native runtime: GT.VOL reader and synthetic modded volume view.
// MIT licensed; see THIRD_PARTY.md / LICENSE. Format: tools/vol/gtvol.py.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "bytefile.hpp"

namespace gt::vfs {

constexpr uint32_t kVolMagic = 0x71D319F3u;
constexpr uint32_t kVolBlock = 0x800u;
constexpr uint32_t kVolCompressedMagic = 0xFFF7EEC5u;

// 256-byte substitution table (header, TOC, and XOR keystream).
extern const uint8_t kVolSbox[256];

struct VolHeader {
  uint32_t deadbeef = 0;
  uint32_t serial_date = 0;
  uint32_t reserved = 0;
  uint32_t toc_block = 0;
  uint32_t data_block = 0;
  uint32_t folder_count = 0;
  uint32_t toc_length = 0;
  uint32_t total_chunks = 0;
  uint64_t toc_offset = 0;
  uint64_t data_offset = 0;
  uint64_t total_data_size = 0;
};

struct VolEntry {
  std::string path;      // volume path without leading '/'
  uint64_t offset = 0;   // bytes from data_offset
  bool compressed = false;
  uint64_t csize = 0;
  uint64_t usize = 0;
};

class Volume {
 public:
  // Throws std::runtime_error on malformed volume data.
  static std::unique_ptr<Volume> load(ByteFile& file);

  ~Volume();
  Volume(const Volume&) = delete;
  Volume& operator=(const Volume&) = delete;

  const VolHeader& header() const { return header_; }
  const std::vector<VolEntry>& entries() const { return entries_; }
  const std::vector<std::string>& dirs() const { return dirs_; }
  const VolEntry* find(std::string_view path) const;
  // Decodes an entry (XOR + optional raw DEFLATE) into out.
  bool read_entry(const VolEntry& entry, ByteFile& file, std::vector<uint8_t>& out) const;

 private:
  Volume() = default;
  VolHeader header_;
  std::vector<VolEntry> entries_;
  std::vector<std::string> dirs_;
  std::vector<std::string> walk_pages_;
  std::unordered_map<std::string, size_t> index_;
};

struct VolOverride {
  std::string path;                  // path inside the volume, '/' separated
  std::filesystem::path host_file;   // host file providing the new bytes
  // Optional in-memory bytes (generated merged table patches); takes precedence
  // over host_file when set.
  std::shared_ptr<const std::vector<uint8_t>> bytes;
  bool aside = false;  // its data is in the volume, but the table does not name it: VolView::aside()
  // In place of the bytes: the `size` bytes of the file, made when they are first read. Stored unpacked. One that is
  // `aside` takes no room in the volume until it is looked up and is held only while it is among the last kMadeFiles
  // looked up, so that thousands of them cost neither memory nor the volume's 4 GiB; another is made once and kept.
  std::function<std::vector<uint8_t>()> make;
  uint32_t size = 0;
  std::string same_as;  // in place of all these: this file of the volume answers to `path` too, for aside()
};

// Made files held at a time; the least recently looked up gives way. The game has at most 32 files open.
inline constexpr size_t kMadeFiles = 128;

// Synthetic GT.VOL file: same format, overridden/added entries point at
// appended (re-encoded) data; untouched ranges map to the original file.
class VolView : public ByteFile {
 public:
  // With no overrides this returns a byte-identical passthrough of original.
  static std::shared_ptr<VolView> build(std::shared_ptr<ByteFile> original,
                                        const std::vector<VolOverride>& overrides,
                                        bool force_rebuild = false);

  uint64_t size() const override;
  uint64_t read(uint64_t off, void* dst, uint64_t len) override;

  bool is_passthrough() const { return passthrough_; }
  size_t override_count() const { return override_count_; }
  // An aside file; the entry of one of `make` stands until kMadeFiles others have been looked up.
  const VolEntry* aside(std::string_view path);
  // A new or changed file beside the table while the game runs (a mod read again): its data goes behind all there is,
  // so that nothing already found moves. False for a passthrough view or past 4 GiB. The old data stays.
  bool put_aside(std::string_view path, const std::vector<uint8_t>& data);

  ~VolView() override = default;

 private:
  struct Segment {
    uint64_t begin = 0;
    uint64_t end = 0;
    std::shared_ptr<std::vector<uint8_t>> buffer;  // null => original, or not made yet
    std::function<std::vector<uint8_t>()> make;    // what fills the buffer
    uint64_t from = 0;                             // of the original: where the segment begins in it
  };

  VolView() = default;
  bool read_from_original(uint64_t off, void* dst, uint64_t len) const;

  std::shared_ptr<ByteFile> original_;
  std::vector<Segment> segments_;
  uint64_t size_ = 0;
  bool passthrough_ = false;
  std::map<std::string, VolEntry, std::less<>> aside_;  // by the path in lower case
  struct Lazy {
    std::function<std::vector<uint8_t>()> make;
    uint32_t size = 0;
  };
  std::map<std::string, Lazy, std::less<>> lazy_;  // the same
  // The room behind the volume where made files are put.
  struct Made {
    std::string path;
    uint64_t used = 0;
    const Lazy* lazy = nullptr;
    std::vector<uint8_t> data;  // as the volume holds it; empty until it is read
    VolEntry entry;
  };
  std::vector<Made> made_;
  uint64_t made_begin_ = 0, made_room_ = 0, made_offset_ = 0;  // where made file 0 lies, and its entry's offset
  uint64_t uses_ = 0;
  uint64_t data_start_ = 0, shift_ = 0;  // where entries count from, and how far the data moved
  size_t override_count_ = 0;
};

}  // namespace gt::vfs
