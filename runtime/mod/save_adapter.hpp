// Runtime adapter bridging gtts:save (ISave) to the profile extended-save
// sidecar. When no sidecar is attached every operation returns
// `save_unavailable`; vanilla saves are never touched.
#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts_save.hpp"
#include "mod/extended_save.hpp"

namespace gt::save {

class SidecarSave final : public gtts::ISave {
 public:
  // `store` is the profile's ExtendedSave (already bound to the profile's
  // sidecar/save_uuid), or null when no profile/sidecar is attached.
  // `mod_id` selects namespace `gtts:<mod_id>`.
  SidecarSave(std::string mod_id, std::string profile_id, ExtendedSave* store);

  const std::string& mod_id() const { return mod_id_; }
  const std::string& profile_id() const { return profile_id_; }
  std::string namespace_id() const { return "gtts:" + mod_id_; }
  ExtendedSave* store() const { return store_; }

  gtts::Result get_string(std::string_view key, std::string* out) override;
  gtts::Result set_string(std::string_view key, std::string_view value) override;
  gtts::Result get_int(std::string_view key, int* out) override;
  gtts::Result set_int(std::string_view key, int value) override;
  gtts::Result get_record(std::string_view key, gtts::SaveRecord* out) override;
  gtts::Result set_record(std::string_view key, const gtts::SaveRecord& record) override;
  gtts::Result remove(std::string_view key) override;
  gtts::Result keys(std::vector<std::string>* out) override;

 private:
  enum class Kind { String, Int, Bool, Record };
  struct Decoded {
    Kind kind = Kind::String;
    std::string text;
    int integer = 0;
    bool boolean = false;
    gtts::SaveRecord record;
  };
  gtts::Result check_store() const;
  gtts::Result decode_for(std::string_view key, Kind want, Decoded* out) const;
  gtts::Result store_value(std::string_view key, const std::string& json, bool replace_existing);
  size_t stored_bytes() const;
  std::string mod_id_;
  std::string profile_id_;
  ExtendedSave* store_ = nullptr;
};

}  // namespace gt::save
