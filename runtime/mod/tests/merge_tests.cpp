// C4 tests: multi-mod disjoint merge, overlap conflicts (last wins),
// whole-file override vs record patch conflict, grouped patch files,
// zero-patch empty output, VFS override layout delivery.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#include "mod/tables/merge.hpp"

static int g_failures = 0;
#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gt::mod::tables;

static void put16(std::vector<uint8_t>& v, uint16_t x) {
  v.push_back(static_cast<uint8_t>(x));
  v.push_back(static_cast<uint8_t>(x >> 8));
}
static void put32(std::vector<uint8_t>& v, uint32_t x) {
  for (int i = 0; i < 4; ++i) v.push_back(static_cast<uint8_t>(x >> (8 * i)));
}
static std::vector<uint8_t> make_dbt(
    uint32_t row_size, const std::vector<std::pair<uint32_t, std::vector<uint8_t>>>& rows) {
  std::vector<uint8_t> out;
  put32(out, 0x42445447u);
  put16(out, 0);
  put16(out, 8);
  put32(out, static_cast<uint32_t>(rows.size()));
  put32(out, row_size);
  for (size_t i = 0; i < rows.size(); ++i) {
    put32(out, rows[i].first);
    put32(out, static_cast<uint32_t>(i * row_size));
  }
  for (const auto& [k, d] : rows) { (void)k; out.insert(out.end(), d.begin(), d.end()); }
  return out;
}
static std::vector<uint8_t> make_sdb(const std::vector<std::string>& strings) {
  std::vector<uint8_t> out;
  put32(out, 0x54535447u);
  put32(out, static_cast<uint32_t>(strings.size()));
  put32(out, 1);
  put32(out, 0);
  uint32_t cursor = 0;
  for (const auto& s : strings) {
    put32(out, cursor);
    cursor += (2u + s.size() + 1u + 1u) & ~1u;
  }
  for (const auto& s : strings) {
    put16(out, static_cast<uint16_t>(s.size() + 1));
    out.insert(out.end(), s.begin(), s.end());
    out.push_back(0);
    if ((2u + s.size() + 1u) & 1u) out.push_back(0);
  }
  return out;
}
static std::vector<uint8_t> bytes_of(const std::string& s) {
  return std::vector<uint8_t>(s.begin(), s.end());
}
static std::string string_of(const std::vector<uint8_t>& b) {
  return std::string(b.begin(), b.end());
}
static const TableOverride* find_override(const MergeResult& r, const std::string& path) {
  for (const auto& o : r.overrides) if (o.path == path) return &o;
  return nullptr;
}

// gt.content.v1 (addCar, addMaker, addToDealer) against small made-up tables of the game.
namespace content {

using Bytes = std::vector<uint8_t>;
const std::string kDb = "specdb/GT_PSP_JP2817/";
constexpr uint32_t kEngineTable = 20, kPartsTable = 30, kPartRows = 0x100000;

static void set32(Bytes& b, size_t at, uint32_t x) {
  for (int i = 0; i < 4; ++i) b[at + i] = static_cast<uint8_t>(x >> (8 * i));
}
static uint32_t get32(const Bytes& b, size_t at) {
  return b[at] | b[at + 1] << 8 | b[at + 2] << 16 | static_cast<uint32_t>(b[at + 3]) << 24;
}
static Bytes make_idi(uint32_t table_id, const std::string& name, uint32_t key) {
  IdiTable t;
  t.table_id = table_id;
  t.entries.push_back({name, key});
  return encode_idi(t);
}
// A part code: the row, then the table.
static Bytes code(uint32_t row, uint32_t table) {
  Bytes b(8);
  set32(b, 0, row);
  set32(b, 4, table);
  return b;
}
static Bytes make_rt2(const std::string& group, const std::vector<std::pair<std::string, std::string>>& entries) {
  Bytes b(32 + entries.size() * 8, 0);
  std::memcpy(b.data(), "RT03", 4);
  set32(b, 12, 1);
  const auto text = [&](const std::string& s) {
    const auto at = static_cast<uint32_t>(b.size());
    b.insert(b.end(), s.begin(), s.end());
    b.push_back(0);
    return at;
  };
  set32(b, 16, text(group));
  set32(b, 20, static_cast<uint32_t>(entries.size()));
  set32(b, 24, 32);
  for (size_t i = 0; i < entries.size(); ++i) {
    const uint32_t key = text(entries[i].first), value = text(entries[i].second);
    set32(b, 32 + i * 8, key);
    set32(b, 36 + i * 8, value);
  }
  return b;
}
// A logo of the game: 16 by 8 pixels of 8 bits, swizzled, with its palette.
static Bytes make_img() {
  Bytes b(0x60 + 128 * 8 + 1024, 0);
  std::memcpy(b.data(), "3SXT", 4);
  set32(b, 0x1c, 0x40);
  set32(b, 0x40, 0x60);
  set32(b, 0x44, 128 * 8);
  set32(b, 0x4c, 16 | 8 << 16);
  set32(b, 0x2c, 0x50);
  set32(b, 0x54, 0x60 + 128 * 8);
  return b;
}

static std::map<std::string, Bytes> game() {
  std::map<std::string, Bytes> g;
  Bytes car(25, 0);
  set32(car, 0, 5);
  set32(car, 4, kPartsTable);
  set32(car, 8, 1000);
  car[18] = 3, car[19] = 3, car[20] = 3;
  g[kDb + "GENERIC_CAR.dbt"] = make_dbt(25, {{1, car}});
  g[kDb + "GENERIC_CAR.idi"] = make_idi(10, "donor", 1);
  g[kDb + "TUNER.idi"] = make_idi(11, "acme", 3);
  g[kDb + "MAKER.idi"] = make_idi(12, "acme", 3);
  g[kDb + "VARIATION.dbt"] = make_dbt(8, {{1, Bytes(8, 9)}});
  g[kDb + "VARIATION.idi"] = make_idi(13, "donor", 1);
  g[kDb + "ENGINE.dbt"] = make_dbt(8, {{7, Bytes(8, 0)}});
  g[kDb + "ENGINE.idi"] = make_idi(kEngineTable, "donor_engine", 7);
  Bytes list = code(7, kEngineTable);
  list.insert(list.end(), 8, 0xff);
  g[kDb + "DEFAULT_PARTS.dbt"] = make_dbt(16, {{5, list}});
  g[kDb + "DEFAULT_PARTS.idi"] = make_idi(kPartsTable, "df_donor", 5);
  for (const char* language : {"american", "big5", "british", "french", "german", "italian", "japanese", "korean", "spanish"}) {
    g[kDb + "CAR_NAME_" + language + ".dbt"] = make_dbt(12, {{1, Bytes(12, 0)}});
    g[kDb + "CAR_NAME_" + language + ".idi"] = make_idi(14, "donor", 1);
  }
  g[kDb + "american_StrDB.sdb"] = make_sdb({"Donor"});
  Bytes tbi(0x30, 0);
  std::memcpy(tbi.data(), "GTST", 4);
  set32(tbi, 8, 2);
  set32(tbi, 0x14, 1);
  set32(tbi, 0x20, 1);
  set32(tbi, 0x28, 8);
  g[kDb + "PartsInfo.tbi"] = tbi;
  g[kDb + "PartsInfo.tbd"] = code(7, kEngineTable);
  g["car/thumbnail/donor.00"] = bytes_of("picture");
  g["description/gt5m/GB.rt2"] = make_rt2("CarDescription", {{"donor", "A donor."}});
  g["projects/gt5m/arcade/GB/rtext.rt2"] = make_rt2("TunerName", {{"acme", "Acme"}});
  g["textdata/gt5m/makerlist.xml"] = bytes_of("<MakerData>\n\t<maker code=\"acme\" car_count=\"2\"/>\n</MakerData>\n");
  g["piece_gt5m/tunner_logo_S/ac.img"] = make_img();
  g["piece_gt5m/tunner_logo_M/ac.img"] = make_img();
  g["textdata/gt5m/buy_car/carsetlist000.xml"] = bytes_of("<list>\n<carsets>\n\t</carsets>\n<carsets>\n\t</carsets>\n</list>\n");
  return g;
}

static MergeResult run(const std::map<std::string, Bytes>& files, const std::vector<PatchModInput>& more = {}) {
  SpecdbSchema schema;
  schema.tables["GENERIC_CAR"].row_size = 25;
  schema.tables["VARIATION"].row_size = 8;
  schema.tables["ENGINE"] = {8, {FieldSpec{"power", 0, "u16", ""}}};
  MergeInput input;
  input.read_base = [&](const std::string& path, Bytes* out) {
    const auto it = files.find(path);
    if (it == files.end()) return false;
    *out = it->second;
    return true;
  };
  input.decode_png = [](const Bytes&, Image* out) {
    *out = {2, 2, std::vector<uint32_t>(4, 0xff0000ffu)};
    return true;
  };
  PatchModInput mod;
  mod.mod_id = "m";
  mod.read_asset = [](const std::string& rel, Bytes* out) {
    *out = bytes_of("png");
    return rel == "logo.png";
  };
  mod.patch_files.push_back({"cars.json", R"({"format":"gt.patches.v1","patches":[
    {"format":"gt.content.v1","table":"maker","ops":[{"row":"newco","fields":{"name":"NewCo","country":"JP","logo":"logo.png"}}]},
    {"format":"gt.content.v1","table":"car","ops":[
      {"row":"my_car","fields":{"like":"donor","name":"My Car","makerId":"newco","price":5000,"year":2001,"ENGINE.power":300}},
      {"row":"my_acme","fields":{"like":"donor","name":"My Acme","makerId":"acme"}}]},
    {"format":"gt.content.v1","table":"dealer","ops":[{"row":"newco","fields":{"everyDays":4}}]}]})"});
  input.mods = more;
  input.mods.push_back(mod);
  return merge_profile(input, schema, XmlSchema{});
}

static std::string text_of(const MergeResult& r, const std::string& path) {
  const TableOverride* o = find_override(r, path);
  return o ? string_of(o->bytes) : std::string();
}
static Bytes row_of(const MergeResult& r, const std::string& table, uint32_t key) {
  const TableOverride* o = find_override(r, kDb + table + ".dbt");
  DbtTable t;
  std::vector<TableError> e;
  Bytes row;
  if (o && parse_dbt(o->bytes, &t, &e)) read_dbt_row(t, key, &row);
  return row;
}
static bool warned(const MergeResult& r, const std::string& a, const std::string& b) {
  for (const auto& w : r.content.warnings)
    if (w.find(a) != std::string::npos && w.find(b) != std::string::npos) return true;
  return false;
}

static void test() {
  const std::map<std::string, Bytes> files = game();
  {
    const MergeResult r = run(files);
    for (const auto& w : r.content.warnings) std::fprintf(stderr, "warning: %s\n", w.c_str());
    CHECK(r.errors.empty() && r.content.warnings.empty());
    CHECK(r.content.cars.size() == 2 && r.content.makers.size() == 1 && r.content.makers[0].id == 128);
    const uint32_t number = mod_car_number("my_car");
    const Bytes car = row_of(r, "GENERIC_CAR", number);
    CHECK(car.size() == 25);
    if (car.size() == 25) {
      CHECK(get32(car, 0) == kPartRows + number && get32(car, 4) == kPartsTable);
      CHECK(get32(car, 8) == 5000 && car[12] == (2001 & 0xff) && car[13] == 2001 >> 8);
      CHECK(car[18] == 2 && car[19] == 128 && car[20] == 128);
    }
    const Bytes engine = row_of(r, "ENGINE", kPartRows + number);
    CHECK(engine.size() == 8 && engine[0] == (300 & 0xff) && engine[1] == 300 >> 8);
    const Bytes list = row_of(r, "DEFAULT_PARTS", kPartRows + number);
    CHECK(list.size() == 16 && get32(list, 0) == kPartRows + number && get32(list, 4) == kEngineTable);
    CHECK(row_of(r, "VARIATION", number) == Bytes(8, 9));
    CHECK(row_of(r, "CAR_NAME_american", number).size() == 12);
    CHECK(text_of(r, kDb + "american_StrDB.sdb").find("My Car") != std::string::npos);
    const TableOverride* index = find_override(r, kDb + "PartsInfo.tbi");
    CHECK(index && get32(index->bytes, 0x14) == 3);
    CHECK(text_of(r, "car/thumbnail/my_car.00") == "picture");
    const TableOverride* texts = find_override(r, "projects/gt5m/arcade/GB/rtext.rt2");
    std::string name;
    CHECK(texts && rt2_get(texts->bytes, "TunerName", "newco", &name) && name == "NewCo");
    const std::string makers = text_of(r, "textdata/gt5m/makerlist.xml");
    CHECK(makers.find("<maker code=\"acme\" car_count=\"3\"/>") != std::string::npos);
    CHECK(makers.find("<maker code=\"newco\" car_count=\"1\"/>") != std::string::npos);
    const TableOverride* logo = find_override(r, "piece_gt5m/tunner_logo_S/newco.img");
    CHECK(logo && get32(logo->bytes, 0x60 + 128 * 8 + 4) == 0xff0000ffu);
    CHECK(text_of(r, "textdata/gt5m/buy_car/cardata/newco_gtmod.xml").find("<car code=\"my_car\"/>") != std::string::npos);
    // Every fourth day is every second block of two days.
    const std::string days = text_of(r, "textdata/gt5m/buy_car/carsetlist000.xml");
    CHECK(days.find("code=\"newco\"") != std::string::npos && days.find("code=\"newco\"") == days.rfind("code=\"newco\""));
  }
  // A damaged brand list of a mod: a warning with the mod and the file, and that brand's entry as it was.
  for (const char* entry : {"<maker code=\"acme\" car_count=\"x\"/>", "<maker code=\"acme\" car_count=\"99999999999999999999\"/>",
                            "<maker code=\"acme\" car_count=\"2\"", "<maker code=\"acme\" car_count=\"2", "<maker code=\"acme\""}) {
    PatchModInput bad;
    bad.mod_id = "broken";
    bad.whole_file_overrides.push_back({"textdata/gt5m/makerlist.xml", bytes_of("<MakerData>\n\t" + std::string(entry) + "\n</MakerData>\n")});
    const MergeResult r = run(files, {bad});
    CHECK(r.errors.empty() && r.content.cars.size() == 2);
    CHECK(warned(r, "mod broken", "makerlist.xml"));
    CHECK(text_of(r, "textdata/gt5m/makerlist.xml").find(entry) != std::string::npos);
  }
  // Damaged tables of a mod: named with the mod, and nothing is read through.
  for (const char* table : {"DEFAULT_PARTS.idi", "GENERIC_CAR.dbt", "american_StrDB.sdb"}) {
    PatchModInput bad;
    bad.mod_id = "broken";
    bad.whole_file_overrides.push_back({kDb + table, bytes_of("not a table")});
    const MergeResult r = run(files, {bad});
    CHECK(warned(r, "mod broken", table));
  }
  // A damaged table under a patch: the error names the patch's mod and file, and the table's.
  {
    PatchModInput bad, patch;
    bad.mod_id = "broken";
    bad.whole_file_overrides.push_back({kDb + "ENGINE.dbt", bytes_of("not a table")});
    patch.mod_id = "tuner";
    patch.patch_files.push_back({"patches/engine.json",
        R"({"format":"gt.specdb.row.v1","table":"ENGINE","ops":[{"op":"upsert","row":7,"fields":{"power":1}}]})"});
    const MergeResult r = run(files, {bad, patch});
    CHECK(!r.errors.empty());
    if (!r.errors.empty())
      for (const char* part : {"mod tuner", "patches/engine.json", "ENGINE.dbt", "mod broken"})
        CHECK(r.errors[0].message.find(part) != std::string::npos);
  }
}

}  // namespace content

int main() {
  SpecdbSchema specdb_schema;
  {
    std::vector<TableError> e = load_specdb_schema_file(
        std::string(GT_REPO_ROOT) + "/schemas/patches/specdb.json", &specdb_schema);
    CHECK(e.empty());
    // Add the synthetic TEST table schema used by the fixtures.
    TableSchema ts;
    ts.row_size = 8;
    ts.fields.push_back(FieldSpec{"power", 0, "u16", ""});
    ts.fields.push_back(FieldSpec{"torque", 2, "u16", ""});
    specdb_schema.tables["TEST"] = ts;
  }
  XmlSchema xml_schema;
  {
    std::vector<TableError> e =
        load_xml_schema_file(std::string(GT_REPO_ROOT) + "/schemas/patches/xml-list.json", &xml_schema);
    CHECK(e.empty());
  }

  std::vector<uint8_t> row1(8, 0), row2(8, 0), row3(8, 0);
  row1[0] = 1;
  const std::map<std::string, std::vector<uint8_t>> bases = {
      {"specdb/GT_PSP_JP2817/TEST.dbt", make_dbt(8, {{1, row1}})},
      {"specdb/GT_PSP_JP2817/StrDB.sdb", make_sdb({"Hello", "World"})},
      {"specdb/GT_PSP_JP2817/TEST.idi", encode_idi(IdiTable{0, {{"ka_01", 7}}})},
      {"textdata/gt5m/carlist.xml",
       bytes_of("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"
                "<CarData>\r\n"
                "\t<car code=\"aa0001\" name=\"Alpha\" power=\"100\"/>\r\n"
                "</CarData>\r\n")},
  };
  auto read_base = [&](const std::string& path, std::vector<uint8_t>* out) {
    auto it = bases.find(path);
    if (it == bases.end()) return false;
    *out = it->second;
    return true;
  };

  // 1. Two-mod disjoint merge across all three codecs.
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput modA;
    modA.mod_id = "modA";
    modA.patch_files.push_back({"a_specdb.json",
        R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":2,"fields":{"power":10}}]})"});
    modA.patch_files.push_back({"a_xml.json",
        R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"cc0003","element":{"name":"Gamma","power":300}}]})"});
    modA.patch_files.push_back({"a_strdb.json",
        R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"0","value":"Hi"}]})"});
    PatchModInput modB;
    modB.mod_id = "modB";
    modB.patch_files.push_back({"b_specdb.json",
        R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":3,"fields":{"power":20}}]})"});
    modB.patch_files.push_back({"b_xml.json",
        R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"dd0004","element":{"name":"Delta"}}]})"});
    modB.patch_files.push_back({"b_strdb.json",
        R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"2","value":"Added"}]})"});
    input.mods = {modA, modB};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty());
    CHECK(r.conflicts.empty());
    CHECK(r.overrides.size() == 3);
    {
      const auto* ov = find_override(r, "specdb/GT_PSP_JP2817/TEST.dbt");
      CHECK(ov != nullptr);
      if (ov) {
        DbtTable t;
        std::vector<TableError> e;
        CHECK(parse_dbt(ov->bytes, &t, &e));
        CHECK(t.rows.size() == 3);
        CHECK(t.rows[0].key == 1 && t.rows[1].key == 2 && t.rows[2].key == 3);
        CHECK(t.rows[1].data[0] == 10 && t.rows[2].data[0] == 20);
      }
    }
    {
      const auto* ov = find_override(r, "textdata/gt5m/carlist.xml");
      CHECK(ov != nullptr);
      if (ov) {
        std::string text = string_of(ov->bytes);
        CHECK(text.find("cc0003") != std::string::npos);
        CHECK(text.find("dd0004") != std::string::npos);
        CHECK(text.find("aa0001") != std::string::npos);
      }
    }
    {
      const auto* ov = find_override(r, "specdb/GT_PSP_JP2817/StrDB.sdb");
      CHECK(ov != nullptr);
      if (ov) {
        StrTable t;
        std::vector<TableError> e;
        CHECK(parse_sdb(ov->bytes, &t, &e));
        CHECK((t.strings == std::vector<std::string>{"Hi", "World", "Added"}));
      }
    }
  }

  // 2. Same-key overlap reported; runtime applies last-wins.
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput modA, modB;
    modA.mod_id = "modA";
    modA.patch_files.push_back({"a.json",
        R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":2,"fields":{"power":10}}]})"});
    modA.patch_files.push_back({"a_xml.json",
        R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"aa0001","element":{"power":50}}]})"});
    modB.mod_id = "modB";
    modB.patch_files.push_back({"b.json",
        R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":2,"fields":{"power":99}}]})"});
    modB.patch_files.push_back({"b_xml.json",
        R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"aa0001","element":{"power":77}}]})"});
    input.mods = {modA, modB};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty());
    CHECK(r.conflicts.size() == 2);
    bool specdb_conflict = false, xml_conflict = false;
    for (const auto& c : r.conflicts) {
      CHECK(c.code == "E_PATCH_CONFLICT");
      if (c.key == "gt.specdb.row.v1:TEST:2") {
        specdb_conflict = true;
        CHECK(c.mod_id == "modA" && c.other_mod && *c.other_mod == "modB");
        CHECK(c.format == "gt.specdb.row.v1" && c.table == "TEST" && c.record == "2");
      }
      if (c.key == "gt.xmllist.v1:carlist:aa0001") {
        xml_conflict = true;
        CHECK(c.mod_id == "modA" && c.other_mod && *c.other_mod == "modB");
      }
    }
    CHECK(specdb_conflict && xml_conflict);
    const auto* ov = find_override(r, "specdb/GT_PSP_JP2817/TEST.dbt");
    CHECK(ov != nullptr);
    if (ov) {
      DbtTable t;
      std::vector<TableError> e;
      CHECK(parse_dbt(ov->bytes, &t, &e));
      std::vector<uint8_t> row;
      CHECK(read_dbt_row(t, 2, &row));
      CHECK(row[0] == 99);  // modB last-wins
    }
    const auto* xv = find_override(r, "textdata/gt5m/carlist.xml");
    CHECK(xv != nullptr);
    if (xv) CHECK(string_of(xv->bytes).find("power=\"77\"") != std::string::npos);
  }

  // 3. Intra-mod overlap conflict (other_mod absent).
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput modA;
    modA.mod_id = "modA";
    modA.patch_files.push_back({"a.json",
        R"({"format":"gt.strdb.v1","table":"StrDB","ops":[
             {"op":"upsert","key":"1","value":"X"},
             {"op":"upsert","key":"1","value":"Y"}]})"});
    input.mods = {modA};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty());
    CHECK(r.conflicts.size() == 1);
    if (!r.conflicts.empty()) {
      CHECK(r.conflicts[0].key == "gt.strdb.v1:StrDB:1");
      CHECK(!r.conflicts[0].other_mod.has_value());
    }
    const auto* ov = find_override(r, "specdb/GT_PSP_JP2817/StrDB.sdb");
    CHECK(ov != nullptr);
    if (ov) {
      StrTable t;
      std::vector<TableError> e;
      CHECK(parse_sdb(ov->bytes, &t, &e));
      CHECK(t.strings[1] == "Y");
    }
  }

  // 4. Whole-file override of a table plus another mod's record patch.
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput modA, modB;
    modA.mod_id = "modA";
    modA.whole_file_overrides.push_back(
        {"GT.VOL/textdata/gt5m/carlist.xml",
         bytes_of("<CarData>\r\n\t<car code=\"aa0001\" name=\"Override\" power=\"1\"/>\r\n</CarData>\r\n")});
    modB.mod_id = "modB";
    modB.patch_files.push_back({"b.json",
        R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"ee0005","element":{"name":"Patched"}}]})"});
    input.mods = {modA, modB};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty());
    CHECK(r.conflicts.size() == 1);
    if (!r.conflicts.empty()) {
      CHECK(r.conflicts[0].code == "E_PATCH_CONFLICT");
      CHECK(r.conflicts[0].key == "vfs:textdata/gt5m/carlist.xml");
      CHECK(r.conflicts[0].mod_id == "modA");
      CHECK(r.conflicts[0].other_mod && *r.conflicts[0].other_mod == "modB");
    }
    const auto* ov = find_override(r, "textdata/gt5m/carlist.xml");
    CHECK(ov != nullptr);
    if (ov) {
      std::string text = string_of(ov->bytes);
      CHECK(text.find("name=\"Override\"") != std::string::npos);
      CHECK(text.find("ee0005") != std::string::npos);
    }
  }

  // 5. Grouped gt.patches.v1 file; mod mismatch diagnostic; unknown table.
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput modA;
    modA.mod_id = "modA";
    modA.patch_files.push_back({"grouped.json",
        R"({"format":"gt.patches.v1","mod":"modA","patches":[
          {"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":2,"fields":{"power":7}}]},
          {"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"1","value":"Z"}]}]})"});
    input.mods = {modA};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty());
    CHECK(r.overrides.size() == 2);

    MergeInput bad;
    bad.read_base = read_base;
    PatchModInput wrong;
    wrong.mod_id = "modA";
    wrong.patch_files.push_back({"wrong.json",
        R"({"format":"gt.patches.v1","mod":"other","patches":[]})"});
    wrong.patch_files.push_back({"unknown.xml.json",
        R"({"format":"gt.xmllist.v1","table":"not_a_table","ops":[{"op":"delete","key":"x"}]})"});
    wrong.patch_files.push_back({"corrupt.json", "{bad"});
    bad.mods = {wrong};
    MergeResult br = merge_profile(bad, specdb_schema, xml_schema);
    CHECK(br.errors.size() >= 3);
  }

  // 6. Missing base table diagnostic.
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput modA;
    modA.mod_id = "modA";
    modA.patch_files.push_back({"a.json",
        R"({"format":"gt.specdb.row.v1","table":"MISSING","ops":[{"op":"upsert","row":1,"fields":{"$raw":"0000000000000000"}}]})"});
    input.mods = {modA};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(!r.errors.empty());
    CHECK(r.errors[0].code == "E_MISSING_BASE");
    CHECK(r.overrides.empty());
  }

  content::test();

  // 7. Zero patches generates nothing; VFS delivery layout writes/cleans.
  const std::filesystem::path tmp =
      std::filesystem::temp_directory_path() / "gt-merge-tests";
  std::error_code ec;
  std::filesystem::remove_all(tmp, ec);
  // Symbolic text keys into a table the game does not have form a mod string table (car-price-spec:
  // textKeySet("ui_strings", "ka_01.name", ...)); later mods win; game StrDB tables keep decimal indices.
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput a, b;
    a.mod_id = "a";
    a.patch_files.push_back({"a.json",
        R"({"format":"gt.strdb.v1","table":"ui_strings","ops":[{"op":"upsert","key":"ka_01.name","value":"Club Compact"},{"op":"upsert","key":"menu.title","value":"A"}]})"});
    b.mod_id = "b";
    b.patch_files.push_back({"b.json",
        R"({"format":"gt.strdb.v1","table":"ui_strings","ops":[{"op":"upsert","key":"menu.title","value":"B"}]})"});
    input.mods = {a, b};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty());
    CHECK(r.overrides.empty());  // nothing is written into game tables
    CHECK(r.mod_strings.size() == 1);
    CHECK(r.mod_strings["ui_strings"]["ka_01.name"] == "Club Compact");
    CHECK(r.mod_strings["ui_strings"]["menu.title"] == "B");
  }
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput m;
    m.mod_id = "m";
    m.patch_files.push_back({"m.json",
        R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"menu.title","value":"X"}]})"});
    input.mods = {m};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.size() == 1 && r.errors[0].code == "E_PATCH_KEY");
    CHECK(r.mod_strings.empty());
  }
  // Named SpecDB rows resolve through the sibling .idi (sample mod car-price-spec: GENERIC_CAR "ka_01").
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput mod;
    mod.mod_id = "named";
    mod.patch_files.push_back({"named.json",
        R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":"ka_01","fields":{"power":42}}]})"});
    input.mods = {mod};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty());
    const auto* ov = find_override(r, "specdb/GT_PSP_JP2817/TEST.dbt");
    CHECK(ov != nullptr);
    if (ov) {
      DbtTable t;
      std::vector<TableError> e;
      CHECK(parse_dbt(ov->bytes, &t, &e));
      CHECK(t.rows.size() == 2 && t.rows[1].key == 7 && t.rows[1].data[0] == 42);
    }
    CHECK(find_override(r, "specdb/GT_PSP_JP2817/TEST.idi") == nullptr);  // names table is read, not rewritten
  }
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput mod;
    mod.mod_id = "unknown";
    mod.patch_files.push_back({"unknown.json",
        R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":"zz_99","fields":{"power":1}}]})"});
    input.mods = {mod};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.size() == 1 && r.errors[0].code == "E_UNKNOWN_ROW");
  }
  {
    MergeInput empty_input;
    empty_input.read_base = read_base;
    MergeResult r = merge_profile(empty_input, specdb_schema, xml_schema);
    CHECK(r.errors.empty() && r.conflicts.empty() && r.overrides.empty());
    auto werr = write_vfs_overrides(tmp / "mods", "gtmod-merged", r.overrides);
    CHECK(werr.empty());
    CHECK(!std::filesystem::exists(tmp / "mods" / "gtmod-merged"));
  }
  {
    MergeInput input;
    input.read_base = read_base;
    PatchModInput modA;
    modA.mod_id = "modA";
    modA.patch_files.push_back({"a.json",
        R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"0","value":"Changed"}]})"});
    input.mods = {modA};
    MergeResult r = merge_profile(input, specdb_schema, xml_schema);
    CHECK(r.errors.empty() && r.overrides.size() == 1);
    auto werr = write_vfs_overrides(tmp / "mods", "gtmod-merged", r.overrides);
    CHECK(werr.empty());
    const auto target =
        tmp / "mods" / "gtmod-merged" / "GT.VOL" / "specdb/GT_PSP_JP2817/StrDB.sdb";
    CHECK(std::filesystem::exists(target));
    std::ifstream in(target, std::ios::binary);
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    CHECK(content == string_of(r.overrides[0].bytes));
    // Re-writing with zero overrides removes stale generated output.
    CHECK(write_vfs_overrides(tmp / "mods", "gtmod-merged", {}).empty());
    CHECK(!std::filesystem::exists(tmp / "mods" / "gtmod-merged"));
  }
  std::filesystem::remove_all(tmp, ec);

  if (g_failures) {
    std::fprintf(stderr, "%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("merge_tests: PASS\n");
  return 0;
}
