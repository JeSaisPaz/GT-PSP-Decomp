// gtts:save: what mods remember, in one file beside the preset's saves (PSP/SAVEDATA/gtts_save.dat),
// and the copies of the save made before a mod first changes the career.
#pragma once

#include <cstddef>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace gt::save {

inline constexpr std::size_t kStoreMaxBytes = 4u * 1024u * 1024u;  // what mods can fill
// Room on top for the program's own owners, whose names start with '@' (no mod's id does): full mods cannot push
// them out. A build that saves without knowing them keeps them: the game's save never touches this file.
inline constexpr std::size_t kStoreReserved = 256u * 1024u;
inline constexpr std::size_t kStoreMaxKey = 128u;
inline constexpr int kSaveCopies = 3;
// The owner of records that belong to the career (championships): after a start they are those that were current when
// the career on the disk was written, so what they say of prizes and fees is always what the career holds.
inline constexpr std::string_view kCareer = "@career";
inline constexpr std::size_t kCareerMaxBytes = 64u * 1024u;

// Values are JSON texts without raw control characters; the caller checks what they hold. Nothing is written
// until flush(): the game's own save and the program's exit call it.
class SaveStore {
 public:
  // Reads `dir`'s file. A damaged one, or one of a career the preset no longer has, is renamed and kept.
  // False when there is a file this program must not replace (a newer version's, or unreadable).
  bool open(const std::filesystem::path& dir);
  bool usable() const { return usable_; }
  // The preset's save folder, where the mods' store and the records beside it live.
  const std::filesystem::path& dir() const { return dir_; }

  static bool valid_key(std::string_view key);
  const std::string* get(const std::string& mod, const std::string& key) const;
  // False when the file would grow over kStoreMaxBytes; the old value stays.
  bool set(const std::string& mod, const std::string& key, std::string json);
  bool erase(const std::string& mod, const std::string& key);
  std::vector<std::string> keys(const std::string& mod) const;  // sorted

  // The game writes its career, `bytes`: call it before, and after it with whether that went well. Between the two
  // the file holds the career's records of both, each with the mark of its career.
  void career_saving(std::string_view bytes);
  void career_saved(bool written);
  // The game has loaded the career that is on the disk: its records count again, whatever was not saved.
  void career_loaded();

  // Writes the file in one step if anything changed. False when it could not (it is tried again next time).
  bool flush();

  // Copies the game's save folders to gt_backup/1, once per session, keeping the last kSaveCopies.
  // False when there was a save and it could not be copied.
  bool backup_career();

  // What happened, for the log; cleared by the caller.
  std::string note;

 private:
  std::filesystem::path dir_;
  std::map<std::string, std::map<std::string, std::string>> mods_;
  std::size_t bytes_ = 0;  // of the record lines, without the career's
  std::map<std::string, std::string> saved_;  // the career's records as of the career on the disk
  std::string mark_, next_mark_;              // of the career on the disk, and of the one being written
  bool usable_ = false;
  bool dirty_ = false;
  bool copied_ = false;
};

// The preset's store; opened at launch when mods are on (app/launch_options.cpp).
SaveStore& mod_store();

}  // namespace gt::save
