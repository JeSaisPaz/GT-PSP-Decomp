// GT native runtime: virtual file system for PSP sceIo paths (M2 contract).
// MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace gt::vfs {

struct VolEntry;

// PSP sceIo open flags (pspiofilemgr_fcntl.h).
constexpr int PSP_O_RDONLY = 0x0001;
constexpr int PSP_O_WRONLY = 0x0002;
constexpr int PSP_O_RDWR = 0x0003;
constexpr int PSP_O_NBLOCK = 0x0004;
constexpr int PSP_O_DIR = 0x0008;
constexpr int PSP_O_APPEND = 0x0100;
constexpr int PSP_O_CREAT = 0x0200;
constexpr int PSP_O_TRUNC = 0x0400;
constexpr int PSP_O_EXCL = 0x0800;
constexpr int PSP_O_NOWAIT = 0x8000;

// PSP seek whence.
constexpr int PSP_SEEK_SET = 0;
constexpr int PSP_SEEK_CUR = 1;
constexpr int PSP_SEEK_END = 2;

// Negative PSP error codes: 0x80010000 | errno (see Library answer
// 20261216T113000Z_VFS_sceio-semantics-and-zlib).
constexpr int32_t KErrEPERM = static_cast<int32_t>(0x80010001u);
constexpr int32_t KErrENOENT = static_cast<int32_t>(0x80010002u);
constexpr int32_t KErrEIO = static_cast<int32_t>(0x80010005u);
constexpr int32_t KErrEBADF = static_cast<int32_t>(0x80010009u);
constexpr int32_t KErrENOMEM = static_cast<int32_t>(0x8001000Cu);
constexpr int32_t KErrEACCES = static_cast<int32_t>(0x8001000Du);
constexpr int32_t KErrEFAULT = static_cast<int32_t>(0x8001000Eu);
constexpr int32_t KErrEBUSY = static_cast<int32_t>(0x80010010u);
constexpr int32_t KErrEEXIST = static_cast<int32_t>(0x80010011u);
constexpr int32_t KErrEXDEV = static_cast<int32_t>(0x80010012u);
constexpr int32_t KErrENODEV = static_cast<int32_t>(0x80010013u);
constexpr int32_t KErrENOTDIR = static_cast<int32_t>(0x80010014u);
constexpr int32_t KErrEISDIR = static_cast<int32_t>(0x80010015u);
constexpr int32_t KErrEINVAL = static_cast<int32_t>(0x80010016u);
constexpr int32_t KErrENFILE = static_cast<int32_t>(0x80010018u);
constexpr int32_t KErrEFBIG = static_cast<int32_t>(0x8001001Bu);
constexpr int32_t KErrENOSPC = static_cast<int32_t>(0x8001001Cu);
constexpr int32_t KErrEROFS = static_cast<int32_t>(0x8001001Eu);
constexpr int32_t KErrENAMETOOLONG = static_cast<int32_t>(0x80010024u);

// Host-side mirrors of the PSP time/stat/dirent structures (SceIoStat is 0x58
// bytes; SceIoDirent is 0x160 bytes with d_private/dummy appended by HLE).
struct DateTime {
  uint16_t year;
  uint16_t month;
  uint16_t day;
  uint16_t hour;
  uint16_t minute;
  uint16_t second;
  uint32_t microsecond;
};

struct Stat {
  uint32_t st_mode;      // FIO_S_IFDIR 0x1000 / FIO_S_IFREG 0x2000 | 0777
  uint32_t st_attr;      // 0x10 dir, 0x20 file
  int64_t st_size;
  DateTime sce_st_ctime;
  DateTime sce_st_atime;
  DateTime sce_st_mtime;
  uint32_t st_private[6];
};

struct DirEntry {
  Stat d_stat;
  char d_name[256];
};

class Vfs {
 public:
  Vfs();
  ~Vfs();
  Vfs(const Vfs&) = delete;
  Vfs& operator=(const Vfs&) = delete;

  // "disc0:" / "umd0:" (ISO9660 image or extracted directory), "ms0:" (host dir).
  void mount(std::string device, std::filesystem::path iso_or_dir);

  // One mod dir under every user mod, kept across add_override_dir/set_mods
  // calls (the built-in PC Options). Empty removes it.
  void set_builtin_dir(std::filesystem::path dir);

  // mods_root contains <mod-name>/ mirrors and optional load_order.txt.
  // Later entries in load order win; repeated calls replace the mods root.
  void add_override_dir(std::filesystem::path mods_root);

  // B2: explicit ordered mod directories (already in load order) plus
  // generated merged-table overrides applied after all mod dirs (they win).
  // Mod dirs use the add_override_dir layout (<mod>/<path>, <mod>/GT.VOL/<vol-path>).
  // Generated override paths are volume-relative unless they start with
  // "psp_game/" (disc file override).
  struct ModOverride {
    std::string path;
    std::vector<uint8_t> bytes;
    bool aside = false;  // not in the volume's table: volume_aside() answers for it
    // In place of `bytes`, for a file of the volume that is not packed: `make` gives its `size` bytes when the game first
    // reads them.
    std::function<std::vector<uint8_t>()> make = {};
    uint32_t size = 0;
    std::string same_as = {};  // in place of both: volume_aside(path) answers with this file of the volume
  };
  void set_mods(const std::vector<std::filesystem::path>& ordered_mod_dirs,
                const std::vector<ModOverride>& generated_overrides);

  // Where the data of a file `aside` is in the volume, null when `path` is none. The entry of a made file stands
  // until kMadeFiles others have been looked up.
  const VolEntry* volume_aside(std::string_view path);
  // Puts or replaces a file `aside` while the game runs (VolView::put_aside). False without a modded volume.
  bool put_aside(std::string_view path, const std::vector<uint8_t>& data);

  int open(std::string_view path, int flags, int mode);
  int close(int fd);
  int64_t read(int fd, void* dst, int64_t n);
  int64_t write(int fd, const void* src, int64_t n);
  int64_t lseek(int fd, int64_t off, int whence);

  int dopen(std::string_view path);
  int dread(int dfd, DirEntry* out);
  int dclose(int dfd);

  int getstat(std::string_view path, Stat* st);
  // When a memory-stick file was last written, in local time; getstat() leaves the guest's times zero.
  bool modified(std::string_view path, DateTime* out);

  // One level, on "ms0:" only (discs are read-only).
  int mkdir(std::string_view path);
  // Writes a whole memory-stick file in one step (whole_file.hpp).
  bool put_file(std::string_view path, std::string_view bytes);

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace gt::vfs
