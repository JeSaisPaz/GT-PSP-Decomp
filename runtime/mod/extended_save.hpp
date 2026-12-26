// Extended-save sidecar codec (C6): versioned, checksummed JSON sidecar next
// to the profile save. Vanilla save bytes are never modified by this codec.
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace gt::save {

inline constexpr uint32_t kSidecarVersion = 1;
inline constexpr const char* kSidecarFormat = "gt.extsave.v1";
inline constexpr size_t kSidecarMaxBytes = 4u * 1024u * 1024u;
inline constexpr size_t kSidecarMaxRecords = 4096u;
inline constexpr size_t kSidecarMaxKeyLen = 128u;
inline constexpr size_t kSidecarMaxValueBytes = 64u * 1024u;
inline constexpr size_t kSidecarMaxTotalValueBytes = 2u * 1024u * 1024u;
inline constexpr int kSidecarMaxValueDepth = 16;

// One sidecar record. `value_json` is a canonical JSON value (string, number,
// bool, null, array or object) validated by ExtendedSave.
struct SaveRecord {
  std::string ns;
  std::string key;
  std::string value_json;
};

class ExtendedSave {
 public:
  ExtendedSave() = default;
  explicit ExtendedSave(std::filesystem::path sidecar_path,
                        std::filesystem::path vanilla_save_path = {});

  void set_paths(std::filesystem::path sidecar_path,
                 std::filesystem::path vanilla_save_path = {});
  const std::filesystem::path& sidecar_path() const { return sidecar_path_; }
  const std::filesystem::path& vanilla_save_path() const { return vanilla_save_path_; }

  // Hash the vanilla save file (sha256:<hex>) and use it as the save UUID.
  bool bind_to_vanilla_save(std::string* error_code = nullptr,
                            std::string* error_message = nullptr);
  bool bind_to_vanilla_save(const std::filesystem::path& vanilla_save_path,
                            std::string* error_code = nullptr,
                            std::string* error_message = nullptr);
  // Explicit save binding (used by headless/tests when no vanilla file exists).
  void set_save_uuid(std::string uuid);
  const std::string& save_uuid() const { return save_uuid_; }

  // Record operations (namespace is e.g. "gtts:<mod_id>" or "gt.cars").
  bool put(const std::string& ns,
           const std::string& key,
           std::string value_json,
           std::string* error_code = nullptr,
           std::string* error_message = nullptr);
  bool get(const std::string& ns, const std::string& key, std::string* value_json) const;
  bool erase(const std::string& ns, const std::string& key);
  std::vector<SaveRecord> records() const;  // sorted by (ns, key)
  std::vector<std::string> keys(const std::string& ns) const;
  size_t record_count() const { return records_.size(); }
  void clear();

  // Load sidecar only when mods are enabled. On success replaces records;
  // on failure leaves records untouched and sets error_code/error_message.
  // Missing sidecar is success with present=false and empty records.
  bool load(bool mods_enabled,
            std::string* error_code = nullptr,
            std::string* error_message = nullptr);
  bool present() const { return present_; }

  // Atomically write the sidecar (temp + fsync + rename) only when mods are
  // enabled. With mods disabled no sidecar is created.
  bool save(bool mods_enabled,
            std::string* error_code = nullptr,
            std::string* error_message = nullptr);

  // Offline helper matching load() semantics without mutating this object.
  static bool load_file(const std::filesystem::path& sidecar_path,
                        const std::string& expected_save_uuid,
                        bool mods_enabled,
                        std::vector<SaveRecord>* out_records,
                        bool* out_present,
                        std::string* error_code = nullptr,
                        std::string* error_message = nullptr);

  // Lowercase SHA-256 hex of arbitrary bytes (also useful for tests/callers).
  static std::string sha256_hex(std::string_view bytes);

 private:
  std::filesystem::path sidecar_path_;
  std::filesystem::path vanilla_save_path_;
  std::string save_uuid_;
  std::vector<SaveRecord> records_;
  bool present_ = false;
};

}  // namespace gt::save
