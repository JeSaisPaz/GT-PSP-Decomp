// GT native runtime: GT.VOL reader and synthetic modded volume view.
// MIT licensed; see THIRD_PARTY.md / LICENSE. Own code: format from
// tools/vol/gtvol.py.
#include "vol.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <fstream>
#include <functional>
#include <map>
#include <stdexcept>
#include <unordered_set>

#include <zlib.h>

namespace gt::vfs {

const uint8_t kVolSbox[256] = {
    0x00, 0x06, 0x86, 0x57, 0x97, 0x69, 0x6C, 0xB5, 0xBD, 0xD6, 0xBE, 0x34, 0xC2, 0x35, 0xCE, 0xFA,
    0x0E, 0x7E, 0x2F, 0xD0, 0x9A, 0x8E, 0xB4, 0x82, 0x25, 0x58, 0x1F, 0x6D, 0x90, 0xF5, 0x8B, 0xA5,
    0xE5, 0x96, 0x56, 0xFF, 0x3B, 0x2B, 0x6B, 0xAE, 0x98, 0x32, 0x2D, 0x60, 0x45, 0xFE, 0x81, 0xA7,
    0xEC, 0x1B, 0xDA, 0xC9, 0xDC, 0x3C, 0x52, 0xF9, 0x7B, 0x04, 0x63, 0xC6, 0xDB, 0xCA, 0x1C, 0x3D,
    0xD1, 0x7A, 0xFD, 0x6F, 0xF1, 0xCD, 0x9C, 0x4D, 0x78, 0x74, 0x0D, 0x40, 0x51, 0x8D, 0x64, 0x5C,
    0xCB, 0x49, 0xF8, 0x39, 0x24, 0x30, 0x3A, 0xE2, 0x22, 0x61, 0xA4, 0x89, 0x09, 0x65, 0xAD, 0x1D,
    0xEF, 0x4E, 0xC8, 0xB8, 0x10, 0xA2, 0xDF, 0x0F, 0xFB, 0x66, 0x54, 0xA6, 0x1E, 0x11, 0x73, 0x62,
    0x13, 0x21, 0x46, 0xB9, 0x33, 0x9D, 0x88, 0xB2, 0xE3, 0x37, 0x0C, 0x4F, 0x84, 0x3E, 0xF0, 0x16,
    0x70, 0x36, 0xDE, 0x8A, 0x1A, 0xEE, 0x28, 0xBC, 0x9F, 0x05, 0x80, 0x67, 0x4A, 0x7C, 0xE0, 0x53,
    0x2E, 0xE7, 0xA3, 0x6A, 0xFC, 0x03, 0x41, 0x6E, 0xD8, 0x14, 0x38, 0xBB, 0xF6, 0xEB, 0x19, 0xAC,
    0x48, 0xD4, 0x27, 0x44, 0xC4, 0x08, 0x95, 0x07, 0x43, 0xD5, 0x18, 0x26, 0xF4, 0x20, 0x75, 0x77,
    0xC0, 0xA1, 0x99, 0x0B, 0xC3, 0x85, 0xE1, 0xBA, 0x4C, 0xB3, 0x9B, 0x47, 0x23, 0xAF, 0x8C, 0x72,
    0x68, 0xA8, 0xCC, 0xC7, 0xAB, 0x5F, 0x5D, 0x93, 0x3F, 0x5E, 0x87, 0x9E, 0xCF, 0xD7, 0xB0, 0x4B,
    0x76, 0xD9, 0x71, 0x31, 0xB6, 0x7D, 0x50, 0x0A, 0x5B, 0xE8, 0x83, 0x2A, 0xB7, 0x7F, 0xDD, 0x59,
    0xC5, 0x79, 0x5A, 0xF7, 0xA9, 0xE9, 0xD2, 0xED, 0xE6, 0xBF, 0xF3, 0xB1, 0x29, 0x01, 0x12, 0xAA,
    0x91, 0x92, 0xF2, 0x15, 0xE4, 0xD3, 0x17, 0x42, 0x02, 0xA0, 0x8F, 0xC1, 0x2C, 0x94, 0x55, 0xEA,
};

namespace {

uint32_t read_u32(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

void write_u32(uint8_t* p, uint32_t v) {
  p[0] = static_cast<uint8_t>(v);
  p[1] = static_cast<uint8_t>(v >> 8);
  p[2] = static_cast<uint8_t>(v >> 16);
  p[3] = static_cast<uint8_t>(v >> 24);
}

void xor_in_place(std::vector<uint8_t>& data, uint64_t abs_offset) {
  for (size_t i = 0; i < data.size(); ++i) {
    data[i] ^= kVolSbox[(abs_offset + i) & 0xFFu];
  }
}

bool read_varint(const std::vector<uint8_t>& buf, size_t limit, size_t& pos, uint64_t& value) {
  if (pos >= limit) return false;
  uint8_t b = buf[pos++];
  uint64_t v = b & 0x7Fu;
  while (b & 0x80u) {
    if (pos >= limit) return false;
    v = (v + 1) << 7;
    b = buf[pos++];
    v += b & 0x7Fu;
  }
  value = v;
  return true;
}

size_t varint_size(uint64_t v) {
  size_t n = 1;
  while (v >= 128u) {
    v = (v >> 7) - 1;
    ++n;
  }
  return n;
}

void write_varint(uint64_t v, std::vector<uint8_t>& out) {
  if (v < 128u) {
    out.push_back(static_cast<uint8_t>(v));
    return;
  }
  std::vector<uint8_t> digits;
  while (v >= 128u) {
    digits.push_back(static_cast<uint8_t>(v & 0x7Fu));
    v = (v >> 7) - 1;
  }
  digits.push_back(static_cast<uint8_t>(v));
  for (size_t i = digits.size(); i-- > 0;) {
    uint8_t byte = digits[i];
    if (i != 0) byte |= 0x80u;
    out.push_back(byte);
  }
}

std::string lower_ascii(std::string_view s) {
  std::string out;
  out.reserve(s.size());
  for (char c : s) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    out.push_back(c);
  }
  return out;
}

uint64_t align_up(uint64_t v, uint64_t a) { return (v + a - 1) / a * a; }

bool deflate_raw(const std::vector<uint8_t>& in, std::vector<uint8_t>& out) {
  z_stream zs{};
  if (deflateInit2(&zs, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -15, 8, Z_DEFAULT_STRATEGY) != Z_OK) {
    return false;
  }
  out.clear();
  std::vector<uint8_t> chunk(65536);
  zs.next_in = const_cast<Bytef*>(reinterpret_cast<const Bytef*>(in.data()));
  zs.avail_in = static_cast<uInt>(in.size());
  int ret = Z_OK;
  while (true) {
    zs.next_out = chunk.data();
    zs.avail_out = static_cast<uInt>(chunk.size());
    ret = deflate(&zs, Z_FINISH);
    if (ret != Z_OK && ret != Z_STREAM_END) {
      deflateEnd(&zs);
      return false;
    }
    out.insert(out.end(), chunk.begin(), chunk.begin() + (chunk.size() - zs.avail_out));
    if (ret == Z_STREAM_END) break;
  }
  deflateEnd(&zs);
  return ret == Z_STREAM_END;
}

bool inflate_raw(const uint8_t* in, size_t in_len, uint64_t expected, std::vector<uint8_t>& out) {
  z_stream zs{};
  if (inflateInit2(&zs, -15) != Z_OK) return false;
  std::vector<uint8_t> tmp(static_cast<size_t>(expected) > 0 ? static_cast<size_t>(expected) : 1);
  zs.next_in = const_cast<Bytef*>(in);
  zs.avail_in = static_cast<uInt>(in_len);
  zs.next_out = tmp.data();
  zs.avail_out = static_cast<uInt>(tmp.size());
  int ret = Z_OK;
  while (true) {
    ret = inflate(&zs, Z_FINISH);
    if (ret == Z_STREAM_END) break;
    if (ret == Z_OK && zs.avail_out != 0) continue;
    inflateEnd(&zs);
    return false;
  }
  const size_t produced = static_cast<size_t>(zs.total_out);
  const bool consumed = zs.avail_in == 0;
  inflateEnd(&zs);
  if (!consumed || produced != expected) return false;
  out.assign(tmp.begin(), tmp.begin() + produced);
  return true;
}

}  // namespace

Volume::~Volume() = default;

std::unique_ptr<Volume> Volume::load(ByteFile& file) {
  auto vol = std::unique_ptr<Volume>(new Volume());
  std::vector<uint8_t> hdr(kVolBlock);
  if (file.read(0, hdr.data(), kVolBlock) != kVolBlock) {
    throw std::runtime_error("GT.VOL: short header block");
  }
  if (read_u32(hdr.data()) != kVolMagic) {
    throw std::runtime_error("GT.VOL: bad magic");
  }
  uint8_t fields[32];
  for (size_t i = 0; i < sizeof(fields); ++i) fields[i] = kVolSbox[hdr[4 + i]];
  VolHeader& h = vol->header_;
  h.deadbeef = read_u32(fields + 0);
  h.serial_date = read_u32(fields + 4);
  h.reserved = read_u32(fields + 8);
  h.toc_block = read_u32(fields + 12);
  h.data_block = read_u32(fields + 16);
  h.folder_count = read_u32(fields + 20);
  h.toc_length = read_u32(fields + 24);
  h.total_chunks = read_u32(fields + 28);
  h.toc_offset = (1ull + h.toc_block) * kVolBlock;
  h.data_offset = (1ull + h.toc_block + h.data_block) * kVolBlock;
  h.total_data_size = static_cast<uint64_t>(h.total_chunks) * 0x10000u;
  if (h.folder_count < 2 || h.toc_length < 2 * h.folder_count) {
    throw std::runtime_error("GT.VOL: bad folder count");
  }
  if (h.toc_offset + h.toc_length > file.size()) {
    throw std::runtime_error("GT.VOL: TOC out of range");
  }
  if (h.toc_length > 0x10000000u) {
    throw std::runtime_error("GT.VOL: TOC too large");
  }
  std::vector<uint8_t> toc(h.toc_length);
  if (file.read(h.toc_offset, toc.data(), toc.size()) != toc.size()) {
    throw std::runtime_error("GT.VOL: short TOC");
  }
  for (uint8_t& b : toc) b = kVolSbox[b];

  std::vector<uint64_t> boundaries(h.folder_count);
  for (uint32_t i = 0; i < h.folder_count; ++i) {
    boundaries[i] = static_cast<uint64_t>(toc[i * 2]) |
                    (static_cast<uint64_t>(toc[i * 2 + 1]) << 8);
  }
  if (boundaries.back() * 0x40u != h.toc_length) {
    throw std::runtime_error("GT.VOL: TOC boundary mismatch");
  }
  std::vector<bool> visited(h.folder_count - 1, false);

  std::function<void(uint32_t, const std::string&)> walk = [&](uint32_t page, const std::string& prefix) {
    if (page >= h.folder_count - 1) throw std::runtime_error("GT.VOL: page out of range");
    if (visited[page]) throw std::runtime_error("GT.VOL: page referenced twice");
    visited[page] = true;
    uint64_t start = boundaries[page] * 0x40u;
    uint64_t end = boundaries[page + 1] * 0x40u;
    if (end > toc.size() || start + 1 >= end) throw std::runtime_error("GT.VOL: bad page span");
    uint32_t val = static_cast<uint32_t>(toc[start]) |
                   ((static_cast<uint32_t>(toc[start + 1]) & 0x0Fu) << 8);
    bool is_index = (val & 1u) != 0;
    uint32_t count = val >> 1;
    size_t pos = static_cast<size_t>(start) + (12u * count + 7u) / 8u;
    const size_t limit = static_cast<size_t>(end);
    if (pos > limit) throw std::runtime_error("GT.VOL: page header overruns");
    if (is_index) {
      for (uint32_t i = 0; i < count; ++i) {
        if (pos >= limit) throw std::runtime_error("GT.VOL: index entry overruns");
        uint8_t hi = toc[pos++];
        uint64_t n = 0;
        if (!read_varint(toc, limit, pos, n) || pos + n + 1 > limit) {
          throw std::runtime_error("GT.VOL: bad index key");
        }
        pos += static_cast<size_t>(n);
        uint8_t lo = toc[pos++];
        walk((static_cast<uint32_t>(hi) << 8) | lo, prefix);
      }
    } else {
      for (uint32_t i = 0; i < count; ++i) {
        if (pos >= limit) throw std::runtime_error("GT.VOL: entry overruns");
        uint8_t hdrb = toc[pos++];
        bool is_dir = (hdrb & 1u) != 0;
        bool compressed = (hdrb & 2u) != 0;
        uint32_t major = hdrb >> 2;
        uint64_t n = 0;
        if (!read_varint(toc, limit, pos, n) || pos + n > limit) {
          throw std::runtime_error("GT.VOL: bad name");
        }
        std::string name(reinterpret_cast<const char*>(toc.data() + pos), static_cast<size_t>(n));
        pos += static_cast<size_t>(n);
        std::string path = prefix.empty() ? name : prefix + "/" + name;
        if (is_dir) {
          if (pos >= limit) throw std::runtime_error("GT.VOL: missing dir low byte");
          uint8_t lo = toc[pos++];
          vol->dirs_.push_back(path);
          walk((major << 8) | lo, path);
        } else {
          uint64_t units = 0;
          if (!read_varint(toc, limit, pos, units)) throw std::runtime_error("GT.VOL: bad offset");
          VolEntry e;
          e.path = path;
          e.offset = units * 0x40u;
          e.compressed = compressed;
          if (compressed) {
            if (!read_varint(toc, limit, pos, e.csize) ||
                !read_varint(toc, limit, pos, e.usize)) {
              throw std::runtime_error("GT.VOL: bad sizes");
            }
          } else {
            if (!read_varint(toc, limit, pos, e.usize)) throw std::runtime_error("GT.VOL: bad size");
            e.csize = e.usize;
          }
          vol->entries_.push_back(std::move(e));
        }
      }
      if (pos > limit) throw std::runtime_error("GT.VOL: page overrun");
    }
  };
  walk(0, "");
  for (bool v : visited) {
    if (!v) throw std::runtime_error("GT.VOL: TOC page not visited");
  }
  vol->index_.reserve(vol->entries_.size());
  for (size_t i = 0; i < vol->entries_.size(); ++i) {
    const std::string key = lower_ascii(vol->entries_[i].path);
    if (!vol->index_.emplace(key, i).second) {
      throw std::runtime_error("GT.VOL: duplicate entry path");
    }
  }
  return vol;
}

const VolEntry* Volume::find(std::string_view path) const {
  while (!path.empty() && path.front() == '/') path.remove_prefix(1);
  auto it = index_.find(lower_ascii(path));
  if (it == index_.end()) return nullptr;
  return &entries_[it->second];
}

bool Volume::read_entry(const VolEntry& entry, ByteFile& file, std::vector<uint8_t>& out) const {
  const uint64_t abs = header_.data_offset + entry.offset;
  if (entry.csize > 0 && (abs > file.size() || entry.csize > file.size() - abs)) return false;
  if (entry.csize > 0x40000000u) return false;
  std::vector<uint8_t> raw(static_cast<size_t>(entry.csize));
  if (raw.size() != 0 && file.read(abs, raw.data(), raw.size()) != raw.size()) return false;
  xor_in_place(raw, abs);
  if (entry.compressed) {
    if (raw.size() < 8 || read_u32(raw.data()) != kVolCompressedMagic) return false;
    const uint32_t neg = read_u32(raw.data() + 4);
    if (((static_cast<uint64_t>(neg) + (entry.usize & 0xFFFFFFFFull)) & 0xFFFFFFFFull) != 0) return false;
    if (!inflate_raw(raw.data() + 8, raw.size() - 8, entry.usize, out)) return false;
  } else {
    if (raw.size() != entry.usize) return false;
    out = std::move(raw);
  }
  return true;
}

namespace {

struct TreeNode {
  std::string name;
  bool is_dir = false;
  bool overridden = false;
  VolEntry entry;
  std::vector<uint8_t> new_data;
  uint32_t entry_page = 0;
  std::shared_ptr<std::vector<uint8_t>> payload;
  uint64_t payload_off = 0;
  std::function<std::vector<uint8_t>()> make;  // VolOverride::make
  uint32_t size = 0;
  std::map<std::string, std::unique_ptr<TreeNode>> children;
};

std::vector<std::string> split_volume_path(std::string_view path, bool* ok) {
  std::vector<std::string> parts;
  *ok = true;
  std::string cur;
  for (size_t i = 0; i <= path.size(); ++i) {
    char c = i < path.size() ? path[i] : '/';
    if (c == '/' || c == '\\') {
      if (!cur.empty()) {
        if (cur == "..") {
          *ok = false;
          return {};
        }
        if (cur != ".") parts.push_back(cur);
        cur.clear();
      }
    } else {
      cur.push_back(c);
    }
  }
  return parts;
}

struct PageItem {
  TreeNode* file = nullptr;
  TreeNode* dir = nullptr;
  std::string name;
  bool is_dir = false;
};

struct Page {
  bool is_index = false;
  std::vector<PageItem> items;
  struct IndexItem {
    std::string key;
    uint32_t child_page = 0;
  };
  std::vector<IndexItem> index_items;
};

size_t file_entry_size(const std::string& name, const VolEntry& e) {
  size_t n = 1;
  n += varint_size(name.size());
  n += name.size();
  n += varint_size(e.offset / 0x40u);
  if (e.compressed) {
    n += varint_size(e.csize);
    n += varint_size(e.usize);
  } else {
    n += varint_size(e.usize);
  }
  return n;
}

size_t dir_entry_size(const std::string& name) {
  return 1 + varint_size(name.size()) + name.size() + 1;
}

void build_page_bytes(const Page& page, std::vector<uint8_t>& out) {
  const size_t n = page.is_index ? page.index_items.size() : page.items.size();
  out.clear();
  if (n == 0) return;
  const size_t hdr_size = (12u * n + 7u) / 8u;
  std::vector<uint8_t> body;
  std::vector<uint16_t> starts(n);
  auto begin_entry = [&](size_t i) { starts[i] = static_cast<uint16_t>(hdr_size + body.size()); };
  if (page.is_index) {
    for (size_t i = 0; i < n; ++i) {
      begin_entry(i);
      auto& it = page.index_items[i];
      body.push_back(static_cast<uint8_t>((it.child_page >> 8) & 0xFFu));
      write_varint(it.key.size(), body);
      body.insert(body.end(), it.key.begin(), it.key.end());
      body.push_back(static_cast<uint8_t>(it.child_page & 0xFFu));
    }
  } else {
    for (size_t i = 0; i < n; ++i) {
      begin_entry(i);
      auto& it = page.items[i];
      if (it.is_dir) {
        uint32_t p = it.dir->entry_page;
        uint8_t hb = static_cast<uint8_t>(1u | (((p >> 8) & 0x3Fu) << 2));
        body.push_back(hb);
        write_varint(it.name.size(), body);
        body.insert(body.end(), it.name.begin(), it.name.end());
        body.push_back(static_cast<uint8_t>(p & 0xFFu));
      } else {
        const VolEntry& e = it.file->entry;
        body.push_back(static_cast<uint8_t>(e.compressed ? 0x02u : 0x00u));
        write_varint(it.name.size(), body);
        body.insert(body.end(), it.name.begin(), it.name.end());
        write_varint(e.offset / 0x40u, body);
        if (e.compressed) {
          write_varint(e.csize, body);
          write_varint(e.usize, body);
        } else {
          write_varint(e.usize, body);
        }
      }
    }
  }
  out.assign(hdr_size + body.size(), 0);
  std::copy(body.begin(), body.end(), out.begin() + hdr_size);
  size_t bitpos = 0;
  auto put12 = [&](uint16_t v) {
    for (int b = 0; b < 12; ++b) {
      if (v & (1u << b)) {
        size_t bp = bitpos + static_cast<size_t>(b);
        out[bp / 8] |= static_cast<uint8_t>(1u << (bp % 8));
      }
    }
    bitpos += 12;
  };
  put12(static_cast<uint16_t>((n << 1) | (page.is_index ? 1u : 0u)));
  for (size_t i = 1; i < n; ++i) put12(starts[i]);
}

}  // namespace

std::shared_ptr<VolView> VolView::build(std::shared_ptr<ByteFile> original,
                                        const std::vector<VolOverride>& overrides,
                                        bool force_rebuild) {
  if (!original) throw std::runtime_error("VolView: null original");
  auto view = std::shared_ptr<VolView>(new VolView());
  view->original_ = original;
  view->override_count_ = overrides.size();
  if (overrides.empty() && !force_rebuild) {
    view->size_ = original->size();
    view->passthrough_ = true;
    return view;
  }
  auto volume = Volume::load(*original);
  const VolHeader& vh = volume->header();
  auto root = std::make_unique<TreeNode>();
  root->is_dir = true;

  auto ensure_dirs = [&](const std::vector<std::string>& parts, size_t count) -> TreeNode* {
    TreeNode* cur = root.get();
    for (size_t i = 0; i < count; ++i) {
      const std::string key = lower_ascii(parts[i]);
      auto it = cur->children.find(key);
      if (it == cur->children.end()) {
        auto node = std::make_unique<TreeNode>();
        node->name = parts[i];
        node->is_dir = true;
        TreeNode* raw = node.get();
        cur->children.emplace(key, std::move(node));
        cur = raw;
      } else {
        if (!it->second->is_dir) throw std::runtime_error("VolView: path component is a file");
        cur = it->second.get();
      }
    }
    return cur;
  };

  for (const std::string& d : volume->dirs()) {
    bool ok = false;
    auto parts = split_volume_path(d, &ok);
    if (!ok) throw std::runtime_error("VolView: bad volume dir path");
    ensure_dirs(parts, parts.size());
  }
  for (const VolEntry& e : volume->entries()) {
    bool ok = false;
    auto parts = split_volume_path(e.path, &ok);
    if (!ok || parts.empty()) throw std::runtime_error("VolView: bad volume entry path");
    TreeNode* parent = ensure_dirs(parts, parts.size() - 1);
    const std::string key = lower_ascii(parts.back());
    if (parent->children.count(key)) throw std::runtime_error("VolView: duplicate volume path");
    auto node = std::make_unique<TreeNode>();
    node->name = parts.back();
    node->entry = e;
    node->entry.path = e.path;
    parent->children.emplace(key, std::move(node));
  }

  auto beside = std::make_unique<TreeNode>();
  beside->is_dir = true;
  for (const VolOverride& ov : overrides) {
    if (!ov.same_as.empty()) continue;
    bool ok = false;
    auto parts = split_volume_path(ov.path, &ok);
    if (!ok || parts.empty()) throw std::runtime_error("VolView: bad override path");
    if (ov.make && ov.aside) {
      if (ov.size == 0) throw std::runtime_error("VolView: a made file has a size");
      view->lazy_[lower_ascii(ov.path)] = {ov.make, ov.size};
      continue;
    }
    if (ov.aside) parts = {lower_ascii(ov.path)};
    TreeNode* parent = ov.aside ? beside.get() : ensure_dirs(parts, parts.size() - 1);
    const std::string key = lower_ascii(parts.back());
    TreeNode* file = nullptr;
    auto it = parent->children.find(key);
    if (it == parent->children.end()) {
      auto node = std::make_unique<TreeNode>();
      node->name = parts.back();
      node->is_dir = false;
      std::string display;
      for (size_t i = 0; i < parts.size(); ++i) {
        if (i) display.push_back('/');
        display += parts[i];
      }
      node->entry.path = display;
      file = node.get();
      parent->children.emplace(key, std::move(node));
    } else {
      if (it->second->is_dir) throw std::runtime_error("VolView: override targets a directory");
      file = it->second.get();
    }
    file->make = ov.make;
    if (ov.make) {
      file->new_data.clear();
      file->size = ov.size;
    } else if (ov.bytes) {
      file->new_data = *ov.bytes;
    } else {
      std::ifstream in(ov.host_file, std::ios::binary);
      if (!in) throw std::runtime_error("VolView: cannot open override file");
      in.seekg(0, std::ios::end);
      std::streamoff len = in.tellg();
      if (len < 0) throw std::runtime_error("VolView: cannot size override file");
      in.seekg(0, std::ios::beg);
      file->new_data.resize(static_cast<size_t>(len));
      if (len > 0 && !in.read(reinterpret_cast<char*>(file->new_data.data()), len)) {
        throw std::runtime_error("VolView: cannot read override file");
      }
    }
    file->overridden = true;
  }

  uint64_t append_cursor = align_up(original->size(), 0x40u);
  const uint64_t data_offset = vh.data_offset;
  std::vector<Segment> segments;
  std::shared_ptr<std::vector<uint8_t>> header_buf;

  std::function<void(TreeNode*)> encode_overrides = [&](TreeNode* node) {
    for (auto& [key, child] : node->children) {
      (void)key;
      if (child->is_dir) {
        encode_overrides(child.get());
        continue;
      }
      if (!child->overridden) continue;
      std::vector<uint8_t> payload;
      std::vector<uint8_t> deflated;
      const bool later = static_cast<bool>(child->make);
      bool use_deflate = !later && deflate_raw(child->new_data, deflated) &&
                         deflated.size() + 8 < child->new_data.size();
      if (use_deflate) {
        payload.resize(8 + deflated.size());
        write_u32(payload.data(), kVolCompressedMagic);
        write_u32(payload.data() + 4, static_cast<uint32_t>(0u - static_cast<uint32_t>(child->new_data.size())));
        std::copy(deflated.begin(), deflated.end(), payload.begin() + 8);
        child->entry.compressed = true;
      } else {
        payload = child->new_data;
        child->entry.compressed = false;
      }
      child->entry.usize = later ? child->size : child->new_data.size();
      child->entry.csize = later ? child->size : payload.size();
      if (append_cursor < data_offset || ((append_cursor - data_offset) % 0x40u) != 0) {
        throw std::runtime_error("VolView: bad append alignment");
      }
      uint64_t units = (append_cursor - data_offset) / 0x40u;
      if (units > 0xFFFFFFFFull) throw std::runtime_error("VolView: offset overflow");
      child->entry.offset = append_cursor - data_offset;
      child->payload_off = append_cursor;
      const uint64_t length = child->entry.csize;
      if (!later) {
        xor_in_place(payload, append_cursor);
        child->payload = std::make_shared<std::vector<uint8_t>>(std::move(payload));
      }
      if (length != 0) {
        Segment seg;
        seg.begin = append_cursor;
        seg.end = append_cursor + length;
        seg.buffer = child->payload;
        seg.make = child->make;
        segments.push_back(std::move(seg));
      }
      append_cursor = align_up(append_cursor + std::max<uint64_t>(length, 1), 0x40u);
      std::vector<uint8_t>().swap(child->new_data);
    }
  };
  encode_overrides(root.get());
  const uint64_t listed_end = append_cursor;
  encode_overrides(beside.get());
  for (const auto& [path, node] : beside->children) view->aside_.emplace(path, node->entry);
  for (const VolOverride& ov : overrides) {
    bool ok = false;
    const TreeNode* node = ov.same_as.empty() ? nullptr : root.get();
    for (const std::string& part : split_volume_path(ov.same_as, &ok)) {
      const auto it = node != nullptr ? node->children.find(lower_ascii(part)) : root->children.end();
      node = node != nullptr && it != node->children.end() ? it->second.get() : nullptr;
    }
    if (node != nullptr && !node->is_dir) view->aside_.emplace(lower_ascii(ov.path), node->entry);
  }

  std::vector<Page> pages;
  constexpr size_t kPageMax = 4096;

  std::function<void(TreeNode*)> plan_dir = [&](TreeNode* dir) {
    std::vector<PageItem> items;
    std::vector<size_t> sizes;
    std::vector<TreeNode*> ordered;
    ordered.reserve(dir->children.size());
    for (auto& kv : dir->children) ordered.push_back(kv.second.get());
    std::sort(ordered.begin(), ordered.end(), [](const TreeNode* a, const TreeNode* b) {
      return a->name < b->name;
    });
    items.reserve(ordered.size());
    sizes.reserve(ordered.size());
    for (TreeNode* child : ordered) {
      PageItem item;
      item.name = child->name;
      item.is_dir = child->is_dir;
      item.dir = child->is_dir ? child : nullptr;
      item.file = child->is_dir ? nullptr : child;
      items.push_back(item);
      sizes.push_back(child->is_dir ? dir_entry_size(child->name)
                                    : file_entry_size(child->name, child->entry));
    }
    auto header_for = [](size_t n) { return (12u * n + 7u) / 8u; };
    size_t total = header_for(items.size());
    for (size_t s : sizes) total += s;
    if (items.empty() || total <= kPageMax) {
      if (pages.size() >= 4096u) throw std::runtime_error("VolView: too many pages");
      uint32_t id = static_cast<uint32_t>(pages.size());
      Page p;
      p.is_index = false;
      p.items = std::move(items);
      pages.push_back(std::move(p));
      dir->entry_page = id;
      if (dir == root.get() && id != 0) throw std::runtime_error("VolView: root not page 0");
    } else {
      if (pages.size() + 2 > 4096u) throw std::runtime_error("VolView: too many pages");
      uint32_t index_id = static_cast<uint32_t>(pages.size());
      pages.push_back(Page{});
      pages[index_id].is_index = true;
      dir->entry_page = index_id;
      std::vector<Page::IndexItem> idx;
      size_t pos = 0;
      while (pos < items.size()) {
        size_t end = pos;
        size_t sum = 0;
        while (end < items.size()) {
          size_t n = end - pos + 1;
          size_t candidate = header_for(n) + sum + sizes[end];
          if (candidate > kPageMax) break;
          sum += sizes[end];
          ++end;
        }
        if (end == pos) throw std::runtime_error("VolView: entry too large for TOC page");
        if (pages.size() >= 4096u) throw std::runtime_error("VolView: too many pages");
        uint32_t page_id = static_cast<uint32_t>(pages.size());
        Page chunk;
        chunk.is_index = false;
        chunk.items.assign(items.begin() + static_cast<std::ptrdiff_t>(pos),
                           items.begin() + static_cast<std::ptrdiff_t>(end));
        idx.push_back({chunk.items.front().name, page_id});
        pages.push_back(std::move(chunk));
        pos = end;
      }
      size_t idx_total = header_for(idx.size());
      for (auto& it : idx) idx_total += 1 + varint_size(it.key.size()) + it.key.size() + 1;
      if (idx_total > kPageMax) throw std::runtime_error("VolView: index page too large");
      pages[index_id].index_items = std::move(idx);
    }
    for (TreeNode* child : ordered) {
      if (child->is_dir) plan_dir(child);
    }
  };
  plan_dir(root.get());
  if (pages.empty() || root->entry_page != 0) {
    throw std::runtime_error("VolView: missing root page");
  }

  std::vector<uint8_t> toc_plain;
  const uint64_t pages_count = pages.size();
  const uint64_t boundary_entries = pages_count + 1;
  // The game reads FolderCount+1 u16 boundaries; reserve that extra slot in
  // the padding before page 0.
  const uint64_t first_page_offset = align_up((boundary_entries + 1u) * 2u, 0x40u);
  toc_plain.assign(static_cast<size_t>(first_page_offset), 0);
  std::vector<uint16_t> bnds(static_cast<size_t>(boundary_entries));
  uint64_t cur = first_page_offset;
  for (uint64_t i = 0; i < pages_count; ++i) {
    if (cur / 0x40u > 0xFFFFu) throw std::runtime_error("VolView: TOC boundary overflow");
    bnds[static_cast<size_t>(i)] = static_cast<uint16_t>(cur / 0x40u);
    std::vector<uint8_t> pb;
    build_page_bytes(pages[static_cast<size_t>(i)], pb);
    toc_plain.insert(toc_plain.end(), pb.begin(), pb.end());
    cur += pb.size();
    if (cur % 0x40u) {
      size_t pad = static_cast<size_t>(0x40u - (cur % 0x40u));
      toc_plain.insert(toc_plain.end(), pad, 0);
      cur += pad;
    }
  }
  if (cur / 0x40u > 0xFFFFu) throw std::runtime_error("VolView: TOC boundary overflow");
  bnds[static_cast<size_t>(pages_count)] = static_cast<uint16_t>(cur / 0x40u);
  for (uint64_t i = 0; i < boundary_entries; ++i) {
    toc_plain[static_cast<size_t>(i) * 2] = static_cast<uint8_t>(bnds[static_cast<size_t>(i)] & 0xFFu);
    toc_plain[static_cast<size_t>(i) * 2 + 1] = static_cast<uint8_t>(bnds[static_cast<size_t>(i)] >> 8);
  }
  // A TOC that outgrows its blocks moves the data back by whole blocks: entries count from the start
  // of the data, and the XOR key repeats every 256 bytes.
  const uint64_t shift = std::max(align_up(vh.toc_offset + toc_plain.size(), kVolBlock), data_offset) - data_offset;

  uint8_t inv[256];
  for (int i = 0; i < 256; ++i) inv[kVolSbox[i]] = static_cast<uint8_t>(i);
  std::vector<uint8_t> toc_cipher(toc_plain.size());
  for (size_t i = 0; i < toc_plain.size(); ++i) toc_cipher[i] = inv[toc_plain[i]];

  std::vector<uint8_t> hdr(static_cast<size_t>(kVolBlock));
  if (original->read(0, hdr.data(), hdr.size()) != hdr.size()) {
    throw std::runtime_error("VolView: cannot read original header");
  }
  const uint64_t orig_size = original->size();
  const uint64_t min_end = std::max(orig_size, listed_end);
  const uint64_t data_region = min_end > data_offset ? (min_end - data_offset) : 0;
  uint64_t chunks = (data_region + 0xFFFFu) / 0x10000u;
  if (chunks < vh.total_chunks) chunks = vh.total_chunks;
  if (chunks > 0xFFFFull) throw std::runtime_error("VolView: volume exceeds 4 GiB");
  uint64_t virtual_size = std::max(data_offset + shift + chunks * 0x10000u, align_up(append_cursor, 0x40u) + shift);
  // The XOR key repeats every 256 bytes and `shift` is a multiple of the block, so a made file is encoded with
  // where it lies in the view.
  if (!view->lazy_.empty()) {
    for (const auto& [path, lazy] : view->lazy_) view->made_room_ = std::max(view->made_room_, align_up(lazy.size, 0x40u));
    view->made_begin_ = align_up(virtual_size, kVolBlock);
    view->made_offset_ = view->made_begin_ - shift - data_offset;
    view->made_.resize(std::min(kMadeFiles, view->lazy_.size()));
    virtual_size = view->made_begin_ + view->made_room_ * view->made_.size();
  }
  if (virtual_size >= 0x100000000ull) throw std::runtime_error("VolView: volume exceeds 4 GiB");
  uint32_t fields[8] = {vh.deadbeef, vh.serial_date, vh.reserved, vh.toc_block,
                        vh.data_block + static_cast<uint32_t>(shift / kVolBlock),
                        static_cast<uint32_t>(boundary_entries),
                        static_cast<uint32_t>(toc_plain.size()), static_cast<uint32_t>(chunks)};
  for (int i = 0; i < 8; ++i) {
    uint8_t tmp[4];
    write_u32(tmp, fields[i]);
    for (int j = 0; j < 4; ++j) hdr[4 + i * 4 + j] = inv[tmp[j]];
  }
  header_buf = std::make_shared<std::vector<uint8_t>>(std::move(hdr));

  std::vector<Segment> final_segs;
  Segment hs;
  hs.begin = 0;
  hs.end = kVolBlock;
  hs.buffer = header_buf;
  final_segs.push_back(hs);
  auto add_orig = [&](uint64_t b, uint64_t e, uint64_t by) {
    if (e > b) {
      Segment s;
      s.begin = b + by;
      s.end = e + by;
      s.from = b;
      final_segs.push_back(s);
    }
  };
  add_orig(kVolBlock, vh.toc_offset, 0);
  const uint64_t toc_end = vh.toc_offset + toc_cipher.size();
  Segment ts;
  ts.begin = vh.toc_offset;
  ts.end = toc_end;
  ts.buffer = std::make_shared<std::vector<uint8_t>>(std::move(toc_cipher));
  final_segs.push_back(std::move(ts));
  add_orig(toc_end, vh.data_offset, 0);
  add_orig(data_offset, orig_size, shift);
  for (auto& s : segments) {
    s.begin += shift;
    s.end += shift;
    final_segs.push_back(std::move(s));
  }
  std::sort(final_segs.begin(), final_segs.end(),
            [](const Segment& a, const Segment& b) { return a.begin < b.begin; });
  for (size_t i = 0; i < final_segs.size(); ++i) {
    if (final_segs[i].end <= final_segs[i].begin) throw std::runtime_error("VolView: empty segment");
    if (final_segs[i].end > virtual_size) throw std::runtime_error("VolView: segment beyond file");
    if (i > 0 && final_segs[i].begin < final_segs[i - 1].end) {
      throw std::runtime_error("VolView: overlapping segments");
    }
  }
  view->segments_ = std::move(final_segs);
  view->size_ = virtual_size;
  view->passthrough_ = false;
  view->data_start_ = data_offset + shift;
  view->shift_ = shift;
  return view;
}

bool VolView::put_aside(std::string_view path, const std::vector<uint8_t>& data) {
  const uint64_t at = align_up(size_, 0x40u);
  if (passthrough_ || at < data_start_ || (at - data_start_) % 0x40u != 0 || at + data.size() + 8u >= 0x100000000ull)
    return false;
  VolEntry entry;
  entry.path = lower_ascii(path);
  std::vector<uint8_t> payload, deflated;
  if (deflate_raw(data, deflated) && deflated.size() + 8 < data.size()) {
    payload.resize(8 + deflated.size());
    write_u32(payload.data(), kVolCompressedMagic);
    write_u32(payload.data() + 4, static_cast<uint32_t>(0u - static_cast<uint32_t>(data.size())));
    std::copy(deflated.begin(), deflated.end(), payload.begin() + 8);
    entry.compressed = true;
  } else {
    payload = data;
  }
  entry.usize = data.size();
  entry.csize = payload.size();
  entry.offset = at - data_start_;
  xor_in_place(payload, at - shift_);  // the key repeats every 256 bytes, the shift is whole blocks
  if (!payload.empty()) {
    Segment s;
    s.begin = at;
    s.end = at + payload.size();
    s.buffer = std::make_shared<std::vector<uint8_t>>(std::move(payload));
    segments_.push_back(std::move(s));
  }
  size_ = at + std::max<uint64_t>(entry.csize, 1);
  aside_.insert_or_assign(entry.path, std::move(entry));
  return true;
}

uint64_t VolView::size() const { return size_; }

const VolEntry* VolView::aside(std::string_view path) {
  const std::string key = lower_ascii(path);
  if (const auto it = aside_.find(key); it != aside_.end()) return &it->second;
  const auto lazy = lazy_.find(key);
  if (lazy == lazy_.end()) return nullptr;
  Made* slot = &made_.front();
  for (Made& m : made_) {
    if (m.path == key) {
      m.used = ++uses_;
      return &m.entry;
    }
    if (m.used < slot->used) slot = &m;
  }
  const size_t at = static_cast<size_t>(slot - made_.data());
  slot->lazy = &lazy->second;
  slot->data.clear();
  slot->path = key;
  slot->used = ++uses_;
  slot->entry = {key, made_offset_ + at * made_room_, false, lazy->second.size, lazy->second.size};
  return &slot->entry;
}

bool VolView::read_from_original(uint64_t off, void* dst, uint64_t len) const {
  return original_->read(off, dst, len) == len;
}

uint64_t VolView::read(uint64_t off, void* dst, uint64_t len) {
  if (off >= size_ || len == 0) return 0;
  if (len > size_ - off) len = size_ - off;
  if (passthrough_) {
    return original_->read(off, dst, len);
  }
  uint8_t* out = static_cast<uint8_t*>(dst);
  uint64_t total = 0;
  while (total < len) {
    uint64_t cur = off + total;
    if (!made_.empty() && cur >= made_begin_ && cur < made_begin_ + made_room_ * made_.size()) {
      const uint64_t at = (cur - made_begin_) / made_room_, in = (cur - made_begin_) % made_room_;
      const uint64_t chunk = std::min(len - total, made_room_ - in);
      Made& slot = made_[static_cast<size_t>(at)];
      if (slot.data.empty() && slot.lazy != nullptr) {
        // Vfs holds its lock while it reads.
        slot.data = slot.lazy->make();
        slot.data.resize(slot.lazy->size);
        xor_in_place(slot.data, made_begin_ + at * made_room_);
      }
      const uint64_t have = in < slot.data.size() ? std::min<uint64_t>(chunk, slot.data.size() - in) : 0;
      if (have != 0) std::memcpy(out + total, slot.data.data() + in, static_cast<size_t>(have));
      std::memset(out + total + have, 0, static_cast<size_t>(chunk - have));
      total += chunk;
      continue;
    }
    Segment* found = nullptr;
    uint64_t next_begin = !made_.empty() && cur < made_begin_ ? made_begin_ : size_;
    // Sorted and apart: the first that ends behind `cur`.
    const auto s = std::upper_bound(segments_.begin(), segments_.end(), cur,
                                    [](uint64_t at, const Segment& x) { return at < x.end; });
    if (s != segments_.end()) {
      if (cur < s->begin) next_begin = std::min(next_begin, s->begin);
      else found = &*s;
    }
    if (!found) {
      uint64_t gap = std::min(len - total, next_begin - cur);
      if (gap == 0) break;
      std::memset(out + total, 0, static_cast<size_t>(gap));
      total += gap;
      continue;
    }
    uint64_t chunk = std::min(found->end - cur, len - total);
    if (chunk == 0) break;
    if (found->make) {
      // Vfs holds its lock while it reads.
      auto made = found->make();
      made.resize(static_cast<size_t>(found->end - found->begin));
      xor_in_place(made, found->begin);
      found->buffer = std::make_shared<std::vector<uint8_t>>(std::move(made));
      found->make = nullptr;
    }
    if (found->buffer) {
      std::memcpy(out + total, found->buffer->data() + (cur - found->begin), static_cast<size_t>(chunk));
    } else {
      if (original_->read(found->from + (cur - found->begin), out + total, chunk) != chunk) break;
    }
    total += chunk;
  }
  return total;
}

}  // namespace gt::vfs
