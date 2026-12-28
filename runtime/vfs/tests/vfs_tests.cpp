// VFS module tests (M2 contract). MIT licensed.
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "vfs/vfs.hpp"
#include "vfs/vol.hpp"

namespace fs = std::filesystem;

static int g_failures = 0;

#define CHECK(cond)                                                           \
  do {                                                                        \
    if (!(cond)) {                                                            \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                           \
    }                                                                         \
  } while (0)

namespace {

std::string repo_root() { return GT_REPO_ROOT; }

std::string read_file(const fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

class HostByteFile : public gt::vfs::ByteFile {
 public:
  explicit HostByteFile(const fs::path& path) : in_(path, std::ios::binary) {
    in_.seekg(0, std::ios::end);
    auto n = in_.tellg();
    size_ = n > 0 ? static_cast<uint64_t>(n) : 0;
    in_.seekg(0, std::ios::beg);
  }
  bool ok() const { return in_.is_open(); }
  uint64_t size() const override { return size_; }
  uint64_t read(uint64_t off, void* dst, uint64_t len) override {
    if (off >= size_ || len == 0) return 0;
    if (len > size_ - off) len = size_ - off;
    in_.clear();
    in_.seekg(static_cast<std::streamoff>(off), std::ios::beg);
    if (!in_) return 0;
    in_.read(static_cast<char*>(dst), static_cast<std::streamsize>(len));
    std::streamsize got = in_.gcount();
    return got > 0 ? static_cast<uint64_t>(got) : 0;
  }

 private:
  std::ifstream in_;
  uint64_t size_ = 0;
};

std::string lower_all(std::string s) {
  for (char& c : s) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
  }
  return s;
}

std::vector<fs::path> list_files(const fs::path& root) {
  std::vector<fs::path> files;
  for (auto& e : fs::recursive_directory_iterator(root)) {
    if (e.is_regular_file()) files.push_back(fs::relative(e.path(), root));
  }
  std::sort(files.begin(), files.end());
  return files;
}

uint64_t toc_varint(const std::vector<uint8_t>& buf, size_t& pos) {
  uint8_t b = buf[pos++];
  uint64_t v = b & 0x7Fu;
  while (b & 0x80u) {
    v = (v + 1) << 7;
    b = buf[pos++];
    v += b & 0x7Fu;
  }
  return v;
}

std::string toc_name(const std::vector<uint8_t>& buf, size_t& pos) {
  uint64_t n = toc_varint(buf, pos);
  std::string s(reinterpret_cast<const char*>(buf.data() + pos), static_cast<size_t>(n));
  pos += static_cast<size_t>(n);
  return s;
}

struct TocPageSummary {
  bool is_index = false;
  std::vector<std::string> items;
};

std::vector<TocPageSummary> parse_toc_pages(gt::vfs::ByteFile& file) {
  std::vector<uint8_t> hdr(0x800);
  if (file.read(0, hdr.data(), hdr.size()) != hdr.size()) return {};
  uint8_t fields[32];
  for (size_t i = 0; i < 32; ++i) fields[i] = gt::vfs::kVolSbox[hdr[4 + i]];
  auto u32 = [&](size_t off) {
    return static_cast<uint32_t>(fields[off]) | (static_cast<uint32_t>(fields[off + 1]) << 8) |
           (static_cast<uint32_t>(fields[off + 2]) << 16) |
           (static_cast<uint32_t>(fields[off + 3]) << 24);
  };
  uint32_t toc_block = u32(12);
  uint32_t folder_count = u32(20);
  uint32_t toc_length = u32(24);
  uint64_t toc_offset = (1ull + toc_block) * 0x800u;
  std::vector<uint8_t> toc(toc_length);
  if (file.read(toc_offset, toc.data(), toc.size()) != toc.size()) return {};
  for (uint8_t& b : toc) b = gt::vfs::kVolSbox[b];
  std::vector<uint32_t> bnd(folder_count);
  for (uint32_t i = 0; i < folder_count; ++i) {
    bnd[i] = static_cast<uint32_t>(toc[i * 2]) | (static_cast<uint32_t>(toc[i * 2 + 1]) << 8);
  }
  std::vector<TocPageSummary> out;
  for (uint32_t pi = 0; pi + 1 < folder_count; ++pi) {
    size_t start = static_cast<size_t>(bnd[pi]) * 0x40;
    size_t end = static_cast<size_t>(bnd[pi + 1]) * 0x40;
    (void)end;
    uint32_t v = static_cast<uint32_t>(toc[start]) |
                 ((static_cast<uint32_t>(toc[start + 1]) & 0x0Fu) << 8);
    TocPageSummary ps;
    ps.is_index = (v & 1u) != 0;
    uint32_t count = v >> 1;
    size_t pos = start + (12u * count + 7u) / 8u;
    for (uint32_t i = 0; i < count; ++i) {
      if (ps.is_index) {
        uint8_t hi = toc[pos++];
        std::string key = toc_name(toc, pos);
        uint8_t lo = toc[pos++];
        uint32_t child = (static_cast<uint32_t>(hi) << 8) | lo;
        ps.items.push_back("I:" + key + ":" + std::to_string(child));
      } else {
        uint8_t hdrb = toc[pos++];
        bool is_dir = (hdrb & 1u) != 0;
        bool compressed = (hdrb & 2u) != 0;
        std::string name = toc_name(toc, pos);
        if (is_dir) {
          uint8_t lo = toc[pos++];
          uint32_t child = (static_cast<uint32_t>(hdrb >> 2) << 8) | lo;
          ps.items.push_back("D:" + name + ":" + std::to_string(child));
        } else {
          (void)toc_varint(toc, pos);
          uint64_t usize = 0;
          if (compressed) {
            (void)toc_varint(toc, pos);
            usize = toc_varint(toc, pos);
          } else {
            usize = toc_varint(toc, pos);
          }
          ps.items.push_back("F:" + name + ":" + std::to_string(usize));
        }
      }
    }
    out.push_back(std::move(ps));
  }
  return out;
}

bool same_pages(const std::vector<TocPageSummary>& a, const std::vector<TocPageSummary>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (a[i].is_index != b[i].is_index || a[i].items != b[i].items) return false;
  }
  return true;
}

}  // namespace

int main() {
  using namespace gt::vfs;

  const fs::path root = repo_root();
  const fs::path iso = root / "ISO" / "Gran Turismo.iso";
  const fs::path extracted = root / "extracted" / "iso";
  if (!fs::exists(iso) || !fs::exists(extracted)) {
    std::puts("skipped: needs the disc, ISO/Gran Turismo.iso and its files in extracted/iso");
    return 77;
  }

  Vfs v;
  v.mount("disc0:", extracted);
  {
    Stat st{};
    CHECK(v.getstat("disc0:/PSP_GAME/PARAM.SFO", &st) == 0);
    CHECK(st.st_size == static_cast<int64_t>(564));
    CHECK((st.st_mode & 0xF000u) == 0x2000u);
    CHECK(v.getstat("disc0:/no/such/file", &st) == KErrENOENT);
    CHECK(v.getstat("baddev:/x", &st) == KErrENODEV);
    Stat st2{};
    CHECK(v.getstat("disc0:/PSP_GAME", &st2) == 0);
    CHECK((st2.st_mode & 0xF000u) == 0x1000u);
  }
  {
    int fd = v.open("disc0:/PSP_GAME/PARAM.SFO", PSP_O_RDONLY, 0);
    CHECK(fd >= 0);
    if (fd >= 0) {
      char buf[16];
      int64_t n = v.read(fd, buf, sizeof(buf));
      CHECK(n == 16);
      CHECK(v.lseek(fd, 0, PSP_SEEK_SET) == 0);
      CHECK(v.lseek(fd, 4, PSP_SEEK_CUR) == 4);
      CHECK(v.lseek(fd, 0, PSP_SEEK_END) == 564);
      CHECK(v.lseek(fd, 0, 7) == KErrEINVAL);
      CHECK(v.lseek(fd, std::numeric_limits<int64_t>::min(), PSP_SEEK_CUR) == KErrEINVAL);
      CHECK(v.read(fd, buf, 1) == 0);
      CHECK(v.close(fd) == 0);
      CHECK(v.close(fd) == KErrEBADF);
      CHECK(v.read(fd, buf, 1) == KErrEBADF);
    }
    CHECK(v.open("disc0:/PSP_GAME/PARAM.SFO", PSP_O_RDWR, 0) == KErrEROFS);
    CHECK(v.open("disc0:/PSP_GAME", PSP_O_RDONLY, 0) == KErrEISDIR);
    CHECK(v.open("disc0:/missing", PSP_O_RDONLY, 0) == KErrENOENT);
    CHECK(v.open("disc0:/PSP_GAME/PARAM.SFO/", PSP_O_RDONLY, 0) == KErrENOTDIR);
    Stat st3{};
    CHECK(v.getstat("disc0:/PSP_GAME/PARAM.SFO/", &st3) == KErrENOTDIR);
    CHECK(v.open("disc0:/PSP_GAME/./USRDIR/../PARAM.SFO", PSP_O_RDONLY, 0) >= 0);
    // case-insensitive + device alias
    int fd2 = v.open("umd0:/psp_game/param.sfo", PSP_O_RDONLY, 0);
    CHECK(fd2 >= 0);
    if (fd2 >= 0) v.close(fd2);
  }
  {
    int dfd = v.dopen("disc0:/");
    CHECK(dfd >= 0);
    if (dfd >= 0) {
      bool saw_param = false;
      bool saw_psp = false;
      DirEntry de{};
      while (v.dread(dfd, &de) == 1) {
        if (std::strcmp(de.d_name, "UMD_DATA.BIN") == 0) saw_param = true;
        if (std::strcmp(de.d_name, "PSP_GAME") == 0) saw_psp = true;
      }
      CHECK(saw_param);
      CHECK(saw_psp);
      CHECK(v.dclose(dfd) == 0);
      CHECK(v.dread(dfd, &de) == KErrEBADF);
    }
    CHECK(v.dopen("disc0:/PSP_GAME/PARAM.SFO") == KErrENOTDIR);
    CHECK(v.dopen("disc0:/missing") == KErrENOENT);
  }

  {
    Vfs viso;
    viso.mount("disc0:", iso);
    std::vector<uint8_t> buf_a(1 << 20);
    std::vector<uint8_t> buf_b(1 << 20);
    auto files = list_files(extracted);
    CHECK(!files.empty());
    for (const auto& rel : files) {
      std::string path = "disc0:/" + lower_all(rel.generic_string());
      int fa = v.open(path, PSP_O_RDONLY, 0);
      int fb = viso.open(path, PSP_O_RDONLY, 0);
      CHECK(fa >= 0);
      CHECK(fb >= 0);
      if (fa < 0 || fb < 0) {
        if (fa >= 0) v.close(fa);
        if (fb >= 0) viso.close(fb);
        continue;
      }
      bool same = true;
      while (true) {
        int64_t na = v.read(fa, buf_a.data(), static_cast<int64_t>(buf_a.size()));
        int64_t nb = viso.read(fb, buf_b.data(), static_cast<int64_t>(buf_b.size()));
        if (na < 0 || nb < 0 || na != nb) {
          same = false;
          break;
        }
        if (na == 0) break;
        if (std::memcmp(buf_a.data(), buf_b.data(), static_cast<size_t>(na)) != 0) {
          same = false;
          break;
        }
      }
      CHECK(same);
      Stat sa{}, sb{};
      CHECK(v.getstat(path, &sa) == 0);
      CHECK(viso.getstat(path, &sb) == 0);
      CHECK(sa.st_size == sb.st_size);
      v.close(fa);
      viso.close(fb);
    }
  }

  auto volunteer_orig = std::make_shared<HostByteFile>(extracted / "PSP_GAME" / "USRDIR" / "GT.VOL");
  CHECK(volunteer_orig->ok());
  auto volume = Volume::load(*volunteer_orig);
  CHECK(volume->header().folder_count == 314);
  CHECK(volume->header().toc_block == 126);
  CHECK(volume->header().data_block == 255);
  CHECK(volume->entries().size() == 21211);
  CHECK(volume->dirs().size() == 200);
  const VolEntry* fe = volume->find("/TEXTDATA/gt5m/buy_car/cardata/amuse000.xml");
  CHECK(fe != nullptr);
  if (fe) {
    CHECK(fe->compressed);
    CHECK(fe->usize == 201);
    std::vector<uint8_t> data;
    CHECK(volume->read_entry(*fe, *volunteer_orig, data));
    CHECK(data.size() == 201);
    fs::path ex = root / "extracted" / "vol" / fe->path;
    if (fs::exists(ex)) CHECK(std::string(data.begin(), data.end()) == read_file(ex));
    else CHECK(std::string(data.begin(), data.end()).rfind("<?xml", 0) == 0);
  }
  const VolEntry* unc = nullptr;
  for (const auto& e : volume->entries()) {
    if (!e.compressed && e.usize >= 20 && e.usize <= 2000) {
      unc = &e;
      break;
    }
  }
  CHECK(unc != nullptr);
  if (unc) {
    std::vector<uint8_t> data;
    CHECK(volume->read_entry(*unc, *volunteer_orig, data));
    CHECK(data.size() == unc->usize);
    fs::path ex = root / "extracted" / "vol" / unc->path;
    if (fs::exists(ex)) CHECK(std::string(data.begin(), data.end()) == read_file(ex));
  }
  CHECK(volume->find("/no/such/entry") == nullptr);

  auto orig_pages = parse_toc_pages(*volunteer_orig);
  CHECK(orig_pages.size() == 313);
  {
    auto view0 = VolView::build(volunteer_orig, {});
    CHECK(view0 && view0->is_passthrough());
    CHECK(view0->size() == volunteer_orig->size());
    bool same = true;
    std::vector<uint8_t> a(1 << 20);
    std::vector<uint8_t> b(1 << 20);
    for (uint64_t off = 0; off < view0->size(); off += a.size()) {
      uint64_t want = std::min<uint64_t>(a.size(), view0->size() - off);
      uint64_t na = volunteer_orig->read(off, a.data(), want);
      uint64_t nb = view0->read(off, b.data(), want);
      if (na != want || nb != want || std::memcmp(a.data(), b.data(), static_cast<size_t>(want)) != 0) {
        same = false;
        break;
      }
    }
    CHECK(same);
  }
  {
    auto rebuilt0 = VolView::build(volunteer_orig, {}, true);
    CHECK(rebuilt0 && !rebuilt0->is_passthrough());
    CHECK(rebuilt0->size() == volunteer_orig->size());
    CHECK(same_pages(orig_pages, parse_toc_pages(*rebuilt0)));
  }
  {
    // More new files than the TOC's own blocks can list: the data moves, every file stays readable.
    std::vector<VolOverride> many(2000);
    for (size_t i = 0; i < many.size(); ++i) {
      const std::string name = "mod/file" + std::to_string(i);
      many[i] = {name, {}, std::make_shared<const std::vector<uint8_t>>(name.begin(), name.end())};
    }
    auto grown = VolView::build(volunteer_orig, many);
    auto listed = Volume::load(*grown);
    CHECK(listed->header().data_offset > volume->header().data_offset);
    CHECK(listed->entries().size() == volume->entries().size() + many.size());
    std::vector<uint8_t> before, after;
    for (size_t i = 0; i < volume->entries().size(); i += 500) {
      const VolEntry& entry = volume->entries()[i];
      const VolEntry* moved = listed->find(entry.path);
      CHECK(moved && volume->read_entry(entry, *volunteer_orig, before) && listed->read_entry(*moved, *grown, after) && before == after);
    }
    const VolEntry* last = listed->find(many.back().path);
    CHECK(last && listed->read_entry(*last, *grown, after) && after == *many.back().bytes);
    // Files put beside the table while the game runs (a mod read again): new, then replaced, packed or not, and the
    // table's files stay where they are.
    const std::vector<uint8_t> packed(5000, 7), plain{1, 2, 3};
    for (const auto* data : {&packed, &plain}) {
      CHECK(grown->put_aside("Scripts/gtmod/slot0.adc", *data));
      const VolEntry* aside = grown->aside("scripts/gtmod/slot0.adc");
      CHECK(aside && listed->read_entry(*aside, *grown, after) && after == *data);
    }
    CHECK(listed->read_entry(*last, *grown, after) && after == *many.back().bytes);
  }

  // Files made when looked up: each reads back as made, also after others have taken its place.
  {
    std::vector<VolOverride> lazy(kMadeFiles + 40);
    int made = 0;
    for (size_t i = 0; i < lazy.size(); ++i) {
      lazy[i].path = "piece_gt5m/gtmod/lazy_" + std::to_string(i) + ".img";
      lazy[i].aside = true;
      lazy[i].size = static_cast<uint32_t>(100 + i);
      lazy[i].make = [i, &made] {
        ++made;
        return std::vector<uint8_t>(100 + i, static_cast<uint8_t>(i * 7 + 1));
      };
    }
    auto view = VolView::build(volunteer_orig, lazy);
    CHECK(made == 0);
    const auto volume_of = Volume::load(*view);
    const auto reads = [&](size_t i) {
      const VolEntry* entry = view->aside("Piece_gt5m/gtmod/LAZY_" + std::to_string(i) + ".img");
      std::vector<uint8_t> out;
      return entry != nullptr && volume_of->read_entry(*entry, *view, out) && out == lazy[i].make();
    };
    for (size_t i = 0; i < lazy.size(); ++i) CHECK(reads(i));
    CHECK(reads(0) && reads(lazy.size() - 1) && reads(1));
    made = 0;
    CHECK(view->aside(lazy[1].path) != nullptr && view->aside(lazy[1].path) != nullptr && made == 0);
    CHECK(view->aside("piece_gt5m/gtmod/none.img") == nullptr);
    CHECK(volume_of->entries().size() == volume->entries().size());
    std::vector<uint8_t> before, after;
    CHECK(volume->read_entry(volume->entries().back(), *volunteer_orig, before) &&
          volume_of->read_entry(*volume_of->find(volume->entries().back().path), *view, after) && before == after);
  }

  const fs::path temp = fs::temp_directory_path();
  const fs::path mods_root = temp / "gt_vfs_test_mods";
  const fs::path dump = temp / "gt_vfs_test_dump.vol";
  const fs::path page_override = temp / "gt_vfs_test_page_override.bin";
  fs::remove_all(mods_root);
  fs::remove(dump);
  fs::remove(page_override);
  {
    const VolEntry* small = nullptr;
    for (const auto& e : volume->entries()) {
      if (!e.compressed && e.usize >= 16 && e.usize <= 600 && e.offset > 200000000ull) {
        small = &e;
        break;
      }
    }
    CHECK(small != nullptr);
    if (small) {
      std::vector<uint8_t> rng(static_cast<size_t>(small->usize));
      uint32_t x = 0x12345678u;
      for (auto& b : rng) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        b = static_cast<uint8_t>(x & 0xFFu);
      }
      std::ofstream out(page_override, std::ios::binary);
      out.write(reinterpret_cast<const char*>(rng.data()), static_cast<std::streamsize>(rng.size()));
      out.close();
      VolOverride ov;
      ov.path = small->path;
      for (char& c : ov.path) {
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
      }
      ov.host_file = page_override;
      auto view1 = VolView::build(volunteer_orig, {ov});
      CHECK(same_pages(orig_pages, parse_toc_pages(*view1)));

      // A file made when it is first read: the game gets its bytes, and it is made once.
      int makes = 0;
      VolOverride later;
      later.path = "car/thumbnail/made.00";
      later.aside = true;
      later.size = 5000;
      later.make = [&makes] {
        ++makes;
        return std::vector<uint8_t>(5000, 7);
      };
      // A file under a second name: the same bytes, as the volume has them after every other change.
      VolOverride second = {}, lost = {};
      second.path = "car/race/second";
      second.same_as = ov.path;
      lost.path = "car/race/lost";
      lost.same_as = "car/race/nothing";
      auto named = VolView::build(volunteer_orig, {second, lost, ov});
      const auto twice = named->aside("CAR/race/second");
      CHECK(twice != nullptr && named->aside("car/race/lost") == nullptr);
      if (twice != nullptr) {
        const auto volume = Volume::load(*named);
        std::vector<uint8_t> one, other;
        CHECK(volume->find(ov.path) != nullptr && volume->read_entry(*volume->find(ov.path), *named, one));
        CHECK(volume->read_entry(*twice, *named, other) && !one.empty() && one == other);
      }
      auto view2 = VolView::build(volunteer_orig, {later});
      const auto made = view2->aside("car/thumbnail/made.00");
      CHECK(made != nullptr && made->usize == 5000 && makes == 0);
      if (made != nullptr) {
        const auto volume = Volume::load(*view2);
        std::vector<uint8_t> first, again;
        CHECK(volume->read_entry(*made, *view2, first) && volume->read_entry(*made, *view2, again));
        CHECK(first == std::vector<uint8_t>(5000, 7) && again == first && makes == 1);
      }
    }
  }
  const std::string target = "textdata/gt5m/buy_car/cardata/amuse000.xml";
  const std::string new_path = "textdata/mod_added/probe.txt";
  const std::string new_content = [] {
    std::string s;
    for (int i = 0; i < 400; ++i) s += "<amuse>MOD</amuse>\n";
    return s;
  }();
  const std::string added_content = "brand new mod entry\n";
  const fs::path mod_file = mods_root / "testmod" / "GT.VOL" / target;
  const fs::path added_file = mods_root / "testmod" / "GT.VOL" / new_path;
  fs::create_directories(mod_file.parent_path());
  fs::create_directories(added_file.parent_path());
  {
    std::ofstream out(mod_file, std::ios::binary);
    out.write(new_content.data(), static_cast<std::streamsize>(new_content.size()));
  }
  {
    std::ofstream out(added_file, std::ios::binary);
    out.write(added_content.data(), static_cast<std::streamsize>(added_content.size()));
  }
  {
    std::ofstream out(mods_root / "load_order.txt");
    out << "# test mods\n" << "testmod\n";
  }
  Vfs vm;
  vm.mount("disc0:", extracted);
  vm.add_override_dir(mods_root);
  Stat vol_st{};
  CHECK(vm.getstat("disc0:/PSP_GAME/USRDIR/GT.VOL", &vol_st) == 0);
  CHECK(vol_st.st_size > static_cast<int64_t>(volunteer_orig->size()));
  {
    int dfd = vm.dopen("disc0:/PSP_GAME/USRDIR");
    CHECK(dfd >= 0);
    if (dfd >= 0) {
      bool saw = false;
      DirEntry de{};
      while (vm.dread(dfd, &de) == 1) {
        if (lower_all(de.d_name) == "gt.vol") {
          saw = true;
          CHECK(de.d_stat.st_size == vol_st.st_size);
        }
      }
      CHECK(saw);
      vm.dclose(dfd);
    }
  }
  int vfd = vm.open("disc0:/psp_game/usrdir/gt.vol", PSP_O_RDONLY, 0);
  CHECK(vfd >= 0);
  bool dumped = false;
  if (vfd >= 0) {
    std::ofstream out(dump, std::ios::binary);
    std::vector<uint8_t> chunk(1 << 20);
    uint64_t total = 0;
    while (true) {
      int64_t n = vm.read(vfd, chunk.data(), static_cast<int64_t>(chunk.size()));
      if (n < 0) break;
      if (n == 0) {
        dumped = true;
        break;
      }
      out.write(reinterpret_cast<const char*>(chunk.data()), n);
      total += static_cast<uint64_t>(n);
    }
    CHECK(total == static_cast<uint64_t>(vol_st.st_size));
    vm.close(vfd);
  }
  CHECK(dumped);
  if (dumped) {
    std::string cmd = "python3 \"" + (root / "runtime" / "vfs" / "tests" / "check_vol_mod.py").string() +
                     "\" \"" + root.string() + "\" \"" + dump.string() + "\" \"" + mod_file.string() +
                     "\" \"" + added_file.string() + "\"";
    int rc = std::system(cmd.c_str());
    CHECK(rc == 0);
  }

  const fs::path mods2 = temp / "gt_vfs_test_mods2";
  fs::remove_all(mods2);
  fs::create_directories(mods2 / "early" / "PSP_GAME" / "USRDIR");
  fs::create_directories(mods2 / "late" / "PSP_GAME" / "USRDIR");
  {
    std::ofstream out(mods2 / "early" / "PSP_GAME" / "USRDIR" / "extra.txt");
    out << "first";
  }
  {
    std::ofstream out(mods2 / "late" / "PSP_GAME" / "USRDIR" / "extra.txt");
    out << "second";
  }
  {
    std::ofstream out(mods2 / "early" / "PSP_GAME" / "PARAM.SFO");
    out << "override_sfo";
  }
  {
    std::ofstream out(mods2 / "load_order.txt");
    out << "early\nlate\n";
  }
  Vfs vo;
  vo.mount("disc0:", extracted);
  vo.add_override_dir(mods2);
  {
    int fd = vo.open("disc0:/PSP_GAME/USRDIR/extra.txt", PSP_O_RDONLY, 0);
    CHECK(fd >= 0);
    if (fd >= 0) {
      char buf[32] = {};
      int64_t n = vo.read(fd, buf, 31);
      CHECK(n == 6);
      CHECK(std::string(buf, 6) == "second");
      vo.close(fd);
    }
    Stat st{};
    CHECK(vo.getstat("disc0:/PSP_GAME/USRDIR/extra.txt", &st) == 0);
    CHECK(st.st_size == 6);
    int fd2 = vo.open("disc0:/PSP_GAME/PARAM.SFO", PSP_O_RDONLY, 0);
    CHECK(fd2 >= 0);
    if (fd2 >= 0) {
      char buf[32] = {};
      int64_t n = vo.read(fd2, buf, 31);
      CHECK(n == 12);
      CHECK(std::string(buf, 12) == "override_sfo");
      vo.close(fd2);
    }
    int dfd = vo.dopen("disc0:/PSP_GAME/USRDIR");
    CHECK(dfd >= 0);
    if (dfd >= 0) {
      bool saw = false;
      DirEntry de{};
      while (vo.dread(dfd, &de) == 1) {
        if (std::strcmp(de.d_name, "extra.txt") == 0) saw = true;
      }
      CHECK(saw);
      vo.dclose(dfd);
    }
  }

  const fs::path ms0 = temp / "gt_vfs_test_ms0";
  fs::remove_all(ms0);
  fs::create_directories(ms0);
  Vfs vs;
  vs.mount("ms0:", ms0);
  {
    int fd = vs.open("ms0:/save.dat", PSP_O_RDWR | PSP_O_CREAT | PSP_O_TRUNC, 0777);
    CHECK(fd >= 0);
    if (fd >= 0) {
      CHECK(vs.write(fd, "hello world", 11) == 11);
      CHECK(vs.close(fd) == 0);
    }
    int ro = vs.open("ms0:/save.dat", PSP_O_RDONLY, 0);
    CHECK(ro >= 0);
    if (ro >= 0) {
      char buf[32] = {};
      CHECK(vs.read(ro, buf, 31) == 11);
      CHECK(std::string(buf, 11) == "hello world");
      CHECK(vs.write(ro, "x", 1) == KErrEBADF);
      CHECK(vs.lseek(ro, 0, PSP_SEEK_END) == 11);
      vs.close(ro);
    }
    int ap = vs.open("ms0:/save.dat", PSP_O_RDWR | PSP_O_APPEND, 0);
    CHECK(ap >= 0);
    if (ap >= 0) {
      CHECK(vs.write(ap, "!", 1) == 1);
      vs.close(ap);
    }
    CHECK(read_file(ms0 / "save.dat") == "hello world!");
    Stat st{};
    CHECK(vs.getstat("ms0:/save.dat", &st) == 0);
    CHECK(st.st_size == 12);
    CHECK(vs.getstat("ms0:/save.dat/", &st) == KErrENOTDIR);
    CHECK(vs.mkdir("ms0:/A/B") == KErrENOENT);
    CHECK(vs.mkdir("ms0:/A") == 0);
    CHECK(vs.mkdir("ms0:/a") == KErrEEXIST);
    CHECK(vs.mkdir("ms0:/A/B") == 0 && fs::is_directory(ms0 / "A" / "B"));
    CHECK(vs.mkdir("ms0:/save.dat/x") == KErrENOTDIR);
    CHECK(vs.open("ms0:/save.dat/", PSP_O_RDONLY, 0) == KErrENOTDIR);
    CHECK(vs.getstat("ms0:/missing", &st) == KErrENOENT);
    CHECK(vs.open("ms0:/save.dat", PSP_O_RDONLY | PSP_O_CREAT | PSP_O_EXCL, 0) == KErrEEXIST);
    CHECK(vs.open("ms0:/missing", PSP_O_RDONLY, 0) == KErrENOENT);
    CHECK(vs.open("ms0:/save.dat", PSP_O_RDWR | PSP_O_TRUNC, 0) >= 0);
    CHECK(read_file(ms0 / "save.dat").empty());
    int dfd = vs.dopen("ms0:/");
    CHECK(dfd >= 0);
    if (dfd >= 0) {
      bool saw = false;
      DirEntry de{};
      while (vs.dread(dfd, &de) == 1) {
        if (std::strcmp(de.d_name, "save.dat") == 0) saw = true;
      }
      CHECK(saw);
      vs.dclose(dfd);
    }
  }

  {
    // Built-in layer: under every user mod, kept by set_mods and add_override_dir.
    const fs::path builtin = temp / "gt_vfs_test_builtin";
    fs::remove_all(builtin);
    fs::create_directories(builtin / "PSP_GAME" / "USRDIR");
    std::ofstream(builtin / "PSP_GAME" / "USRDIR" / "extra.txt") << "builtin";
    std::ofstream(builtin / "PSP_GAME" / "USRDIR" / "only.txt") << "kept";
    const auto content = [](Vfs& v, const char* path) {
      int fd = v.open(path, PSP_O_RDONLY, 0);
      if (fd < 0) return std::string("<missing>");
      char buf[64] = {};
      const int64_t n = v.read(fd, buf, sizeof buf - 1);
      v.close(fd);
      return std::string(buf, n > 0 ? static_cast<size_t>(n) : 0);
    };
    const char* extra = "disc0:/PSP_GAME/USRDIR/extra.txt";
    const char* only = "disc0:/PSP_GAME/USRDIR/only.txt";
    Vfs vb;
    vb.mount("disc0:", extracted);
    vb.set_builtin_dir(builtin);
    CHECK(content(vb, extra) == "builtin");
    vb.add_override_dir(mods2);
    CHECK(content(vb, extra) == "second");
    CHECK(content(vb, only) == "kept");
    vb.set_mods({}, {});
    CHECK(content(vb, extra) == "builtin");
    vb.set_mods({mods2 / "early"}, {});
    CHECK(content(vb, extra) == "first");
    vb.set_builtin_dir({});
    CHECK(content(vb, only) == "<missing>");
    fs::remove_all(builtin);
  }

  {
    const fs::path missing_ms0 = temp / "gt_vfs_test_missing_ms0";
    fs::remove_all(missing_ms0);
    Vfs vmiss;
    vmiss.mount("ms0:", missing_ms0);
    Stat st{};
    CHECK(vmiss.getstat("ms0:/", &st) == KErrENOENT);
    CHECK(vmiss.getstat("ms0:/file", &st) == KErrENOENT);
    CHECK(vmiss.dopen("ms0:/") == KErrENOENT);
  }
  fs::remove_all(mods_root);
  fs::remove(dump);
  fs::remove(page_override);
  fs::remove_all(mods2);
  fs::remove_all(ms0);

  std::fprintf(stderr, "failures: %d\n", g_failures);
  return g_failures ? 1 : 0;
}
