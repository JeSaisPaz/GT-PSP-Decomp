// The line transport of the test connection (app/headless_control.hpp): one client at a time, on a Unix socket or, on
// Windows, on a named pipe that other PCs cannot reach. With a secret a client's first line must be "auth <secret>";
// until it has sent that, nothing is answered and anything else ends its connection.
#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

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
#include <cstring>
#include <poll.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/un.h>
#include <unistd.h>
#endif

namespace gt::app {

class ControlLink {
public:
    static constexpr std::size_t kLine = 1u << 20; // the longest command
    static constexpr std::size_t kHello = 512;     // before the secret

    // `name`: the socket's path, or the pipe's name after \\.\pipe\.
    ControlLink(const std::string &name, std::string secret) : secret_(std::move(secret)) { listen_on(name); }
    ControlLink(const ControlLink &) = delete;
    ControlLink &operator=(const ControlLink &) = delete;

    // The next command of a client that has given the secret. nullopt when there is none; only when `wait` is false.
    std::optional<std::string> next(bool wait) {
        for (;;) {
            if (!accepted(wait)) return std::nullopt;
            if (const auto eol = pending_.find('\n'); eol != std::string::npos) {
                std::string line = pending_.substr(0, eol);
                pending_.erase(0, eol + 1);
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (trusted_) return line;
                if (line == "auth " + secret_) {
                    trusted_ = true;
                    reply("ok");
                } else {
                    drop();
                }
                continue;
            }
            if (pending_.size() > (trusted_ ? kLine : kHello)) {
                drop();
                continue;
            }
            char buf[4096];
            const long n = receive(buf, sizeof buf, wait);
            if (n == 0) return std::nullopt;
            if (n < 0) drop();
            else pending_.append(buf, static_cast<std::size_t>(n));
        }
    }

    // A client that has given the secret is there.
    bool trusted() const { return trusted_; }

    // One line to the client; nothing without one that has given the secret.
    void reply(std::string_view text) {
        if (!trusted_) return;
        std::string line(text);
        for (char &c : line)
            if (c == '\n' || c == '\r') c = ' ';
        line += '\n';
        if (!send_all(line)) drop();
    }

#ifdef _WIN32
    ~ControlLink() { ::CloseHandle(pipe_); }

private:
    HANDLE pipe_ = INVALID_HANDLE_VALUE;
    bool connected_ = false;

    void listen_on(const std::string &name) {
        if (name.empty() || name.size() > 200 ||
            name.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.-") != name.npos)
            throw std::runtime_error("the connection's name must be letters, digits, '_', '.' or '-'");
        const std::string path = "\\\\.\\pipe\\" + name;
        // Never waits (PIPE_NOWAIT): the game's frames must go on. One instance, ours alone.
        pipe_ = ::CreateNamedPipeA(path.c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_FIRST_PIPE_INSTANCE,
                                   PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_NOWAIT | PIPE_REJECT_REMOTE_CLIENTS, 1,
                                   1u << 16, 1u << 16, 0, nullptr);
        if (pipe_ == INVALID_HANDLE_VALUE) throw std::runtime_error("cannot open the pipe " + path);
    }

    bool accepted(bool wait) {
        while (!connected_) {
            if (::ConnectNamedPipe(pipe_, nullptr)) continue; // it listens now
            const DWORD why = ::GetLastError();
            if (why == ERROR_PIPE_CONNECTED) {
                connected_ = true;
                trusted_ = secret_.empty();
                pending_.clear();
            } else if (why == ERROR_NO_DATA) { // came and went
                ::DisconnectNamedPipe(pipe_);
            } else if (!wait) {
                return false;
            } else {
                ::Sleep(5);
            }
        }
        return true;
    }

    // Bytes read; 0 when none are there (only without `wait`), below 0 when the client is gone.
    long receive(char *out, std::size_t n, bool wait) {
        for (;;) {
            DWORD got = 0;
            if (::ReadFile(pipe_, out, static_cast<DWORD>(n), &got, nullptr) && got != 0) return static_cast<long>(got);
            if (got == 0 && ::GetLastError() != ERROR_NO_DATA && ::GetLastError() != ERROR_SUCCESS) return -1;
            if (!wait) return 0;
            ::Sleep(1);
        }
    }

    bool send_all(const std::string &line) {
        for (std::size_t off = 0, idle = 0; off < line.size();) {
            DWORD sent = 0;
            if (!::WriteFile(pipe_, line.data() + off, static_cast<DWORD>(line.size() - off), &sent, nullptr)) return false;
            off += sent;
            if (sent != 0) idle = 0;
            else if (++idle > 2000) return false; // a client that does not read
            else ::Sleep(1);
        }
        return true;
    }

public:
    void drop() {
        ::DisconnectNamedPipe(pipe_);
        connected_ = false;
        trusted_ = false;
        pending_.clear();
    }
#else
    ~ControlLink() {
        drop();
        ::close(listen_);
    }

    void drop() {
        if (conn_ >= 0) ::close(conn_);
        conn_ = -1;
        trusted_ = false;
        pending_.clear();
    }

private:
    int listen_ = -1;
    int conn_ = -1;

    void listen_on(const std::string &path) {
        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        if (path.size() >= sizeof addr.sun_path) throw std::runtime_error("the connection's path is too long: " + path);
        std::memcpy(addr.sun_path, path.c_str(), path.size() + 1u);
        ::unlink(path.c_str());
        listen_ = ::socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
        // Only this user may connect (nobody can before listen).
        if (listen_ < 0 || ::bind(listen_, reinterpret_cast<sockaddr *>(&addr), sizeof addr) != 0 ||
            ::chmod(path.c_str(), 0600) != 0 || ::listen(listen_, 4) != 0) {
            if (listen_ >= 0) ::close(listen_);
            throw std::runtime_error("cannot listen on " + path);
        }
    }

    static bool readable(int fd, bool wait) {
        pollfd p{fd, POLLIN, 0};
        int n = 0;
        do n = ::poll(&p, 1, wait ? -1 : 0);
        while (n < 0 && errno == EINTR);
        return n > 0;
    }

    bool accepted(bool wait) {
        while (conn_ < 0) {
            if (!readable(listen_, wait)) return false;
            conn_ = ::accept4(listen_, nullptr, nullptr, SOCK_CLOEXEC);
            if (conn_ < 0) continue;
            const timeval patience{2, 0}; // a client that does not read must not hold the game
            ::setsockopt(conn_, SOL_SOCKET, SO_SNDTIMEO, &patience, sizeof patience);
            trusted_ = secret_.empty();
            pending_.clear();
        }
        return true;
    }

    long receive(char *out, std::size_t n, bool wait) {
        if (!readable(conn_, wait)) return 0;
        const ssize_t got = ::read(conn_, out, n);
        return got > 0 ? static_cast<long>(got) : -1;
    }

    bool send_all(const std::string &line) {
        for (std::size_t off = 0; off < line.size();) {
            const ssize_t n = ::send(conn_, line.data() + off, line.size() - off, MSG_NOSIGNAL);
            if (n <= 0) return false;
            off += static_cast<std::size_t>(n);
        }
        return true;
    }
#endif

private:
    std::string secret_, pending_;
    bool trusted_ = false;
};

} // namespace gt::app
