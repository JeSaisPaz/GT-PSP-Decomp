// GT native runtime: extracted-directory disc backend. Own code, MIT.
#include "internal.hpp"

#include <fstream>
#include <stdexcept>
#include <system_error>

namespace gt::vfs {

namespace {

std::string lower_str(std::string_view s) {
  std::string out;
  out.reserve(s.size());
  for (char c : s) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    out.push_back(c);
  }
  return out;
}

// Resolves `lower_path` (already lowercase, '/' separated) under root,
// matching each component case-insensitively. Returns false if missing;
// sets blocked=true if an intermediate component is a file.
bool resolve_path(const std::filesystem::path& root, const std::string& lower_path,
                  std::filesystem::path& out, bool& blocked) {
  blocked = false;
  std::filesystem::path cur = root;
  size_t i = 0;
  while (i < lower_path.size()) {
    size_t j = lower_path.find('/', i);
    if (j == std::string::npos) j = lower_path.size();
    const std::string comp = lower_path.substr(i, j - i);
    if (!comp.empty()) {
      std::error_code ec;
      std::filesystem::path candidate = cur / comp;
      bool found = std::filesystem::exists(candidate, ec) && !ec;
      std::filesystem::path child;
      if (found) {
        child = candidate;
      } else {
        std::filesystem::directory_iterator it(cur, ec);
        if (ec) return false;
        for (; it != std::filesystem::directory_iterator(); it.increment(ec)) {
          if (ec) break;
          const std::string name = lower_str(it->path().filename().string());
          if (name == comp) {
            child = it->path();
            found = true;
            break;
          }
        }
      }
      if (!found) return false;
      std::error_code sec;
      bool is_dir = std::filesystem::is_directory(child, sec) && !sec;
      bool is_last = (j == lower_path.size());
      if (!is_last) {
        if (!is_dir) {
          blocked = true;
          return false;
        }
        cur = child;
      } else {
        out = child;
      }
    }
    i = j + 1;
  }
  if (lower_path.empty()) out = root;
  return true;
}

class DirBackend : public DiscBackend {
 public:
  explicit DirBackend(std::filesystem::path root) : root_(std::move(root)) {}

  DiscFind find(const std::string& lower_path, uint64_t& size) const override {
    std::filesystem::path actual;
    bool blocked = false;
    if (!resolve_path(root_, lower_path, actual, blocked)) {
      return blocked ? DiscFind::kNotDir : DiscFind::kMissing;
    }
    std::error_code ec;
    if (std::filesystem::is_directory(actual, ec) && !ec) {
      size = 0;
      return DiscFind::kDir;
    }
    if (std::filesystem::is_regular_file(actual, ec) && !ec) {
      size = std::filesystem::file_size(actual, ec);
      if (ec) size = 0;
      return DiscFind::kFile;
    }
    return DiscFind::kMissing;
  }

  std::unique_ptr<ByteFile> open(const std::string& lower_path) const override {
    std::filesystem::path actual;
    bool blocked = false;
    if (!resolve_path(root_, lower_path, actual, blocked)) return nullptr;
    std::error_code ec;
    if (!std::filesystem::is_regular_file(actual, ec) || ec) return nullptr;
    struct HostFile : ByteFile {
      std::ifstream in;
      uint64_t size_ = 0;
      uint64_t read(uint64_t off, void* dst, uint64_t len) override {
        if (off >= size_ || len == 0) return 0;
        if (len > size_ - off) len = size_ - off;
        in.clear();
        in.seekg(static_cast<std::streamoff>(off), std::ios::beg);
        if (!in) return 0;
        in.read(static_cast<char*>(dst), static_cast<std::streamsize>(len));
        std::streamsize got = in.gcount();
        return got > 0 ? static_cast<uint64_t>(got) : 0;
      }
      uint64_t size() const override { return size_; }
    };
    auto f = std::make_unique<HostFile>();
    f->in.open(actual, std::ios::binary);
    if (!f->in) return nullptr;
    f->in.seekg(0, std::ios::end);
    std::streamoff len = f->in.tellg();
    if (len < 0) return nullptr;
    f->size_ = static_cast<uint64_t>(len);
    f->in.seekg(0, std::ios::beg);
    return f;
  }

  bool list(const std::string& lower_dir,
            std::vector<std::pair<std::string, bool>>& out) const override {
    std::filesystem::path actual;
    bool blocked = false;
    if (!resolve_path(root_, lower_dir, actual, blocked)) return false;
    std::error_code ec;
    if (!std::filesystem::is_directory(actual, ec) || ec) return false;
    std::filesystem::directory_iterator it(actual, ec);
    if (ec) return false;
    for (; it != std::filesystem::directory_iterator(); it.increment(ec)) {
      if (ec) break;
      std::error_code dec;
      bool is_dir = it->is_directory(dec) && !dec;
      out.emplace_back(it->path().filename().string(), is_dir);
    }
    return true;
  }

 private:
  std::filesystem::path root_;
};

}  // namespace

std::shared_ptr<DiscBackend> make_dir_backend(const std::filesystem::path& dir_path) {
  if (!std::filesystem::is_directory(dir_path)) {
    throw std::runtime_error("VFS: extracted directory not found");
  }
  return std::make_shared<DirBackend>(dir_path);
}

}  // namespace gt::vfs
