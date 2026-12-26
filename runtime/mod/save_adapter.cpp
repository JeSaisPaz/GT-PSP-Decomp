// gtts:save runtime adapter over ExtendedSave sidecar. MIT licensed.
#include "mod/save_adapter.hpp"

#include <algorithm>
#include <climits>
#include <cstdio>
#include <cmath>
#include <map>

#include "mod/tables/json.hpp"

namespace gt::save {
using gt::mod::tables::Json;

namespace {

bool valid_key(std::string_view key) {
  if (key.empty() || key.size() > gtts::kSaveMaxKeyLength) return false;
  for (char c : key) {
    const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                    c == '_' || c == '.' || c == '-';
    if (!ok) return false;
  }
  return true;
}

bool valid_field(std::string_view name) {
  if (name.empty() || name.size() > 32) return false;
  char first = name[0];
  if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z') || first == '_')) return false;
  for (size_t i = 1; i < name.size(); ++i) {
    char c = name[i];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) return false;
  }
  return true;
}

size_t value_bytes(const gtts::SaveValue& v) {
  if (v.kind == gtts::SaveValueKind::String) return v.text.size();
  if (v.kind == gtts::SaveValueKind::Int) return sizeof(int);
  return 1;
}

gtts::Result validate_record(const gtts::SaveRecord& record) {
  if (record.fields.empty() || record.fields.size() > gtts::kSaveMaxRecordFields) {
    return gtts::Result::fail("invalid_value", "record must have 1 to 16 fields");
  }
  size_t total = 0;
  for (const auto& [name, value] : record.fields) {
    if (!valid_field(name)) return gtts::Result::fail("invalid_value", "invalid record field: " + name);
    if (value.kind == gtts::SaveValueKind::String && value.text.size() > gtts::kSaveMaxStringLength) {
      return gtts::Result::fail("invalid_value", "record field string too long: " + name);
    }
    total += name.size() + value_bytes(value);
    if (total > gtts::kSaveMaxRecordBytes) {
      return gtts::Result::fail("invalid_value", "record exceeds 4096 byte limit");
    }
  }
  return gtts::Result::success();
}

void quote(const std::string& s, std::string& out) {
  out.push_back('"');
  for (unsigned char c : s) {
    switch (c) {
      case '"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (c < 0x20) {
          char b[8];
          std::snprintf(b, sizeof(b), "\\u%04x", c);
          out += b;
        } else {
          out.push_back(static_cast<char>(c));
        }
    }
  }
  out.push_back('"');
}

void encode_value(const gtts::SaveValue& v, std::string& out) {
  if (v.kind == gtts::SaveValueKind::String) quote(v.text, out);
  else if (v.kind == gtts::SaveValueKind::Int) out += std::to_string(v.integer);
  else out += v.boolean ? "true" : "false";
}

std::string encode_record(const gtts::SaveRecord& rec) {
  std::string out = "{";
  bool first = true;
  for (const auto& [name, value] : rec.fields) {
    if (!first) out.push_back(',');
    first = false;
    quote(name, out);
    out.push_back(':');
    encode_value(value, out);
  }
  out.push_back('}');
  return out;
}

bool parse_int_value(const Json& v, int* out) {
  if (v.type != Json::Type::Number) return false;
  if (v.number_is_uint) {
    if (v.uint_value > static_cast<uint64_t>(INT_MAX)) return false;
    *out = static_cast<int>(v.uint_value);
    return true;
  }
  if (!std::isfinite(v.number) || std::floor(v.number) != v.number) return false;
  if (v.number < static_cast<double>(INT_MIN) || v.number > static_cast<double>(INT_MAX)) return false;
  *out = static_cast<int>(v.number);
  return true;
}

bool decode_save_value(const Json& v, gtts::SaveValue* out) {
  if (v.type == Json::Type::String) {
    if (v.string.size() > gtts::kSaveMaxStringLength) return false;
    *out = gtts::SaveValue::make_string(v.string);
    return true;
  }
  if (v.type == Json::Type::Bool) {
    *out = gtts::SaveValue::make_bool(v.boolean);
    return true;
  }
  if (v.type == Json::Type::Number) {
    int i = 0;
    if (!parse_int_value(v, &i)) return false;
    *out = gtts::SaveValue::make_int(i);
    return true;
  }
  return false;
}

size_t decoded_value_bytes(const gtts::SaveValue& v) {
  if (v.kind == gtts::SaveValueKind::String) return v.text.size();
  if (v.kind == gtts::SaveValueKind::Int) return sizeof(int);
  return 1;
}

}  // namespace

SidecarSave::SidecarSave(std::string mod_id, std::string profile_id, ExtendedSave* store)
    : mod_id_(std::move(mod_id)), profile_id_(std::move(profile_id)), store_(store) {}

gtts::Result SidecarSave::check_store() const {
  if (!store_) return gtts::Result::fail("save_unavailable", "no profile sidecar attached");
  return gtts::Result::success();
}

gtts::Result SidecarSave::decode_for(std::string_view key, Kind want, Decoded* out) const {
  gtts::Result r = check_store();
  if (!r.ok) return r;
  if (!valid_key(key)) return gtts::Result::fail("invalid_key", "key must match [A-Za-z0-9_.-]{1,64}");
  std::string json;
  if (!store_->get(namespace_id(), std::string(key), &json)) {
    return gtts::Result::fail("key_not_found", "missing key: " + std::string(key));
  }
  Json v;
  std::string err;
  if (!gt::mod::tables::parse_json(json, &v, &err)) {
    return gtts::Result::fail("save_unavailable", "stored sidecar value is corrupt");
  }
  Decoded d;
  if (want == Kind::String) {
    if (v.type != Json::Type::String) return gtts::Result::fail("type_mismatch", "key is not a string: " + std::string(key));
    d.kind = Kind::String;
    d.text = v.string;
  } else if (want == Kind::Int) {
    int i = 0;
    if (!parse_int_value(v, &i)) {
      if (v.type == Json::Type::Number) return gtts::Result::fail("type_mismatch", "key is not an int: " + std::string(key));
      return gtts::Result::fail("type_mismatch", "key is not an int: " + std::string(key));
    }
    d.kind = Kind::Int;
    d.integer = i;
  } else {
    if (v.type != Json::Type::Object) return gtts::Result::fail("type_mismatch", "key is not a record: " + std::string(key));
    gtts::SaveRecord rec;
    if (v.object.size() > gtts::kSaveMaxRecordFields) return gtts::Result::fail("type_mismatch", "stored record exceeds field limit");
    for (const auto& [name, val] : v.object) {
      if (!valid_field(name)) return gtts::Result::fail("save_unavailable", "stored record has invalid field");
      gtts::SaveValue sv;
      if (!decode_save_value(val, &sv)) {
        return gtts::Result::fail("type_mismatch", "stored record has unsupported value type");
      }
      rec.fields.emplace(name, std::move(sv));
    }
    d.kind = Kind::Record;
    d.record = std::move(rec);
  }
  *out = std::move(d);
  return gtts::Result::success();
}

gtts::Result SidecarSave::get_string(std::string_view key, std::string* out) {
  Decoded d;
  gtts::Result r = decode_for(key, Kind::String, &d);
  if (!r.ok) return r;
  if (out) *out = d.text;
  return gtts::Result::success();
}

gtts::Result SidecarSave::get_int(std::string_view key, int* out) {
  Decoded d;
  gtts::Result r = decode_for(key, Kind::Int, &d);
  if (!r.ok) return r;
  if (out) *out = d.integer;
  return gtts::Result::success();
}

gtts::Result SidecarSave::get_record(std::string_view key, gtts::SaveRecord* out) {
  Decoded d;
  gtts::Result r = decode_for(key, Kind::Record, &d);
  if (!r.ok) return r;
  if (out) *out = d.record;
  return gtts::Result::success();
}

size_t SidecarSave::stored_bytes() const {
  if (!store_) return 0;
  size_t total = 0;
  for (const auto& rec : store_->records()) {
    if (rec.ns != namespace_id()) continue;
    Json v;
    std::string err;
    if (!gt::mod::tables::parse_json(rec.value_json, &v, &err)) {
      total += rec.key.size() + 1 + rec.value_json.size();
      continue;
    }
    size_t vb = 0;
    if (v.type == Json::Type::String) vb = v.string.size();
    else if (v.type == Json::Type::Number) vb = sizeof(int);
    else if (v.type == Json::Type::Object) {
      for (const auto& [name, val] : v.object) {
        vb += name.size();
        if (val.type == Json::Type::String) vb += val.string.size();
        else if (val.type == Json::Type::Number) vb += sizeof(int);
        else vb += 1;
      }
    } else vb = 1;
    total += rec.key.size() + 1 + vb;
  }
  return total;
}

gtts::Result SidecarSave::store_value(std::string_view key, const std::string& json, bool replace_existing) {
  gtts::Result r = check_store();
  if (!r.ok) return r;
  const std::string ns = namespace_id();
  const std::string k(key);
  std::string old_json;
  bool had_old = store_->get(ns, k, &old_json);
  // Keys limit.
  if (!had_old && store_->keys(ns).size() >= gtts::kSaveMaxKeys) {
    return gtts::Result::fail("save_limit", "at most 128 keys per mod");
  }
  // Compute per-mod stored bytes after this change, matching gtts:save accounting.
  auto json_to_bytes = [](const std::string& j) -> size_t {
    Json v;
    std::string err;
    if (!gt::mod::tables::parse_json(j, &v, &err)) return j.size();
    if (v.type == Json::Type::String) return v.string.size();
    if (v.type == Json::Type::Number) return sizeof(int);
    if (v.type == Json::Type::Object) {
      size_t vb = 0;
      for (const auto& [name, val] : v.object) {
        vb += name.size();
        if (val.type == Json::Type::String) vb += val.string.size();
        else if (val.type == Json::Type::Number) vb += sizeof(int);
        else vb += 1;
      }
      return vb;
    }
    return 1;
  };
  size_t total = k.size() + 1 + json_to_bytes(json);
  for (const auto& rec : store_->records()) {
    if (rec.ns != ns || rec.key == k) continue;
    total += rec.key.size() + 1 + json_to_bytes(rec.value_json);
  }
  if (total > gtts::kSaveMaxTotalBytes) {
    return gtts::Result::fail("save_limit", "mod save data exceeds 65536 bytes");
  }
  (void)replace_existing;
  std::string code, msg;
  if (!store_->put(ns, k, json, &code, &msg)) {
    return gtts::Result::fail(code == "extended_save_limit" ? "save_limit" : "invalid_value", msg);
  }
  std::string save_code, save_msg;
  if (!store_->save(true, &save_code, &save_msg)) {
    if (had_old) store_->put(ns, k, old_json, nullptr, nullptr);
    else store_->erase(ns, k);
    return gtts::Result::fail("save_unavailable", "cannot persist sidecar: " + save_msg);
  }
  return gtts::Result::success();
}

gtts::Result SidecarSave::set_string(std::string_view key, std::string_view value) {
  gtts::Result r = check_store();
  if (!r.ok) return r;
  if (!valid_key(key)) return gtts::Result::fail("invalid_key", "key must match [A-Za-z0-9_.-]{1,64}");
  if (value.size() > gtts::kSaveMaxStringLength) return gtts::Result::fail("invalid_value", "string exceeds 4096 bytes");
  std::string json;
  quote(std::string(value), json);
  return store_value(key, json, false);
}

gtts::Result SidecarSave::set_int(std::string_view key, int value) {
  gtts::Result r = check_store();
  if (!r.ok) return r;
  if (!valid_key(key)) return gtts::Result::fail("invalid_key", "key must match [A-Za-z0-9_.-]{1,64}");
  return store_value(key, std::to_string(value), false);
}

gtts::Result SidecarSave::set_record(std::string_view key, const gtts::SaveRecord& record) {
  gtts::Result r = check_store();
  if (!r.ok) return r;
  if (!valid_key(key)) return gtts::Result::fail("invalid_key", "key must match [A-Za-z0-9_.-]{1,64}");
  r = validate_record(record);
  if (!r.ok) return r;
  return store_value(key, encode_record(record), false);
}

gtts::Result SidecarSave::remove(std::string_view key) {
  gtts::Result r = check_store();
  if (!r.ok) return r;
  if (!valid_key(key)) return gtts::Result::fail("invalid_key", "key must match [A-Za-z0-9_.-]{1,64}");
  const std::string ns = namespace_id();
  std::string old_json;
  if (!store_->get(ns, std::string(key), &old_json)) {
    return gtts::Result::fail("key_not_found", "missing key: " + std::string(key));
  }
  store_->erase(ns, std::string(key));
  std::string save_code, save_msg;
  if (!store_->save(true, &save_code, &save_msg)) {
    store_->put(ns, std::string(key), old_json, nullptr, nullptr);
    return gtts::Result::fail("save_unavailable", "cannot persist sidecar: " + save_msg);
  }
  return gtts::Result::success();
}

gtts::Result SidecarSave::keys(std::vector<std::string>* out) {
  gtts::Result r = check_store();
  if (!r.ok) return r;
  if (out) *out = store_->keys(namespace_id());
  return gtts::Result::success();
}

}  // namespace gt::save
