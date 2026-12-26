// C2 tests: XML list schemas, record parse, zero-patch passthrough,
// add/update/delete records, formatting preservation, invalid keys.
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "mod/tables/xml_list.hpp"

static int g_failures = 0;
#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gt::mod::tables;

static std::vector<uint8_t> bytes_of(const std::string& s) {
  return std::vector<uint8_t>(s.begin(), s.end());
}
static std::string string_of(const std::vector<uint8_t>& b) {
  return std::string(b.begin(), b.end());
}
static std::vector<std::string> keys_of(const std::vector<XmlRecord>& recs) {
  std::vector<std::string> keys;
  for (const auto& r : recs) keys.push_back(r.key);
  return keys;
}

int main() {
  XmlSchema schema;
  {
    std::vector<TableError> errs =
        load_xml_schema_file(std::string(GT_REPO_ROOT) + "/schemas/patches/xml-list.json", &schema);
    CHECK(errs.empty());
  }
  CHECK(resolve_xml_table(schema, "carlist") != nullptr);
  CHECK(resolve_xml_table(schema, "buy_car/cardata/amuse000") != nullptr);
  CHECK(resolve_xml_table(schema, "enemy_gt4") != nullptr);
  CHECK(resolve_xml_table(schema, "nope") == nullptr);
  {
    const XmlTableSchema* e = resolve_xml_table(schema, "carlist");
    CHECK(e && expand_xml_path(*e, "carlist") == "textdata/gt5m/carlist.xml");
    const XmlTableSchema* d = resolve_xml_table(schema, "buy_car/cardata/amuse000");
    CHECK(d && expand_xml_path(*d, "buy_car/cardata/amuse000") ==
                   "textdata/gt5m/buy_car/cardata/amuse000.xml");
  }

  const XmlTableSchema* carlist = resolve_xml_table(schema, "carlist");
  CHECK(carlist != nullptr);
  const std::string base_xml =
      "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"
      "<CarData>\r\n"
      "\t<car code=\"aa0001\" name=\"Alpha\" power=\"100\"/>\r\n"
      "\t<car code=\"bb0002\" name=\"Beta &amp; Co\" power=\"200\"/>\r\n"
      "</CarData>\r\n";
  const auto base = bytes_of(base_xml);

  std::vector<XmlRecord> records;
  std::vector<TableError> errs;
  CHECK(parse_xml_records(base, *carlist, &records, &errs));
  CHECK(errs.empty());
  CHECK(records.size() == 2);
  CHECK(records[0].key == "aa0001");
  CHECK(records[1].key == "bb0002");
  bool name_decoded = false;
  for (const auto& [k, v] : records[1].attrs) if (k == "name") name_decoded = (v == "Beta & Co");
  CHECK(name_decoded);

  // Zero ops: byte passthrough.
  {
    std::vector<TableError> e;
    auto out = apply_xml_patch_bytes(
        base, R"({"format":"gt.xmllist.v1","table":"carlist","ops":[]})", schema, &e);
    CHECK(out.has_value() && e.empty());
    CHECK(out && *out == base);
  }

  // Add new car to carlist.
  {
    const std::string patch = R"({"format":"gt.xmllist.v1","table":"carlist","ops":[
      {"op":"upsert","key":"cc0003","element":{"name":"Gamma","power":300}}
    ]})";
    std::vector<TableError> e;
    auto out = apply_xml_patch_bytes(base, patch, schema, &e);
    CHECK(out.has_value() && e.empty());
    std::string text = string_of(*out);
    CHECK(text.find("<?xml version=\"1.0\" encoding=\"UTF-8\"?>") == 0);
    CHECK(text.find("<car code=\"cc0003\" name=\"Gamma\" power=\"300\"/>") != std::string::npos);
    CHECK(text.size() > base.size());
    std::vector<XmlRecord> recs;
    CHECK(parse_xml_records(*out, *carlist, &recs, &e));
    CHECK(recs.size() == 3);
    CHECK(recs[2].key == "cc0003");
  }

  // Update existing car preserves attribute order and untouched attrs.
  {
    const std::string patch = R"({"format":"gt.xmllist.v1","table":"carlist","ops":[
      {"op":"upsert","key":"bb0002","element":{"power":999,"maker":"Toyota & Sons"}}
    ]})";
    std::vector<TableError> e;
    auto out = apply_xml_patch_bytes(base, patch, schema, &e);
    CHECK(out.has_value() && e.empty());
    std::string text = string_of(*out);
    CHECK(text.find("<car code=\"bb0002\" name=\"Beta &amp; Co\" power=\"999\" maker=\"Toyota &amp; Sons\"/>") !=
          std::string::npos);
    CHECK(text.find("<car code=\"aa0001\" name=\"Alpha\" power=\"100\"/>") != std::string::npos);
  }

  // Delete existing record removes its line; delete missing errors.
  {
    const std::string patch = R"({"format":"gt.xmllist.v1","table":"carlist","ops":[
      {"op":"delete","key":"aa0001"}
    ]})";
    std::vector<TableError> e;
    auto out = apply_xml_patch_bytes(base, patch, schema, &e);
    CHECK(out.has_value() && e.empty());
    std::string text = string_of(*out);
    CHECK(text.find("aa0001") == std::string::npos);
    CHECK(text.find("bb0002") != std::string::npos);
    CHECK(text.find("<CarData>\r\n\t<car code=\"bb0002\"") != std::string::npos);
    CHECK(text.find("</CarData>\r\n") != std::string::npos);

    e.clear();
    auto missing = apply_xml_patch_bytes(
        base, R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"delete","key":"zz"}]})",
        schema, &e);
    CHECK(!missing.has_value() && !e.empty() && e[0].code == "E_XML_NOT_FOUND");
  }

  // Add course to courselist and maker/dealer entry.
  {
    const XmlTableSchema* course = resolve_xml_table(schema, "courselist");
    CHECK(course != nullptr);
    const std::string courselist =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<CourseData>\n"
        "\t<course id=\"c01\" name=\"Test Course\"/>\n"
        "</CourseData>\n";
    const std::string patch = R"({"format":"gt.xmllist.v1","table":"courselist","ops":[
      {"op":"upsert","key":"c02","element":{"name":"New Course","laps":3}},
      {"op":"upsert","key":"c01","element":{"name":"Renamed"}}
    ]})";
    std::vector<TableError> e;
    auto out = apply_xml_patch_bytes(bytes_of(courselist), patch, schema, &e);
    CHECK(out.has_value() && e.empty());
    std::string text = string_of(*out);
    CHECK(text.find("<course id=\"c01\" name=\"Renamed\"/>") != std::string::npos);
    CHECK(text.find("<course id=\"c02\" name=\"New Course\" laps=\"3\"/>") != std::string::npos);
  }
  {
    const XmlTableSchema* cardata = resolve_xml_table(schema, "buy_car/cardata/amuse000");
    CHECK(cardata != nullptr);
    const std::string data = "<CarData></CarData>";
    const std::string patch = R"({"format":"gt.xmllist.v1","table":"buy_car/cardata/amuse000","ops":[
      {"op":"upsert","key":"car9","element":{"color":7}}
    ]})";
    std::vector<TableError> e;
    auto out = apply_xml_patch_bytes(bytes_of(data), patch, schema, &e);
    CHECK(out.has_value() && e.empty());
    CHECK(string_of(*out) == "<CarData><car code=\"car9\" color=\"7\"/></CarData>");
  }
  // Nested carsetlist update/delete.
  {
    const XmlTableSchema* carset = resolve_xml_table(schema, "buy_car/carsetlist01");
    CHECK(carset != nullptr);
    const std::string data =
        "<BuyCarData>\n"
        "  <carsets id=\"g1\">\n"
        "    <carset code=\"s1\" enabled=\"1\"/>\n"
        "    <carset code=\"s2\" enabled=\"1\"/>\n"
        "  </carsets>\n"
        "</BuyCarData>\n";
    const std::string patch = R"({"format":"gt.xmllist.v1","table":"buy_car/carsetlist01","ops":[
      {"op":"delete","key":"s1"},
      {"op":"upsert","key":"s3","element":{"enabled":0}}
    ]})";
    std::vector<TableError> e;
    auto out = apply_xml_patch_bytes(bytes_of(data), patch, schema, &e);
    CHECK(out.has_value() && e.empty());
    std::vector<XmlRecord> recs;
    CHECK(parse_xml_records(*out, *carset, &recs, &e));
    CHECK(recs.size() == 2);
    CHECK(recs[0].key == "s2");
    CHECK(recs[1].key == "s3");
  }

  // Invalid key rejected; unknown table rejected; key attr mismatch rejected.
  {
    std::vector<TableError> e;
    auto bad = apply_xml_patch_bytes(
        base, R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"delete","key":""}]})",
        schema, &e);
    CHECK(!bad.has_value() && !e.empty() && e[0].code == "E_PATCH_KEY");
    e.clear();
    auto bad_char = apply_xml_patch_bytes(
        base, R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"delete","key":"a<b"}]})",
        schema, &e);
    CHECK(!bad_char.has_value() && !e.empty());
    e.clear();
    auto unknown = apply_xml_patch_bytes(
        base, R"({"format":"gt.xmllist.v1","table":"not_a_table","ops":[{"op":"delete","key":"x"}]})",
        schema, &e);
    CHECK(!unknown.has_value() && !e.empty() && e[0].code == "E_XML_TABLE");
    e.clear();
    auto mismatch = apply_xml_patch_bytes(
        base,
        R"({"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"aa0001","element":{"code":"bb0002"}}]})",
        schema, &e);
    CHECK(!mismatch.has_value() && !e.empty() && e[0].code == "E_PATCH_KEY");
  }

  if (g_failures) {
    std::fprintf(stderr, "%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("xml_codec_tests: PASS\n");
  return 0;
}
