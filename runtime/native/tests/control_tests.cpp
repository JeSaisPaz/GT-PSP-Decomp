// The test connection's commands (app/headless_control.hpp): it is there only for the program that asked for it, and a
// click in the window is taken once, for whoever asked.
#include "arena_preinit.h"
#include "guest_ram.hpp"

#include "app/headless_control.hpp"
#include "mod/tests/control_client.hpp"

#include <filesystem>
#include <functional>
#include <string>

namespace {

void set(const char *name, const std::string &value) {
    value.empty() ? ::unsetenv(name) : ::setenv(name, value.c_str(), 1);
}

} // namespace

int main() {
    if (gt_arena_verify_preinit(64ull << 20) != GT_ARENA_OK) return 1;
    const std::string secret(16, 'x');
    const std::string name = (std::filesystem::temp_directory_path() / ("gt_control_" + std::to_string(::getpid()))).string();
    // A game somebody plays: no variables. Nor does half of what is needed open anything.
    using gt::app::HeadlessControl;
    set("GT_BEYOND_CONTROL", "");
    set("GT_BEYOND_CONTROL_SECRET", "");
    check(HeadlessControl::from_environment() == nullptr, "a game started normally has no connection");
    for (const std::string &half : {std::string(), secret.substr(1)}) {
        set("GT_BEYOND_CONTROL", name);
        set("GT_BEYOND_CONTROL_SECRET", half);
        check(HeadlessControl::from_environment() == nullptr, "nor does one without a secret, or with a short one");
        check(std::getenv("GT_BEYOND_CONTROL") == nullptr, "and it tells no program it starts");
    }
    check(!std::filesystem::exists(name), "nothing was opened");

    set("GT_BEYOND_CONTROL", name);
    set("GT_BEYOND_CONTROL_SECRET", secret);
    const auto control = HeadlessControl::from_environment();
    check(control != nullptr && control->live(), "the program that asked for it has one");
    if (control == nullptr) return 1;
    auto rt = gt::native::make_arena_runtime(gt::native::kHleRamSmall);

    std::function<void(int, int)> click;
    std::string looked;
    int frames = 0;
    control->find = [&](int x, int y) {
        looked = std::to_string(x) + "," + std::to_string(y);
        frames = 0;
        return [&frames]() -> std::optional<std::string> { return ++frames < 3 ? std::nullopt : std::optional<std::string>("ok [1]"); };
    };
    {
        Client client(name);
        const auto ask = [&](const std::string &line) {
            client.say(line + "\n");
            for (int frame = 0; frame < 4; ++frame) control->serve(*rt);
            return client.hear();
        };
        check(ask("auth " + secret) == "ok", "the secret is answered");
        check(ask("find") == "ok off", "nobody waits for a click");
        check(ask("find 12 34") == "ok [1]" && looked == "12,34", "a place of the screen");
        check(ask("find 480 0").starts_with("error"), "no place of the screen");
        check(ask("find here").starts_with("error"), "no place at all");
        check(ask("find 5 abc").starts_with("error") && looked == "12,34", "half a place");
        check(ask("find click").starts_with("error"), "no window");

        control->next_click = [&](std::function<void(int, int)> taker) { click = std::move(taker); };
        check(ask("find click").starts_with("ok") && click, "the window is told");
        check(ask("find") == "ok waiting", "not clicked yet");
        looked.clear();
        click(7, 8);
        check(ask("find") == "ok [1]" && looked == "7,8", "what the click found");
        check(ask("find") == "ok off", "it is told once");
        ask("find click");
        check(ask("find off").starts_with("ok") && !click && ask("find") == "ok off", "taken back");
        ask("find click");
        check(static_cast<bool>(click), "waits again");
    }
    for (int frame = 0; frame < 100 && click; ++frame) control->serve(*rt);
    check(!click, "who asked is gone: the next click is the game's");
    std::filesystem::remove(name);
    return failures != 0;
}
