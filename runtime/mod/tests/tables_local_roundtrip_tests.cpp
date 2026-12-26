// Local-only round-trip test against the owner's extracted GT.VOL through
// gt::vfs::Vfs + Volume: decode and re-encode every SpecDB/XML-list/strdb
// table, requiring byte-identical output. Skips cleanly when GT.VOL is absent.
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include "mod/tables/merge.hpp"
#include "mod/tables/specdb.hpp"
#include "mod/tables/strdb.hpp"
#include "mod/tables/xml_list.hpp"
#include "vfs/vol.hpp"
#include "vfs/vfs.hpp"

static int g_failures = 0;
#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gt::mod::tables;

namespace {

std::string lower(std::string s) {
  for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return s;
}
std::string strip_slash(std::string s) {
  while (!s.empty() && s[0] == '/') s.erase(s.begin());
  for (char& c : s) if (c == '\\') c = '/';
  return s;
}
bool ends_with(const std::string& s, const std::string& suffix) {
  return s.size() >= suffix.size() && s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

class VfsByteFile final : public gt::vfs::ByteFile {
 public:
  VfsByteFile(gt::vfs::Vfs* vfs, int fd, uint64_t size) : vfs_(vfs), fd_(fd), size_(size) {}
  uint64_t size() const override { return size_; }
  uint64_t read(uint64_t off, void* dst, uint64_t len) override {
    if (vfs_->lseek(fd_, static_cast<int64_t>(off), gt::vfs::PSP_SEEK_SET) !=
        static_cast<int64_t>(off)) {
      return 0;
    }
    uint8_t* out = static_cast<uint8_t*>(dst);
    uint64_t total = 0;
    while (total < len) {
      int64_t n = vfs_->read(fd_, out + total, static_cast<int64_t>(len - total));
      if (n <= 0) break;
      total += static_cast<uint64_t>(n);
    }
    return total;
  }

 private:
  gt::vfs::Vfs* vfs_;
  int fd_;
  uint64_t size_;
};

}  // namespace

int main() {
  const std::filesystem::path root = GT_REPO_ROOT;
  const std::filesystem::path extracted_iso = root / "extracted" / "iso";
  gt::vfs::Vfs vfs;
  if (!std::filesystem::exists(extracted_iso / "PSP_GAME" / "USRDIR" / "GT.VOL")) {
    std::printf("tables_local_roundtrip: SKIP (no extracted GT.VOL)\n");
    return 0;
  }
  vfs.mount("disc0:", extracted_iso);
  const std::string vol_path = "disc0:/PSP_GAME/USRDIR/GT.VOL";
  gt::vfs::Stat st{};
  if (vfs.getstat(vol_path, &st) != 0) {
    std::printf("tables_local_roundtrip: SKIP (GT.VOL not visible through VFS)\n");
    return 0;
  }
  int fd = vfs.open(vol_path, gt::vfs::PSP_O_RDONLY, 0);
  if (fd < 0) {
    std::printf("tables_local_roundtrip: SKIP (cannot open GT.VOL through VFS)\n");
    return 0;
  }
  VfsByteFile byte_file(&vfs, fd, static_cast<uint64_t>(st.st_size));
  std::unique_ptr<gt::vfs::Volume> volume;
  try {
    volume = gt::vfs::Volume::load(byte_file);
  } catch (const std::exception& ex) {
    vfs.close(fd);
    std::fprintf(stderr, "FAIL: Volume::load: %s\n", ex.what());
    return 1;
  }

  SpecdbSchema specdb_schema;
  {
    auto e = load_specdb_schema_file((root / "schemas/patches/specdb.json").string(), &specdb_schema);
    CHECK(e.empty());
  }
  // Add open column schemas absent from the default file would live here; all
  // local tables use $raw / decode-only round-trip.
  XmlSchema xml_schema;
  {
    auto e = load_xml_schema_file((root / "schemas/patches/xml-list.json").string(), &xml_schema);
    CHECK(e.empty());
  }

  int dbt_count = 0, idi_count = 0, sdb_count = 0, xml_count = 0, xml_docs = 0, xml_unknown = 0;
  size_t specdb_named_fields = 0, specdb_unknown_fields = 0, specdb_decoded_named = 0;
  int failures_before = g_failures;
  for (const auto& entry : volume->entries()) {
    const std::string path = strip_slash(entry.path);
    const std::string lpath = lower(path);
    bool specdb = lpath.rfind("specdb/gt_psp_jp2817/", 0) == 0;
    bool is_dbt = specdb && ends_with(lpath, ".dbt");
    bool is_idi = specdb && ends_with(lpath, ".idi");
    bool is_sdb = specdb && ends_with(lpath, ".sdb");
    bool is_xml = lpath.rfind("textdata/gt5m/", 0) == 0 && ends_with(lpath, ".xml");
    if (!is_dbt && !is_idi && !is_sdb && !is_xml) continue;
    const XmlTableSchema* xml_entry = nullptr;
    if (is_xml) {
      std::string table = path.substr(std::string("textdata/gt5m/").size());
      table = table.substr(0, table.size() - std::string(".xml").size());
      xml_entry = resolve_xml_table(xml_schema, table);
      if (!xml_entry) {
        // Only list tables named by the schema are in scope; other gt5m XML
        // assets are not table lists.
        ++xml_unknown;
        continue;
      }
    }
    std::vector<uint8_t> bytes;
    if (!volume->read_entry(entry, byte_file, bytes)) {
      std::fprintf(stderr, "FAIL read_entry %s\n", path.c_str());
      ++g_failures;
      continue;
    }
    if (is_dbt) {
      DbtTable table;
      std::vector<TableError> errs;
      if (!parse_dbt(bytes, &table, &errs)) {
        std::fprintf(stderr, "FAIL decode %s: %s\n", path.c_str(), errs.empty() ? "?" : errs[0].message.c_str());
        ++g_failures;
        continue;
      }
      if (encode_dbt(table) != bytes) {
        std::fprintf(stderr, "FAIL roundtrip %s\n", path.c_str());
        ++g_failures;
        continue;
      }
      {
        std::string table_name = path.substr(path.rfind('/') + 1);
        if (ends_with(lower(table_name), ".dbt")) table_name.resize(table_name.size() - 4);
        auto sit = specdb_schema.tables.find(table_name);
        if (sit == specdb_schema.tables.end()) {
          std::fprintf(stderr, "FAIL specdb schema missing table %s\n", table_name.c_str());
          ++g_failures;
        } else {
          const TableSchema& ts = sit->second;
          if (ts.row_size != 0 && ts.row_size != table.row_size) {
            std::fprintf(stderr, "FAIL specdb row_size mismatch %s schema=%u file=%u\n",
                         table_name.c_str(), ts.row_size, table.row_size);
            ++g_failures;
          }
          std::vector<int> covered(table.row_size, 0);
          for (const auto& f : ts.fields) {
            uint32_t fsize = 0;
            if (f.type == "u8" || f.type == "i8") fsize = 1;
            else if (f.type == "u16" || f.type == "i16") fsize = 2;
            else if (f.type == "u32" || f.type == "i32" || f.type == "f32") fsize = 4;
            else if (f.type == "u64" || f.type == "i64" || f.type == "f64") fsize = 8;
            else if (f.type == "bytes") fsize = f.size;
            if (fsize == 0 || f.offset + fsize > table.row_size) {
              std::fprintf(stderr, "FAIL specdb field %s.%s out of row (offset=%u size=%u row=%u)\n",
                           table_name.c_str(), f.name.c_str(), f.offset, fsize, table.row_size);
              ++g_failures;
              continue;
            }
            for (uint32_t i = 0; i < fsize; ++i) {
              if (covered[f.offset + i]) {
                std::fprintf(stderr, "FAIL specdb field overlap %s.%s offset %u\n",
                             table_name.c_str(), f.name.c_str(), f.offset + i);
                ++g_failures;
                break;
              }
              covered[f.offset + i] = 1;
            }
            if (f.name.rfind("f_", 0) == 0) ++specdb_unknown_fields;
            else ++specdb_named_fields;
          }
          for (uint32_t i = 0; i < table.row_size; ++i) {
            if (!covered[i]) {
              std::fprintf(stderr, "FAIL specdb schema gap %s byte %u\n", table_name.c_str(), i);
              ++g_failures;
              break;
            }
          }
          // Decode every named column (and bounds-check every unknown span) on every row.
          for (const auto& row : table.rows) {
            for (const auto& f : ts.fields) {
              uint32_t fsize = 0;
              if (f.type == "u8" || f.type == "i8") fsize = 1;
              else if (f.type == "u16" || f.type == "i16") fsize = 2;
              else if (f.type == "u32" || f.type == "i32" || f.type == "f32") fsize = 4;
              else if (f.type == "u64" || f.type == "i64" || f.type == "f64") fsize = 8;
              else if (f.type == "bytes") fsize = f.size;
              if (fsize == 0 || f.offset + fsize > row.data.size()) continue;
              if (f.type == "bytes") {
                volatile uint8_t sink = 0;
                for (uint32_t i = 0; i < fsize; ++i) sink ^= row.data[f.offset + i];
                (void)sink;
              } else if (fsize == 1) {
                uint8_t v = 0; std::memcpy(&v, row.data.data() + f.offset, 1); (void)v;
              } else if (fsize == 2) {
                uint16_t v = 0; std::memcpy(&v, row.data.data() + f.offset, 2); (void)v;
              } else if (fsize == 4) {
                uint32_t v = 0; std::memcpy(&v, row.data.data() + f.offset, 4); (void)v;
              } else {
                uint64_t v = 0; std::memcpy(&v, row.data.data() + f.offset, 8); (void)v;
              }
              if (f.name.rfind("f_", 0) != 0) ++specdb_decoded_named;
            }
          }
        }
      }
      ++dbt_count;
    } else if (is_idi) {
      IdiTable table;
      std::vector<TableError> errs;
      if (!parse_idi(bytes, &table, &errs)) {
        std::fprintf(stderr, "FAIL decode %s: %s\n", path.c_str(), errs.empty() ? "?" : errs[0].message.c_str());
        ++g_failures;
        continue;
      }
      if (encode_idi(table) != bytes) {
        std::fprintf(stderr, "FAIL roundtrip %s\n", path.c_str());
        ++g_failures;
        continue;
      }
      ++idi_count;
    } else if (is_sdb) {
      StrTable table;
      std::vector<TableError> errs;
      if (!parse_sdb(bytes, &table, &errs)) {
        std::fprintf(stderr, "FAIL decode %s: %s\n", path.c_str(), errs.empty() ? "?" : errs[0].message.c_str());
        ++g_failures;
        continue;
      }
      if (encode_sdb(table) != bytes) {
        std::fprintf(stderr, "FAIL roundtrip %s\n", path.c_str());
        ++g_failures;
        continue;
      }
      ++sdb_count;
    } else {
      std::vector<XmlRecord> records;
      std::vector<TableError> errs;
      if (!parse_xml_records(bytes, *xml_entry, &records, &errs)) {
        std::fprintf(stderr, "FAIL xml decode %s: %s\n", path.c_str(), errs.empty() ? "?" : errs[0].message.c_str());
        ++g_failures;
        continue;
      }
      XmlPatch empty;
      empty.table = path;
      std::vector<uint8_t> out;
      if (!apply_xml_patch(*xml_entry, bytes, empty, &out, &errs) || out != bytes) {
        std::fprintf(stderr, "FAIL xml zero-patch passthrough %s\n", path.c_str());
        ++g_failures;
        continue;
      }
      if (xml_entry->mode == "document") ++xml_docs;
      else ++xml_count;
    }
  }
  vfs.close(fd);

  CHECK(dbt_count > 0);
  CHECK(sdb_count > 0);
  CHECK(xml_count > 0);
  CHECK(xml_unknown == 0);
  CHECK(specdb_named_fields > 0);
  std::printf("tables_local_roundtrip: dbt=%d idi=%d sdb=%d xml=%d (xml_list=%d xml_docs=%d other_gt5m_xml_skipped=%d) specdb_schema_tables=%zu named_fields=%zu unknown_fields=%zu decoded_named_cells=%zu failures=%d\n",
              dbt_count, idi_count, sdb_count, xml_count + xml_docs, xml_count, xml_docs, xml_unknown,
              specdb_schema.tables.size(), specdb_named_fields, specdb_unknown_fields, specdb_decoded_named,
              g_failures - failures_before);
  if (g_failures) {
    std::fprintf(stderr, "%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("tables_local_roundtrip: PASS\n");
  return 0;
}
