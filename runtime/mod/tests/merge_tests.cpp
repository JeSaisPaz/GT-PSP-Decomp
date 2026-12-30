// C4 tests: multi-mod disjoint merge, overlap conflicts (last wins),
// whole-file override vs record patch conflict, grouped patch files,
// zero-patch empty output, VFS override layout delivery.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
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

// An engine sound of the game: loops at 1000, 2000 and 3000 a minute, each a wave of two blocks behind a header.
static Bytes make_engine() {
  Bytes b(0x60, 0);
  std::memcpy(b.data(), "ESGX", 4);
  set32(b, 8, 0x60);
  set32(b, 12, 3);
  set32(b, 16, 0x24);
  for (uint32_t i = 0; i < 3; ++i) {
    const uint32_t rpm = 1000 * (i + 1), at = 0x24 + 16 * i;
    set32(b, at, rpm | (i == 0 ? 0 : rpm) << 16);
    set32(b, at + 4, (i == 2 ? 0x7fff : rpm) | 0x3000u << 16);
    set32(b, at + 8, 0x800);
    set32(b, at + 12, static_cast<uint32_t>(b.size()));
    Bytes wave(0x60, 0x55);
    std::memcpy(wave.data(), "SGXD", 4);
    set32(wave, 8, 0x40);
    wave[0x51] = 3;
    b.insert(b.end(), wave.begin(), wave.end());
  }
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
  Bytes variation(24, 9);
  set32(variation, 0, 0);  // the name of its files: the first string
  g[kDb + "VARIATION.dbt"] = make_dbt(24, {{1, variation}});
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
  g[kDb + "UnistrDB.sdb"] = make_sdb({"Blue"});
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
  g["carsound/engine/00000"] = g["carsound/normal0/00000"] = g["carsound/turbo2/00000"] = make_engine();
  g["piece_gt5m/tunner_logo_S/ac.img"] = make_img();
  g["piece_gt5m/tunner_logo_M/ac.img"] = make_img();
  g["textdata/gt5m/buy_car/carsetlist000.xml"] = bytes_of("<list>\n<carsets>\n\t</carsets>\n<carsets>\n\t</carsets>\n</list>\n");
  return g;
}

static MergeResult run(const std::map<std::string, Bytes>& files, const std::vector<PatchModInput>& more = {},
                       const std::map<std::string, uint32_t>& numbers = {},
                       const std::map<std::string, uint32_t>& brand_numbers = {}) {
  SpecdbSchema schema;
  schema.tables["GENERIC_CAR"].row_size = 25;
  schema.tables["VARIATION"].row_size = 24;
  schema.tables["ENGINE"] = {8, {FieldSpec{"power", 0, "u16", ""}, FieldSpec{"engine_sound_id", 0, "u32", ""}}};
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
  input.car_numbers = numbers;
  input.brand_numbers = brand_numbers;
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
    CHECK(r.content.cars.size() == 2 && r.content.makers.size() == 1 && r.content.makers[0].id == mod_brand_number("newco"));
    const uint32_t number = mod_car_number("my_car");
    const Bytes car = row_of(r, "GENERIC_CAR", number);
    CHECK(car.size() == 25);
    if (car.size() == 25) {
      CHECK(get32(car, 0) == kPartRows + number && get32(car, 4) == kPartsTable);
      CHECK(get32(car, 8) == 5000 && car[12] == (2001 & 0xff) && car[13] == 2001 >> 8);
      CHECK(car[18] == 2 && car[19] == mod_brand_number("newco") && car[20] == car[19]);
    }
    const Bytes engine = row_of(r, "ENGINE", kPartRows + number);
    CHECK(engine.size() == 8 && engine[0] == (300 & 0xff) && engine[1] == 300 >> 8);
    const Bytes list = row_of(r, "DEFAULT_PARTS", kPartRows + number);
    CHECK(list.size() == 16 && get32(list, 0) == kPartRows + number && get32(list, 4) == kEngineTable);
    Bytes colour(24, 9);
    set32(colour, 0, 0);
    CHECK(row_of(r, "VARIATION", number) == colour && row_of(r, "VARIATION", 1) == colour);  // the donor's
    CHECK(row_of(r, "CAR_NAME_american", number).size() == 12);
    CHECK(text_of(r, kDb + "american_StrDB.sdb").find("My Car") != std::string::npos);
    const TableOverride* index = find_override(r, kDb + "PartsInfo.tbi");
    CHECK(index && get32(index->bytes, 0x14) == 3);
    CHECK(r.content.pictures.size() == 2 && r.content.pictures[1].label == "my_car" && r.content.pictures[1].like == "donor" &&
          r.content.pictures[1].colours.empty());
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
  const auto adds = [](const std::string& mod_id, const std::string& car) {
    PatchModInput in;
    in.mod_id = mod_id;
    in.patch_files.push_back({"cars.json", "{\"format\":\"gt.content.v1\",\"table\":\"car\",\"ops\":[{\"row\":\"" + car +
                                              "\",\"fields\":{\"like\":\"donor\",\"name\":\"Car\"}}]}"});
    return in;
  };
  // Two ids that give one number: without the launcher the later id is left out; with the launcher's number both are there.
  {
    const uint32_t number = mod_car_number("gt_288");
    CHECK(number == mod_car_number("gt_510"));
    const std::vector<PatchModInput> pair = {adds("one", "gt_510"), adds("two", "gt_288")};
    const MergeResult alone = run(files, pair);
    CHECK(alone.content.cars.size() == 3 && warned(alone, "mod one", "gt_288"));
    const MergeResult moved = run(files, pair, {{"gt_288", number + 1}});
    CHECK(moved.content.warnings.empty() && moved.content.cars.size() == 4);
    CHECK(row_of(moved, "GENERIC_CAR", number).size() == 25 && row_of(moved, "GENERIC_CAR", number + 1).size() == 25);
    for (const auto& car : moved.content.cars)
      if (car.label == "gt_288") CHECK(car.key == number + 1);
  }
  // Two mods with one car id: the second is refused and both are named.
  {
    const MergeResult r = run(files, {adds("first", "twin"), adds("second", "twin")});
    CHECK(warned(r, "mod second", "mod first") && r.content.cars.size() == 3);
    for (const auto& car : r.content.cars)
      if (car.label == "twin") CHECK(car.mod == "first");
  }
  // Two mods with the same new brand, one car each: one brand, as the first of the two in load order names it, with that
  // one's logo and both cars at its dealer. With the first off, the second's definition counts.
  {
    std::string logos;  // whose logo was read
    const auto brand = [&](const std::string& mod_id, const std::string& label) {
      PatchModInput in;
      in.mod_id = mod_id;
      in.patch_files.push_back({"cars.json", "{\"format\":\"gt.patches.v1\",\"patches\":["
          "{\"format\":\"gt.content.v1\",\"table\":\"maker\",\"ops\":[{\"row\":\"" + label + "\",\"fields\":{\"name\":\"Of " + mod_id +
          "\",\"country\":\"DE\",\"logo\":\"logo.png\"}}]},"
          "{\"format\":\"gt.content.v1\",\"table\":\"car\",\"ops\":[{\"row\":\"car_" + mod_id +
          "\",\"fields\":{\"like\":\"donor\",\"name\":\"Car\",\"makerId\":\"" + label + "\"}}]},"
          "{\"format\":\"gt.content.v1\",\"table\":\"dealer\",\"ops\":[{\"row\":\"" + label + "\",\"fields\":{\"everyDays\":2}}]}]}"});
      in.read_asset = [&logos, mod_id](const std::string&, Bytes* out) {
        logos += mod_id + ";";
        *out = bytes_of("png");
        return true;
      };
      return in;
    };
    const auto name_of = [](const MergeResult& r, const std::string& label) {
      for (const auto& maker : r.content.makers)
        if (maker.label == label) return maker.name;
      return std::string();
    };
    const MergeResult both = run(files, {brand("zz", "porsche"), brand("aa", "porsche")});
    CHECK(both.content.warnings.empty() && both.content.makers.size() == 2 && both.conflicts.empty());
    CHECK(name_of(both, "porsche") == "Of zz" && logos == "zz;");
    const std::string sold = text_of(both, "textdata/gt5m/buy_car/cardata/porsche_gtmod.xml");
    CHECK(sold.find("car_zz") != std::string::npos && sold.find("car_aa") != std::string::npos);
    CHECK(text_of(both, "textdata/gt5m/makerlist.xml").find("<maker code=\"porsche\" car_count=\"2\"/>") != std::string::npos);
    CHECK(name_of(run(files, {brand("aa", "porsche")}), "porsche") == "Of aa");

    // A brand's number is in saved cars: it comes from its id, whatever other brands are there, and the launcher's counts.
    const auto id_of = [](const MergeResult& r, const std::string& label) {
      for (const auto& maker : r.content.makers)
        if (maker.label == label) return int{maker.id};
      return 0;
    };
    CHECK(id_of(both, "porsche") == int(mod_brand_number("porsche")));
    CHECK(mod_brand_number("brand_35") == mod_brand_number("brand_40"));
    const std::vector<PatchModInput> pair = {brand("x", "brand_40"), brand("y", "brand_35")};
    const MergeResult alone = run(files, pair);
    CHECK(id_of(alone, "brand_35") == int(mod_brand_number("brand_35")) && id_of(alone, "brand_40") == id_of(alone, "brand_35") + 1);
    // The launcher's: brand_40 was there first and keeps the number, whatever the ids' order.
    const uint32_t shared = mod_brand_number("brand_40");
    const MergeResult told = run(files, pair, {}, {{"brand_35", shared + 9}});
    CHECK(id_of(told, "brand_40") == int(shared) && id_of(told, "brand_35") == int(shared) + 9);
  }
  // A car's own colours: more than the donor's one, numbered from 1, with their names and dots; a bad list leaves the
  // car out.
  {
    const auto painted = [](const std::string& car, const std::string& fields) {
      PatchModInput in;
      in.mod_id = "paint";
      in.patch_files.push_back({"cars.json", "{\"format\":\"gt.content.v1\",\"table\":\"car\",\"ops\":[{\"row\":\"" + car +
                                                "\",\"fields\":{\"like\":\"donor\",\"name\":\"Car\"," + fields + "}}]}"});
      return in;
    };
    const MergeResult r = run(files, {painted("painted", R"("colourName0":"Red","colourRgb0":"#ff8001",
      "colourName1":"Green","colourRgb1":"#00ff00","colourPicture1":"cars/painted.1.png","colourName2":"Black","colourRgb2":"#000000")")});
    CHECK(r.content.warnings.empty() && r.content.cars.size() == 3);
    const TableOverride* table = find_override(r, kDb + "VARIATION.dbt");
    DbtTable t;
    std::vector<TableError> e;
    CHECK(table && parse_dbt(table->bytes, &t, &e));
    std::vector<Bytes> rows;
    for (const auto& row : t.rows)
      if (row.key == mod_car_number("painted")) rows.push_back(row.data);
    CHECK(rows.size() == 3);
    StrTable names;
    const TableOverride* strings = find_override(r, kDb + "UnistrDB.sdb");
    CHECK(strings && parse_sdb(strings->bytes, &names, &e) && names.strings.size() == 4);
    if (rows.size() == 3 && names.strings.size() == 4) {
      CHECK(get32(rows[0], 4) == 1 && get32(rows[2], 4) == 3);
      CHECK(names.strings[get32(rows[0], 12)] == "Red" && names.strings[get32(rows[2], 12)] == "Black");
      CHECK(get32(rows[1], 8) == get32(rows[1], 12) && get32(rows[1], 16) == 0);
      CHECK(get32(rows[0], 20) == 0x0180ffu && get32(rows[1], 20) == 0x00ff00u);
    }
    for (const auto& p : r.content.pictures)
      if (p.label == "painted") CHECK((p.colours == std::vector<std::string>{"", "cars/painted.1.png", ""}));

    std::string many;
    for (int i = 0; i <= 32; ++i)
      many += (i ? "," : "") + ("\"colourName" + std::to_string(i) + "\":\"c\",\"colourRgb" + std::to_string(i) + "\":\"#000000\"");
    for (const std::string& bad : {many, std::string(R"("colourName0":"Red","colourRgb0":"#ff00")"),
                                   std::string(R"("colourName0":"Red","colourRgb0":"#ff000g")"),
                                   std::string(R"("colourName0":"Red","colourRgb0":"#ff0000","colourPicture0":"../x.png")")}) {
      const MergeResult refused = run(files, {painted("painted", bad)});
      CHECK(refused.content.cars.size() == 2 && warned(refused, "car painted", "colour"));
    }
  }
  // A picture file of the game from a mod's PNG: what it shows is in the file, with a clear ground around it.
  {
    Image wide{4, 2, std::vector<uint32_t>(8, 0xff0000ffu)};
    for (uint32_t x = 0; x < 4; ++x) wide.rgba[4 + x] = 0xff00ff00u;
    Bytes out;
    Image shown;
    CHECK(palette_picture(make_img(), wide, &out, &shown));
    CHECK(out.size() == make_img().size() && shown.width == 16 && shown.height == 8);
    if (shown.rgba.size() == 128) CHECK(shown.rgba[0] == 0xff0000ffu && shown.rgba[127] == 0xff00ff00u);
    Image many{16, 8, {}};  // more colours than a palette holds would need 256: 128 are all kept
    for (uint32_t i = 0; i < 128; ++i) many.rgba.push_back(0xff000000u | i);
    CHECK(palette_picture(make_img(), many, &out, &shown) && shown.rgba == many.rgba);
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
  // Models: each car's files have a name no other car has, and what that name stands for is told; the donor's stays.
  {
    PatchModInput models;
    models.mod_id = "models";
    models.patch_files.push_back({"cars.json", R"({"format":"gt.patches.v1","patches":[
      {"format":"gt.content.v1","table":"car","ops":[
        {"row":"sleek","fields":{"like":"donor","name":"S","model":"cars/sleek.gtcar","colourName0":"a","colourRgb0":"#000000","colourName1":"b","colourRgb1":"#ffffff"}},
        {"row":"astray","fields":{"like":"donor","name":"A","model":"cars/../x.gtcar"}}]},
      {"format":"gt.content.v1","table":"model","ops":[{"row":"nobody","fields":{"model":"cars/n.gtcar"}}]}]})"});
    PatchModInput change = models;
    change.patch_files = {{"cars.json", R"({"format":"gt.content.v1","table":"model","ops":[{"row":"donor","fields":{"model":"cars/d.gtcar"}}]})"}};
    const auto name_in = [](const MergeResult& r, uint32_t key) {
      DbtTable t;
      StrTable names;
      std::vector<TableError> e;
      const TableOverride *table = find_override(r, kDb + "VARIATION.dbt"), *strings = find_override(r, kDb + "UnistrDB.sdb");
      std::set<std::string> found;
      if (table && strings && parse_dbt(table->bytes, &t, &e) && parse_sdb(strings->bytes, &names, &e))
        for (const auto& row : t.rows)
          if (row.key == key && get32(row.data, 0) < names.strings.size()) found.insert(names.strings[get32(row.data, 0)]);
      return found;
    };
    const MergeResult r = run(files, {models});
    CHECK(warned(r, "astray", "model: no .gtcar file in the folder cars") && warned(r, "car nobody", "no such car"));
    CHECK(r.content.models.size() == 1);
    if (r.content.models.size() == 1) {
      const CarModelFile& m = r.content.models[0];
      char name[16];
      std::snprintf(name, sizeof name, "gm%04x00", mod_car_number("sleek"));
      CHECK(m.mod == "models" && m.label == "sleek" && m.file == "cars/sleek.gtcar");
      CHECK((m.names == std::vector<std::pair<std::string, std::string>>{{name, "Blue"}}));
      CHECK(name_in(r, mod_car_number("sleek")) == std::set<std::string>{name});
      CHECK(name_in(r, 1) == std::set<std::string>{"Blue"} && name_in(r, mod_car_number("astray")) == std::set<std::string>{"Blue"});
    }
    const MergeResult changed = run(files, {change});
    CHECK(changed.content.models.size() == 1 && name_in(changed, 1) == std::set<std::string>{"gm000100"});
  }
  // A livery's car: painted by the launcher, called like its donor and the livery, and sold by the donor's brand.
  {
    const auto car = [](const std::string& id, const std::string& livery) {
      return R"({"row":")" + id + R"(","fields":{"like":"donor","name":"Night","model":"made:)" + livery + R"(","colourName0":"Night","colourRgb0":"#102030","colourPicture0":"made:)" + livery + "\"}}";
    };
    const auto cars = [](const std::string& ops, const std::string& more = "") {
      return R"({"format":"gt.patches.v1","patches":[{"format":"gt.content.v1","table":"car","ops":[)" + ops + "]}" + more + "]}";
    };
    PatchModInput painted;
    painted.mod_id = "paint";
    painted.made_car = [](const std::string& livery) { return livery == "night" ? std::filesystem::path("/made/key") : std::filesystem::path(); };
    painted.patch_files.push_back({"cars.json", cars(car("l_night", "night") + "," + car("l_gone", "gone"))});
    const auto names = [](const MergeResult& r) {
      StrTable t;
      std::vector<TableError> e;
      const TableOverride* strings = find_override(r, kDb + "american_StrDB.sdb");
      CHECK(strings && parse_sdb(strings->bytes, &t, &e));
      return t.strings;
    };
    const std::string sold = "textdata/gt5m/buy_car/cardata/acme_gtmod.xml", days = "textdata/gt5m/buy_car/carsetlist000.xml";
    const MergeResult r = run(files, {painted});
    CHECK(warned(r, "mod paint: car l_gone", "made:gone") && r.content.warnings.size() == 1);
    CHECK(r.content.cars.size() == 3 && r.content.models.size() == 1);
    if (r.content.models.size() == 1)
      CHECK(r.content.models[0].label == "l_night" && r.content.models[0].made == std::filesystem::path("/made/key/car.gtcar"));
    const auto all = names(r);
    CHECK(std::find(all.begin(), all.end(), "Donor · Night") != all.end());
    CHECK(text_of(r, sold).find("l_night") != std::string::npos && text_of(r, sold).find("l_gone") == std::string::npos);
    CHECK(text_of(r, days).find("acme_gtmod") != std::string::npos);

    // What the mod's own dealer sells, and when, stays as it says.
    PatchModInput dealer = painted;
    dealer.patch_files = {{"cars.json", cars(car("l_night", "night") + R"(,{"row":"plain","fields":{"like":"donor","name":"Plain"}})",
                                             R"(,{"format":"gt.content.v1","table":"dealer","ops":[{"row":"acme","fields":{"cars":"my_acme","everyDays":4}}]})")}};
    const std::string list = text_of(run(files, {dealer}), sold);
    CHECK(list.find("my_acme") != std::string::npos && list.find("l_night") != std::string::npos && list.find("plain") == std::string::npos);

    // Without the launcher's folder no car of a livery is there, and nothing is sold.
    painted.made_car = nullptr;
    const MergeResult none = run(files, {painted});
    CHECK(none.content.warnings.size() == 2 && none.content.models.empty() && text_of(none, sold).find("l_night") == std::string::npos);
  }
  // like_a_car_of_a_mod_takes_its_values: whatever they are at this start, and though its id comes first.
  {
    const auto pack = [](const std::string& price) {
      PatchModInput in;
      in.mod_id = "fox-pack";
      in.read_asset = [](const std::string& rel, Bytes* out) {
        *out = bytes_of("pack's " + rel);
        return true;
      };
      in.patch_files.push_back({"cars.json", R"({"format":"gt.patches.v1","patches":[
        {"format":"gt.content.v1","table":"maker","ops":[{"row":"foxes","fields":{"name":"Foxes","country":"DE","logo":"logo.png"}}]},
        {"format":"gt.content.v1","table":"car","ops":[{"row":"fox","fields":{"like":"donor","name":"Fox","makerId":"foxes","model":"cars/fox.gtcar","ENGINE.power":444,
          "price":)" + price + R"(,"engine":"{\"like\":\"donor\",\"pitch\":1.5}","colourName0":"Red","colourRgb0":"#ff0000","colourPicture0":"cars/red.png",
          "colourName1":"Blue","colourRgb1":"#0000ff"}}]}]})"});
      return in;
    };
    PatchModInput mine;
    mine.mod_id = "mine";
    mine.made_car = [](const std::string&) { return std::filesystem::path("/made/key"); };
    mine.read_asset = [](const std::string& rel, Bytes* out) {
      *out = bytes_of("my " + rel);
      return true;
    };
    mine.patch_files.push_back({"cars.json", R"({"format":"gt.content.v1","table":"car","ops":[
      {"row":"a_livery","fields":{"like":"fox-pack:fox","name":"Night","model":"made:night","colourName0":"Night","colourRgb0":"#102030","colourPicture0":"made:night"}},
      {"row":"a_kit","fields":{"like":"fox-pack:fox","name":"Kit"}},
      {"row":"a_loud","fields":{"like":"fox-pack:fox","name":"Loud","engine":"{\"on\":[{\"rpm\":3000,\"file\":\"sounds/engine/b.wav\"}]}","colourName0":"One","colourRgb0":"#000000","colourName1":"Two","colourRgb1":"#ffffff","colourPicture1":"cars/red.png"}},
      {"row":"a_second","fields":{"like":"mine:a_kit","name":"Second"}},
      {"row":"a_repaint","fields":{"like":"mine:a_livery","name":"Again"}},
      {"row":"a_wolf","fields":{"like":"fox-pack:wolf","name":"Wolf"}},
      {"row":"a_ring","fields":{"like":"mine:b_ring","name":"Ring"}},
      {"row":"b_ring","fields":{"like":"mine:a_ring","name":"Ring"}},
      {"row":"a_plain","fields":{"like":"fox","name":"Plain"}}]})"});
    const MergeResult r = run(files, {pack("7000"), mine});
    CHECK(r.errors.empty() && r.content.cars.size() == 7 && r.content.warnings.size() == 5);
    CHECK(warned(r, "car a_repaint", "painted") && warned(r, "car a_wolf", "fox-pack") && warned(r, "car a_plain", "the game has no car fox"));
    CHECK(warned(r, "car a_ring", "mine:b_ring") && warned(r, "car b_ring", "mine:a_ring"));
    const Bytes fox = row_of(r, "GENERIC_CAR", mod_car_number("fox"));
    CHECK(fox.size() == 25 && get32(fox, 8) == 7000 && fox[20] == mod_brand_number("foxes"));
    for (const char* id : {"a_livery", "a_kit", "a_second"}) CHECK(row_of(r, "GENERIC_CAR", mod_car_number(id)) == fox);
    // The parts are the fox's own: its engine with its sound.
    CHECK(get32(fox, 0) == kPartRows + mod_car_number("fox") && r.content.engines.size() == 2);
    const TableOverride* index = find_override(r, kDb + "PartsInfo.tbi");
    CHECK(index && get32(index->bytes, 0x14) == 1 + 7);
    const Bytes loud = row_of(r, "ENGINE", kPartRows + mod_car_number("a_loud"));
    CHECK(loud.size() == 8 && loud[0] != 0);
    const auto rows_of = [&](const MergeResult& from, const char* id) {
      DbtTable t;
      std::vector<TableError> e;
      const TableOverride* table = find_override(from, kDb + "VARIATION.dbt");
      std::vector<Bytes> rows;
      if (table && parse_dbt(table->bytes, &t, &e))
        for (const auto& row : t.rows)
          if (row.key == mod_car_number(id)) rows.push_back(row.data);
      return rows;
    };
    CHECK(rows_of(r, "fox").size() == 2 && rows_of(r, "a_kit") == rows_of(r, "fox") && rows_of(r, "a_livery").size() == 1);
    CHECK(r.content.models.size() == 2);
    for (const auto& model : r.content.models)
      for (const auto& [name, stands_for] : model.names) CHECK(stands_for == "Blue");  // the game's file, not the fox's name for it
    StrTable names;
    std::vector<TableError> e;
    const TableOverride* strings = find_override(r, kDb + "american_StrDB.sdb");
    CHECK(strings && parse_sdb(strings->bytes, &names, &e) && std::find(names.strings.begin(), names.strings.end(), "Fox · Night") != names.strings.end());
    const TableOverride* texts = find_override(r, "description/gt5m/GB.rt2");
    std::string text;
    CHECK(texts && rt2_get(texts->bytes, "CarDescription", "a_second", &text) && text == "A donor.");
    CHECK(text_of(r, "textdata/gt5m/buy_car/cardata/foxes_gtmod.xml").find("a_livery") != std::string::npos);
    // Its pictures are the fox's where it has none.
    int seen = 0;
    for (const auto& p : r.content.pictures) {
      const auto read = [&](std::size_t n) {
        Bytes png;
        return n < p.colours.size() && !p.colours[n].empty() && p.read_asset(p.colours[n], &png) ? string_of(png) : std::string();
      };
      if (p.label == "a_kit") CHECK(++seen && p.like == "donor" && read(0) == "pack's cars/red.png" && p.colours.size() == 2 && p.colours[1].empty());
      if (p.label == "a_loud") CHECK(++seen && p.like == "donor" && read(0) == "pack's cars/red.png" && read(1) == "my cars/red.png");
      if (p.label == "a_livery") CHECK(++seen && read(0) == "my made:night");
    }
    CHECK(seen == 3);
    // The other mod changed the car: so have those like it.
    CHECK(get32(row_of(run(files, {pack("9000"), mine}), "GENERIC_CAR", mod_car_number("a_second")), 8) == 9000);
    // Without the other mod they are not there, and the log says whose it is; the other cars are.
    const MergeResult without = run(files, {mine});
    CHECK(without.content.cars.size() == 2 && warned(without, "car a_livery", "the mod fox-pack is not on") && without.content.models.empty());
  }
  // One mod gives a car of the game a model, another an engine, or one mod does both one after the other: it has both.
  {
    const auto mod = [](const std::string& id, const std::string& fields) {
      PatchModInput m;
      m.mod_id = id;
      m.patch_files.push_back({"p.json", R"({"format":"gt.patches.v1","patches":[)" + fields + "]}"});
      return m;
    };
    const auto set = [](const std::string& fields) { return R"({"format":"gt.content.v1","table":"model","ops":[{"row":"donor","fields":{)" + fields + "}}]}"; };
    const std::string shape = set(R"("model":"cars/d.gtcar")"), other = set(R"("model":"cars/e.gtcar")"), sound = set(R"("engine":"{\"like\":\"donor\",\"pitch\":1.5}")");
    const auto both = [&](const std::vector<PatchModInput>& mods, const std::string& model_of, const std::string& file) {
      const MergeResult r = run(files, mods);
      CHECK(r.content.engines.size() == 1 && r.content.models.size() == 1);
      if (r.content.models.size() == 1) CHECK(r.content.models[0].mod == model_of && r.content.models[0].file == file);
      return r;
    };
    CHECK(both({mod("shape", shape), mod("sound", sound)}, "shape", "cars/d.gtcar").content.warnings.empty());
    CHECK(both({mod("sound", sound), mod("shape", shape)}, "shape", "cars/d.gtcar").content.warnings.empty());
    CHECK(both({mod("one", shape + "," + sound)}, "one", "cars/d.gtcar").content.warnings.empty());
    const MergeResult two = both({mod("shape", shape), mod("sound", sound), mod("later", other)}, "later", "cars/e.gtcar");
    CHECK(two.content.warnings.size() == 1 && warned(two, "mod later: car donor: its model is used", "of mod shape"));
  }
  // Engine sounds: of a new car and of a car of the game, in files of their own; the donor's stay.
  {
    PatchModInput loud;
    loud.mod_id = "loud";
    loud.patch_files.push_back({"p.json", R"({"format":"gt.patches.v1","patches":[
      {"format":"gt.content.v1","table":"car","ops":[
        {"row":"howler","fields":{"like":"donor","name":"H","engine":"{\"like\":\"donor\",\"pitch\":1.5,\"volume\":0.5,\"exhaust\":0,\"shiftRpm\":500}"}},
        {"row":"silent","fields":{"like":"donor","name":"S","engine":"{\"like\":\"nobody\"}"}}]},
      {"format":"gt.content.v1","table":"model","ops":[
        {"row":"nobody","fields":{"engine":"{\"like\":\"donor\"}"}},
        {"row":"donor","fields":{"engine":"{\"on\":[{\"rpm\":3000,\"file\":\"sounds/engine/b.wav\"},{\"rpm\":900,\"file\":\"sounds/engine/v/a.ogg\"}],\"volume\":2}"}}]}]})"});
    const MergeResult r = run(files, {loud});
    CHECK(warned(r, "silent", "engine: the game has no car nobody") && warned(r, "car nobody", "no such car"));
    CHECK(r.content.cars.size() == 4 && r.content.engines.size() == 2);
    if (r.content.engines.size() == 2) {
      const Engine &howler = r.content.engines[0], &own = r.content.engines[1];
      CHECK(!howler.own() && own.own() && own.mod == "loud" && own.loops.on[0].rpm == 900 && own.volume == 2.0f);
      CHECK(get32(row_of(r, "ENGINE", kPartRows + mod_car_number("howler")), 0) == howler.id);
      CHECK(get32(row_of(r, "ENGINE", 7), 0) == own.id);
      char name[8];
      std::snprintf(name, sizeof name, "%05u", howler.id);
      const TableOverride* engine = find_override(r, std::string("carsound/engine/") + name);
      const Bytes old = make_engine();
      CHECK(engine && engine->bytes.size() == old.size() + sizeof(EngineTag));
      if (engine && engine->bytes.size() == old.size() + sizeof(EngineTag)) {
        const Bytes& b = engine->bytes;
        CHECK(get32(b, 0x24) == 1500 && get32(b, 0x34) == (2500 | 2500u << 16) && (get32(b, 0x48) & 0xffff) == 0x7fff);
        CHECK(get32(b, 0x2c) == 0x800 * 3 / 2 * 3 / 2);  // the note at 1500 is the one it had there, and a half more
        CHECK(get32(b, 0x28) >> 16 == 0x1800);
        CHECK(std::memcmp(b.data() + get32(b, 0x50), "SGXD", 4) == 0);
        CHECK(Bytes(b.end() - 0x60, b.end()) == Bytes(old.end() - 0x60, old.end()));
      }
      // Every muffler has a file, and "exhaust": 0 is silence there.
      for (const char* folder : {"normal0/", "normal3/", "turbo0/", "turbo3/"}) {
        const TableOverride* exhaust = find_override(r, std::string("carsound/") + folder + name);
        CHECK(exhaust && get32(exhaust->bytes, 0x28) >> 16 == 0);
      }
      std::snprintf(name, sizeof name, "%05u", own.id);
      const TableOverride* silent = find_override(r, std::string("carsound/engine/") + name);
      CHECK(silent && get32(silent->bytes, 0x0c) == 1);
      if (silent) {
        const uint32_t wave = get32(silent->bytes, 0x30);
        CHECK(std::memcmp(silent->bytes.data() + engine_tag_at(1), "GTBE", 4) == 0);
        CHECK(Bytes(silent->bytes.begin() + wave + 0x40, silent->bytes.begin() + wave + 0x50)[2] == 0 && silent->bytes[wave + 0x51] == 3);
      }
    }
    CHECK(find_override(r, "carsound/engine/00000") == nullptr);
  }
  // Engines from strangers: nothing odd is taken, and a damaged sound file is not read past its end.
  {
    Engine e;
    std::string why;
    for (const char* text : {"", "[]", "{}", R"({"on":[]})", R"({"on":[{"rpm":1000}]})", R"({"on":[{"rpm":1000,"file":"sounds/engine/../../x.wav"}]})",
                             R"({"on":[{"rpm":1000,"file":"sounds/engine/x.wav"},{"rpm":1000,"file":"sounds/engine/y.wav"}]})",
                             R"({"on":[{"rpm":1e9,"file":"sounds/engine/x.wav"}]})", R"({"like":"a","pitch":-1})", R"({"like":"a","pitch":"1"})",
                             R"({"like":"a","more":1})", R"({"on":[{"rpm":1000,"file":"sounds/engine/x.wav"}],"gears":{"0":{}}})"})
      CHECK(!parse_engine(text, &e, &why));
    CHECK(parse_engine(R"({"like":"a","shiftRpm":-10000})", &e, &why));
    const Bytes good = make_engine();
    Bytes out;
    CHECK(make_engine_file(good, e, false, &out));
    for (size_t cut = 0; cut < good.size() - 0x40; cut += 5) make_engine_file(Bytes(good.begin(), good.begin() + cut), e, false, &out);
    for (size_t at = 0; at < 0x60; ++at)
      for (const uint8_t odd : {0x00, 0x7f, 0x80, 0xff}) {
        Bytes bad = good;
        bad[at] = odd;
        make_engine_file(bad, e, true, &out);
        Engine own = e;
        own.loops.on.push_back({1000, "sounds/engine/x.wav"});
        make_engine_file(bad, own, true, &out);
      }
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
