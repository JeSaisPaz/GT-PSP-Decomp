// GT native runtime: own ISO9660 reader (M2 contract). No third-party code.
// MIT licensed; see THIRD_PARTY.md / LICENSE.
#include "internal.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <mutex>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>

namespace gt::vfs {

namespace {

uint32_t le32(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

std::string lower_str(std::string_view s) {
  std::string out;
  out.reserve(s.size());
  for (char c : s) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    out.push_back(c);
  }
  return out;
}

class IsoDisc : public DiscBackend, public std::enable_shared_from_this<IsoDisc> {
 public:
  struct Node {
    bool is_dir = false;
    uint32_t lba = 0;
    uint64_t size = 0;
    std::string name;
  };

  static std::shared_ptr<IsoDisc> open(const std::filesystem::path& path) {
    auto disc = std::make_shared<IsoDisc>();
    disc->file_.open(path, std::ios::binary);
    if (!disc->file_) throw std::runtime_error("ISO: cannot open image");
    disc->file_.seekg(0, std::ios::end);
    std::streamoff len = disc->file_.tellg();
    if (len < 0) throw std::runtime_error("ISO: cannot size image");
    disc->file_size_ = static_cast<uint64_t>(len);
    disc->parse();
    return disc;
  }

  uint64_t read_at(uint64_t off, void* dst, uint64_t len) const {
    std::lock_guard<std::mutex> lock(mu_);
    if (off >= file_size_) return 0;
    if (len > file_size_ - off) len = file_size_ - off;
    file_.clear();
    file_.seekg(static_cast<std::streamoff>(off), std::ios::beg);
    if (!file_) return 0;
    file_.read(static_cast<char*>(dst), static_cast<std::streamsize>(len));
    std::streamsize got = file_.gcount();
    return got > 0 ? static_cast<uint64_t>(got) : 0;
  }

  DiscFind find(const std::string& lower_path, uint64_t& size) const override {
    auto it = nodes_.find(lower_path);
    if (it != nodes_.end()) {
      size = it->second.is_dir ? 0 : it->second.size;
      return it->second.is_dir ? DiscFind::kDir : DiscFind::kFile;
    }
    std::string prefix;
    for (size_t i = 0; i < lower_path.size();) {
      size_t j = lower_path.find('/', i);
      if (j == std::string::npos) j = lower_path.size();
      if (!prefix.empty()) prefix.push_back('/');
      prefix.append(lower_path, i, j - i);
      auto pit = nodes_.find(prefix);
      if (pit != nodes_.end() && !pit->second.is_dir) return DiscFind::kNotDir;
      i = j + 1;
    }
    return DiscFind::kMissing;
  }

  std::unique_ptr<ByteFile> open(const std::string& lower_path) const override {
    auto it = nodes_.find(lower_path);
    if (it == nodes_.end() || it->second.is_dir) return nullptr;
    struct IsoFile : ByteFile {
      std::shared_ptr<const IsoDisc> disc;
      uint64_t base = 0;
      uint64_t extent = 0;
      uint64_t size() const override { return extent; }
      uint64_t read(uint64_t off, void* dst, uint64_t len) override {
        if (off >= extent || len == 0) return 0;
        if (len > extent - off) len = extent - off;
        return disc->read_at(base + off, dst, len);
      }
    };
    auto f = std::make_unique<IsoFile>();
    f->disc = shared_from_this();
    f->base = static_cast<uint64_t>(it->second.lba) * block_size_;
    f->extent = it->second.size;
    return f;
  }

  bool list(const std::string& lower_dir,
            std::vector<std::pair<std::string, bool>>& out) const override {
    auto it = listings_.find(lower_dir);
    if (it == listings_.end()) return false;
    out = it->second;
    return true;
  }

 private:
  bool read_block(uint64_t off, void* dst, size_t len) const {
    return read_at(off, dst, len) == len;
  }

  void parse() {
    std::vector<uint8_t> pvd(2048);
    if (!read_block(16 * 2048ull, pvd.data(), pvd.size())) throw std::runtime_error("ISO: short PVD");
    if (std::memcmp(pvd.data() + 1, "CD001", 5) != 0) throw std::runtime_error("ISO: not ISO9660");
    block_size_ = static_cast<uint32_t>(pvd[128]) | (static_cast<uint32_t>(pvd[129]) << 8);
    if (block_size_ < 512 || block_size_ > 4096) throw std::runtime_error("ISO: unsupported block size");
    const uint8_t* root = pvd.data() + 156;
    if (root[0] < 34) throw std::runtime_error("ISO: bad root record");
    root_lba_ = le32(root + 2);
    root_size_ = le32(root + 10);
    Node root_node;
    root_node.is_dir = true;
    root_node.lba = root_lba_;
    root_node.size = root_size_;
    root_node.name = "";
    nodes_[""] = root_node;
    std::unordered_set<uint64_t> visited;
    scan_dir("", root_lba_, root_size_, visited);
  }

  void scan_dir(const std::string& dir_path, uint32_t lba, uint64_t size,
                std::unordered_set<uint64_t>& visited) {
    const uint64_t key = (static_cast<uint64_t>(lba) << 32) ^ size;
    if (!visited.insert(key).second) return;
    if (size > 0x10000000ull) throw std::runtime_error("ISO: directory too large");
    std::vector<uint8_t> data(static_cast<size_t>(size));
    if (size != 0 && !read_block(static_cast<uint64_t>(lba) * block_size_, data.data(), data.size())) {
      throw std::runtime_error("ISO: short directory");
    }
    std::vector<std::pair<std::string, bool>> entries;
    size_t pos = 0;
    while (pos + 34 <= data.size()) {
      uint8_t reclen = data[pos];
      if (reclen == 0) {
        size_t next = (pos / block_size_ + 1) * block_size_;
        if (next <= pos) break;
        pos = next;
        continue;
      }
      if (reclen < 34 || pos + reclen > data.size()) break;
      const uint8_t* rec = data.data() + pos;
      uint8_t flags = rec[25];
      uint8_t name_len = rec[32];
      if (33 + name_len > reclen) break;
      const char* name_ptr = reinterpret_cast<const char*>(rec + 33);
      std::string raw(name_ptr, name_len);
      std::string display = raw;
      auto semi = display.find(';');
      if (semi != std::string::npos) display.erase(semi);
      if (display.empty()) display = raw;
      bool is_dir = (flags & 0x02) != 0;
      bool special = (name_len == 1 && (name_ptr[0] == 0 || name_ptr[0] == 1));
      if (!special) {
        std::string lower = lower_str(display);
        std::string full = dir_path.empty() ? lower : dir_path + "/" + lower;
        Node n;
        n.is_dir = is_dir;
        n.lba = le32(rec + 2);
        n.size = le32(rec + 10);
        n.name = display;
        nodes_[full] = n;
        entries.emplace_back(display, is_dir);
        if (is_dir) {
          scan_dir(full, n.lba, n.size, visited);
        }
      }
      pos += reclen;
    }
    listings_[dir_path] = std::move(entries);
  }

  mutable std::ifstream file_;
  mutable std::mutex mu_;
  uint64_t file_size_ = 0;
  uint32_t block_size_ = 2048;
  uint32_t root_lba_ = 0;
  uint64_t root_size_ = 0;
  std::unordered_map<std::string, Node> nodes_;
  std::unordered_map<std::string, std::vector<std::pair<std::string, bool>>> listings_;
};

}  // namespace

std::shared_ptr<DiscBackend> make_iso_backend(const std::filesystem::path& iso_path) {
  return IsoDisc::open(iso_path);
}

}  // namespace gt::vfs
