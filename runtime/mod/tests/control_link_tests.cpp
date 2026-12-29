// The test connection's transport (app/control_link.hpp), on this system's kind: a Unix socket, on Windows a pipe.
// Without the secret nothing is answered.
#include <filesystem>
#include <string>
#include <thread>

#include "app/control_link.hpp"
#include "control_client.hpp"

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
