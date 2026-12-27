// gt_headless --control <socket>: drive a headless run from another process, one text command per line
// over a Unix socket (tools/recomp/ctl.py). Commands are served at vblank boundaries, so guest time
// stands still between them and a session replays exactly from the input script it
// writes. `fork` clones the whole machine: explore or sweep from one booted state.
//   run <us>             advance guest time              pad [buttons] [lx=N] [ly=N] [accel=N] [brake=N]
//                                                        hold until changed
//   shot <png>           write the displayed frame       peek <addr> <len>             guest RAM as hex
//   poke <addr> <hex>    write guest RAM (not in the input script, so not replayed)
//   ram <file>           dump guest RAM                  script <file>                 write the inputs so far
//   render on|off        skip GE drawing: several times faster; turn it on a few frames before a shot
//   art on|off           the GPU renderer's own drawings, as Options switches them
//   mouse <x> <y> [left] [right] | off   the PC's mouse at a pixel of 480x272, the buttons held until changed;
//                                        'wheel=N' turns it (not in the input script, so not replayed)
//   key <name>           the source a waiting press-to-set takes (SDL scancode or Pad* name)
//   gerec <file> <n>     record the GE work of the next n vblanks (tools/ge/bench.cpp)
//   audio <file>|off     write the sound from now on: raw 44.1 kHz stereo s16
//   fork <socket> <log>  child serves <socket>           quit
#pragma once

#include "core/core.hpp"
#include "mod/menu_mouse.hpp"
#include "mod/text_entry.hpp"

#include <csignal>
#include <fcntl.h>
#include <memory>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

namespace gt::app {

class HeadlessControl {
public:
    std::function<bool(const std::string &)> shot;
    std::function<bool(const std::string &)> key; // a key or pad button press for press-to-set
    std::function<void(bool)> render; // GE drawing on/off
    std::function<void(bool)> art;
    std::function<void(const std::string &, std::uint32_t)> record_ge;
    std::function<void()> after_fork; // runs in the child

    explicit HeadlessControl(const std::string &path) {
        std::signal(SIGCHLD, SIG_IGN);
        std::signal(SIGPIPE, SIG_IGN);
        listen_on(path);
    }

    // Call once per vblank; returns when the guest should run on.
    void serve(Runtime &rt) {
        const std::uint64_t now = gt::core::virtual_time_us();
        if (mouse_) gt::core::g_ctrl_buttons = gt::pc::g_menu_mouse.frame(!pad_.idle());
        if (now < resume_us_) return;
        if (running_) {
            running_ = false;
            reply("ok " + std::to_string(now));
        }
        while (!rt.stopped() && !running_) {
            if (conn_ < 0) {
                conn_ = ::accept4(listen_, nullptr, nullptr, SOCK_CLOEXEC);
                pending_.clear();
                continue;
            }
            const auto eol = pending_.find('\n');
            if (eol == std::string::npos) {
                char buf[4096];
                const ssize_t n = ::read(conn_, buf, sizeof buf);
                if (n <= 0) {
                    ::close(conn_);
                    conn_ = -1;
                } else {
                    pending_.append(buf, static_cast<std::size_t>(n));
                }
                continue;
            }
            const std::string line = pending_.substr(0, eol);
            pending_.erase(0, eol + 1);
            execute(rt, line, now);
        }
    }

private:
    int listen_ = -1;
    int conn_ = -1;
    bool running_ = false;
    bool mouse_ = false;
    std::uint64_t resume_us_ = 0;
    std::string pending_;
    gt::core::ScriptedInput pad_{};

    void listen_on(const std::string &path) {
        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        if (path.size() >= sizeof addr.sun_path) throw psprecomp::Error("--control path too long: " + path);
        std::memcpy(addr.sun_path, path.c_str(), path.size() + 1u);
        ::unlink(path.c_str());
        listen_ = ::socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
        if (listen_ < 0 || ::bind(listen_, reinterpret_cast<sockaddr *>(&addr), sizeof addr) != 0 ||
            ::listen(listen_, 4) != 0)
            throw psprecomp::Error("--control cannot listen on " + path);
    }

    void reply(const std::string &text) {
        if (conn_ < 0) return;
        const std::string line = text + "\n";
        for (std::size_t off = 0; off < line.size();) {
            const ssize_t n = ::write(conn_, line.data() + off, line.size() - off);
            if (n <= 0) return;
            off += static_cast<std::size_t>(n);
        }
    }

    // A pad state holds until the next `pad`: close the open interval and start the new one.
    void set_pad(const std::string &spec, std::uint64_t now) {
        auto &inputs = gt::core::g_scripted_inputs;
        if (!pad_.idle()) {
            std::erase_if(inputs, [](const auto &e) { return e.end_us == UINT64_MAX; });
            pad_.end_us = now;
            if (pad_.end_us > pad_.start_us) inputs.push_back(pad_);
        }
        pad_ = gt::core::parse_pad(spec);
        pad_.start_us = now;
        pad_.end_us = UINT64_MAX;
        if (!pad_.idle()) inputs.push_back(pad_);
    }

    // Forked file descriptors share their offsets with the parent; give the child its own.
    static void reopen_files() {
        for (const auto &e : std::filesystem::directory_iterator("/proc/self/fd")) {
            const int fd = std::atoi(e.path().filename().c_str());
            const int flags = ::fcntl(fd, F_GETFL);
            std::error_code ec;
            if (flags < 0 || !std::filesystem::is_regular_file(e.path(), ec)) continue;
            const off_t pos = ::lseek(fd, 0, SEEK_CUR);
            const int own = ::open(e.path().c_str(), flags & (O_ACCMODE | O_APPEND));
            if (own < 0) continue;
            ::lseek(own, pos, SEEK_SET);
            ::dup2(own, fd);
            ::close(own);
        }
    }

    void execute(Runtime &rt, const std::string &line, std::uint64_t now) {
        std::istringstream in(line);
        std::string cmd, a, b;
        in >> cmd;
        if (cmd == "run") {
            std::uint64_t us = 0;
            in >> us;
            resume_us_ = now + us;
            running_ = true;
            return;
        }
        if (cmd == "pad") {
            std::getline(in, a);
            // The game may already have sampled the pad in this microsecond; from the next one on, the live
            // session and a replay of its script see the same input.
            set_pad(a, now + 1u);
        } else if (cmd == "mouse") {
            mouse_ = true;
            auto &mouse = gt::pc::g_menu_mouse;
            int x = 0, y = 0;
            if (in >> x >> y) mouse.move(std::pair{x, y});
            else mouse.off();
            bool left = false, right = false;
            in.clear();
            for (std::string word; in >> word;) {
                left |= word == "left";
                right |= word == "right";
                if (word.starts_with("wheel=")) mouse.wheel(std::atoi(word.c_str() + 6));
            }
            mouse.click(false, left);
            mouse.click(true, right);
        } else if (cmd == "key") {
            std::getline(in >> std::ws, a);
            if (!key || !key(a)) return reply("error: no key capture waiting");
        } else if (cmd == "write") {  // letters for a field of a page, or the key that ends it
            std::getline(in >> std::ws, a);
            auto &entry = gt::pc::g_text_entry;
            if (!entry.active()) return reply("error: no text is written");
            if (a == "Return" || a == "Escape") entry.finish(a == "Return");
            else if (a == "Backspace") entry.erase();
            else entry.type(a);
        } else if (cmd == "shot") {
            in >> a;
            if (!shot || !shot(a)) return reply("error: no frame");
        } else if (cmd == "render") {
            in >> a;
            render(a != "off");
        } else if (cmd == "art") {
            in >> a;
            if (!art) return reply("error: only with the GPU renderer");
            art(a != "off");
        } else if (cmd == "audio") {
            in >> a;
            gt::core::g_audio_output_hook = nullptr;
            if (a != "off")
                gt::core::g_audio_output_hook = [out = std::make_shared<std::ofstream>(a, std::ios::binary)](const std::int16_t *samples, std::uint32_t frames) {
                    out->write(reinterpret_cast<const char *>(samples), static_cast<std::streamsize>(frames) * 4);
                };
        } else if (cmd == "gerec") {
            std::uint32_t frames = 0;
            in >> a >> frames;
            if (frames == 0) return reply("error: gerec <file> <vblanks>");
            record_ge(a, frames);
        } else if (cmd == "peek") {
            std::uint32_t len = 0;
            in >> a >> len;
            const auto addr = static_cast<std::uint32_t>(std::strtoul(a.c_str(), nullptr, 0));
            if (!rt.memory().contains(addr, len)) return reply("error: address");
            static constexpr char kHex[] = "0123456789abcdef";
            const std::uint8_t *p = rt.memory().raw_pointer(addr, len);
            std::string hex(2u * len, '0');
            for (std::uint32_t i = 0; i < len; ++i) {
                hex[2u * i] = kHex[p[i] >> 4];
                hex[2u * i + 1u] = kHex[p[i] & 15u];
            }
            return reply("ok " + hex);
        } else if (cmd == "poke") {
            std::string hex;
            in >> a >> hex;
            const auto addr = static_cast<std::uint32_t>(std::strtoul(a.c_str(), nullptr, 0));
            const auto len = static_cast<std::uint32_t>(hex.size() / 2u);
            if (len == 0 || hex.size() % 2u || hex.find_first_not_of("0123456789abcdefABCDEF") != hex.npos ||
                !rt.memory().contains(addr, len))
                return reply("error: poke <addr> <hex bytes>");
            std::uint8_t *p = rt.memory().raw_pointer(addr, len);
            for (std::uint32_t i = 0; i < len; ++i)
                p[i] = static_cast<std::uint8_t>(std::stoul(hex.substr(2u * i, 2u), nullptr, 16));
        } else if (cmd == "ram") {
            in >> a;
            const auto ram = rt.memory().ram_view();
            std::ofstream(a, std::ios::binary).write(reinterpret_cast<const char *>(ram.data()),
                                                     static_cast<std::streamsize>(ram.size()));
        } else if (cmd == "script") {
            in >> a;
            std::ofstream out(a);
            for (const auto &e : gt::core::g_scripted_inputs)
                out << e.start_us << ' ' << std::min(e.end_us, now + 1u) << gt::core::format_pad(e) << '\n';
        } else if (cmd == "fork") {
            in >> a >> b;
            const int old_listen = listen_;
            listen_on(a);
            const pid_t child = ::fork();
            if (child < 0) return reply("error: fork");
            if (child != 0) {
                ::close(listen_);
                listen_ = old_listen;
            } else {
                ::close(old_listen);
                ::close(conn_);
                conn_ = -1;
                pending_.clear();
                reopen_files();
                if (after_fork) after_fork();
                gt::core::g_log.close();
                gt::core::g_log.open(b, std::ios::out | std::ios::trunc);
                return;
            }
        } else if (cmd == "quit") {
            rt.stop("control: quit");
        } else {
            return reply("error: unknown command " + cmd);
        }
        reply("ok " + std::to_string(now));
    }
};

} // namespace gt::app
