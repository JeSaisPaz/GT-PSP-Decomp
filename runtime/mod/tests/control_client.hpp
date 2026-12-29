// A program at the other end of the test connection, for its tests: a Unix socket, on Windows a pipe.
#pragma once

#include <cstdio>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#endif

inline int failures = 0;
inline void check(bool ok, const char *what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

struct Client {
#ifdef _WIN32
    HANDLE h;
    explicit Client(const std::string &name)
        : h(::CreateFileA(("\\\\.\\pipe\\" + name).c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr)) {}
    ~Client() { ::CloseHandle(h); }
    void say(const std::string &text) {
        DWORD n = 0;
        ::WriteFile(h, text.data(), static_cast<DWORD>(text.size()), &n, nullptr);
    }
    // Everything up to the next line's end; what came when the other side closed.
    std::string hear() {
        std::string out;
        char c = 0;
        DWORD n = 0;
        while (::ReadFile(h, &c, 1, &n, nullptr) && n == 1 && c != '\n') out += c;
        return out;
    }
#else
    int fd;
    explicit Client(const std::string &path) : fd(::socket(AF_UNIX, SOCK_STREAM, 0)) {
        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        std::snprintf(addr.sun_path, sizeof addr.sun_path, "%s", path.c_str());
        check(::connect(fd, reinterpret_cast<sockaddr *>(&addr), sizeof addr) == 0, "connects");
    }
    ~Client() { ::close(fd); }
    void say(const std::string &text) { check(::write(fd, text.data(), text.size()) == static_cast<ssize_t>(text.size()), "writes"); }
    std::string hear() {
        std::string out;
        char c = 0;
        while (::read(fd, &c, 1) == 1 && c != '\n') out += c;
        return out;
    }
#endif
};
