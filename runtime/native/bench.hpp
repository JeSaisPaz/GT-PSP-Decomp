// The benchmark of the main menu's second page (runtime/mod/parts/benchmark): three runs of one minute of the
// game's time, the same frames on every PC, as fast as the PC can.
//
// The runs happen in a second gt_native (`--bench DIR`): a new game in a folder of its own, without mods, with a copy
// of the player's settings. So his career, records, options and place in the menus cannot be touched, however a run
// ends. This process only waits for it, its window hidden. The second one is driven by the same part, which asks the
// host function "bench" what it is to do; its inputs go by the game's own time, so both runs of it are the same.
#pragma once

#include <filesystem>
#include <functional>
#include <memory>
#include <string>

namespace gt::app {
struct LaunchOptions;
}
namespace gt::pc {
class SettingsHost;
}
namespace psprecomp {
class Runtime;
}

namespace gt::native {

class NativeWindow;

class Benchmark {
public:
    // job: the folder --bench names, empty in the player's own game.
    Benchmark(int argc, char **argv, std::filesystem::path job);
    ~Benchmark();
    Benchmark(const Benchmark &) = delete;
    Benchmark &operator=(const Benchmark &) = delete;

    bool child() const;
    // After mount_game and the window: from here on the host function "bench" answers. ms0 is the player's stick.
    void attach(NativeWindow *window, pc::SettingsHost &pc, psprecomp::Runtime &rt, const app::LaunchOptions &launch,
                const std::filesystem::path &ms0);
    // At each vblank, before the window takes in what happened. capture(path) writes the shown picture to a PNG.
    void vblank(const std::function<bool(const std::string &)> &capture);
    // The second game, after the window has read pad and keys: they are thrown away, but for breaking off.
    void input();
    // The run is over (also because the window was closed): the second game writes what it has to say.
    void ended();

private:
    struct State;
    std::unique_ptr<State> s_;
};

} // namespace gt::native
