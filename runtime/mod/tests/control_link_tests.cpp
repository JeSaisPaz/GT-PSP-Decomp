// The test connection's transport (app/control_link.hpp), on this system's kind: a Unix socket, on Windows a pipe.
// Without the secret nothing is answered.
#include <cstdio>
#include <filesystem>
#include <string>
#include <thread>

#include "app/control_link.hpp"

#ifndef _WIN32
#include <sys/socket.h>
#include <sys/un.h>
#endif

namespace {

int failures = 0;
void check(bool ok, const char *what) {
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

} // namespace

int main() {
    const std::string secret = "0123456789abcdef0123456789abcdef";
#ifdef _WIN32
    const std::string name = "gt-control-link-tests-" + std::to_string(::GetCurrentProcessId());
#else
    const std::string name = (std::filesystem::temp_directory_path() / ("gt_link_" + std::to_string(::getpid()))).string();
#endif
    gt::app::ControlLink link(name, secret);
    check(!link.next(false), "nothing before anybody connects");

    // Read what a client gets on another thread: a pipe has no end of file until the server lets go of it.
    for (const std::string &hello : {std::string("run 5\n"), std::string("auth wrong\nrun 5\n"), std::string(600, 'x')}) {
        Client stranger(name);
        stranger.say(hello);
        std::string heard = "?";
        std::thread listens([&] { heard = stranger.hear(); });
        check(!link.next(false), "a stranger's command is not taken");
        listens.join();
        check(heard.empty(), "a stranger is told nothing");
    }

    Client friendly(name);
    friendly.say("auth " + secret + "\nrun 5\r\npic");
    const auto first = link.next(false);
    check(first && *first == "run 5", "the command after the secret");
    check(friendly.hear() == "ok", "the secret is answered");
    check(!link.next(false), "half a command waits, and the game does not");
    friendly.say("ture 1 2\n");
    const auto second = link.next(true);
    check(second && *second == "picture 1 2", "the rest of it");
    link.reply("ok two\nlines");
    check(friendly.hear() == "ok two lines", "a reply is one line");
#ifndef _WIN32
    std::filesystem::remove(name);
#endif
    return failures != 0;
}
