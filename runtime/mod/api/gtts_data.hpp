// gtts:data build-time patch builder (no live game state; no live native).
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

enum class DataValueKind { Text, Integer, Float, Bool };

struct DataValue {
  DataValueKind kind = DataValueKind::Text;
  std::string text;
  long long integer = 0;
  double number = 0.0;
  bool boolean = false;

  static DataValue make_text(std::string value) { return DataValue{DataValueKind::Text, std::move(value), 0, 0.0, false}; }
  static DataValue make_int(long long value) { return DataValue{DataValueKind::Integer, {}, value, 0.0, false}; }
  static DataValue make_float(double value) { return DataValue{DataValueKind::Float, {}, 0, value, false}; }
  static DataValue make_bool(bool value) { return DataValue{DataValueKind::Bool, {}, 0, 0.0, value}; }
  bool operator==(const DataValue&) const = default;
};

struct DataField {
  std::string name;
  DataValue value;
  bool operator==(const DataField&) const = default;
};

struct DataPatch {
  std::string format;     // gt.specdb.row.v1 | gt.xmllist.v1 | gt.strdb.v1
  std::string table;
  std::string op;         // upsert | delete
  std::string record_key; // row id or xml/text key
  std::vector<DataField> fields;
  std::string value;      // strdb text value
  bool operator==(const DataPatch&) const = default;
};

struct DataCallRecord {
  std::string op;
  bool ok = true;
  std::string code;
  bool operator==(const DataCallRecord&) const = default;
};

class IDataBuilder {
 public:
  virtual ~IDataBuilder() = default;
  virtual Result specdb_upsert(std::string_view table, std::string_view row_id, const std::vector<DataField>& fields) = 0;
  virtual Result specdb_delete(std::string_view table, std::string_view row_id) = 0;
  virtual Result xml_list_upsert(std::string_view table, std::string_view key, const std::vector<DataField>& fields) = 0;
  virtual Result xml_list_delete(std::string_view table, std::string_view key) = 0;
  virtual Result text_key_set(std::string_view table, std::string_view key, std::string_view value) = 0;
  virtual const std::vector<DataPatch>& patches() const = 0;
  virtual const std::vector<DataCallRecord>& calls() const = 0;
};

// Build-time patch collector (real gtts:data implementation).
class DataBuilder final : public IDataBuilder {
 public:
  Result specdb_upsert(std::string_view table, std::string_view row_id, const std::vector<DataField>& fields) override;
  Result specdb_delete(std::string_view table, std::string_view row_id) override;
  Result xml_list_upsert(std::string_view table, std::string_view key, const std::vector<DataField>& fields) override;
  Result xml_list_delete(std::string_view table, std::string_view key) override;
  Result text_key_set(std::string_view table, std::string_view key, std::string_view value) override;
  const std::vector<DataPatch>& patches() const override { return patches_; }
  const std::vector<DataCallRecord>& calls() const override { return calls_; }

 private:
  void log(const char* op, const Result& r) { calls_.push_back(DataCallRecord{op, r.ok, r.code}); }
  std::vector<DataPatch> patches_;
  std::vector<DataCallRecord> calls_;
};

// Build-time test double for standalone runner examples (fixture builder,
// asserted call contract, never a live-table native).
class DataBuildDouble final : public IDataBuilder {
 public:
  Result specdb_upsert(std::string_view table, std::string_view row_id, const std::vector<DataField>& fields) override;
  Result specdb_delete(std::string_view table, std::string_view row_id) override;
  Result xml_list_upsert(std::string_view table, std::string_view key, const std::vector<DataField>& fields) override;
  Result xml_list_delete(std::string_view table, std::string_view key) override;
  Result text_key_set(std::string_view table, std::string_view key, std::string_view value) override;
  const std::vector<DataPatch>& patches() const override { return patches_; }
  const std::vector<DataCallRecord>& calls() const override { return calls_; }
  std::string expect_calls(const std::vector<DataCallRecord>& expected) const;

 private:
  void log(const char* op, const Result& r) { calls_.push_back(DataCallRecord{op, r.ok, r.code}); }
  std::vector<DataPatch> patches_;
  std::vector<DataCallRecord> calls_;
};

}  // namespace gtts
