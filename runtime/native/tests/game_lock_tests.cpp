// The game takes over the lock of a launcher that ended, and never before.
#include "app/game_lock.hpp"

#include <chrono>
#include <cstdio>
#include <fstream>
#include <thread>
#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;
static int failed = 0;
#define CHECK(x) ((x) ? (void)0 : (void)(++failed, std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x)))

namespace {

// What Rust's File::try_lock does in the launcher.
struct Launcher {
#ifdef _WIN32
    HANDLE file;
    explicit Launcher(const fs::path &path)
        : file(CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr)) {}
    ~Launcher() { CloseHandle(file); }
    bool try_lock() {
        OVERLAPPED start{};
        return LockFileEx(file, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, MAXDWORD, MAXDWORD, &start) != 0;
    }
#else
    int file;
    explicit Launcher(const fs::path &path) : file(open(path.c_str(), O_WRONLY | O_CLOEXEC)) {}
    ~Launcher() { close(file); }
    bool try_lock() { return flock(file, LOCK_EX | LOCK_NB) == 0; }
#endif
};

}  // namespace

int main() {
    using namespace std::chrono_literals;
    const fs::path folder = fs::temp_directory_path() / fs::path(u8"gt-game-lock-tests-é日");
    fs::remove_all(folder);
    fs::create_directories(folder);
    const fs::path lock = folder / "lock";
    gt::app::hold_game_lock(lock);
    CHECK(!fs::exists(lock)); // a game started by hand leaves no file

    std::ofstream(lock).close();
    {
        Launcher launcher(lock);
        CHECK(launcher.try_lock());
        gt::app::hold_game_lock(lock);
        std::this_thread::sleep_for(100ms);
        CHECK(!Launcher(lock).try_lock());
    }   // The launcher ends.
    bool taken = false;
    for (int i = 0; i < 100 && !taken; ++i) {
        std::this_thread::sleep_for(50ms);
        taken = !Launcher(lock).try_lock();
    }
    CHECK(taken);
    std::this_thread::sleep_for(100ms);
    CHECK(!Launcher(lock).try_lock()); // for good
#ifndef _WIN32
    fs::remove_all(folder);
#endif
    if (failed) std::fprintf(stderr, "game_lock: %d failed\n", failed);
    else std::puts("game_lock: ok");
    return failed ? 1 : 0;
}
