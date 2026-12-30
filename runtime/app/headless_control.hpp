// The test connection: drive a running game from another process, one text command per line (tools/recomp/ctl.py).
// Commands are served at vblank boundaries. Two ways to open it (the transport is app/control_link.hpp):
//   --control <socket>   (Linux) guest time stands still between commands, so a session replays exactly from the
//                        input script it writes. `fork` clones the whole machine.
//   environment          GT_BEYOND_CONTROL (socket path; on Windows a pipe's name) and GT_BEYOND_CONTROL_SECRET, set
//                        by the program that starts the game (gtmod dev, the Studio), which first sends
//                        "auth <secret>". The game runs on while it waits. A game started otherwise opens nothing.
//   run <us>             advance guest time              pad [buttons] [lx=N] [ly=N] [accel=N] [brake=N]
//                                                        hold until changed
//   shot <png>           write the displayed frame       peek <addr> <len>             guest RAM as hex
//   poke <addr> <hex>    write guest RAM (not in the input script, so not replayed)
//   ram <file>           dump guest RAM                  script <file>                 write the inputs so far
//   render on|off        skip GE drawing: several times faster; turn it on a few frames before a shot
//   art on|off           the GPU renderer's own drawings, as Options switches them
//   set <key> <value>    a setting of the PC, by its place in the list, as Options sets it: set car_lighting 1
//   mouse <x> <y> [left] [right] | off   the PC's mouse at a pixel of 480x272, the buttons held until changed;
//                                        'wheel=N' turns it (not in the input script, so not replayed)
//   key <name>           the source a waiting press-to-set takes (SDL scancode or Pad* name)
//   gerec <file> <n>     record the GE work of the next n vblanks (tools/ge/bench.cpp)
//   audio <file>|off     write the sound from now on: raw 44.1 kHz stereo s16
//   reload <mod>         read the scripts, pictures, sounds and texts of one mod again; answers once it runs
//   find <x> <y>         the pictures drawn at a pixel of 480x272, the topmost first, as JSON: [{"name": of the file
//                        in pictures/replace/ that takes its place, "palette", "key", "width", "height"}], and "why"
//                        for "name" where none can ("text", "made", "mod" with "file", "mod_car")
//   find click | off     take the next click in the game's window for that, instead of the game; or no more
//   find                 "waiting", what the click found, once, or "off"
//   picture <x> <y>      the topmost of them: "none", or key=<HD key>
//                        [palette=<HD key>] size=<W>x<H> [file=<name in the HD pack or the mod>]
//   fork <socket> <log>  child serves <socket> (--control only)
//   quit
#pragma once

#include "app/control_link.hpp"
#include "core/core.hpp"
#include "mod/menu_mouse.hpp"
#include "mod/text_entry.hpp"

#include <csignal>
#include <cstdlib>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#ifndef _WIN32
#include <fcntl.h>
#endif

namespace gt::app {

class HeadlessControl {
public:
    std::function<bool(const std::string &)> shot;
    std::function<bool(const std::string &)> key; // a key or pad button press for press-to-set
    std::function<void(bool)> render; // GE drawing on/off
    std::function<void(bool)> art;
    std::function<bool(const std::string &, int)> set;
    std::function<void(const std::string &, std::uint32_t)> record_ge;
    std::function<void()> after_fork; // runs in the child
    // Work the game does over its next frames: asked after each, until it gives the reply's line.
    using Answer = std::function<std::optional<std::string>()>;
    std::function<Answer(const std::string &)> reload;
    std::function<Answer(int, int)> picture, find;
    // Gives the next click in the window to its argument, at a pixel of 480x272; null: to the game again.
    std::function<void(std::function<void(int, int)>)> next_click;

    // --control: no secret, the game waits for each command.
    explicit HeadlessControl(const std::string &name, const std::string &secret = {})
        : link_(std::make_unique<ControlLink>(name, secret)), live_(!secret.empty()) {
#ifndef _WIN32
        std::signal(SIGCHLD, SIG_IGN);
        std::signal(SIGPIPE, SIG_IGN);
#endif
    }

    // The connection the starting program asked for through the environment; null, with nothing opened, when it asked
    // for none. Both variables are taken away: a program the game starts must not open it again.
    static std::unique_ptr<HeadlessControl> from_environment() {
        const auto take = [](const char *variable) {
            const char *value = std::getenv(variable);
            std::string out = value != nullptr ? value : "";
#ifdef _WIN32
            ::_putenv_s(variable, "");
            ::SetEnvironmentVariableA(variable, nullptr);
#else
            ::unsetenv(variable);
#endif
            return out;
        };
        const std::string name = take("GT_BEYOND_CONTROL"), secret = take("GT_BEYOND_CONTROL_SECRET");
        if (name.empty() || secret.size() < 16) return nullptr;
        return std::make_unique<HeadlessControl>(name, secret);
    }

    bool live() const { return live_; }

    // Call once per vblank; returns when the guest should run on.
    void serve(Runtime &rt) {
        const std::uint64_t now = gt::core::virtual_time_us();
        if (mouse_) gt::core::g_ctrl_buttons = gt::pc::g_menu_mouse.frame(!pad_.idle());
        if (waiting_) {
            const std::optional<std::string> answer = waiting_();
            if (!answer && now < give_up_us_) return;
            waiting_ = nullptr;
            const std::string text = answer ? *answer : "error: not done yet: the game's scripts do not run here; it happens when a menu opens";
            if (click_ == Click::Looking) click_ = Click::Found, found_ = text;
            else link_->reply(text);
        }
        if (now < resume_us_) return;
        if (running_) {
            running_ = false;
            reply("ok " + std::to_string(now));
        }
        if (clicked_) {
            click_ = Click::Looking;
            wait_for(find(clicked_->first, clicked_->second), now);
            clicked_.reset();
        }
        while (!rt.stopped() && !running_ && !waiting_) {
            const std::optional<std::string> line = link_->next(!live_);
            if (!line) break;
            execute(rt, *line, now);
        }
        if (click_ != Click::Off && !link_->trusted()) await_click(false);  // who asked for it is gone
    }

private:
    std::unique_ptr<ControlLink> link_;
    bool live_ = false;
    bool running_ = false;
    bool mouse_ = false;
    std::uint64_t resume_us_ = 0, give_up_us_ = 0;
    Answer waiting_;
    enum class Click { Off, Awaited, Looking, Found } click_ = Click::Off;
    std::optional<std::pair<int, int>> clicked_;
    std::string found_;
    gt::core::ScriptedInput pad_{};

    void reply(const std::string &text) { link_->reply(text); }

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

#ifndef _WIN32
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
#endif

    void wait_for(Answer answer, std::uint64_t now) {
        waiting_ = std::move(answer);
        give_up_us_ = now + 10'000'000;
    }

    void await_click(bool on) {
        click_ = on ? Click::Awaited : Click::Off;
        clicked_.reset();
        next_click(on ? [this](int x, int y) { clicked_ = {x, y}; } : std::function<void(int, int)>());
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
        } else if (cmd == "set") {
            int value = 0;
            if (!(in >> a >> value) || !set || !set(a, value)) return reply("error: no such setting or value");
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
        } else if (cmd == "reload") {
            std::getline(in >> std::ws, a);
            if (!reload) return reply("error: this program cannot reload");
            return wait_for(reload(a), now);
        } else if (cmd == "find" && !(in >> std::ws >> a)) {
            if (click_ == Click::Found) return click_ = Click::Off, reply(found_);
            return reply(click_ == Click::Off ? "ok off" : "ok waiting");
        } else if (cmd == "find" && (a == "click" || a == "off")) {
            if (!next_click) return reply("error: this program has no window to click in");
            await_click(a == "click");
        } else if (cmd == "picture" || cmd == "find") {
            int x = -1, y = -1;
            if (!(std::istringstream(line.substr(line.find(cmd) + cmd.size())) >> x >> y) || x < 0 || x >= 480 || y < 0 || y >= 272) return reply("error: " + cmd + " <x 0..479> <y 0..271>");
            const auto &look = cmd == "find" ? find : picture;
            if (!look) return reply("error: this program cannot say");
            return wait_for(look(x, y), now);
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
#ifndef _WIN32
        } else if (cmd == "fork" && !live_) {
            in >> a >> b;
            auto child_link = std::make_unique<ControlLink>(a, std::string());
            const pid_t child = ::fork();
            if (child < 0) return reply("error: fork");
            if (child == 0) {
                link_ = std::move(child_link);
                reopen_files();
                if (after_fork) after_fork();
                gt::core::g_log.close();
                gt::core::g_log.open(b, std::ios::out | std::ios::trunc);
                return;
            }
#endif
        } else if (cmd == "quit") {
            rt.stop("control: quit");
        } else {
            return reply("error: unknown command " + cmd);
        }
        reply("ok " + std::to_string(now));
    }
};

} // namespace gt::app
