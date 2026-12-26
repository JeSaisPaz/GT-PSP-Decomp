// gtts:unsafe/fs live implementation. Sandbox paths are validated up front,
// selected root+relative path is walked with openat(O_NOFOLLOW) on POSIX,
// reads are bounded/regular-file-only, writes are atomic temp+rename and
// directory listings use the opened fd. Permission defaults to denied.
// MIT licensed.
#include "mod/api/gtts_unsafe.hpp"

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstddef>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winternl.h>
#else
#include <cstdio>
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#endif

namespace gtts {

namespace {

namespace fs = std::filesystem;

bool is_path_char(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
         c == '_' || c == '.' || c == '-';
}

std::vector<std::string_view> split_path(std::string_view path) {
  std::vector<std::string_view> parts;
  size_t start = 0;
  while (start <= path.size()) {
    size_t slash = path.find('/', start);
    if (slash == std::string_view::npos) {
      parts.push_back(path.substr(start));
      break;
    }
    parts.push_back(path.substr(start, slash - start));
    start = slash + 1;
  }
  return parts;
}

bool is_reserved_windows_name(std::string_view part) {
  std::string upper;
  upper.reserve(part.size());
  for (char c : part) {
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    upper.push_back(c);
  }
  const size_t dot = upper.find('.');
  if (dot != std::string::npos) upper.resize(dot);
  if (upper == "CON" || upper == "PRN" || upper == "AUX" || upper == "NUL") return true;
  if (upper.size() == 4 &&
      ((upper.compare(0, 3, "COM") == 0) || (upper.compare(0, 3, "LPT") == 0)) &&
      upper[3] >= '1' && upper[3] <= '9') {
    return true;
  }
  return false;
}

Result validate_fs_path(std::string_view path) {
  if (path.empty() || path.size() > kFsMaxPathLength) {
    return Result::fail("invalid_path", "path must be 1 to 512 characters");
  }
  if (path[0] == '/') {
    return Result::fail("path_denied", "absolute paths are not allowed");
  }
  for (char c : path) {
    if (c == '\0' || c == '\\' || static_cast<unsigned char>(c) < 0x20 || c == 0x7f) {
      return Result::fail("invalid_path", "path contains a forbidden character");
    }
    if (c == ':') {
      return Result::fail("path_denied", "drive-qualified paths are not allowed");
    }
  }
  for (std::string_view part : split_path(path)) {
    if (part.empty()) {
      return Result::fail("invalid_path", "path contains an empty segment");
    }
    if (part == ".." || part == ".") {
      return Result::fail("path_denied", "parent or dot segments are not allowed");
    }
    for (char c : part) {
      if (!is_path_char(c)) {
        return Result::fail("invalid_path", "path contains an unsupported character");
      }
    }
    if (part.back() == '.') {
      return Result::fail("invalid_path", "path segment must not end with a dot");
    }
    if (is_reserved_windows_name(part)) {
      return Result::fail("path_denied", "reserved Windows device name in path");
    }
  }
  return Result::success();
}

#if defined(_WIN32)

Result io_fail() { return Result::fail("io_error", "host filesystem error"); }

#else

Result io_fail() { return Result::fail("io_error", "host filesystem error"); }

struct SafeFd {
  int fd = -1;
  SafeFd() = default;
  ~SafeFd() {
    if (fd >= 0) ::close(fd);
  }
  SafeFd(const SafeFd&) = delete;
  SafeFd& operator=(const SafeFd&) = delete;
  void set(int value) {
    if (fd >= 0) ::close(fd);
    fd = value;
  }
  int release() {
    const int value = fd;
    fd = -1;
    return value;
  }
};

Result open_root_dir(const std::string& root, bool create, SafeFd* out) {
  if (root.empty()) return io_fail();
  int fd = ::open(root.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
  if (fd < 0 && errno == ENOENT && create) {
    if (::mkdir(root.c_str(), 0755) != 0 && errno != EEXIST) return io_fail();
    fd = ::open(root.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
  }
  if (fd < 0) {
    if (errno == ENOENT || errno == ENOTDIR) {
      return Result::fail("not_found", "path not found");
    }
    return io_fail();
  }
  out->set(fd);
  return Result::success();
}

Result walk_dirs(int root_fd, const std::vector<std::string_view>& parts, size_t count, bool create,
                 SafeFd* out) {
  int fd = ::dup(root_fd);
  if (fd < 0) return io_fail();
  SafeFd current;
  current.set(fd);
  for (size_t i = 0; i < count; ++i) {
    const std::string name(parts[i]);
    int next = ::openat(current.fd, name.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (next < 0 && errno == ENOENT && create) {
      if (::mkdirat(current.fd, name.c_str(), 0755) != 0 && errno != EEXIST) return io_fail();
      next = ::openat(current.fd, name.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    }
    if (next < 0) {
      if (errno == ENOENT || errno == ENOTDIR) {
        return Result::fail("not_found", "path not found");
      }
      if (errno == ELOOP) {
        return Result::fail("path_denied", "symbolic links are not allowed in sandbox paths");
      }
      return io_fail();
    }
    current.set(next);
  }
  out->set(current.release());
  return Result::success();
}

Result write_all(int fd, std::string_view content) {
  size_t written = 0;
  while (written < content.size()) {
    const ssize_t n = ::write(fd, content.data() + written, content.size() - written);
    if (n < 0) {
      if (errno == EINTR) continue;
      return io_fail();
    }
    if (n == 0) return io_fail();
    written += static_cast<size_t>(n);
  }
  return Result::success();
}

#endif

}  // namespace

Result call_fs_read_text(IUnsafeFs& fs_impl, std::string_view path, std::string* out) {
  Result r = validate_fs_path(path);
  if (!r.ok) return r;
  return fs_impl.read_text(path, out);
}

Result call_fs_write_text(IUnsafeFs& fs_impl, std::string_view path, std::string_view content) {
  Result r = validate_fs_path(path);
  if (!r.ok) return r;
  return fs_impl.write_text(path, content);
}

Result call_fs_list(IUnsafeFs& fs_impl, std::string_view path, std::vector<std::string>* out) {
  Result r = validate_fs_path(path);
  if (!r.ok) return r;
  return fs_impl.list(path, out);
}

Result call_fs_exists(IUnsafeFs& fs_impl, std::string_view path, bool* out) {
  Result r = validate_fs_path(path);
  if (!r.ok) return r;
  return fs_impl.exists(path, out);
}

Result FsSandbox::resolve(std::string_view path, Access access, Resolved* out) const {
  if (!roots_.permission_granted) {
    return Result::fail("permission_denied", "the mod does not have the fs permission");
  }
  // Defense in depth: syntax is validated even when the adapter is bypassed.
  Result valid = validate_fs_path(path);
  if (!valid.ok) return valid;
  const auto parts = split_path(path);
  if (parts.empty()) return Result::fail("invalid_path", "empty path");
  std::string_view root_str;
  std::string_view rel;
  bool is_data = false;
  if (parts[0] == "data") {
    root_str = roots_.data_dir;
    is_data = true;
    if (parts.size() == 1) rel = {};
    else rel = path.substr(5);
  } else if (parts[0] == "game") {
    root_str = roots_.game_dir;
    if (parts.size() == 1) rel = {};
    else rel = path.substr(5);
  } else {
    root_str = roots_.mod_dir;
    rel = path;
  }
  if (access == Access::Write && !is_data) {
    return Result::fail("path_denied", "writes are restricted to data/...");
  }
  if (root_str.empty()) return io_fail();
  if (out) {
    out->root = std::string(root_str);
    out->rel = std::string(rel);
    out->is_data = is_data;
  }
  return Result::success();
}

#if !defined(_WIN32)

Result FsSandbox::read_text(std::string_view path, std::string* out) {
  Resolved resolved;
  Result r = resolve(path, Access::Read, &resolved);
  if (!r.ok) return r;
  if (resolved.rel.empty()) return io_fail();
  const auto parts = split_path(resolved.rel);
  SafeFd root;
  r = open_root_dir(resolved.root, false, &root);
  if (!r.ok) {
    if (r.code == "not_found") {
      return Result::fail("not_found", "file not found: " + std::string(path));
    }
    return r;
  }
  SafeFd parent;
  r = walk_dirs(root.fd, parts, parts.size() - 1, false, &parent);
  if (!r.ok) {
    if (r.code == "not_found") {
      return Result::fail("not_found", "file not found: " + std::string(path));
    }
    return r;
  }
  const std::string leaf(parts.back());
  int fd = ::openat(parent.fd, leaf.c_str(), O_RDONLY | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK);
  if (fd < 0) {
    const int err = errno;
    if (err == ELOOP) {
      return Result::fail("path_denied", "symbolic links are not allowed in sandbox paths");
    }
    if (err == ENOENT || err == ENOTDIR) {
      return Result::fail("not_found", "file not found: " + std::string(path));
    }
    return io_fail();
  }
  SafeFd file;
  file.set(fd);
  struct stat st {};
  if (::fstat(fd, &st) != 0) return io_fail();
  if (!S_ISREG(st.st_mode)) return io_fail();  // reject directories, FIFOs, sockets, devices
  if (st.st_size > static_cast<off_t>(kFsMaxFileBytes)) {
    return Result::fail("file_too_large", "file exceeds 1 MiB: " + std::string(path));
  }
  std::string content;
  if (st.st_size > 0) {
    content.reserve(static_cast<size_t>(st.st_size));
  }
  char buffer[8192];
  while (true) {
    const ssize_t n = ::read(fd, buffer, sizeof(buffer));
    if (n < 0) {
      if (errno == EINTR) continue;
      return io_fail();
    }
    if (n == 0) break;
    content.append(buffer, static_cast<size_t>(n));
    if (content.size() > kFsMaxFileBytes) {
      return Result::fail("file_too_large", "file exceeds 1 MiB: " + std::string(path));
    }
  }
  if (out) *out = std::move(content);
  return Result::success();
}

Result FsSandbox::write_text(std::string_view path, std::string_view content) {
  Resolved resolved;
  Result r = resolve(path, Access::Write, &resolved);
  if (!r.ok) return r;
  if (content.size() > kFsMaxFileBytes) {
    return Result::fail("file_too_large", "content exceeds 1 MiB");
  }
  if (resolved.rel.empty()) {
    return Result::fail("path_denied", "write target must name a file under data/...");
  }
  const auto parts = split_path(resolved.rel);
  SafeFd root;
  r = open_root_dir(resolved.root, true, &root);
  if (!r.ok) return io_fail();
  SafeFd parent;
  r = walk_dirs(root.fd, parts, parts.size() - 1, true, &parent);
  if (!r.ok) return io_fail();
  const std::string leaf(parts.back());

  static std::atomic<unsigned long long> temp_counter{0};
  std::string temp_name;
  int temp_fd = -1;
  for (int attempt = 0; attempt < 16; ++attempt) {
    temp_name = ".gtts-tmp-" + std::to_string(static_cast<long long>(::getpid())) + "-" +
                std::to_string(temp_counter.fetch_add(1));
    temp_fd = ::openat(parent.fd, temp_name.c_str(),
                       O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0644);
    if (temp_fd >= 0) break;
    if (errno != EEXIST) return io_fail();
  }
  if (temp_fd < 0) return io_fail();
  SafeFd temp;
  temp.set(temp_fd);
  r = write_all(temp.fd, content);
  if (!r.ok) {
    ::unlinkat(parent.fd, temp_name.c_str(), 0);
    return r;
  }
  if (::close(temp.release()) != 0) {
    ::unlinkat(parent.fd, temp_name.c_str(), 0);
    return io_fail();
  }
  if (::renameat(parent.fd, temp_name.c_str(), parent.fd, leaf.c_str()) != 0) {
    ::unlinkat(parent.fd, temp_name.c_str(), 0);
    return io_fail();
  }
  return Result::success();
}

Result FsSandbox::list(std::string_view path, std::vector<std::string>* out) {
  Resolved resolved;
  Result r = resolve(path, Access::Read, &resolved);
  if (!r.ok) return r;
  SafeFd root;
  r = open_root_dir(resolved.root, false, &root);
  if (!r.ok) {
    if (r.code == "not_found") {
      return Result::fail("not_found", "directory not found: " + std::string(path));
    }
    return r;
  }
  SafeFd target;
  if (resolved.rel.empty()) {
    target.set(::dup(root.fd));
    if (target.fd < 0) return io_fail();
  } else {
    const auto parts = split_path(resolved.rel);
    r = walk_dirs(root.fd, parts, parts.size(), false, &target);
    if (!r.ok) {
      if (r.code == "not_found") {
        bool present = false;
        Result er = exists(path, &present);
        if (er.ok && present) return io_fail();
        return Result::fail("not_found", "directory not found: " + std::string(path));
      }
      return r;
    }
  }
  const int dfd = target.release();
  DIR* dir = ::fdopendir(dfd);
  if (!dir) {
    ::close(dfd);
    return io_fail();
  }
  std::vector<std::string> names;
  while (true) {
    errno = 0;
    dirent* entry = ::readdir(dir);
    if (!entry) {
      if (errno != 0) {
        ::closedir(dir);
        return io_fail();
      }
      break;
    }
    if (std::strcmp(entry->d_name, ".") == 0 || std::strcmp(entry->d_name, "..") == 0) continue;
    names.emplace_back(entry->d_name);
  }
  ::closedir(dir);
  std::sort(names.begin(), names.end());
  if (out) *out = std::move(names);
  return Result::success();
}

Result FsSandbox::exists(std::string_view path, bool* out) {
  Resolved resolved;
  Result r = resolve(path, Access::Read, &resolved);
  if (!r.ok) return r;
  SafeFd root;
  r = open_root_dir(resolved.root, false, &root);
  if (!r.ok) {
    if (r.code == "not_found") {
      if (out) *out = false;
      return Result::success();
    }
    return r;
  }
  if (resolved.rel.empty()) {
    if (out) *out = true;
    return Result::success();
  }
  const auto parts = split_path(resolved.rel);
  SafeFd parent;
  r = walk_dirs(root.fd, parts, parts.size() - 1, false, &parent);
  if (!r.ok) {
    if (r.code == "not_found") {
      if (out) *out = false;
      return Result::success();
    }
    return r;
  }
  const std::string leaf(parts.back());
  const int fd = ::openat(parent.fd, leaf.c_str(), O_RDONLY | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK);
  if (fd < 0) {
    const int err = errno;
    if (err == ENOENT || err == ENOTDIR) {
      if (out) *out = false;
      return Result::success();
    }
    if (err == ELOOP) {
      return Result::fail("path_denied", "symbolic links are not allowed in sandbox paths");
    }
    return io_fail();
  }
  ::close(fd);
  if (out) *out = true;
  return Result::success();
}

#else  // _WIN32 handle-relative NT implementation

namespace {

using WinNtCreateFileFn = NTSTATUS (NTAPI*)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES, PIO_STATUS_BLOCK,
                                            PLARGE_INTEGER, ULONG, ULONG, ULONG, ULONG, PVOID, ULONG);
using WinNtSetInformationFileFn = NTSTATUS (NTAPI*)(HANDLE, PIO_STATUS_BLOCK, PVOID, ULONG,
                                                    FILE_INFORMATION_CLASS);
using WinNtQueryDirectoryFileFn = NTSTATUS (NTAPI*)(HANDLE, HANDLE, PVOID, PVOID, PIO_STATUS_BLOCK,
                                                    PVOID, ULONG, FILE_INFORMATION_CLASS, BOOLEAN,
                                                    PUNICODE_STRING, BOOLEAN);

constexpr NTSTATUS kWinObjectNameNotFound = static_cast<NTSTATUS>(0xC0000034L);
constexpr NTSTATUS kWinObjectPathNotFound = static_cast<NTSTATUS>(0xC000003AL);
constexpr NTSTATUS kWinObjectNameCollision = static_cast<NTSTATUS>(0xC0000035L);
constexpr NTSTATUS kWinNotADirectory = static_cast<NTSTATUS>(0xC0000103L);
constexpr NTSTATUS kWinNoMoreFiles = static_cast<NTSTATUS>(0x80000006L);
constexpr NTSTATUS kWinBufferOverflow = static_cast<NTSTATUS>(0x80000005L);

template <typename Fn>
Fn load_nt(const char* name) {
  const HMODULE ntdll = ::GetModuleHandleW(L"ntdll.dll");
  if (ntdll == nullptr) return nullptr;
  const FARPROC proc = ::GetProcAddress(ntdll, name);
  Fn fn = nullptr;
  static_assert(sizeof(fn) == sizeof(proc));
  std::memcpy(&fn, &proc, sizeof(fn));
  return fn;
}

struct WinHandle {
  HANDLE h = INVALID_HANDLE_VALUE;
  WinHandle() = default;
  ~WinHandle() { reset(); }
  WinHandle(const WinHandle&) = delete;
  WinHandle& operator=(const WinHandle&) = delete;
  WinHandle(WinHandle&& other) noexcept : h(other.h) { other.h = INVALID_HANDLE_VALUE; }
  WinHandle& operator=(WinHandle&& other) noexcept {
    if (this != &other) {
      reset();
      h = other.h;
      other.h = INVALID_HANDLE_VALUE;
    }
    return *this;
  }
  void reset() {
    if (h != INVALID_HANDLE_VALUE && h != nullptr) ::CloseHandle(h);
    h = INVALID_HANDLE_VALUE;
  }
  void set(HANDLE value) {
    reset();
    h = value;
  }
};

bool to_wide(const std::string& text, std::wstring* out) {
  if (text.empty()) {
    out->clear();
    return true;
  }
  int count = ::MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(),
                                    static_cast<int>(text.size()), nullptr, 0);
  UINT code_page = CP_UTF8;
  DWORD flags = MB_ERR_INVALID_CHARS;
  if (count <= 0) {
    code_page = CP_ACP;
    flags = 0;
    count = ::MultiByteToWideChar(code_page, flags, text.data(), static_cast<int>(text.size()),
                                  nullptr, 0);
  }
  if (count <= 0) return false;
  out->resize(static_cast<size_t>(count));
  return ::MultiByteToWideChar(code_page, flags, text.data(), static_cast<int>(text.size()),
                               out->data(), count) == count;
}

std::wstring wide_ascii(std::string_view text) {
  std::wstring out;
  out.assign(text.begin(), text.end());
  return out;
}

std::string from_wide(const wchar_t* data, int length) {
  if (length <= 0) return {};
  const int count = ::WideCharToMultiByte(CP_UTF8, 0, data, length, nullptr, 0, nullptr, nullptr);
  if (count <= 0) return {};
  std::string out(static_cast<size_t>(count), '\0');
  ::WideCharToMultiByte(CP_UTF8, 0, data, length, out.data(), count, nullptr, nullptr);
  return out;
}

Result win_status_failure(NTSTATUS status) {
  if (status == kWinObjectNameNotFound || status == kWinObjectPathNotFound ||
      status == kWinNotADirectory) {
    return Result::fail("not_found", "path not found");
  }
  return io_fail();
}

Result win_check_handle(HANDLE handle, bool require_directory, bool reject_directory) {
  BY_HANDLE_FILE_INFORMATION info{};
  if (!::GetFileInformationByHandle(handle, &info)) return io_fail();
  if ((info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
    return Result::fail("path_denied", "reparse points are not allowed in sandbox paths");
  }
  if (require_directory && (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
    return io_fail();
  }
  if (reject_directory && (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
    return io_fail();
  }
  return Result::success();
}

Result open_root_dir_win(const std::string& root, bool create, bool writable, WinHandle* out) {
  if (root.empty()) return io_fail();
  std::wstring wroot;
  if (!to_wide(root, &wroot)) return io_fail();
  const DWORD access = GENERIC_READ | (writable ? GENERIC_WRITE : 0) | SYNCHRONIZE;
  HANDLE handle = ::CreateFileW(wroot.c_str(), access,
                                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
  if (handle == INVALID_HANDLE_VALUE && create && ::GetLastError() == ERROR_FILE_NOT_FOUND) {
    if (!::CreateDirectoryW(wroot.c_str(), nullptr) && ::GetLastError() != ERROR_ALREADY_EXISTS) {
      return io_fail();
    }
    handle = ::CreateFileW(wroot.c_str(), access,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
  }
  if (handle == INVALID_HANDLE_VALUE) {
    const DWORD error = ::GetLastError();
    if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
      return Result::fail("not_found", "path not found");
    }
    return io_fail();
  }
  WinHandle root_handle;
  root_handle.set(handle);
  Result check = win_check_handle(handle, true, false);
  if (!check.ok) return check;
  *out = std::move(root_handle);
  return Result::success();
}

Result nt_open_child(HANDLE parent, const std::wstring& name, ACCESS_MASK access, ULONG share,
                     ULONG disposition, ULONG options, bool missing_is_not_found,
                     NTSTATUS* out_status, WinHandle* out) {
  auto create_file = load_nt<WinNtCreateFileFn>("NtCreateFile");
  if (create_file == nullptr) return io_fail();
  UNICODE_STRING unicode{};
  unicode.Length = static_cast<USHORT>(name.size() * sizeof(wchar_t));
  unicode.MaximumLength = static_cast<USHORT>((name.size() + 1) * sizeof(wchar_t));
  unicode.Buffer = const_cast<PWSTR>(name.c_str());
  OBJECT_ATTRIBUTES attributes{};
  attributes.Length = sizeof(attributes);
  attributes.RootDirectory = parent;
  attributes.ObjectName = &unicode;
  attributes.Attributes = OBJ_CASE_INSENSITIVE;
  IO_STATUS_BLOCK iosb{};
  HANDLE handle = INVALID_HANDLE_VALUE;
  const NTSTATUS status = create_file(&handle, access, &attributes, &iosb, nullptr,
                                      FILE_ATTRIBUTE_NORMAL, share, disposition, options,
                                      nullptr, 0);
  if (out_status) *out_status = status;
  if (status < 0) {
    if (missing_is_not_found) return win_status_failure(status);
    return io_fail();
  }
  out->set(handle);
  return Result::success();
}

Result open_child_dir(HANDLE parent, const std::wstring& name, bool create, bool writable,
                      WinHandle* out) {
  const ACCESS_MASK access = GENERIC_READ | (writable ? GENERIC_WRITE : 0) | SYNCHRONIZE;
  const ULONG share = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;
  const ULONG options = FILE_DIRECTORY_FILE | FILE_OPEN_REPARSE_POINT |
                        FILE_SYNCHRONOUS_IO_NONALERT | FILE_OPEN_FOR_BACKUP_INTENT;
  NTSTATUS status = 0;
  Result r = nt_open_child(parent, name, access, share, FILE_OPEN, options, true, &status, out);
  if (!r.ok && create && (status == kWinObjectNameNotFound || status == kWinObjectPathNotFound)) {
    r = nt_open_child(parent, name, access, share, FILE_OPEN_IF, options, true, &status, out);
  }
  if (!r.ok) return r;
  Result check = win_check_handle(out->h, true, false);
  if (!check.ok) {
    out->reset();
    return check;
  }
  return Result::success();
}

Result walk_win_dirs(HANDLE root, const std::vector<std::string_view>& parts, size_t count,
                     bool create, bool writable, WinHandle* out) {
  HANDLE parent = root;
  WinHandle current;
  for (size_t i = 0; i < count; ++i) {
    WinHandle next;
    Result r = open_child_dir(parent, wide_ascii(parts[i]), create, writable, &next);
    if (!r.ok) return r;
    current = std::move(next);
    parent = current.h;
  }
  if (count == 0) {
    HANDLE duplicate = INVALID_HANDLE_VALUE;
    if (!::DuplicateHandle(::GetCurrentProcess(), root, ::GetCurrentProcess(), &duplicate, 0,
                           FALSE, DUPLICATE_SAME_ACCESS)) {
      return io_fail();
    }
    out->set(duplicate);
  } else {
    *out = std::move(current);
  }
  return Result::success();
}

void discard_win_temp(HANDLE handle) {
  auto set_info = load_nt<WinNtSetInformationFileFn>("NtSetInformationFile");
  if (set_info == nullptr) return;
  FILE_DISPOSITION_INFORMATION disposition{};
  disposition.DoDeleteFile = TRUE;
  IO_STATUS_BLOCK iosb{};
  set_info(handle, &iosb, &disposition, sizeof(disposition), FileDispositionInformation);
}

}  // namespace

Result FsSandbox::read_text(std::string_view path, std::string* out) {
  Resolved resolved;
  Result r = resolve(path, Access::Read, &resolved);
  if (!r.ok) return r;
  if (resolved.rel.empty()) return io_fail();
  const auto parts = split_path(resolved.rel);
  WinHandle root;
  r = open_root_dir_win(resolved.root, false, false, &root);
  if (!r.ok) {
    if (r.code == "not_found") {
      return Result::fail("not_found", "file not found: " + std::string(path));
    }
    return r;
  }
  WinHandle parent;
  r = walk_win_dirs(root.h, parts, parts.size() - 1, false, false, &parent);
  if (!r.ok) {
    if (r.code == "not_found") {
      return Result::fail("not_found", "file not found: " + std::string(path));
    }
    return r;
  }
  WinHandle file;
  NTSTATUS status = 0;
  r = nt_open_child(parent.h, wide_ascii(parts.back()), GENERIC_READ | SYNCHRONIZE,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, FILE_OPEN,
                    FILE_NON_DIRECTORY_FILE | FILE_OPEN_REPARSE_POINT |
                        FILE_SYNCHRONOUS_IO_NONALERT,
                    true, &status, &file);
  if (!r.ok) {
    if (r.code == "not_found") {
      return Result::fail("not_found", "file not found: " + std::string(path));
    }
    return r;
  }
  Result check = win_check_handle(file.h, false, true);
  if (!check.ok) return check;
  if (::GetFileType(file.h) != FILE_TYPE_DISK) return io_fail();
  LARGE_INTEGER size{};
  if (!::GetFileSizeEx(file.h, &size) || size.QuadPart < 0) return io_fail();
  if (static_cast<unsigned long long>(size.QuadPart) > kFsMaxFileBytes) {
    return Result::fail("file_too_large", "file exceeds 1 MiB: " + std::string(path));
  }
  std::string content;
  if (size.QuadPart > 0) content.reserve(static_cast<size_t>(size.QuadPart));
  char buffer[8192];
  while (true) {
    DWORD got = 0;
    if (!::ReadFile(file.h, buffer, sizeof(buffer), &got, nullptr)) {
      if (::GetLastError() == ERROR_HANDLE_EOF) break;
      return io_fail();
    }
    if (got == 0) break;
    content.append(buffer, got);
    if (content.size() > kFsMaxFileBytes) {
      return Result::fail("file_too_large", "file exceeds 1 MiB: " + std::string(path));
    }
  }
  if (out) *out = std::move(content);
  return Result::success();
}

Result FsSandbox::write_text(std::string_view path, std::string_view content) {
  Resolved resolved;
  Result r = resolve(path, Access::Write, &resolved);
  if (!r.ok) return r;
  if (content.size() > kFsMaxFileBytes) {
    return Result::fail("file_too_large", "content exceeds 1 MiB");
  }
  if (resolved.rel.empty()) {
    return Result::fail("path_denied", "write target must name a file under data/...");
  }
  const auto parts = split_path(resolved.rel);
  WinHandle root;
  r = open_root_dir_win(resolved.root, true, true, &root);
  if (!r.ok) return io_fail();
  WinHandle parent;
  r = walk_win_dirs(root.h, parts, parts.size() - 1, true, true, &parent);
  if (!r.ok) return io_fail();
  const std::wstring leaf = wide_ascii(parts.back());

  static std::atomic<unsigned long long> temp_counter{0};
  WinHandle temp;
  NTSTATUS status = 0;
  for (int attempt = 0; attempt < 16; ++attempt) {
    const std::wstring temp_name =
        L".gtts-tmp-" + std::to_wstring(static_cast<unsigned long long>(::GetCurrentProcessId())) +
        L"-" + std::to_wstring(temp_counter.fetch_add(1));
    WinHandle candidate;
    r = nt_open_child(parent.h, temp_name, GENERIC_WRITE | GENERIC_READ | DELETE | SYNCHRONIZE,
                      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, FILE_CREATE,
                      FILE_NON_DIRECTORY_FILE | FILE_OPEN_REPARSE_POINT |
                          FILE_SYNCHRONOUS_IO_NONALERT,
                      false, &status, &candidate);
    if (r.ok) {
      temp = std::move(candidate);
      break;
    }
    if (status != kWinObjectNameCollision) return io_fail();
  }
  if (temp.h == INVALID_HANDLE_VALUE) return io_fail();
  Result check = win_check_handle(temp.h, false, true);
  if (!check.ok) return check;

  size_t written = 0;
  while (written < content.size()) {
    const DWORD chunk = static_cast<DWORD>(std::min<size_t>(content.size() - written, 1u << 20));
    DWORD wrote = 0;
    if (!::WriteFile(temp.h, content.data() + written, chunk, &wrote, nullptr) || wrote == 0) {
      discard_win_temp(temp.h);
      return io_fail();
    }
    written += wrote;
  }
  auto set_info = load_nt<WinNtSetInformationFileFn>("NtSetInformationFile");
  if (set_info == nullptr) {
    discard_win_temp(temp.h);
    return io_fail();
  }
  const size_t header = offsetof(FILE_RENAME_INFORMATION, FileName);
  std::vector<uint8_t> rename_buffer(header + leaf.size() * sizeof(wchar_t));
  auto* rename_info = reinterpret_cast<FILE_RENAME_INFORMATION*>(rename_buffer.data());
  rename_info->ReplaceIfExists = TRUE;
  rename_info->RootDirectory = parent.h;
  rename_info->FileNameLength = static_cast<ULONG>(leaf.size() * sizeof(wchar_t));
  std::memcpy(rename_info->FileName, leaf.data(), leaf.size() * sizeof(wchar_t));
  IO_STATUS_BLOCK iosb{};
  status = set_info(temp.h, &iosb, rename_buffer.data(),
                    static_cast<ULONG>(rename_buffer.size()), FileRenameInformation);
  if (status < 0) {
    discard_win_temp(temp.h);
    return io_fail();
  }
  temp.reset();
  return Result::success();
}

Result FsSandbox::list(std::string_view path, std::vector<std::string>* out) {
  Resolved resolved;
  Result r = resolve(path, Access::Read, &resolved);
  if (!r.ok) return r;
  WinHandle root;
  r = open_root_dir_win(resolved.root, false, false, &root);
  if (!r.ok) {
    if (r.code == "not_found") {
      return Result::fail("not_found", "directory not found: " + std::string(path));
    }
    return r;
  }
  WinHandle target;
  if (resolved.rel.empty()) {
    HANDLE duplicate = INVALID_HANDLE_VALUE;
    if (!::DuplicateHandle(::GetCurrentProcess(), root.h, ::GetCurrentProcess(), &duplicate, 0,
                           FALSE, DUPLICATE_SAME_ACCESS)) {
      return io_fail();
    }
    target.set(duplicate);
  } else {
    const auto parts = split_path(resolved.rel);
    r = walk_win_dirs(root.h, parts, parts.size(), false, false, &target);
    if (!r.ok) {
      if (r.code == "not_found") {
        bool present = false;
        Result er = exists(path, &present);
        if (er.ok && present) return io_fail();
        return Result::fail("not_found", "directory not found: " + std::string(path));
      }
      return r;
    }
  }
  Result check = win_check_handle(target.h, true, false);
  if (!check.ok) return check;
  auto query_directory = load_nt<WinNtQueryDirectoryFileFn>("NtQueryDirectoryFile");
  if (query_directory == nullptr) return io_fail();
  std::vector<uint64_t> buffer(8192);  // 64 KiB, 8-byte aligned for directory records
  std::vector<std::string> names;
  bool restart = true;
  while (true) {
    IO_STATUS_BLOCK iosb{};
    const NTSTATUS status =
        query_directory(target.h, nullptr, nullptr, nullptr, &iosb, buffer.data(),
                        static_cast<ULONG>(buffer.size() * sizeof(uint64_t)),
                        FileDirectoryInformation, FALSE, nullptr, restart ? TRUE : FALSE);
    restart = false;
    if (status == kWinNoMoreFiles) break;
    if (status < 0 && status != kWinBufferOverflow) return io_fail();
    if (iosb.Information == 0) break;
    const auto* base = reinterpret_cast<const uint8_t*>(buffer.data());
    size_t offset = 0;
    const size_t name_offset = offsetof(FILE_DIRECTORY_INFORMATION, FileName);
    while (offset + name_offset <= iosb.Information) {
      const auto* entry = reinterpret_cast<const FILE_DIRECTORY_INFORMATION*>(base + offset);
      const size_t name_bytes = entry->FileNameLength;
      if (offset + name_offset + name_bytes > iosb.Information) break;
      const int wchars = static_cast<int>(name_bytes / sizeof(wchar_t));
      const std::wstring wname(entry->FileName, entry->FileName + wchars);
      if (wname != L"." && wname != L"..") {
        names.push_back(from_wide(entry->FileName, wchars));
      }
      if (entry->NextEntryOffset == 0) break;
      offset += entry->NextEntryOffset;
    }
  }
  std::sort(names.begin(), names.end());
  if (out) *out = std::move(names);
  return Result::success();
}

Result FsSandbox::exists(std::string_view path, bool* out) {
  Resolved resolved;
  Result r = resolve(path, Access::Read, &resolved);
  if (!r.ok) return r;
  WinHandle root;
  r = open_root_dir_win(resolved.root, false, false, &root);
  if (!r.ok) {
    if (r.code == "not_found") {
      if (out) *out = false;
      return Result::success();
    }
    return r;
  }
  if (resolved.rel.empty()) {
    if (out) *out = true;
    return Result::success();
  }
  const auto parts = split_path(resolved.rel);
  WinHandle parent;
  r = walk_win_dirs(root.h, parts, parts.size() - 1, false, false, &parent);
  if (!r.ok) {
    if (r.code == "not_found") {
      if (out) *out = false;
      return Result::success();
    }
    return r;
  }
  WinHandle target;
  NTSTATUS status = 0;
  r = nt_open_child(parent.h, wide_ascii(parts.back()),
                    FILE_READ_ATTRIBUTES | SYNCHRONIZE,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, FILE_OPEN,
                    FILE_OPEN_REPARSE_POINT | FILE_SYNCHRONOUS_IO_NONALERT |
                        FILE_OPEN_FOR_BACKUP_INTENT,
                    true, &status, &target);
  if (!r.ok) {
    if (r.code == "not_found") {
      if (out) *out = false;
      return Result::success();
    }
    return r;
  }
  Result check = win_check_handle(target.h, false, false);
  if (!check.ok) return check;
  if (out) *out = true;
  return Result::success();
}

#endif

}  // namespace gtts
