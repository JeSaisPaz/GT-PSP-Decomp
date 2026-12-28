// GT native runtime: VFS implementation (M2 contract). MIT licensed.
#include "vfs.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <limits>
#include <map>
#include <mutex>
#include <stdexcept>
#include <system_error>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "internal.hpp"
#include "vol.hpp"
#include "whole_file.hpp"

namespace gt::vfs {

namespace fs = std::filesystem;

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

std::string trim_str(std::string s) {
  size_t b = 0;
  size_t e = s.size();
  while (b < e && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n')) ++b;
  while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r' || s[e - 1] == '\n')) --e;
  return s.substr(b, e - b);
}

std::vector<std::string> split_slash(const std::string& s) {
  std::vector<std::string> out;
  std::string cur;
  for (char c : s) {
    if (c == '/' || c == '\\') {
      if (!cur.empty()) out.push_back(cur);
      cur.clear();
    } else {
      cur.push_back(c);
    }
  }
  if (!cur.empty()) out.push_back(cur);
  return out;
}

struct ParsedPath {
  std::string device;
  std::string lower;
  std::vector<std::string> parts;
  bool trailing_slash = false;
};

int parse_path(std::string_view raw, ParsedPath& out) {
  if (raw.empty()) return KErrEINVAL;
  if (raw.size() > 1024) return KErrENAMETOOLONG;
  std::string s;
  s.reserve(raw.size());
  for (char c : raw) {
    if (c == '\0') return KErrEINVAL;
    s.push_back(c == '\\' ? '/' : c);
  }
  out.trailing_slash = !s.empty() && s.back() == '/';
  const size_t colon = s.find(':');
  if (colon == std::string::npos || colon == 0) return KErrEINVAL;
  const size_t slash = s.find('/');
  if (slash != std::string::npos && slash < colon) return KErrEINVAL;
  out.device = lower_str(std::string(s, 0, colon));
  out.device.push_back(':');
  out.parts.clear();
  std::string cur;
  for (size_t i = colon + 1; i <= s.size(); ++i) {
    char c = (i < s.size()) ? s[i] : '/';
    if (c == '/') {
      if (!cur.empty()) {
        if (cur == ".") {
        } else if (cur == "..") {
          if (!out.parts.empty()) out.parts.pop_back();
        } else {
          if (cur.size() > 255) return KErrENAMETOOLONG;
          out.parts.push_back(cur);
        }
        cur.clear();
      }
    } else {
      cur.push_back(c);
    }
  }
  out.lower.clear();
  for (size_t i = 0; i < out.parts.size(); ++i) {
    const std::string low = lower_str(out.parts[i]);
    if (i) out.lower.push_back('/');
    out.lower += low;
  }
  return 0;
}

Stat make_stat(bool is_dir, uint64_t size) {
  Stat st{};
  st.st_mode = (is_dir ? 0x1000u : 0x2000u) | 0777u;
  st.st_attr = is_dir ? 0x10u : 0x20u;
  st.st_size = is_dir ? 0 : static_cast<int64_t>(size);
  return st;
}

class HostFile : public ByteFile {
 public:
  HostFile(std::filesystem::path path, bool writable) : path_(std::move(path)), writable_(writable) {}
  bool open() {
    std::ios::openmode mode = std::ios::binary;
    if (writable_) mode |= std::ios::in | std::ios::out;
    else mode |= std::ios::in;
    io_.open(path_, mode);
    return io_.is_open();
  }
  uint64_t size() const override {
    std::error_code ec;
    auto s = std::filesystem::file_size(path_, ec);
    return ec ? 0 : static_cast<uint64_t>(s);
  }
  uint64_t read(uint64_t off, void* dst, uint64_t len) override {
    uint64_t sz = size();
    if (off >= sz || len == 0) return 0;
    if (len > sz - off) len = sz - off;
    io_.clear();
    io_.seekg(static_cast<std::streamoff>(off), std::ios::beg);
    if (!io_) return 0;
    io_.read(static_cast<char*>(dst), static_cast<std::streamsize>(len));
    std::streamsize got = io_.gcount();
    return got > 0 ? static_cast<uint64_t>(got) : 0;
  }
  uint64_t write(uint64_t off, const void* src, uint64_t len) override {
    if (!writable_) return 0;
    io_.clear();
    io_.seekp(static_cast<std::streamoff>(off), std::ios::beg);
    if (!io_) return 0;
    io_.write(static_cast<const char*>(src), static_cast<std::streamsize>(len));
    if (!io_) return 0;
    io_.flush();
    return len;
  }

 private:
  std::filesystem::path path_;
  bool writable_ = false;
  std::fstream io_;
};

class BufferFile : public ByteFile {
 public:
  explicit BufferFile(std::shared_ptr<const std::vector<uint8_t>> bytes) : bytes_(std::move(bytes)) {}
  uint64_t size() const override { return bytes_ ? bytes_->size() : 0; }
  uint64_t read(uint64_t off, void* dst, uint64_t len) override {
    if (!bytes_ || off >= bytes_->size() || len == 0) return 0;
    if (len > bytes_->size() - off) len = bytes_->size() - off;
    std::memcpy(dst, bytes_->data() + off, static_cast<size_t>(len));
    return len;
  }
 private:
  std::shared_ptr<const std::vector<uint8_t>> bytes_;
};

enum class HFind { kOk, kMissing, kNotDir };

struct HRes {
  HFind kind = HFind::kMissing;
  std::filesystem::path actual;
  bool is_dir = false;
};

HRes resolve_host(const std::filesystem::path& root, const std::vector<std::string>& parts) {
  std::error_code ec;
  if (parts.empty()) {
    HRes r;
    r.actual = root;
    if (!std::filesystem::exists(root, ec) || ec) {
      r.kind = HFind::kMissing;
      return r;
    }
    r.is_dir = std::filesystem::is_directory(root, ec) && !ec;
    r.kind = r.is_dir ? HFind::kOk : HFind::kNotDir;
    return r;
  }
  std::filesystem::path cur = root;
  for (size_t i = 0; i < parts.size(); ++i) {
    const std::string& comp = parts[i];
    std::filesystem::path candidate = cur / comp;
    bool found = std::filesystem::exists(candidate, ec) && !ec;
    if (!found) {
      std::filesystem::directory_iterator it(cur, ec);
      if (!ec) {
        for (; it != std::filesystem::directory_iterator(); it.increment(ec)) {
          if (ec) break;
          if (lower_str(it->path().filename().string()) == lower_str(comp)) {
            candidate = it->path();
            found = true;
            break;
          }
        }
      }
    }
    if (!found) {
      std::filesystem::path tail = cur;
      for (size_t j = i; j < parts.size(); ++j) tail /= parts[j];
      HRes r;
      r.kind = HFind::kMissing;
      r.actual = tail;
      return r;
    }
    std::error_code dec;
    bool is_dir = std::filesystem::is_directory(candidate, dec) && !dec;
    const bool last = (i + 1 == parts.size());
    if (!last) {
      if (!is_dir) return {HFind::kNotDir, candidate, false};
      cur = candidate;
    } else {
      return {HFind::kOk, candidate, is_dir};
    }
  }
  return {HFind::kMissing, cur, false};
}

}  // namespace

struct Vfs::Impl {
  struct ModFile {
    fs::path host;
    std::string display;
    std::shared_ptr<const std::vector<uint8_t>> bytes;
  };

  struct Mount {
    bool is_ms0 = false;
    fs::path root;
    std::shared_ptr<DiscBackend> disc;
    std::shared_ptr<VolView> vol_view;
  };

  struct OpenFile {
    std::shared_ptr<ByteFile> file;
    int flags = 0;
    uint64_t pos = 0;
    bool writable = false;
    bool append = false;
  };

  struct DirItem {
    std::string name;
    Stat st;
  };

  struct DirState {
    std::vector<DirItem> entries;
    size_t next = 0;
  };

  std::mutex mu;
  std::map<std::string, std::shared_ptr<Mount>> mounts;
  fs::path mods_root;
  bool has_mods_root = false;
  fs::path builtin_dir;
  // The last set_mods() arguments, so set_builtin_dir() can re-apply them.
  std::vector<fs::path> set_dirs;
  std::vector<Vfs::ModOverride> set_overrides;
  std::unordered_map<std::string, ModFile> disc_overrides;
  std::vector<VolOverride> vol_overrides;
  std::map<int, OpenFile> files;
  std::map<int, DirState> dirs;
  int next_fd = 3;
  int next_dfd = 3;

  int alloc_fd() {
    while (files.count(next_fd)) ++next_fd;
    return next_fd++;
  }

  int alloc_dfd() {
    while (dirs.count(next_dfd)) ++next_dfd;
    return next_dfd++;
  }

  Mount* find_mount(const std::string& device) {
    auto it = mounts.find(device);
    if (it != mounts.end()) return it->second.get();
    if (device == "disc0:" || device == "umd0:") {
      const char* other = (device == "disc0:") ? "umd0:" : "disc0:";
      auto it2 = mounts.find(other);
      if (it2 != mounts.end()) return it2->second.get();
    }
    return nullptr;
  }

  void rebuild_view(Mount& mount) {
    if (mount.is_ms0 || !mount.disc) return;
    auto f = mount.disc->open("psp_game/usrdir/gt.vol");
    if (!f) {
      mount.vol_view.reset();
      return;
    }
    std::shared_ptr<ByteFile> original(std::move(f));
    try {
      mount.vol_view = VolView::build(original, vol_overrides);
    } catch (const std::exception& e) {
      std::fprintf(stderr, "[vfs] no mod is in the game: %s\n", e.what());
      mount.vol_view.reset();
    }
  }

  void scan_one_mod_dir(const fs::path& mod,
                        std::map<std::string, ModFile>& disc_map,
                        std::map<std::string, VolOverride>& vol_map) {
    std::error_code wec;
    for (fs::recursive_directory_iterator it(mod, fs::directory_options::skip_permission_denied, wec);
         !wec && it != fs::recursive_directory_iterator(); it.increment(wec)) {
      std::error_code fec;
      if (!it->is_regular_file(fec) || fec) continue;
      std::error_code rec;
      std::string rel = fs::relative(it->path(), mod, rec).generic_string();
      if (rec || rel.empty()) continue;
      std::replace(rel.begin(), rel.end(), '\\', '/');
      size_t slash = rel.find('/');
      if (slash == std::string::npos) continue;
      std::string first = rel.substr(0, slash);
      std::string rest = rel.substr(slash + 1);
      if (rest.empty()) continue;
      if (lower_str(first) == "gt.vol") {
        VolOverride ov;
        ov.path = rest;
        ov.host_file = it->path();
        vol_map[lower_str(rest)] = std::move(ov);
      } else {
        std::string key = lower_str(rel);
        if (key == "psp_game/usrdir/gt.vol") continue;
        ModFile mf;
        mf.host = it->path();
        mf.display = rel;
        disc_map[key] = std::move(mf);
      }
    }
  }

  void apply_overrides(const std::map<std::string, ModFile>& disc_map,
                       const std::map<std::string, VolOverride>& vol_map) {
    disc_overrides.clear();
    vol_overrides.clear();
    for (auto& kv : disc_map) {
      ModFile f;
      f.host = kv.second.host;
      f.display = kv.second.display;
      f.bytes = kv.second.bytes;
      disc_overrides.emplace(kv.first, std::move(f));
    }
    vol_overrides.reserve(vol_map.size());
    for (auto& kv : vol_map) vol_overrides.push_back(kv.second);
    for (auto& kv : mounts) {
      if (!kv.second->is_ms0) rebuild_view(*kv.second);
    }
  }

  // shortcut: a user mod that replaces only one of a built-in's paired files
  // (option.adc without option.mproject) is not detected; report it as a clash
  // when the resolver learns about built-ins.
  void scan_builtin(std::map<std::string, ModFile>& disc_map,
                    std::map<std::string, VolOverride>& vol_map) {
    std::error_code ec;
    if (!builtin_dir.empty() && fs::is_directory(builtin_dir, ec) && !ec)
      scan_one_mod_dir(builtin_dir, disc_map, vol_map);
  }

  void scan_mods() {
    std::map<std::string, ModFile> disc_map;
    std::map<std::string, VolOverride> vol_map;
    scan_builtin(disc_map, vol_map);
    std::error_code ec;
    if (!has_mods_root || !fs::is_directory(mods_root, ec) || ec) {
      apply_overrides(disc_map, vol_map);
      return;
    }
    std::vector<fs::path> mod_dirs;
    const fs::path order_file = mods_root / "load_order.txt";
    if (fs::exists(order_file, ec) && !ec) {
      std::ifstream in(order_file);
      std::string line;
      while (std::getline(in, line)) {
        line = trim_str(line);
        if (line.empty() || line[0] == '#') continue;
        fs::path dir = mods_root / line;
        if (fs::is_directory(dir, ec) && !ec) mod_dirs.push_back(dir);
      }
    } else {
      for (fs::directory_iterator it(mods_root, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) {
        std::error_code dec;
        if (it->is_directory(dec) && !dec) mod_dirs.push_back(it->path());
      }
      std::sort(mod_dirs.begin(), mod_dirs.end(), [](const fs::path& a, const fs::path& b) {
        return a.filename().string() < b.filename().string();
      });
    }
    for (const auto& mod : mod_dirs) scan_one_mod_dir(mod, disc_map, vol_map);
    apply_overrides(disc_map, vol_map);
  }

  void set_mods_impl(const std::vector<fs::path>& ordered_mod_dirs,
                     const std::vector<Vfs::ModOverride>& generated_overrides) {
    has_mods_root = false;
    mods_root.clear();
    std::map<std::string, ModFile> disc_map;
    std::map<std::string, VolOverride> vol_map;
    scan_builtin(disc_map, vol_map);
    for (const auto& mod : ordered_mod_dirs) {
      std::error_code ec;
      if (fs::is_directory(mod, ec) && !ec) scan_one_mod_dir(mod, disc_map, vol_map);
    }
    for (const auto& ov : generated_overrides) {
      std::string path = ov.path;
      std::replace(path.begin(), path.end(), '\\', '/');
      while (!path.empty() && path.front() == '/') path.erase(path.begin());
      if (path.rfind("GT.VOL/", 0) == 0) path.erase(0, 7);
      else if (path.rfind("gt.vol/", 0) == 0) path.erase(0, 7);
      if (path.empty() || path.find("..") != std::string::npos) continue;
      auto bytes = ov.make ? nullptr : std::make_shared<const std::vector<uint8_t>>(ov.bytes);
      std::string lower = lower_str(path);
      if (lower.rfind("psp_game/", 0) == 0) {
        if (ov.make || !ov.same_as.empty()) continue;  // only files of the volume are made later
        ModFile mf;
        mf.display = path;
        mf.bytes = bytes;
        disc_map[lower] = std::move(mf);
      } else {
        VolOverride vo;
        vo.path = path;
        vo.bytes = bytes;
        vo.aside = ov.aside;
        vo.make = ov.make;
        vo.size = ov.size;
        vo.same_as = ov.same_as;
        vol_map[lower] = std::move(vo);
      }
    }
    apply_overrides(disc_map, vol_map);
  }

  bool mod_dir_exists(const std::string& lower) {
    if (lower.empty()) return !disc_overrides.empty();
    const std::string prefix = lower + "/";
    for (const auto& kv : disc_overrides) {
      const std::string& k = kv.first;
      if (k.size() > prefix.size() && k.compare(0, prefix.size(), prefix) == 0) return true;
    }
    return false;
  }

  void mount_device(std::string device, fs::path path) {
    device = lower_str(device);
    if (!device.empty() && device.back() != ':') device.push_back(':');
    auto m = std::make_shared<Mount>();
    if (device == "ms0:") {
      m->is_ms0 = true;
      m->root = std::move(path);
    } else if (device == "disc0:" || device == "umd0:") {
      std::error_code ec;
      if (fs::is_directory(path, ec) && !ec) m->disc = make_dir_backend(path);
      else m->disc = make_iso_backend(path);
      m->vol_view = nullptr;
    } else {
      throw std::runtime_error("VFS: unsupported device");
    }
    mounts[device] = m;
    if (!m->is_ms0) rebuild_view(*m);
  }

  void set_override_dir(fs::path root) {
    set_dirs.clear();
    set_overrides.clear();
    has_mods_root = !root.empty();
    mods_root = std::move(root);
    scan_mods();
  }

  void set_builtin(fs::path dir) {
    builtin_dir = std::move(dir);
    if (has_mods_root) scan_mods();
    else set_mods_impl(set_dirs, set_overrides);
  }

  int open_disc(Mount& mount, const ParsedPath& pp, int flags, int accesstype, std::shared_ptr<ByteFile>& out) {
    (void)accesstype;
    if ((flags & 3) == 0) return KErrEINVAL;
    if ((flags & 3) & 2) return KErrEROFS;
    if (flags & (PSP_O_CREAT | PSP_O_TRUNC | PSP_O_EXCL)) return KErrEROFS;
    if (pp.lower == "psp_game/usrdir/gt.vol" && mount.vol_view) {
      if (pp.trailing_slash) return KErrENOTDIR;
      out = mount.vol_view;
      return 0;
    }
    auto ov = disc_overrides.find(pp.lower);
    if (ov != disc_overrides.end()) {
      if (pp.trailing_slash) return KErrENOTDIR;
      if (ov->second.bytes) {
        out = std::make_shared<BufferFile>(ov->second.bytes);
        return 0;
      }
      auto hf = std::make_shared<HostFile>(ov->second.host, false);
      if (!hf->open()) return KErrENOENT;
      out = hf;
      return 0;
    }
    uint64_t size = 0;
    DiscFind found = mount.disc->find(pp.lower, size);
    if (found == DiscFind::kMissing) {
      if (mod_dir_exists(pp.lower)) return KErrEISDIR;
      return KErrENOENT;
    }
    if (found == DiscFind::kNotDir) return KErrENOTDIR;
    if (found == DiscFind::kDir) return KErrEISDIR;
    if (pp.trailing_slash) return KErrENOTDIR;
    auto file = mount.disc->open(pp.lower);
    if (!file) return KErrENOENT;
    out = std::shared_ptr<ByteFile>(std::move(file));
    return 0;
  }

  int open_ms0(const fs::path& root, const ParsedPath& pp, int flags, std::shared_ptr<ByteFile>& out) {
    int access = flags & 3;
    if (access == 0) return KErrEINVAL;
    bool want_write = (access & 2) != 0;
    if ((flags & PSP_O_TRUNC) && !want_write) return KErrEACCES;
    HRes hr = resolve_host(root, pp.parts);
    if (hr.kind == HFind::kNotDir) return KErrENOTDIR;
    bool exists = hr.kind == HFind::kOk;
    fs::path target = hr.actual;
    if (exists && hr.is_dir) return KErrEISDIR;
    if (exists && pp.trailing_slash) return KErrENOTDIR;
    if (exists && (flags & PSP_O_CREAT) && (flags & PSP_O_EXCL)) return KErrEEXIST;
    std::error_code ec;
    if (!exists) {
      if (!(flags & PSP_O_CREAT)) return KErrENOENT;
      if (pp.parts.empty() || pp.trailing_slash) return KErrENOTDIR;
      fs::path parent = target.parent_path();
      if (!fs::is_directory(parent, ec) || ec) {
        return fs::exists(parent, ec) && !ec ? KErrENOTDIR : KErrENOENT;
      }
      std::ofstream touch(target, std::ios::binary);
      if (!touch) return KErrEACCES;
    } else if (flags & PSP_O_TRUNC) {
      fs::resize_file(target, 0, ec);
      if (ec) return KErrEACCES;
    }
    auto hf = std::make_shared<HostFile>(target, want_write);
    if (!hf->open()) return KErrEACCES;
    out = hf;
    return 0;
  }

  int getstat_impl(const ParsedPath& pp, Stat* st) {
    if (!st) return KErrEINVAL;
    Mount* mount = find_mount(pp.device);
    if (!mount) return KErrENODEV;
    if (mount->is_ms0) {
      HRes hr = resolve_host(mount->root, pp.parts);
      if (hr.kind == HFind::kNotDir) return KErrENOTDIR;
      if (hr.kind == HFind::kMissing) return KErrENOENT;
      std::error_code ec;
      if (hr.is_dir) {
        *st = make_stat(true, 0);
      } else {
        if (pp.trailing_slash) return KErrENOTDIR;
        auto sz = fs::file_size(hr.actual, ec);
        *st = make_stat(false, ec ? 0 : sz);
      }
      return 0;
    }
    if (pp.lower == "psp_game/usrdir/gt.vol" && mount->vol_view) {
      if (pp.trailing_slash) return KErrENOTDIR;
      *st = make_stat(false, mount->vol_view->size());
      return 0;
    }
    auto ov = disc_overrides.find(pp.lower);
    if (ov != disc_overrides.end()) {
      if (pp.trailing_slash) return KErrENOTDIR;
      if (ov->second.bytes) {
        *st = make_stat(false, ov->second.bytes->size());
        return 0;
      }
      std::error_code ec;
      if (!fs::is_regular_file(ov->second.host, ec) || ec) return KErrENOENT;
      auto sz = fs::file_size(ov->second.host, ec);
      *st = make_stat(false, ec ? 0 : sz);
      return 0;
    }
    uint64_t size = 0;
    DiscFind found = mount->disc->find(pp.lower, size);
    if (found == DiscFind::kMissing) {
      if (mod_dir_exists(pp.lower)) {
        *st = make_stat(true, 0);
        return 0;
      }
      return KErrENOENT;
    }
    if (found == DiscFind::kNotDir) return KErrENOTDIR;
    if (found == DiscFind::kDir) {
      *st = make_stat(true, 0);
      return 0;
    }
    if (pp.trailing_slash) return KErrENOTDIR;
    *st = make_stat(false, size);
    return 0;
  }

  std::string mod_child_name(const ModFile& mf, const std::string& lower_dir, const std::string& first_lower) {
    auto disp = split_slash(mf.display);
    size_t idx = 0;
    if (!lower_dir.empty()) idx = static_cast<size_t>(std::count(lower_dir.begin(), lower_dir.end(), '/')) + 1;
    if (idx < disp.size()) return disp[idx];
    return first_lower;
  }

  int build_disc_dir_listing(Mount& mount, const std::string& lower, std::vector<DirItem>& items) {
    if (!lower.empty() && disc_overrides.count(lower)) return KErrENOTDIR;
    uint64_t size = 0;
    DiscFind found = mount.disc->find(lower, size);
    if (found == DiscFind::kFile || found == DiscFind::kNotDir) return KErrENOTDIR;
    std::vector<std::pair<std::string, bool>> base;
    if (found == DiscFind::kDir) {
      mount.disc->list(lower, base);
    } else if (found == DiscFind::kMissing) {
      if (lower.empty() || !mod_dir_exists(lower)) return KErrENOENT;
    }
    std::map<std::string, DirItem> rest;
    for (auto& ent : base) {
      DirItem item;
      item.name = ent.first;
      uint64_t fsz = 0;
      if (!ent.second) {
        std::string child = lower.empty() ? lower_str(ent.first) : lower + "/" + lower_str(ent.first);
        uint64_t s2 = 0;
        if (mount.vol_view && child == "psp_game/usrdir/gt.vol") fsz = mount.vol_view->size();
      else if (mount.disc->find(child, s2) == DiscFind::kFile) fsz = s2;
      }
      item.st = make_stat(ent.second, fsz);
      rest[lower_str(ent.first)] = item;
    }
    const std::string prefix = lower.empty() ? std::string() : lower + "/";
    for (const auto& kv : disc_overrides) {
      const std::string& key = kv.first;
      if (!lower.empty() && (key.size() <= prefix.size() || key.compare(0, prefix.size(), prefix) != 0)) continue;
      if (lower.empty() && key.empty()) continue;
      std::string rel = key.substr(prefix.size());
      if (rel.empty()) continue;
      size_t slash = rel.find('/');
      bool child_is_dir = slash != std::string::npos;
      std::string first_l = child_is_dir ? rel.substr(0, slash) : rel;
      std::string display = mod_child_name(kv.second, lower, first_l);
      DirItem item;
      item.name = display;
      uint64_t fsz = 0;
      if (!child_is_dir) {
        if (kv.second.bytes) fsz = kv.second.bytes->size();
        else {
          std::error_code ec;
          auto fs_sz = fs::file_size(kv.second.host, ec);
          if (!ec) fsz = fs_sz;
        }
      }
      item.st = make_stat(child_is_dir, fsz);
      rest[lower_str(first_l)] = item;
    }
    items.clear();
    items.push_back({".", make_stat(true, 0)});
    items.push_back({"..", make_stat(true, 0)});
    for (auto& kv : rest) items.push_back(kv.second);
    (void)mount;
    return 0;
  }

  int build_ms0_dir_listing(const fs::path& root, const ParsedPath& pp, std::vector<DirItem>& items) {
    HRes hr = resolve_host(root, pp.parts);
    if (hr.kind == HFind::kNotDir) return KErrENOTDIR;
    if (hr.kind == HFind::kMissing) return KErrENOENT;
    if (hr.kind != HFind::kOk || !hr.is_dir) return KErrENOTDIR;
    std::map<std::string, DirItem> rest;
    std::error_code ec;
    for (fs::directory_iterator it(hr.actual, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) {
      std::error_code dec;
      std::string name = it->path().filename().string();
      bool is_dir = it->is_directory(dec) && !dec;
      uint64_t sz = 0;
      if (!is_dir) {
        std::error_code sec;
        auto s = fs::file_size(it->path(), sec);
        if (!sec) sz = s;
      }
      DirItem item;
      item.name = name;
      item.st = make_stat(is_dir, sz);
      rest[lower_str(name)] = item;
    }
    items.clear();
    items.push_back({".", make_stat(true, 0)});
    items.push_back({"..", make_stat(true, 0)});
    for (auto& kv : rest) items.push_back(kv.second);
    return 0;
  }

  int open_parsed(const ParsedPath& pp, int flags, int mode) {
    (void)mode;
    Mount* mount = find_mount(pp.device);
    if (!mount) return KErrENODEV;
    std::shared_ptr<ByteFile> file;
    int rc;
    if (mount->is_ms0) rc = open_ms0(mount->root, pp, flags, file);
    else rc = open_disc(*mount, pp, flags, flags & 3, file);
    if (rc != 0) return rc;
    int fd = alloc_fd();
    OpenFile of;
    of.file = file;
    of.flags = flags;
    of.writable = mount->is_ms0 && ((flags & 2) != 0);
    of.append = mount->is_ms0 && ((flags & PSP_O_APPEND) != 0);
    of.pos = of.append ? file->size() : 0;
    files[fd] = std::move(of);
    return fd;
  }

  int close_impl(int fd) {
    auto it = files.find(fd);
    if (it == files.end()) return KErrEBADF;
    if (it->second.file) it->second.file->flush();
    files.erase(it);
    return 0;
  }

  int64_t read_impl(int fd, void* dst, int64_t n) {
    auto it = files.find(fd);
    if (it == files.end()) return KErrEBADF;
    if (n < 0) return KErrEINVAL;
    if (n == 0) return 0;
    if (!dst) return KErrEFAULT;
    if (((it->second.flags & 3) & 1) == 0) return KErrEBADF;
    uint64_t got = it->second.file->read(it->second.pos, dst, static_cast<uint64_t>(n));
    it->second.pos += got;
    return static_cast<int64_t>(got);
  }

  int64_t write_impl(int fd, const void* src, int64_t n) {
    auto it = files.find(fd);
    if (it == files.end()) return KErrEBADF;
    if (n < 0) return KErrEINVAL;
    if (n == 0) return 0;
    if (!src) return KErrEFAULT;
    if (((it->second.flags & 3) & 2) == 0 || !it->second.writable) return KErrEBADF;
    uint64_t at = it->second.append ? it->second.file->size() : it->second.pos;
    uint64_t wrote = it->second.file->write(at, src, static_cast<uint64_t>(n));
    if (wrote == 0) return KErrEIO;
    it->second.pos = at + wrote;
    return static_cast<int64_t>(wrote);
  }

  int64_t lseek_impl(int fd, int64_t off, int whence) {
    auto it = files.find(fd);
    if (it == files.end()) return KErrEBADF;
    int64_t base = 0;
    if (whence == PSP_SEEK_SET) base = 0;
    else if (whence == PSP_SEEK_CUR) base = static_cast<int64_t>(it->second.pos);
    else if (whence == PSP_SEEK_END) base = static_cast<int64_t>(it->second.file->size());
    else return KErrEINVAL;
    if (off > 0 && base > INT64_MAX - off) return KErrEINVAL;
    if (off < 0 && (off == std::numeric_limits<int64_t>::min() || base < -off)) return KErrEINVAL;
    int64_t np = base + off;
    if (np < 0) return KErrEINVAL;
    it->second.pos = static_cast<uint64_t>(np);
    return np;
  }

  int dopen_impl(const ParsedPath& pp) {
    Mount* mount = find_mount(pp.device);
    if (!mount) return KErrENODEV;
    std::vector<DirItem> items;
    int rc;
    if (mount->is_ms0) rc = build_ms0_dir_listing(mount->root, pp, items);
    else rc = build_disc_dir_listing(*mount, pp.lower, items);
    if (rc != 0) return rc;
    int dfd = alloc_dfd();
    DirState ds;
    ds.entries = std::move(items);
    ds.next = 0;
    dirs[dfd] = std::move(ds);
    return dfd;
  }

  int dread_impl(int dfd, DirEntry* out) {
    auto it = dirs.find(dfd);
    if (it == dirs.end()) return KErrEBADF;
    if (!out) return KErrEFAULT;
    if (it->second.next >= it->second.entries.size()) return 0;
    const DirItem& item = it->second.entries[it->second.next++];
    *out = DirEntry{};
    out->d_stat = item.st;
    size_t n = std::min<size_t>(item.name.size(), 255);
    std::memcpy(out->d_name, item.name.data(), n);
    out->d_name[n] = '\0';
    return 1;
  }

  int dclose_impl(int dfd) {
    auto it = dirs.find(dfd);
    if (it == dirs.end()) return KErrEBADF;
    dirs.erase(it);
    return 0;
  }
};

Vfs::Vfs() : impl_(std::make_unique<Impl>()) {}
Vfs::~Vfs() = default;

void Vfs::mount(std::string device, std::filesystem::path iso_or_dir) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  impl_->mount_device(std::move(device), std::move(iso_or_dir));
}

void Vfs::add_override_dir(std::filesystem::path mods_root) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  impl_->set_override_dir(std::move(mods_root));
}

void Vfs::set_mods(const std::vector<std::filesystem::path>& ordered_mod_dirs,
                   const std::vector<ModOverride>& generated_overrides) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  impl_->set_dirs = ordered_mod_dirs;
  impl_->set_overrides = generated_overrides;
  impl_->set_mods_impl(impl_->set_dirs, impl_->set_overrides);
}

void Vfs::set_builtin_dir(std::filesystem::path dir) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  impl_->set_builtin(std::move(dir));
}

bool Vfs::put_aside(std::string_view path, const std::vector<uint8_t>& data) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  // disc0: and umd0: each have a view of their own, built alike: the same file goes to the same place in both.
  bool put = false;
  for (const auto& [device, mount] : impl_->mounts)
    if (!mount->is_ms0 && mount->vol_view != nullptr) put = mount->vol_view->put_aside(path, data);
  return put;
}

const VolEntry* Vfs::volume_aside(std::string_view path) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  const auto* disc = impl_->find_mount("disc0:");
  if (disc == nullptr || disc->vol_view == nullptr) return nullptr;
  while (path.starts_with('/')) path.remove_prefix(1);
  return disc->vol_view->aside(path);
}

int Vfs::open(std::string_view path, int flags, int mode) {
  ParsedPath pp;
  int rc = parse_path(path, pp);
  if (rc != 0) return rc;
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->open_parsed(pp, flags, mode);
}

int Vfs::close(int fd) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->close_impl(fd);
}

int64_t Vfs::read(int fd, void* dst, int64_t n) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->read_impl(fd, dst, n);
}

int64_t Vfs::write(int fd, const void* src, int64_t n) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->write_impl(fd, src, n);
}

int64_t Vfs::lseek(int fd, int64_t off, int whence) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->lseek_impl(fd, off, whence);
}

int Vfs::getstat(std::string_view path, Stat* st) {
  ParsedPath pp;
  int rc = parse_path(path, pp);
  if (rc != 0) return rc;
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->getstat_impl(pp, st);
}

bool Vfs::modified(std::string_view path, DateTime* out) {
  ParsedPath pp;
  if (parse_path(path, pp) != 0) return false;
  std::lock_guard<std::mutex> lock(impl_->mu);
  auto* mount = impl_->find_mount(pp.device);
  if (!mount || !mount->is_ms0) return false;
  const HRes hr = resolve_host(mount->root, pp.parts);
  if (hr.kind != HFind::kOk) return false;
  std::error_code ec;
  const auto written = fs::last_write_time(hr.actual, ec);
  if (ec) return false;
  // shortcut: std::chrono::clock_cast is missing from mingw's library, so the file clock is shifted by hand.
  const auto since = written - fs::file_time_type::clock::now();
  const std::time_t at = std::chrono::system_clock::to_time_t(
      std::chrono::system_clock::now() + std::chrono::duration_cast<std::chrono::system_clock::duration>(since));
  const std::tm* local = std::localtime(&at);
  if (!local) return false;
  *out = {static_cast<uint16_t>(local->tm_year + 1900), static_cast<uint16_t>(local->tm_mon + 1),
          static_cast<uint16_t>(local->tm_mday), static_cast<uint16_t>(local->tm_hour),
          static_cast<uint16_t>(local->tm_min), static_cast<uint16_t>(local->tm_sec), 0};
  return true;
}

int Vfs::mkdir(std::string_view path) {
  ParsedPath pp;
  int rc = parse_path(path, pp);
  if (rc != 0) return rc;
  std::lock_guard<std::mutex> lock(impl_->mu);
  auto* mount = impl_->find_mount(pp.device);
  if (!mount) return KErrENODEV;
  if (!mount->is_ms0) return KErrEROFS;
  HRes hr = resolve_host(mount->root, pp.parts);
  if (hr.kind == HFind::kNotDir) return KErrENOTDIR;
  if (hr.kind == HFind::kOk) return KErrEEXIST;
  std::error_code ec;
  if (!std::filesystem::is_directory(hr.actual.parent_path(), ec)) return KErrENOENT;
  return std::filesystem::create_directory(hr.actual, ec) && !ec ? 0 : KErrEACCES;
}

bool Vfs::put_file(std::string_view path, std::string_view bytes) {
  ParsedPath pp;
  if (parse_path(path, pp) != 0 || pp.parts.empty() || pp.trailing_slash) return false;
  std::lock_guard<std::mutex> lock(impl_->mu);
  auto* mount = impl_->find_mount(pp.device);
  if (!mount || !mount->is_ms0) return false;
  const HRes hr = resolve_host(mount->root, pp.parts);
  if (hr.kind == HFind::kNotDir || (hr.kind == HFind::kOk && hr.is_dir)) return false;
  return write_whole(hr.actual, bytes);
}

int Vfs::dopen(std::string_view path) {
  ParsedPath pp;
  int rc = parse_path(path, pp);
  if (rc != 0) return rc;
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->dopen_impl(pp);
}

int Vfs::dread(int dfd, DirEntry* out) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->dread_impl(dfd, out);
}

int Vfs::dclose(int dfd) {
  std::lock_guard<std::mutex> lock(impl_->mu);
  return impl_->dclose_impl(dfd);
}

}  // namespace gt::vfs
