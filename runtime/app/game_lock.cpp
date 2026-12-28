#include "app/game_lock.hpp"

#include <system_error>
#include <thread>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#endif

namespace gt::app {

void hold_game_lock(const std::filesystem::path &file) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(file, ec)) return;
    // Waits as long as the launcher lives. Never closed: the system releases it with the process.
    std::thread([file] {
#ifdef _WIN32
        const HANDLE handle = CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                          nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        OVERLAPPED start{};
        if (handle != INVALID_HANDLE_VALUE) LockFileEx(handle, LOCKFILE_EXCLUSIVE_LOCK, 0, MAXDWORD, MAXDWORD, &start);
#else
        const int fd = open(file.c_str(), O_RDONLY | O_CLOEXEC);
        while (fd >= 0 && flock(fd, LOCK_EX) != 0 && errno == EINTR) {}
#endif
    }).detach();
}

}  // namespace gt::app
