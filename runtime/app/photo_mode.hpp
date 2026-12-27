// The photo mode: a race or a replay stands still, a free camera, exposure and blur as on a real one, and a picture
// larger than the screen saved as a file. It belongs to the program, not to the mods: the camera is
// mod/api/race_camera.hpp's, the picture platform/gpu_ge.hpp's, and the panel is drawn here over the finished frame.
#pragma once

#include "app/photo_file.hpp"
#include "ge/hdtex.hpp"
#include "mod/api/race_camera.hpp"
#include "platform/gpu_ge.hpp"
#include "platform/input.hpp"
#include "platform/window.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <vector>

namespace gt::app {

class PhotoMode {
  public:
    struct Host {
        // The picture without the panel; empty with a reason. Whether it has the enhanced renderer's effects.
        std::function<std::vector<std::uint32_t>(const platform::GpuGe::Photo &, std::uint32_t &, std::uint32_t &, platform::PhotoFault &)> take;
        bool effects = true;
        std::uint32_t scale = 1;             // of the picture on the screen, 480x272 times this
        std::filesystem::path folder;        // of the photos; made when the first one is saved
        std::function<std::string(const std::string &label)> course;  // its name for the player
        std::uint32_t language = 1;          // the PSP's: 2 French, 3 Spanish, else English
        gt::ge::DrawSvg draw = nullptr;
        std::filesystem::path drawings;      // hdart.zip, for the letters
        std::function<void(const std::filesystem::path &)> show_folder;
    };
    explicit PhotoMode(Host host);
    ~PhotoMode();

    // Once a frame, before the game reads its buttons. True while it is open: then the game gets none.
    bool frame(const HostInput &input, const platform::Window::Mouse &mouse);
    bool open() const { return open_; }
    // Opens when a race or replay stands still or can: false otherwise.
    bool start();
    void leave();

    platform::GpuGe::Look look() const { return original_ || !open_ ? platform::GpuGe::Look{} : look_; }
    bool scene_only() const { return open_ && !with_display_; }
    // What lies over the finished frame. Pixels stay until the next call.
    const std::vector<platform::GpuGe::Layer> &layers();

  private:
    enum Row { Movement, Speed, Fov, Roll, Blur, Focus, Exposure, Colour, Warmth, Vignette, Grain, Grid, Display, Kind, Size, Take, Album, Folder, Reset, kRows };
    static constexpr int kTabs = 5;
    struct Sheet;
    struct Picture {
        std::vector<std::uint32_t> rgba;
        platform::GpuGe::Layer layer;
        std::string key;
    };

    bool available(int row) const;
    float share(int row) const;                  // where the slider's knob is, 0 to 1; below 0: no slider
    void set_share(int row, float share);
    void step(int row, int by);
    void press(int row);
    void reset();
    void look_for_photos();
    void change_tab(int by);
    int row() const;                             // the chosen one
    int rows() const;                            // how many the tab has
    float panel_height() const;
    void move(const HostInput &input, const platform::Window::Mouse &mouse);
    std::string value(int row) const;
    void take();
    void say(std::string text, float seconds);
    void say_failed(platform::PhotoFault fault);
    bool draw(Picture &to, const std::string &key, float x, float y, float width, float height, const std::function<void(Sheet &)> &what);

    Host host_;
    gt::ge::Drawings letters_;
    bool open_ = false, stopped_ = false, hidden_ = false;
    mod::race::Shot start_{};
    float eye_[3] = {}, yaw_ = 0, pitch_ = 0, roll_ = 0, fov_ = 45;
    float speed_[3] = {}, turn_[2] = {};         // what is left of the last movement
    bool steps_ = false, with_display_ = false, original_ = false;
    int pace_ = 4, grid_ = 0, size_ = 0;
    int tab_ = 0, place_[kTabs] = {};            // and the chosen line of each tab
    platform::GpuGe::Look look_{};
    std::uint32_t held_ = ~0u;
    int repeat_held_ = 0;                       // frames an arrow is held
    bool stepped_[5] = {}, drags_ = false, slides_ = false, pad_ = false;
    int asked_ = 0;                              // frames until the photo is taken: the panel says so first
    std::string said_;
    float said_for_ = 0;
    std::future<platform::PhotoFault> writing_;
    std::filesystem::path written_;
    std::vector<std::filesystem::path> photos_;  // the newest first
    int album_ = 0;
    std::future<SmallPhoto> reading_;
    SmallPhoto shown_;
    platform::GpuGe::Layer shown_layer_;
    std::filesystem::path shown_path_;
    Picture panel_, help_, hint_, line_;
    std::vector<platform::GpuGe::Layer> layers_;
    std::uint64_t version_ = 0;
    int offered_ = 0;                            // frames a replay has shown how to get here
};

} // namespace gt::app
